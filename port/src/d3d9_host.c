/* d3d9_host.c —— 重写的 D3D9/COM 宿主层
 *
 * 设计原则（用户指定）：
 *   - D3D9 保留为 API 面：设备对象、纹理对象、方法编号与真实 D3D9 一致
 *   - 底下换成我们自己的薄层：绘制最终交给 r2d.c 的 4 个原语
 *   - 不依赖 DrawIndexedPrimitiveUP 的索引、SetRenderTarget、真实的 LockRect 内存语义
 *
 * 栈规约（已由 hle.c 现有实现确认）：
 *   [r4]     = 返回地址
 *   [r4+4]   = 第 1 个参数（COM 方法里就是 this）
 *   [r4+4+4i]= 第 i+1 个参数
 *   退出：g->r[4] += 4 + 4*参数个数（参数个数含 this）
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "x86rt.h"
#include "mb_psvmem.h"

/* ---- 外部依赖 ---- */
extern unsigned char *hle_fb_ptr(void);   /* hle.c 里的 640x480 RGB 帧缓冲 */
extern void r2d_clear(unsigned char *fb, unsigned char r, unsigned char g, unsigned char b);
extern void r2d_title_frame(unsigned char *fb, int logo_idx, int show_text);
extern void r2d_fill(unsigned char *fb, int x, int y, int w, int h,
                     unsigned char r, unsigned char g, unsigned char b, unsigned char a);

/* ---- 常量 ---- */
#define D9_DEV_BASE_IDX   512u
#define D9_DEV_MAX        200u
#define D9_TEX_MAX        1024u
#define D9_SURF_BASE_IDX  2624u   /* 深度表面方法区，stub 基址 0xA400 */
#define D9_SURF_MAX       64u

typedef struct {
    uint32_t va;
    uint32_t w, h;
    uint32_t pitch;
    uint32_t pix_va;
    unsigned refs;
    int      used; /* 0 free, 1 live, 2 retained until queued draws finish */
} d9_tex;

static d9_tex g_tex[D9_TEX_MAX];
#if defined(__vita__) && defined(__arm__)
#include "layout117.h"
unsigned char mb_role117[D9_TEX_MAX];
static unsigned char fxPage117[D9_TEX_MAX];
unsigned char skinSlot73[D9_TEX_MAX];
unsigned skinMode73;
#endif
#ifdef MB_GXM
static unsigned char *map_native46[D9_TEX_MAX];
static unsigned char pat_native102[D9_TEX_MAX];
static unsigned char quote_native107[D9_TEX_MAX];
/* The slot lifetime matches the d9 texture, not a guest wrapper.
   1 = font, 2 = portrait. Never inherit a sampler from a freed slot. */
unsigned char mb_detail64[D9_TEX_MAX];
static void detail_mark64(uint32_t va,unsigned kind);
#endif
#ifdef MB_GXM
#include <stdlib.h>
#include "portrait52.inc"
extern int mb_gpu_ready;
extern void mb_gpu_dirty(unsigned);
static const unsigned char *replay_v;
static unsigned sw_erase42,sw_add72;
static void mb_gpu_modify(d9_tex *);
static int retire96(d9_tex *);
#define VERT(va) (replay_v ? replay_v+((va)-vtx) : X86PTR2(g,(va)))
#else
#define VERT(va) X86PTR2(g,(va))
#define mb_gpu_modify(t) ((void)0)
#endif
static uint32_t g_tex_next = 0;
/* SETTEX_TRACK：当前绑定的纹理（SetTexture 方法 65） */
static uint32_t g_cur_tex = 0;
static uint32_t g_rt_aux[3];
static uint32_t g_rt = 0;   /* RT_FIX：当前渲染目标表面 */
static d9_tex  *g_cur_texp = 0;
/* LOCKTRACK: 游戏自带软件光栅化器，它 LockRect 拿到表面指针后自己写像素。
 * 我们 Present 时拷的是 g_rt，但游戏实际画的是它锁的那块 —— 所以永远读到 0。
 * 这里记录"最后一次被锁的表面"，Present 时优先拷它。*/
static d9_tex  *g_last_lock = 0;

int d9_frame_count = 0;
int d9_clear_count = 0;
int d9_draw_count  = 0;
uint32_t g_d9_title_idx = 0;
int g_d9_title_on = 0;


/* D9_DEV_ARGC：IDirect3DDevice9 每个方法的参数个数（含 this）。
 * 数值来自 D3D9 头文件的 vtable 定义。用于未显式处理的方法也能正确弹栈，
 * 避免 ESP 漂移（这是 8.17 事故的根因之一）。*/
static const unsigned char D9_DEV_ARGC[119] = {
/*   0 */ 3,1,1,1,1,1,2,2,3,2,
/*  10 */ 4,4,2,3,3,1,2,5,5,3,
/*  20 */ 2,4,3,9,10,8,7,7,9,9,
/*  30 */ 5,3,3,3,6,4,7,3,3,2,
/*  40 */ 2,1,1,7,3,3,3,2,2,2,
/*  50 */ 2,3,3,3,3,3,3,3,3,3,
/*  60 */ 1,2,2,2,3,3,4,4,4,4,
/*  70 */ 2,3,3,2,2,2,2,2,1,2,
/*  80 */ 1,4,7,5,9,7,3,2,2,2,
/*  90 */ 2,3,2,2,4,4,4,4,4,4,
/* 100 */ 5,5,3,3,2,2,3,2,2,4,
/* 110 */ 4,4,4,4,4,4,4,2,3,
};

/* ---------- 工具 ---------- */
static uint32_t A(X86Guest *g, unsigned i) { return RD32(g, g->r[4] + 4u + i * 4u); }

/* argc = 参数总数（含 this） */
static void d9_ret(X86Guest *g, uint32_t argc, uint32_t v)
{
    g->r[0] = v;
    g->r[4] += 4u + argc * 4u;
}

/* Texture and level-zero surface have distinct COM layouts. They share
 * ownership of a pixel buffer, allocated on first actual access. */
#define MB_TEX_IDX  3072u
#define MB_SURF_IDX 3136u
static uint32_t tex_base, tex_vt, surf_vt, device_va, backbuf;
static unsigned tex_live, tex_bytes;
/* R2: depth surfaces are descriptor-only in the CPU renderer. Their guest
 * addresses follow the 1024 texture slots; the old address overlapped VB0.
 * A creation returns one reference. Each binding owns another reference. */
#define MB_DEPTH_MAX 32u
#define MB_D3D_INVALID 0x8876086cu
#define MB_D3D_MISSING 0x88760866u
typedef struct {
    uint32_t va,w,h,format,samples,quality,refs;
} mb_depth_desc;
static mb_depth_desc depth_pool[MB_DEPTH_MAX], *bound_depth;
static uint32_t depth_base,depth_vt;
unsigned d9_coop_checks,d9_resets,d9_depth_creates;
static mb_depth_desc *depth_find(uint32_t va) {
    if(va<depth_base || (va-depth_base)%64u) return NULL;
    unsigned i=(va-depth_base)/64u;
    if(i>=MB_DEPTH_MAX || !depth_pool[i].refs || depth_pool[i].va!=va)return NULL;
    return &depth_pool[i];
}
static mb_depth_desc *depth_make(X86Guest *g,uint32_t w,uint32_t h,uint32_t fmt,uint32_t samples,uint32_t quality) {
    if(!w||!h||w>4096u||h>4096u)return NULL;
    for(unsigned i=0;i<MB_DEPTH_MAX;i++) {
        mb_depth_desc *ds=depth_pool+i;
        if(ds->refs)continue;
        uint32_t va=depth_base+64u*i;
        if(!mb_span(g,va,64u))return NULL;
        *ds=(mb_depth_desc){va,w,h,fmt,samples,quality,1u};
        WR32(g,va,depth_vt);
        return ds;
    }
    return NULL;
}
static void depth_bind(mb_depth_desc *next) {
    if(next==bound_depth)return;
    if(next)next->refs++;
    if(bound_depth)bound_depth->refs--;
    bound_depth=next;
}
static void depth_init(X86Guest *g,uint32_t objects,uint32_t vt,uint32_t stub) {
    memset(depth_pool,0,sizeof depth_pool);
    depth_base=objects+0x40000u+128u*D9_TEX_MAX;
    depth_vt=vt+0x4000u;
    for(unsigned i=0;i<D9_SURF_MAX;i++)
        WR32(g,depth_vt+4u*i,stub+(D9_SURF_BASE_IDX+i)*16u);
    bound_depth=depth_make(g,640u,480u,80u,0u,0u);
    d9_coop_checks=d9_resets=d9_depth_creates=0;
}
void d9_texture_init(X86Guest *g,uint32_t objects,uint32_t vt,uint32_t stub)
{
    depth_init(g,objects,vt,stub);
    tex_base=objects+0x40000u;
    tex_vt=vt+0x5000u;
    surf_vt=vt+0x5400u;
    device_va=objects+0x200u;
    for (unsigned i=0;i<64;i++) {
        WR32(g,tex_vt+4*i,stub+(MB_TEX_IDX+i)*16u);
        WR32(g,surf_vt+4*i,stub+(MB_SURF_IDX+i)*16u);
    }
}
static d9_tex *tex_find(uint32_t va)
{
    uint32_t offset=va-tex_base;
    if ((offset & 63u) || (offset>>7)>=D9_TEX_MAX) return NULL;
    d9_tex *t=&g_tex[offset>>7];
    return t->used ? t : NULL;
}
int mb_lockable_texture(X86Guest *g,uint32_t wrapper){
    if(!mb_span(g,wrapper,68u))return 0;
    uint32_t va=RD32(g,wrapper+8);
    d9_tex *t=tex_find(va);
    return t && t->va==va && tex_vt && RD32(g,va)==tex_vt && RD32(g,tex_vt+76);
}
uint32_t d9_tex_create(X86Guest *g,uint32_t w,uint32_t h)
{
    if (!w || !h || w>4096u || h>4096u || !tex_base) return 0;
    for (unsigned i=0;i<D9_TEX_MAX;i++) {
        unsigned slot=g_tex_next++ % D9_TEX_MAX;
        d9_tex *t=&g_tex[slot];
        if (t->used) continue;
        uint32_t va=tex_base+128u*slot;
        unsigned char *obj=mb_span(g,va,128u);
        if (!obj) return 0;
        memset(obj,0,128u);
        memset(t,0,sizeof(*t));
#if defined(__vita__) && defined(__arm__)
        skinSlot73[slot]=0;mb_role117[slot]=0;fxPage117[slot]=0;
#endif
        t->va=va; t->w=w; t->h=h; t->pitch=w*4u; t->used=1; t->refs=1;
        WR32(g,va,tex_vt); WR32(g,va+64u,surf_vt);
        WR32(g,va+56u,w); WR32(g,va+60u,h);
        tex_live++;
        if (tex_live<=4u || !(tex_live%32u))
            fprintf(stderr,"[texmem] va=%08X %ux%u live=%u bytes=%u\n",va,w,h,tex_live,tex_bytes);
        return va;
    }
    return 0;
}
static uint32_t d9_backbuffer(X86Guest *g)
{
    if (!backbuf) {
        uint32_t obj=d9_tex_create(g,640,480);
        if (obj) backbuf=obj+64u; /* device keeps its initial reference */
    }
    return backbuf;
}
static unsigned tex_release(d9_tex *t)
{
    extern void hle_heap_free(uint32_t);
    if (!t || !t->refs) return 0;
    if (--t->refs) return t->refs;
    if (g_last_lock==t) g_last_lock=NULL;
#ifdef MB_GXM
    if(t->used==2 || retire96(t))return 0;
#endif
    mb_gpu_modify(t);
#ifdef MB_GXM
    mb_detail64[t-g_tex]=0;
    quote_native107[t-g_tex]=0;
    if(map_native46[t-g_tex]){
        portrait_free52(map_native46[t-g_tex],portrait_blocks52[t-g_tex]);
        portrait_blocks52[t-g_tex]=0;
        map_native46[t-g_tex]=NULL;
        pat_native102[t-g_tex]=0;
    }
#endif
    if (t->pix_va) {
        tex_bytes-=t->pitch*t->h;
        hle_heap_free(t->pix_va);
    }
    t->used=0;
    tex_live--;
    return 0;
}
void mb_cg_tex_release(uint32_t va){tex_release(tex_find(va));}
extern const unsigned char *mb_cg_pixels(X86Guest*,uint32_t);
#ifdef MB_GXM
/* Native storage shares the texture lifetime, including delayed retirement. */
__attribute__((noinline,noclone))
const unsigned char *mb_pat_pixels102(X86Guest *g,uint32_t va){
    (void)g;
    d9_tex *t=tex_find(va);
    return t && !t->pix_va && pat_native102[t-g_tex] ? map_native46[t-g_tex] : NULL;
}
#endif
static const unsigned char *d9_external46(X86Guest *g,d9_tex *t){
#ifdef MB_GXM
    if(map_native46[t-g_tex])return map_native46[t-g_tex];
#endif
    return mb_cg_pixels(g,t->va);
}
static void tex_bind(uint32_t *bound,uint32_t va)
{
    if (*bound==va) return;
    d9_tex *next=tex_find(va), *old=tex_find(*bound);
    if (next) next->refs++;
    *bound=va;
    if (old) tex_release(old);
}
#include "glyph51.inc"
static uint32_t tex_pixels(X86Guest *g,d9_tex *t)
{
    extern uint32_t hle_heap_alloc_noreuse(uint32_t);
    if (!t || !t->used) return 0;
    if (!t->pix_va) {
        uint32_t n=t->pitch*t->h, p=hle_heap_alloc_noreuse(n);
        unsigned char *dst=mb_span(g,p,n);
        if (!dst) {
            static unsigned failed;
            if (failed++<8) fprintf(stderr,"[texheap] alloc FAIL n=%u live=%u bytes=%u\n",n,tex_live,tex_bytes);
            return 0;
        }
#ifdef MB_GXM
        /* A later CPU lock must preserve a page uploaded outside the guest. */
        unsigned idx=t-g_tex;
        const unsigned char *pat=pat_native102[idx]?mb_pat_pixels102(g,t->va):NULL;
        if(pat){
            mb_gpu_modify(t);
            memcpy(dst,pat,n);
            portrait_free52(map_native46[idx],portrait_blocks52[idx]);
            portrait_blocks52[idx]=0;
            map_native46[idx]=NULL;
            pat_native102[idx]=0;
        }else
#endif
            memset(dst,0,n);
        t->pix_va=p;
        tex_bytes+=n;
    }
    return t->pix_va;
}
#if defined(MB_GXM) && defined(MB_VITA)
/* 483110 builds a 1024 x 512 caption. A failed LockRect leaves 4BC1F0
 * writing at an invalid address and every subsequent caption draw on
 * the CPU. If the guest cannot supply 2 MiB, keep that exact texture on
 * the host and lock just one glyph at a time. The original renderer still
 * handles the font, combining marks, colors and character advance. */
int mb_result_glyph107(X86Guest *g){
    unsigned sp=g->r[4],fp=g->r[5],handle=g->r[2];
    if(RD32(g,0x55d1d0)!=5 || !mb_span(g,fp,8) || RD32(g,fp+4)!=0x483157 ||
       !mb_span(g,sp,20) || !mb_span(g,handle,4))return 0;
    unsigned obj=RD32(g,handle),font=RD32(g,sp+4);
    if(!mb_span(g,obj,68) || RD32(g,obj+64) || RD32(g,obj+16)!=21 ||
       !mb_span(g,font,16) || !mb_span(g,g->r[1],2))return 0;
    d9_tex *t=tex_find(RD32(g,obj+8));
    if(!t || t->used!=1 || !t->refs || t->pix_va || t->va!=RD32(g,obj+8) ||
       tex_find(RD32(g,obj+12))!=t || t->w!=1024 || t->h!=512 || t->pitch!=4096)return 0;
    unsigned idx=t-g_tex,bytes=t->pitch*t->h;
    if(!quote_native107[idx]){
        if(d9_external46(g,t) || tex_pixels(g,t))return 0;
        unsigned char *dst=malloc(bytes);
#ifdef __vita__
        if(!dst){
            int block=sceKernelAllocMemBlock("MBA_caption",SCE_KERNEL_MEMBLOCK_TYPE_USER_RW,bytes,NULL);
            if(block>0){
                void *p=NULL;
                if(sceKernelGetMemBlockBase(block,&p)<0 || !p)sceKernelFreeMemBlock(block);
                else {portrait_blocks52[idx]=block;dst=p;}
            }
        }
#endif
        /* tex_release owns the backing, including deferred destruction.
         * A failed allocation is remembered only for this texture. */
        quote_native107[idx]=1;
        if(dst){
            mb_gpu_modify(t);
            memset(dst,0,bytes);
            map_native46[idx]=dst;
        }
    }
    unsigned w=RD16(g,font+2),h=RD16(g,font+4),x=RD32(g,sp+8),y=RD32(g,sp+12);
    unsigned char *dst=map_native46[idx];
    if(dst && w && !(w%4) && w<=64 && h && h<=64 && x<=t->w-w && y<=t->h-h &&
       ((RD8(g,font+6)==2 && RD8(g,font+7)==4) || (RD8(g,font+6)==4 && RD8(g,font+7)==2))){
        extern uint32_t hle_heap_alloc_noreuse(uint32_t);
        extern void hle_heap_free(uint32_t),f_004BC1F0(X86Guest *);
        unsigned stride=w*4,tmp=hle_heap_alloc_noreuse(stride*h);
        unsigned char *row=mb_span(g,tmp,stride*h);
        if(row){
            unsigned pitch=RD32(g,obj+48),addr=RD32(g,obj+52);
            dst+=y*t->pitch+x*4;
            for(unsigned j=0;j<h;j++)memcpy(row+j*stride,dst+j*t->pitch,stride);
            WR32(g,obj+48,stride);WR32(g,obj+52,tmp);WR32(g,obj+64,1);
            WR32(g,sp+8,0);WR32(g,sp+12,0);
            f_004BC1F0(g);
            WR32(g,sp+8,x);WR32(g,sp+12,y);
            WR32(g,obj+48,pitch);WR32(g,obj+52,addr);WR32(g,obj+64,0);
            for(unsigned j=0;j<h;j++)memcpy(dst+j*t->pitch,row+j*stride,stride);
            hle_heap_free(tmp);
            return 1;
        }
        if(tmp)hle_heap_free(tmp);
    }
    /* No writable pixels: preserve the guest's character advance without
       letting the failed lock become a write to the low guest addresses. */
    unsigned c=RD8(g,g->r[1]);
    g->r[0]=(c>=0x20 && c<=0x7e)?1:2;
    g->r[4]=sp+4;
    return 1;
}
#endif
/* 00404711 -> 00403A70, immediately after the persistent texture is made.
   PGTX boss pages are tightly packed BGRA. Locking another 1 MiB staging
   texture can fail silently, leaving a valid but transparent character.
   Only consume a complete memory-backed page. Keep all other PC paths. */
#if defined(__vita__) && defined(__arm__)
#include "pal.h"
/* Only this guest and the exact 404580 input descriptor own this read.
   A yielded loader cannot redirect another guest's texture upload. */
static struct { X86Guest *g; pal_file *file; unsigned reader,ok; } pat_page106;
int mb_pat_page106(X86Guest *g,unsigned reader,pal_file *file){
    if(pat_page106.g)return 0;
    pat_page106.g=g;pat_page106.reader=reader;pat_page106.file=file;
    x86_call(g,0x404580u);
    unsigned ok=pat_page106.ok;
    memset(&pat_page106,0,sizeof pat_page106);
    return ok;
}
#endif
static int pat_upload102(X86Guest *g,int stream){
    const uint32_t sp=g->r[4], bytes=512u*512u*4u;
    if(g->r[5]!=512u || g->r[7]!=512u || !mb_span(g,sp,48) ||
       RD32(g,sp+0x24)!=0x404716u || RD32(g,sp+0x20)!=32u)return 0;
    uint32_t f=RD32(g,sp+0x2c),handle=RD32(g,sp+0x14);
    if(!f || !mb_span(g,f,76) || RD32(g,f+28)!=2u || RD32(g,f+60) ||
       !handle || !mb_span(g,handle,4))return 0;
    uint32_t base=RD32(g,f+4),pos=RD32(g,f+16),len=RD32(g,f+40);
    if(!base || pos<16 || pos>len || base>UINT32_MAX-pos ||
       (stream?(pos!=68 || len!=72):bytes>len-pos) ||
       !mb_span(g,base+pos-16,stream?16:bytes+16) || RD32(g,base+pos-16)!=0x58544750u)return 0;
    const unsigned char *src=mb_span(g,base+pos,stream?4:bytes);
    uint32_t obj=RD32(g,handle);
    if(!src || !obj || !mb_span(g,obj,12))return 0;
    d9_tex *t=tex_find(RD32(g,obj+8));
    if(!t || t->used!=1 || !t->refs || t->va!=RD32(g,obj+8) ||
       t->w!=512u || t->h!=512u ||
       t->pitch!=2048u || t->pix_va)return 0;
#ifdef MB_GXM
    unsigned idx=t-g_tex;
    if(map_native46[idx])return 0;
#endif
    uint32_t va=tex_pixels(g,t);
    unsigned char *dst=va?mb_span(g,va,bytes):NULL;
#ifdef MB_GXM
    if(!dst){
        dst=malloc(bytes);
#ifdef __vita__
        /* A fragmented C heap can still leave a full page in USER_RW. */
        if(!dst){
            int block=sceKernelAllocMemBlock("MBA_PAT",SCE_KERNEL_MEMBLOCK_TYPE_USER_RW,bytes,NULL);
            if(block<=0)return 0;
            void *p=NULL;
            if(sceKernelGetMemBlockBase(block,&p)<0 || !p){
                sceKernelFreeMemBlock(block);
                return 0;
            }
            portrait_blocks52[idx]=block;
            dst=p;
        }
#endif
        if(!dst)return 0;
        map_native46[idx]=dst;
        pat_native102[idx]=1;
    }
#endif
    if(!dst)return 0;
    mb_gpu_modify(t);
#if defined(__vita__) && defined(__arm__)
    if(stream)return pal_read(dst,bytes,pat_page106.file)==bytes;
#endif
    memcpy(dst,src,bytes);
    WR32(g,f+16,pos+bytes);
    return 1;
}
#if defined(__vita__) && defined(__arm__)
void mb_ring117(uint32_t va){
    d9_tex *t=tex_find(va);
    if(t && t->va==va && t->w==256 && t->h==256)fxPage117[t-g_tex]=1;
}
/* PAT also contains portraits, so don't classify every 512px page
   as a particle. This path observes the transfer, never consumes it. */
static void tagParticle117(X86Guest *g){
    unsigned sp=g->r[4],w=g->r[5];
    if((w!=512 && w!=256) || g->r[7]!=w || !mb_span(g,sp,48) ||
       RD32(g,sp+0x24)!=0x404716u || RD32(g,sp+0x20)!=32)return;
    unsigned f=RD32(g,sp+0x2c);
    if(!f || !mb_span(g,f,76) || RD32(g,f+28)!=2u)return;
    unsigned start=RD32(g,f+4),pos=RD32(g,f+16);
    if(!start || pos<60 || pos>RD32(g,f+40) || pos>UINT32_MAX-start)return;
    const char *meta=(const char*)mb_span(g,start+pos-60,60);
    if(!meta || memcmp(meta,"PGNM",4) || memcmp(meta+44,"PGTX",4))return;
    const char *name=meta+4;
    /* HERMES.PAT builds the Dust of Osiris body from these three pages.
       They must use the same camera as the CG anims and their shadows.
       Keep portraits and unrelated PAT uploads in their original space. */
    int dust122=w==512 && !memcmp(name,"parts_00",8) &&
        name[8]>='0' && name[8]<='2' && !memcmp(name+9,".BMP",5);
    if(!dust122 && memcmp(name,"ef00.bmp",9) && memcmp(name,"ef01.bmp",9) &&
       memcmp(name,"RingEff.bmp",12) && memcmp(name,"war_ef00.bmp",13))return;
    unsigned h=RD32(g,sp+0x14);
    if(!h || !mb_span(g,h,4))return;
    unsigned o=RD32(g,h);
    if(!o || !mb_span(g,o,12))return;
    unsigned va=RD32(g,o+8);
    d9_tex *t=va?tex_find(va):NULL;
    if(t && t->used==1 && t->va==va && t->w==w && t->h==w)fxPage117[t-g_tex]=1;
}
#endif
int mb_pat_upload102(X86Guest *g){
#if defined(__vita__) && defined(__arm__)
    tagParticle117(g);
    if(pat_page106.g==g && RD32(g,g->r[4]+0x2c)==pat_page106.reader){
        /* The compact stream contains no scanlines. On failure, finish
           this wrapper normally so the PAT destructor can release it. */
        pat_page106.ok=pat_upload102(g,1);
        return 1;
    }
#endif
    return pat_upload102(g,0);
}
/* 00418420 makes a transient square and immediately copies it into
   a second, persistent texture. 00418197 loops forever if LockRect
   fails. Use the original BGRA data directly for the full-size copy;
   do not reserve another guest allocation for the temporary surface. */
int mb_map_upload46(X86Guest *g,unsigned target){
    static uint32_t skip46;
    uint32_t sp=g->r[4];
    if(target==0x4de560u){
        if(!skip46 || skip46!=sp+16u || RD32(g,sp)!=0x418514u)return 0;
        skip46=0;
        g->r[0]=0;g->r[4]=sp+36u;return 1;
    }
    skip46=0;
    if(RD32(g,sp)!=0x4184efu)return 0;
    uint32_t addr=RD32(g,sp+8),w=RD32(g,sp+12),h=RD32(g,sp+16);
    uint32_t handle=g->r[7],obj=handle?RD32(g,handle):0;
    d9_tex *t=obj?tex_find(RD32(g,obj+8)):NULL;
    unsigned ok=0;
    if(t && w && w==h && t->w==w && t->h==h && w<=4096 && t->pitch==w*4u){
        unsigned size=t->pitch*h;
        if(addr){
            mb_gpu_modify(t);
            unsigned char *p=NULL;
#ifdef MB_GXM
            unsigned idx=t-g_tex;
            if(!t->pix_va && !map_native46[idx])map_native46[idx]=malloc(size);
            p=map_native46[idx];
#endif
            if(!p){
                uint32_t va=tex_pixels(g,t);
                if(va)p=mb_span(g,va,size);
            }
            if(p){
                int streamed=0;
#if defined(__vita__) || defined(MB_STAGE49_TEST)
                extern int mb_stage_fx_read86(X86Guest *,unsigned,unsigned char *,unsigned);
                streamed=mb_stage_fx_read86(g,addr,p,size);
#endif
                if(streamed>0)ok=1;
                else if(!streamed){
                    const unsigned char *raw=mb_span(g,addr,size);
                    if(raw){memcpy(p,raw,size);ok=1;}
                }
                if(!ok)memset(p,0,size);
            }
        }
    }
    static unsigned logs;
    if(!ok || ++logs<=12)fprintf(stderr,"[r65-map-upload] id=%u w=%u h=%u tex=%08X ok=%u\n",
        RD32(g,0x74fd98),w,h,t?t->va:0,ok);
    if(handle)skip46=sp;
    g->r[0]=ok;g->r[4]=sp+4u;return 1;
}
uint32_t mb_texture_pixels(X86Guest *g,uint32_t obj,uint32_t w,uint32_t h)
{
    d9_tex *t=tex_find(obj);
    mb_gpu_modify(t);
    return t && t->w==w && t->h==h ? tex_pixels(g,t) : 0;
}
static int mb_texture_method(X86Guest *g,uint32_t m,int surface)
{
    d9_tex *t=tex_find(A(g,0));
    uint32_t bad=0x8876086Cu;
    if (m==1 || m==2) {
        unsigned refs=m==2 ? tex_release(t) : (t ? ++t->refs : 0);
        d9_ret(g,1,refs); return 1;
    }
    if (m==3) {
        uint32_t pp=A(g,1);
        if (!mb_span(g,pp,4u)) { d9_ret(g,2,bad); return 1; }
        WR32(g,pp,device_va); d9_ret(g,2,0); return 1;
    }
    if (m==10) { d9_ret(g,1,surface?1u:3u); return 1; }
    if (!surface && m==13) { d9_ret(g,1,1); return 1; }
    if (m==(surface?12u:17u)) {
        uint32_t d=A(g,surface?1u:2u);
        unsigned char *desc=mb_span(g,d,32u);
        if (!t || !desc) { d9_ret(g,surface?2:3,bad); return 1; }
        memset(desc,0,32);
        WR32(g,d,21u); WR32(g,d+4u,1u);
        WR32(g,d+24u,t->w); WR32(g,d+28u,t->h);
        d9_ret(g,surface?2:3,0); return 1;
    }
    if (!surface && m==18) {
        uint32_t pp=A(g,2);
        if (!t || !mb_span(g,pp,4u)) { d9_ret(g,3,bad); return 1; }
        WR32(g,pp,t->va+64u); t->refs++;
        d9_ret(g,3,0); return 1;
    }
    if (m==(surface?13u:19u)) {
        uint32_t lr=A(g,surface?1:2),rect=A(g,surface?2:3), offset=0;
        unsigned argc=surface?4:5;
        if (!t || !mb_span(g,lr,8u)) { d9_ret(g,argc,bad); return 1; }
        if (rect) {
            if (!mb_span(g,rect,16u)) { d9_ret(g,argc,bad); return 1; }
            uint32_t x=RD32(g,rect), y=RD32(g,rect+4), r=RD32(g,rect+8), b=RD32(g,rect+12);
            if (x>=r || r>t->w || y>=b || b>t->h) { d9_ret(g,argc,bad); return 1; }
            offset=y*t->pitch+x*4u;
        }
        if (!tex_pixels(g,t)) { d9_ret(g,argc,0x8007000Eu); return 1; }
        mb_gpu_modify(t);
        WR32(g,lr,t->pitch); WR32(g,lr+4,t->pix_va+offset);
        g_last_lock=t;
        d9_ret(g,argc,0); return 1;
    }
    if (m==(surface?14u:20u)) { d9_ret(g,surface?1:2,0); return 1; }
    static const unsigned char argc[]={3,1,1,2,5,4,2,2,1,1,1,2,1,1,2,1,1,3,3,5,2,2};
    d9_ret(g,surface && m==11 ? 3 : m<sizeof(argc) ? argc[m] : 2,0x80004001u);
    return 1;
}

/* ---------- D3DXLoadSurfaceFromSurface ----------
 * HRESULT D3DXLoadSurfaceFromSurface(dst, dstPal, dstRect, src, srcPal, srcRect, filter)
 * 表面对象两种来源：
 *   1) d3d9_host 自己的纹理池（d9_tex）
 *   2) hle.c 里的纹理对象：+0x00 像素指针、+0x38 宽、+0x3C 高
 * 按 srcRect / dstRect 做行拷贝（矩形可为 NULL = 整幅）。
 */
static int lsfs_surface(X86Guest *g, uint32_t obj, uint32_t *pix, uint32_t *w, uint32_t *h)
{
    d9_tex *t = tex_find(obj);
    if (t) { *pix=tex_pixels(g,t); *w=t->w; *h=t->h; return (*pix != 0); }
    if (obj > 0x1000u && mb_span(g,obj,0x40u)) {
        uint32_t p = RD32(g, obj + 0x00u);
        uint32_t ww = RD32(g, obj + 0x38u);
        uint32_t hh = RD32(g, obj + 0x3Cu);
        if (p > 0x1000u && ww > 0u && ww <= 4096u && hh > 0u && hh <= 4096u) {
            *pix = p; *w = ww; *h = hh; return 1;
        }
    }
    return 0;
}

int d9_load_surface_from_surface(X86Guest *g, uint32_t dsurf, uint32_t drect,
                                 uint32_t ssurf, uint32_t srect)
{
    uint32_t dpix = 0, dw = 0, dh = 0, spix = 0, sw = 0, sh = 0;
    int sl = 0, st = 0, sr, sb, dl, dt, dr, db, row, col;
    uint32_t nrow, ncol;

    if (!lsfs_surface(g, dsurf, &dpix, &dw, &dh)) return 0x88760000u;  /* 无目标像素 */
    if (!lsfs_surface(g, ssurf, &spix, &sw, &sh)) return 0x88760000u;

    sr = (int)sw; sb = (int)sh;
    if (srect) { sl = (int)RD32(g, srect + 0u); st = (int)RD32(g, srect + 4u);
                 sr = (int)RD32(g, srect + 8u); sb = (int)RD32(g, srect + 12u); }
    dl = 0; dt = 0; dr = sr - sl; db = sb - st;
    if (drect) { dl = (int)RD32(g, drect + 0u); dt = (int)RD32(g, drect + 4u);
                 dr = (int)RD32(g, drect + 8u) - dl; db = (int)RD32(g, drect + 12u) - dt; }

    ncol = (uint32_t)((dr < sr - sl) ? dr : (sr - sl));
    nrow = (uint32_t)((db < sb - st) ? db : (sb - st));
    if ((int)ncol <= 0 || (int)nrow <= 0) return 0;
    if ((int)(uint32_t)dl + (int)ncol > (int)dw) ncol = dw - (uint32_t)dl;
    if ((int)(uint32_t)dt + (int)nrow > (int)dh) nrow = dh - (uint32_t)dt;

    for (row = 0; row < (int)nrow; row++) {
        uint32_t so = spix + ((uint32_t)(st + row) * sw + (uint32_t)sl) * 4u;
        uint32_t dofs = dpix + ((uint32_t)(dt + row) * dw + (uint32_t)dl) * 4u;
        unsigned char *s=mb_span(g,so,(uint64_t)ncol*4);
        unsigned char *d=mb_span(g,dofs,(uint64_t)ncol*4);
        if (!s || !d) break;
        memmove(d,s,ncol*4u);
    }
    { static unsigned _ls = 0;
      if (_ls < 8u) { _ls++;
          fprintf(stderr, "[lsfs] dst=%ux%u src=%ux%u 拷贝 %ux%u\n", dw, dh, sw, sh, ncol, nrow); } }
    return 0;
}

/* ---------- DrawIndexedPrimitiveUP/* ---------- DrawIndexedPrimitiveUP（按《D3D9层完整逆向》规格实现） ----------
 * 顶点 0x20 字节：{x, y, z, w, color1, color2, u, v}
 * 四边形 = 4 顶点 / 6 索引；用 4 个顶点的包围盒 + UV 覆盖区做 sprite blit。
 * 索引缓冲不可靠（实测是 0,1,2,3... 递增），按顶点顺序取四边形。
 */
/* The visible surface is RGB24, offscreen targets use D3D BGRA8.
   An auxiliary target binding must never replace the color surface. */
typedef struct {
    unsigned char *ptr;
    int w,h,step;
} mb_target;
static mb_target mb_color_target(X86Guest *g)
{
    if(!g_rt || g_rt==backbuf) return (mb_target){hle_fb_ptr(),640,480,3};
    d9_tex *t=tex_find(g_rt);
    uint32_t va=tex_pixels(g,t);
    if(!va) return (mb_target){0};
    return (mb_target){mb_span(g,va,(uint64_t)t->pitch*t->h),(int)t->w,(int)t->h,4};
}
static inline void mb_plot(unsigned char *dst,int step,unsigned r,unsigned green,unsigned b,unsigned a)
{
    if(!a) return;
    if(step==4) {
        unsigned swap=r;r=b;b=swap;
        dst[3]=a+(dst[3]*(255-a)+127)/255;
    }
    if(a==255){dst[0]=r;dst[1]=green;dst[2]=b;}
    else {
        dst[0]=(r*a+dst[0]*(255-a)+127)/255;
        dst[1]=(green*a+dst[1]*(255-a)+127)/255;
        dst[2]=(b*a+dst[2]*(255-a)+127)/255;
    }
}
/* Horizontal or vertical two-color bands from the original 00415450.
   Interpolate in unclipped screen coordinates, with the same channel order
   and compositing as the textured renderer. Leave other quads unchanged. */
static unsigned mb_tween(unsigned a,unsigned b,unsigned pos,unsigned span) {
    return (a*(span-pos)+b*pos+span/2)/span;
}
static int mb_band(mb_target dst,int dx,int dy,int w,int h,float *xs,float *ys,
                   float left,float right,float top,float bottom,uint32_t *colors) {
    uint32_t corners[4]={0};
    unsigned seen=0;
    for(int j=0;j<4;j++) {
        if((xs[j]!=left && xs[j]!=right) || (ys[j]!=top && ys[j]!=bottom)) return 0;
        unsigned k=(xs[j]==right)+2*(ys[j]==bottom);
        corners[k]=colors[j];seen|=1u<<k;
    }
    if(seen!=15) return 0;
    int across=corners[0]==corners[2] && corners[1]==corners[3];
    if(!across && (corners[0]!=corners[1] || corners[2]!=corners[3])) return 0;
    unsigned first=across?dx:dy;
    unsigned span=2u*(across?w:h);
    int x0=dx<0?0:dx,x1=dx+w>dst.w?dst.w:dx+w;
    int y0=dy<0?0:dy,y1=dy+h>dst.h?dst.h:dy+h;
    uint32_t a=corners[0],b=corners[3];
    for(int j=across?x0:y0;j<(across?x1:y1);j++) {
        unsigned pos=2u*((unsigned)j-first)+1;
        unsigned alpha=mb_tween(a>>24,b>>24,pos,span);
        if(!alpha) continue;
        unsigned red=mb_tween((a>>16)&255,(b>>16)&255,pos,span);
        unsigned green=mb_tween((a>>8)&255,(b>>8)&255,pos,span);
        unsigned blue=mb_tween(a&255,b&255,pos,span);
        for(int i=across?y0:x0;i<(across?y1:x1);i++) {
            int x=across?j:i,y=across?i:j;
            mb_plot(dst.ptr+dst.step*(y*dst.w+x),dst.step,red,green,blue,alpha);
        }
    }
    return 1;
}
static unsigned r9_movie_capture=~0u;
static unsigned r4_total,r4_bad_xy,r4_transparent,r4_missing,r4_bad_uv,r4_textured,r4_backbuffer;
#ifdef __ARM_NEON
#include <arm_neon.h>
#endif

/* Consecutive BGRA samples, white modulation. Retain exact source-over
   rounding on partially covered pixels and preserve transparent pixels. */
__attribute__((noinline)) void mb_copy_row(unsigned char *d,const unsigned char *s,int n,int step) {
#ifdef __ARM_NEON
    for(;n>=8;n-=8,d+=8*step,s+=32){
        uint8x8x4_t p=vld4_u8(s);
        uint64_t a=vget_lane_u64(vreinterpret_u64_u8(p.val[3]),0);
        if(!a)continue;
        if(a==UINT64_MAX){
            if(step==4)vst4_u8(d,p);
            else {
                uint8x8x3_t rgb={{p.val[2],p.val[1],p.val[0]}};
                vst3_u8(d,rgb);
            }
        }else{
            for(int k=0;k<8;k++)mb_plot(d+k*step,step,s[k*4+2],s[k*4+1],s[k*4],s[k*4+3]);
        }
    }
#endif
    for(;n>0;n--,d+=step,s+=4)mb_plot(d,step,s[2],s[1],s[0],s[3]);
}

#ifdef __vita__
extern unsigned sceKernelGetProcessTimeLow(void);
extern uint32_t mb_title_consume_us(void);
static uint32_t mb_clock_us(void){return (uint32_t)sceKernelGetProcessTimeLow();}

#endif

/* The final You Win frame can be replayed in software as the battle
 * textures retire. Stretching a rotated square to its bounding rectangle
 * expands its disk by up to sqrt(2). Use the two original strip axes and
 * clip each of the six RD_DISK00 cells before sampling. No changes to the
 * GPU or Round Call. The guest may already have cleared the sheet handle. */
static int win_disk60(X86Guest *g,mb_target out,const unsigned char *pixels,
                      unsigned pitch,unsigned alpha,const float *x,const float *y,
                      const float uv[4][2],int left,int top,int right,int bottom){
    unsigned scene=RD32(g,0x55d1d0);
    if((scene!=1 && scene!=5) || RD32(g,0x54cfe4)!=~0u)return 0;
    float u0=uv[0][0]*512,v0=uv[0][1]*512;
    int u=(int)u0,v=(int)v0;
    int size=0;
    if(v==0)size=u==0?304:u==304?176:0;
    else if(v==304 && (u==0 || u==176))size=176;
    else if(v==176)size=u==304?80:u==384?48:0;
    if(!size || uv[0][0]!=uv[2][0] || uv[0][1]!=uv[1][1] ||
       uv[1][0]!=uv[3][0] || uv[2][1]!=uv[3][1])return 0;
    float du=uv[1][0]*512-u0,dv=uv[2][1]*512-v0;
    float ax=x[1]-x[0],ay=y[1]-y[0],bx=x[2]-x[0],by=y[2]-y[0];
    float det=ax*by-ay*bx,area=4.f*size*size;
    if(!(du>=size-1 && du<=size && dv>=size-1 && dv<=size &&
         ax*ax+ay*ay<=area*1.01f && bx*bx+by*by<=area*1.01f &&
         det>=area*.99f && det<=area*1.01f))return 0;
    float ux=du*by/det,uy=-du*bx/det,vx=-dv*ay/det,vy=dv*ax/det;
    /* 16.16 texel steps, reset at each scanline. This RT's visible copy
       uses just the upper-left 640x480, even when its storage is padded. */
    if(left<0)left=0;
    if(top<0)top=0;
    if(right>out.w)right=out.w;
    if(bottom>out.h)bottom=out.h;
    if(right>640)right=640;
    if(bottom>480)bottom=480;
    if(left>=right || top>=bottom)return 1;
    int ix=(int)(ux*65536),iy=(int)(vx*65536);
    float dx=left+.5f-x[0];
    for(int row=top;row<bottom;row++){
        float dy=row+.5f-y[0];
        int tx=(int)((u0+ux*dx+uy*dy)*65536),ty=(int)((v0+vx*dx+vy*dy)*65536);
        unsigned char *p=out.ptr+(row*out.w+left)*out.step;
        for(int col=left;col<right;col++,tx+=ix,ty+=iy,p+=out.step){
            int sx=tx>>16,sy=ty>>16;
            if((unsigned)(sx-u)>=(unsigned)size || (unsigned)(sy-v)>=(unsigned)size)continue;
            const unsigned char *s=pixels+sy*pitch+sx*4;
            if(s[3])mb_plot(p,out.step,s[2],s[1],s[0],(s[3]*alpha+127)/255);
        }
    }
    return 1;
}

/* The last battle submission can be replayed while pinned textures
 * retire. Match add38's SRC_ALPHA, ONE for light layers, including the
 * render-target alpha. A black light texel contributes no RGB at all. */
static inline unsigned char sw_light72(unsigned base,unsigned source,unsigned a){
    unsigned sum=base+(source*a+127)/255;
    return sum>255?255:sum;
}
static inline void sw_glow72(unsigned char *dst,int step,unsigned r,unsigned green,unsigned b,unsigned a){
    if(step==4){
        unsigned swap=r;r=b;b=swap;
        dst[3]=sw_light72(dst[3],a,a);
    }
    dst[0]=sw_light72(dst[0],r,a);
    dst[1]=sw_light72(dst[1],green,a);
    dst[2]=sw_light72(dst[2],b,a);
}
static void d9_draw_up_core(X86Guest *g, uint32_t vtx, uint32_t nv, uint32_t stride)
{
    /* VTXDUMP2：放在所有提前返回之前，确保一定能看到真实顶点数据 */
    { static unsigned _vd = 0;
#ifdef MB_GXM
      if (!replay_v && _vd < 3u) {
#else
      if (_vd < 3u) {
#endif
          uint32_t _q;
          _vd++;
          fprintf(stderr, "[vtxdump] nv=%u stride=%u vtx=0x%08X\n", nv, stride, vtx);
          for (_q = 0; _q < 4u && _q < nv; _q++) {
              uint32_t _b = vtx + _q * stride;
              if (_b + 32u >= g->mem_size) break;
              fprintf(stderr, "  v%u: %08X %08X %08X %08X %08X %08X %08X %08X\n",
                      _q,
                      RD32(g, _b +  0u), RD32(g, _b +  4u), RD32(g, _b +  8u), RD32(g, _b + 12u),
                      RD32(g, _b + 16u), RD32(g, _b + 20u), RD32(g, _b + 24u), RD32(g, _b + 28u));
          }
      } }
    uint32_t q, nq;

    if (!vtx || !nv || stride < 32u || stride > 256u) return;
#ifdef MB_GXM
    if(!replay_v)
#endif
    if (!mb_span(g,vtx,(uint64_t)nv*stride)) return;
    mb_target dstbuf=mb_color_target(g);
#ifdef MB_GXM
    const int erase42=sw_erase42;
    /* The result crossfade can begin before 54CFE4 becomes -1. Its queued
       SRC_ALPHA,ONE fire and gauge glows must retain the additive blend. */
    const int glow72=sw_add72 && g_cur_tex &&
                     (RD32(g,0x55d1d0)==1 || RD32(g,0x55d1d0)==5);
    if(erase42 && dstbuf.step!=4)return;
#else
    const int erase42=0,glow72=0;
#endif
    if (!dstbuf.ptr) return;
#if defined(MB_GXM) && defined(__vita__) && defined(__arm__)
    const unsigned char *legacy76=NULL;
    unsigned char *tmp76=NULL;
#endif

    nq = nv / 4u;                       /* 每四边形 4 顶点 */

    for (q = 0; q < nq; q++) {
        r4_total++;
        uint32_t v0 = vtx + (q * 4u + 0u) * stride;
        uint32_t v1 = vtx + (q * 4u + 1u) * stride;
        uint32_t v2 = vtx + (q * 4u + 2u) * stride;
        uint32_t v3 = vtx + (q * 4u + 3u) * stride;
        float x0 = *(float *)(VERT(v0) + 0u);
        float y0 = *(float *)(VERT(v0) + 4u);
        float x2 = *(float *)(VERT(v2) + 0u);
        float y2 = *(float *)(VERT(v2) + 4u);
        float x1 = *(float *)(VERT(v1) + 0u);
        float y1 = *(float *)(VERT(v1) + 4u);
        float x3 = *(float *)(VERT(v3) + 0u);
        float y3 = *(float *)(VERT(v3) + 4u);
        uint32_t c0 = *(uint32_t *)(VERT(v0) + 16u);
        uint32_t c1 = *(uint32_t *)(VERT(v1) + 16u);
        uint32_t c2 = *(uint32_t *)(VERT(v2) + 16u);
        uint32_t c3 = *(uint32_t *)(VERT(v3) + 16u);
        /* QUADFIX：用 4 个顶点的包围盒，并取 alpha 最大的顶点颜色。
         * 原来只看顶点 0，而顶点 0 常常是退化点（alpha=0），导致整块被丢弃。*/
        { float xa = x0, xb = x0, ya = y0, yb = y0;
          float _xs[4], _ys[4]; uint32_t _cs[4]; int _i;
          _xs[0]=x0; _xs[1]=x1; _xs[2]=x2; _xs[3]=x3;
          _ys[0]=y0; _ys[1]=y1; _ys[2]=y2; _ys[3]=y3;
          _cs[0]=c0;  _cs[1]=c1;  _cs[2]=c2;  _cs[3]=c3;
          for (_i = 1; _i < 4; _i++) {
              if (_xs[_i] < xa) xa = _xs[_i];
              if (_xs[_i] > xb) xb = _xs[_i];
              if (_ys[_i] < ya) ya = _ys[_i];
              if (_ys[_i] > yb) yb = _ys[_i];
          }
          if (!(xa>=-32768.f && xb<=32768.f && ya>=-32768.f && yb<=32768.f)) {++r4_bad_xy; continue;}
          { int dx = (int)xa, dy = (int)ya;
            int dw = (int)(xb - xa), dh = (int)(yb - ya);
            uint32_t cc = 0; unsigned best_a = 0;
            for (_i = 0; _i < 4; _i++) {
                unsigned a = (_cs[_i] >> 24) & 0xFFu;
                if (a > best_a) { best_a = a; cc = _cs[_i]; }
            }
            if (!best_a) {++r4_transparent;continue;}
            if(dw<=0 || dh<=0 || dw>4096 || dh>4096) {++r4_bad_xy;continue;}
            {
                if (!g_cur_tex) {
                    if(erase42){
                        for(int y=dy<0?0:dy;y<dy+dh && y<dstbuf.h;y++)
                            for(int x=dx<0?0:dx;x<dx+dw && x<dstbuf.w;x++){
                                unsigned char *p=dstbuf.ptr+4*(y*dstbuf.w+x);
                                p[3]=(p[3]*(255-best_a)+127)/255;
                            }
                        ++d9_draw_count;
                        continue;
                    }
                    if((c0!=c1 || c0!=c2 || c0!=c3) &&
                       mb_band(dstbuf,dx,dy,dw,dh,_xs,_ys,xa,xb,ya,yb,_cs)) {
                        ++d9_draw_count;
                        continue;
                    }
                    if(dstbuf.step==3) r2d_fill(dstbuf.ptr,dx,dy,dw,dh,(cc>>16)&255,(cc>>8)&255,cc&255,best_a);
                    else {
                        for(int y=dy<0?0:dy;y<dy+dh && y<dstbuf.h;y++)
                            for(int x=dx<0?0:dx;x<dx+dw && x<dstbuf.w;x++)
                                mb_plot(dstbuf.ptr+4*(y*dstbuf.w+x),4,(cc>>16)&255,(cc>>8)&255,cc&255,best_a);
                    }
                    ++d9_draw_count;
                    continue;
                }
                /* The first two strip vertices often share V. Determine the
                   three corners from XY, including reversed texture axes. */
                d9_tex *t=g_cur_texp;
                const unsigned char *pixels=NULL;
                if (t && t->used && t->pix_va && t->w && t->h &&
                    t->w<=4096 && t->h<=4096 && t->pitch>=4*t->w)
                    pixels=mb_span(g,t->pix_va,(uint64_t)t->pitch*t->h);
                if(t && t->used && !t->pix_va)
                    pixels=d9_external46(g,t);
#if defined(MB_GXM) && defined(__vita__) && defined(__arm__)
                if(pixels && skinMode73 && skinSlot73[t-g_tex] &&
                   (RD32(g,0x55d1d0)==1 || RD32(g,0x55d1d0)==5)){
                    extern const unsigned char *mb_sw_skin76(unsigned,const unsigned char *,
                        unsigned,unsigned,unsigned,unsigned char **);
                    if(!legacy76)legacy76=mb_sw_skin76(t-g_tex,pixels,t->w,t->h,t->pitch,&tmp76);
                    pixels=legacy76;
                }
#endif
                int tl=0,tr=0,bl=0,valid=1;
                float uv[4][2];
                for (int k=0;k<4;k++) {
                    if (_xs[k]+_ys[k]<_xs[tl]+_ys[tl]) tl=k;
                    if (_xs[k]-_ys[k]>_xs[tr]-_ys[tr]) tr=k;
                    if (_ys[k]-_xs[k]>_ys[bl]-_xs[bl]) bl=k;
                    memcpy(uv[k],VERT(v0+k*stride)+24u,8);
                    for (int j=0;j<2;j++)
                        if (!(uv[k][j]>=-8.f && uv[k][j]<=8.f)) valid=0;
                }
                if(valid && !erase42 && t && pixels && t->w==512 && t->h==512 &&
                   t->pitch>=2048 && (cc&0xffffff)==0xffffff &&
                   win_disk60(g,dstbuf,pixels,t->pitch,best_a,_xs,_ys,uv,
                              dx,dy,(int)xb+1,(int)yb+1)){
                    ++d9_draw_count;
                    continue;
                }
                if (tl==tr || bl==tl || bl==tr) valid=0;
#if defined(__vita__) || defined(MB_TEST_MOVIE)
                /* The slot-0 surface in the R10 trace is 03D40140, i.e.
                   the 1024x512 texture at 03D40100, not the RGB display. */
                if(!pixels && valid && dstbuf.w>=640 && dstbuf.h>=480 &&
                   dw==640 && dh==480 && dx>=-1 && dx<=1 && dy>=-1 && dy<=1 &&
                   RD32(g,0x55D1D0u)==2u &&
                   (RD32(g,0x773120u) || (t && t->w==16 && t->h==16))) {
                    extern int mb_title_rgb(int,unsigned char *);
                    extern int mb_title_bgra(int,unsigned char *,int);
                    int ok=dstbuf.step==4 ? mb_title_bgra(d9_frame_count,dstbuf.ptr,dstbuf.w*4) :
                        dstbuf.step==3 && dstbuf.w==640 && mb_title_rgb(d9_frame_count,dstbuf.ptr);
                    if(ok){
                        extern double mb_title_seconds(int);
                        static unsigned captured,placed;
                        double at=mb_title_seconds(d9_frame_count);
                        unsigned flag=at>=9.2?4:(at>=6.2?2:(at>=0.6?1:0));
                        if(!placed++ || (flag && !(captured&flag))) {
                            fprintf(stderr,"[r65-movie] frame=%d drawn=1 target=%08X size=%dx%d step=%d pts_ms=%u\n",
                                d9_frame_count,g_rt,dstbuf.w,dstbuf.h,dstbuf.step,(unsigned)(at*1000.0));
                        }
                        if(flag && !(captured&flag)) {
                            captured|=flag;
                            if(flag==1 || flag==4) r9_movie_capture=(unsigned)d9_frame_count+1u;
                        }
                        ++d9_draw_count;continue;
                    }
                }
#endif
                static unsigned misses,drawn,after;
                if (!pixels || !valid) {
                    if(!pixels) {
                        ++r4_missing;
                        static uint32_t last_missing;
                        static unsigned missing_reports;
                        if (last_missing!=g_cur_tex && missing_reports<16) {
                            fprintf(stderr,"[r65-missing] frame=%d tex=%08X allocated=%u w=%u h=%u rt=%08X vt=%08X\n",
                                    d9_frame_count,g_cur_tex,t ? t->pix_va:0,t?t->w:0,t?t->h:0,g_rt,vtx);
                            last_missing=g_cur_tex;missing_reports++;
                        }
                    }
                    if(!valid) ++r4_bad_uv;
                    if (misses++<12) fprintf(stderr,"[r65-quad] skip tex=%08X pixels=%d uv=%d size=%dx%d\n",
                                             g_cur_tex,pixels!=NULL,valid,dw,dh);
                    continue;
                }
                if (drawn++<8 || (t->w==640 && t->h==256 && after++<8))
                    fprintf(stderr,"[r65-quad] frame=%d tex=%08X src=%ux%u dst=%d,%d %dx%d argb=%08X\n",
                            d9_frame_count,g_cur_tex,t->w,t->h,dx,dy,dw,dh,cc);
                float dux=(uv[tr][0]-uv[tl][0])*t->w/dw, dvx=(uv[tr][1]-uv[tl][1])*t->h/dw;
                float duy=(uv[bl][0]-uv[tl][0])*t->w/dh, dvy=(uv[bl][1]-uv[tl][1])*t->h/dh;
                int first=dx<0?-dx:0, end=dx+dw>dstbuf.w?dstbuf.w-dx:dw;
                if (first>=end) continue;
            /* Verify the incremental sampler once per rectangle, including
               fractional starts and left clipping. Never assume UV alignment. */
            int sx=0, linear=!erase42 && !glow72 && cc==0xffffffffu && duy==0 && dvx==0 &&
                            dux>0 && pixels!=dstbuf.ptr && end-first>=16;
            if(linear){
                float u=uv[tl][0]*t->w+dux*(first+.5f);
                sx=(int)u;
                if(sx<0 || sx+(end-first)>(int)t->w)linear=0;
                for(int i=0;linear && i<end-first;i++,u+=dux)
                    if((int)u!=sx+i)linear=0;
            }
                for (int y=dy<0?-dy:0;y<dh && dy+y<dstbuf.h;y++) {
                    float u=uv[tl][0]*t->w+duy*(y+.5f)+dux*(first+.5f);
                    float v=uv[tl][1]*t->h+dvy*(y+.5f)+dvx*(first+.5f);
                    unsigned char *dst=dstbuf.ptr+((dy+y)*dstbuf.w+dx+first)*dstbuf.step;
                    if(linear){
                    int ty=(int)v;
                    if(ty<0)ty=0;
                    if((unsigned)ty>=t->h)ty=t->h-1;
                    mb_copy_row(dst,pixels+ty*t->pitch+sx*4,end-first,dstbuf.step);
                    continue;
                }
                for (int x=first;x<end;x++,dst+=dstbuf.step,u+=dux,v+=dvx) {
                        int tx=(int)u, ty=(int)v;
                        if (tx<0) tx=0;
                        if (ty<0) ty=0;
                        if ((unsigned)tx>=t->w) tx=t->w-1;
                        if ((unsigned)ty>=t->h) ty=t->h-1;
                        const unsigned char *src=pixels+ty*t->pitch+tx*4;
                        unsigned alpha=(src[3]*best_a+127)/255;
                        if (!alpha) continue;
                        if(erase42){dst[3]=(dst[3]*(255-alpha)+127)/255;continue;}
                        unsigned r=(src[2]*((cc>>16)&255)+127)/255;
                        unsigned green=(src[1]*((cc>>8)&255)+127)/255;
                        unsigned b=(src[0]*(cc&255)+127)/255;
                        if(glow72)sw_glow72(dst,dstbuf.step,r,green,b,alpha);
                        else mb_plot(dst,dstbuf.step,r,green,b,alpha);
                    }
                }
                ++r4_textured;
                if(dstbuf.step==3) ++r4_backbuffer;
                ++d9_draw_count;
            } } }
    }
#if defined(MB_GXM) && defined(__vita__) && defined(__arm__)
    if(tmp76)free(tmp76);
#endif
}

/* ---------- 设备方法（this = A(g,0)） ---------- *//* ---------- 设备方法（this = A(g,0)） ---------- */
static unsigned local_scene;
#include "lines101.inc"
#ifdef MB_GXM
#include "info_text.inc"
static void detail_mark64(uint32_t va,unsigned kind){
    d9_tex *t=va?tex_find(va):NULL;
    if(t && t->va==va)mb_detail64[t-g_tex]=kind;
}
#include "gpu_route.inc"
#include "border_state47.inc"
#if defined(__vita__) && defined(__arm__)
#include "cue68.inc"
#endif
#ifdef __vita__
/* At the scene boundary the queued packets still belong to selection
   or dialogue. Start the original movie here. While 00438D70 prepares
   the PC layers, advance only the movie, on the presenting thread. */
unsigned mb_early41;
static unsigned early_last41;
static void mb_start41(void){
    extern void mb_vs_begin35(void),mb_vs_time40(unsigned),mb_vs_audio35(void);
    extern void mb_voice_reset(void);
    mb_voice_reset();
    mb_vs_begin35();
    mb_vs_time40(0);
    picture41=-1;
    mb_early41=mb_clock_us();
    if(!mb_early41)mb_early41=1;
    early_last41=mb_early41;
    mb_vs_audio35();
    /* No guest overlays have been assembled for this scene yet. */
    clearQueue96();
    extern void mb_layer36(unsigned);
    mb_layer36(8);
}
void mb_preroll41(void){
    extern void mb_vs_time40(unsigned);
    unsigned now=mb_clock_us(),age=now-mb_early41;
    if(now-early_last41<33333u || age>4000000u || queued || bypass)return;
    early_last41=now;
    /* Only the first 80 ms have no guest portrait layer. Stay within
       that span during setup instead of seeking back over the opening. */
    if(age>80000u)age=80000u;
    if(picture41==2 && age==80000u)return;
    mb_vs_time40(age);
#if defined(__vita__) && defined(__arm__)
    if(skinMode73 && vsReady74)return;
#endif
    mb_gpu_prepare();
    /* Guest layers have not started. Prewarm the movie cache and its
       clock without presenting the all-black frames at 0..80 ms. */
    mb_vs_upload35(8);
}
#if defined(__vita__) && defined(__arm__)
#include <psp2/kernel/threadmgr.h>
static unsigned extraFirst71;
extern void mb_menu_begin71(int),mb_menu_cancel71(void),mb_extra_out71(void),mb_extra_alpha71(unsigned);
void mb_extra_boundary71(int entering){
    if(entering){
        mb_extra_out71();extraFirst71=1;
    }else{
        if(!extraFirst71)mb_extra_out71();
        extraFirst71=0;retireFrame71=1;
        mb_menu_begin71(1);
    }
}
#endif
int mb_op_frame39(unsigned char *data,unsigned frame,unsigned width,unsigned height){
    extern void mb_layer36(unsigned);
    if(!data || !width || !height ||
       ((width>640 || height>480) && !(width==960 && height==544)))return 0;
    mb_layer36(8);
    mb_gpu_prepare();mb_gpu_dirty(D9_TEX_MAX);
    if(!mb_gpu_upload(D9_TEX_MAX,data,width,height,width*4))return 0;
#if defined(__vita__) && defined(__arm__)
    extern int mb_faces_upload82(const unsigned char *,unsigned,unsigned);
    extern void mb_faces_draw82(void);
    int faces82=mb_faces_upload82(data,width,height);
#endif
#if defined(__vita__) && defined(__arm__)
    if(extraFirst71){
        static const unsigned char a[]={240,209,165,110,63,25};
        extraFirst71=0;
        for(unsigned i=0;i<sizeof a;i++){
            extern void mb_extra_wait116(unsigned);
            unsigned started116=mb_clock_us();
            mb_extra_alpha71(a[i]);
            mb_gpu_begin(0xff000000u);mb_vs_draw35();
            mb_gpu_end((int)frame,1);
            mb_extra_wait116(started116);
            extern void mb_gpu_sync(void);mb_gpu_sync();
        }
        mb_extra_alpha71(0);
    }
#endif
    mb_gpu_begin(0xff000000u);
    mb_vs_draw35();
#if defined(__vita__) && defined(__arm__)
    if(faces82)mb_faces_draw82();
#endif
    mb_gpu_end((int)frame,1);
    return 1;
}
int mb_op_frame37(unsigned char *data,unsigned frame){
    return mb_op_frame39(data,frame,640,480);
}
#endif
#endif
static void d9_draw_up(X86Guest *g,uint32_t vtx,uint32_t nv,uint32_t stride){
#ifdef MB_GXM
    if(!nv || mb_record(g,vtx,nv,stride,0))return;
    sw_add72=blend_enabled && blend_src==5 && blend_dst==2 && blend_op==1;
    sw_erase42=blend_enabled && separate34 && blend_op==1 && alpha_op34==1 &&
               blend_src==1 && blend_dst==2 && alpha_src34==1 && alpha_dst34==6;
#endif
    d9_draw_up_core(g,vtx,nv,stride);
#ifdef MB_GXM
    sw_add72=sw_erase42=0;
#endif
}

static unsigned g_devm_cnt[256];   /* DEVHIST：设备方法调用直方图 */
/* Tracking is observational only. The guest owns the startup sequence. */
static int intro_done, intro_seen;
static unsigned intro_end_frame;
void mb_intro_finish(X86Guest *g,const char *reason)
{
    if (intro_done) return;
    intro_done=1;
    intro_end_frame=d9_frame_count;
    fprintf(stderr,"[intro-end] frame=%d reason=%s sub=%u scene=%u index=%u\n",
            d9_frame_count,reason,RD32(g,0x77C240u),RD32(g,0x55D1D0u),RD32(g,0x74D804u));
}
static unsigned mb_fb_hash(const unsigned char *fb, unsigned *nz)
{
    unsigned v=2166136261u;
    *nz=0;
    if (!fb) return 0;
    for (unsigned i=0;i<640*480*3;i+=3) {
        unsigned c=fb[i]|(fb[i+1]<<8)|(fb[i+2]<<16);
        if (c) ++*nz;
        v=(v^c)*16777619u;
    }
    return v;
}
static unsigned menu_start_frame, select_start,select_visits;
static unsigned local_since, local_shots;
/* The introduction can outlast every fixed-time screenshot. Reserve the
   last two samples for actual gameplay, even with a slow intro. */
static unsigned played_frames,round_age34,ko_age35,win_age35;
static unsigned result_shots36;
#ifdef __vita__
#include <psp2/kernel/threadmgr.h>
/* VBlank wait is off in the compositor. Use one deadline per submitted
 * frame, reset on late frames rather than paying for them with a burst.
 * Neither local nor linked games run extra logic ticks to fill a gap. */
static unsigned deadline36;
static unsigned next65(unsigned now,unsigned step){
    int left=(int)(deadline36-now);
    if(!deadline36 || left<=0 || left>(int)step){
        deadline36=now+step;
        return 0;
    }
    deadline36+=step;
    return left>250u?(unsigned)left-200:0;
}
unsigned mb_budget36(unsigned now,int play){
    if(!play || !now){deadline36=0;return 0;}
    return next65(now,16667u);
}
unsigned mb_pace39(unsigned now,unsigned scene){
    static unsigned last=~0u;
    if(scene!=last){last=scene;deadline36=0;}
    /* Absorb at most half a millisecond of scheduler jitter in battle.
       Do not accumulate debt, speed up long frames, or skip logic ticks.
       Larger misses and transitions still start a fresh deadline. */
    if(scene==1 && now && deadline36 && (unsigned)(now-deadline36)<=500u){
        deadline36+=16667u;
        return 0;
    }
    return mb_budget36(now,1);
}
static unsigned combat44;
#if defined(__arm__) && defined(MB_GXM)
extern unsigned mb_fence88,mb_swap88,mb_timing88;
#include "samples111.inc"
#ifdef TRACK111
BattleSamples111 mb_samples111;
static unsigned start_phase111,read_prev111,decode_prev111;
static struct {
    unsigned prev_actor,prev_map,peak_actor,peak_map,peak_both;
    unsigned worst_actor,worst_map;
    unsigned fx_frame,fx_actor,fx_map,fx_present,fx_read,fx_decode;
    uint64_t actors,maps,late_actors,late_maps;
} cold112;
#ifdef TRACK113
/* Only the two actual player bodies are sampled. A large composition
 * anywhere on the frame is a separate, overlapping category: effects and
 * partner sprites need not be owned by the player starting an attack. */
typedef struct {
    unsigned n,late,peak,action,frame,tick,actor,map,read,decode;
    unsigned present,before_wait,nap,fence,swap;
    uint64_t elapsed;
} ParcGroup113;
typedef struct {
    unsigned action,tick;
    ParcGroup113 group[4];
} ParcSide113;
static ParcSide113 parc113[2];
static unsigned swap_start113;
/* Body action IDs from P_ARC.HA6 and P_ARC_{0,1,2,9}_C.TXT. Do not
 * infer attacks from button presses, air movement, or an effect ID. */
static unsigned attack113(unsigned a){
    if(a>=1 && a<=9)return 1;
    switch(a){
    case 121: case 124: case 126: case 127: case 290:
    case 140: case 141: case 142: case 148: case 149:
    case 150: case 151: case 152: case 160: case 161: case 162:
    case 170: case 171: case 172: case 181: case 195: case 196:
    case 197: case 200: case 201: case 230: case 231: case 232:
    case 240: case 241: case 242: case 297: case 298: case 299:
    case 300: case 301: case 330: case 331:return 2;
    default:return 0;
    }
}
#endif
#endif
/* Time actual Present intervals. Do not turn a VBlank wait, a missed
   deadline or an intentionally paused tick into an estimated FPS. */
static struct {
    unsigned prev,valid,count,worst,over20,over25,over33,software,nap;
    uint64_t total,fence,swap,sleep;
    unsigned over58,fill,index,windows,low,ring[60];
    uint64_t sum,peak;
    unsigned heavy109,late109,peak109,mode109;
    unsigned load110,toFirst110,pause110;
} frames88;
extern unsigned mb_large109,mb_loader_start110,mb_loader_us110;
#ifdef TRACK113
static void parc_bucket113(ParcGroup113 *r,unsigned now,unsigned action,unsigned frame,unsigned tick){
    unsigned dt=now-frames88.prev;
    ++r->n;
    r->elapsed+=dt;
    r->late+=dt>17241u;
    if(dt<=r->peak)return;
    r->peak=dt;r->action=action;r->frame=frame;r->tick=tick;
    r->actor=mb_samples111.actor_us112-cold112.prev_actor;
    r->map=mb_samples111.map_us112-cold112.prev_map;
    r->read=mb_samples111.disk_us-read_prev111;
    r->decode=mb_samples111.decode_us-decode_prev111;
    r->present=now-start_phase111;
    unsigned elapsed=swap_start113-start_phase111;
    r->before_wait=elapsed<=r->present?elapsed:0;
    r->nap=frames88.nap;r->fence=mb_fence88;r->swap=mb_swap88;
}
static void parc_sample113(X86Guest *g,unsigned now,unsigned side){
    /* Same action and animation-frame fields as mb_actor_report.
       Track the first four consecutive displayed frames of each action
       independently of animation speed and repeated hit-stop poses. */
    ParcSide113 *s=parc113+side;
    unsigned b=0x555134u+side*0xafcu;
    unsigned action=RD32(g,b+12),frame=RD32(g,b+16);
    if(action!=s->action)s->tick=0;
    s->action=action;
    if(s->tick!=~0u)++s->tick;
    if(!frames88.valid)return;
    unsigned kind=attack113(action);
    if(kind)parc_bucket113(s->group+(s->tick<=4?kind-1:2),now,action,frame,s->tick);
    if(mb_large109)parc_bucket113(s->group+3,now,action,frame,s->tick);
}
static unsigned parc_report113(char *line,unsigned room,const char *prefix,unsigned sides){
    static const char *const phase[]={"normal","skill","follow","large"};
    unsigned stats[5]={0};
    mb_cg_status113(stats);
    int used=snprintf(line,room,
        "[%sparc113] heap=%u user=%u worker=%d openings=%u hits=%u spill_cdram=%u floor=%u kept=%u\n",
        prefix,stats[0],stats[1],(int)stats[2],stats[3],stats[4],
        mb_samples111.cdram115,mb_samples111.floor115,mb_samples111.kept115);
    if(used<=0 || (unsigned)used>=room)return 0;
    for(unsigned i=0;i<2;i++)if(sides&(1u<<i)){
        for(unsigned j=0;j<4;j++){
            const ParcGroup113 *r=parc113[i].group+j;
            if(!r->n)continue;
            int n=snprintf(line+used,room-used,
                "[%sparc113] side=%u phase=%s n=%u late=%u avg_us=%u peak_us=%u action=%u frame=%u tick=%u actor_us=%u map_us=%u card_us=%u decode_us=%u present_us=%u before_wait_us=%u nap_us=%u fence_us=%u swap_us=%u\n",
                prefix,i+1,phase[j],r->n,r->late,(unsigned)(r->elapsed/r->n),r->peak,
                r->action,r->frame,r->tick,r->actor,r->map,r->read,r->decode,
                r->present,r->before_wait,r->nap,r->fence,r->swap);
            if(n<=0 || (unsigned)n>=room-used)break;
            used+=n;
        }
    }
    return (unsigned)used;
}
#endif
/* Match the input path. A training menu can exist while closed. */
static int paused110(X86Guest *g){
    if(RD32(g,0x562a74)==0x1010)return RD8(g,0x55d203)!=0;
    unsigned menu=RD32(g,0x564b50);
    return menu && mb_span(g,menu,4) && RD32(g,menu)==0x537930;
}
static __attribute__((noinline,noclone,optimize("no-tree-vectorize"))) void interval88(unsigned now,int active,int accelerated){
    if(active && frames88.valid){
        unsigned dt=now-frames88.prev;
        if(mb_large109){
            ++frames88.heavy109;
            frames88.late109+=dt>17241u;
            if(dt>frames88.peak109)frames88.peak109=dt;
        }
        frames88.count++;
        frames88.total+=dt;
#ifdef TRACK111
        /* Sample deltas only on uninterrupted active intervals. Composition
           includes its nested reads and decoding, so these are not additive. */
        unsigned actor=mb_samples111.actor_us112-cold112.prev_actor;
        unsigned map=mb_samples111.map_us112-cold112.prev_map;
        cold112.actors+=actor;
        cold112.maps+=map;
        if(actor>cold112.peak_actor)cold112.peak_actor=actor;
        if(map>cold112.peak_map)cold112.peak_map=map;
        if(actor+map>cold112.peak_both)cold112.peak_both=actor+map;
        if(mb_large109 && dt>17241u){
            cold112.late_actors+=actor;
            cold112.late_maps+=map;
            if(dt>cold112.fx_frame){
                cold112.fx_frame=dt;
                cold112.fx_actor=actor;
                cold112.fx_map=map;
                cold112.fx_present=now-start_phase111;
                cold112.fx_read=mb_samples111.disk_us-read_prev111;
                cold112.fx_decode=mb_samples111.decode_us-decode_prev111;
            }
        }
        if(dt>frames88.worst){
            cold112.worst_actor=actor;
            cold112.worst_map=map;
            mb_samples111.gap=dt;
            mb_samples111.draw=now-start_phase111;
            mb_samples111.read=mb_samples111.disk_us-read_prev111;
            mb_samples111.decode=mb_samples111.decode_us-decode_prev111;
        }
#endif
        if(dt>frames88.worst)frames88.worst=dt;
        frames88.over20+=dt>20000;
        frames88.over25+=dt>25000;
        frames88.over33+=dt>33333;
        frames88.fence+=mb_fence88;
        frames88.swap+=mb_swap88;
        frames88.sleep+=frames88.nap;
        frames88.software+=!accelerated;
        /* Every uninterrupted 60-interval window, including long presents.
         * No per-tick division, logging, extra clock queries or allocation. */
        frames88.over58+=dt>17241u;
        unsigned ring=frames88.index;
        if(frames88.fill==60)frames88.sum-=frames88.ring[ring];
        else ++frames88.fill;
        frames88.ring[ring]=dt;
        frames88.index=ring==59 ? 0 : ring+1;
        frames88.sum+=dt;
        if(frames88.fill==60){
            ++frames88.windows;
            frames88.low+=frames88.sum>1034482u;
            if(frames88.sum>frames88.peak)frames88.peak=frames88.sum;
        }
    }else{
        frames88.fill=frames88.index=0;
        frames88.sum=0;
    }
    mb_large109=0;
#ifdef TRACK111
    cold112.prev_actor=mb_samples111.actor_us112;
    cold112.prev_map=mb_samples111.map_us112;
    read_prev111=mb_samples111.disk_us;
    decode_prev111=mb_samples111.decode_us;
#endif
    frames88.valid=active;frames88.prev=now;
    mb_fence88=mb_swap88=frames88.nap=0;
}
/* Keep completed bouts across cold starts. Never seek or write in gameplay. */
static unsigned arena91,first91,second91;
/* Count the real handoff from player one to player two. Do no file I/O
 * during selection. Only report once, after we have left the picker. */
static void pickerTime93(X86Guest *g,unsigned scene,unsigned now,int accelerated){
    static unsigned previous,valid,count,slow,worst,software;
    static uint64_t elapsed;
    if(scene==20){
        unsigned second=RD32(g,0x773194)==0 && RD32(g,0x74d8ec)==5 && RD32(g,0x74d910)<5;
        if(second && valid){
            unsigned dt=now-previous;
            elapsed+=dt;count++;
            if(dt>worst)worst=dt;
            if(dt>33333)slow++;
            if(!accelerated)software++;
        }
        valid=second;
        previous=now;
        return;
    }
    if(!previous && !pickerPeak93)return;
    if(count && elapsed){
        char line[208];
        int n=snprintf(line,sizeof line,
            "[select93] p2_frames=%u fps_x100=%u over33ms=%u max_us=%u software=%u last_error=%u sources_KiB=%u\n",
            count,(unsigned)(100000000ull*count/elapsed),slow,worst,software,pickerFail93,pickerPeak93>>10);
        if(n>0 && (unsigned)n<sizeof line){fputs(line,stderr);fflush(stderr);}
    }
    pickerPeak93=pickerFail93=valid=previous=count=slow=worst=software=0;
    elapsed=0;
}
static void save_bout91(const char *line,unsigned length){
    const char *path="ux0:data/mbaacc/battle91.log";
    FILE *file=fopen(path,"ab");
    if(!file)return;
    if(fseek(file,0,SEEK_END)){fclose(file);return;}
    long n=ftell(file);
    if(n<0){fclose(file);return;}
    if((unsigned long)n+length>128*1024u){
        fclose(file);
        file=fopen(path,"wb");
        if(!file)return;
    }
    fwrite(line,1,length,file);
    fclose(file);
}
/* Use the same metrics for paused snapshots and final summaries. Give
   snapshots separate tags to keep existing final-bout parsers unambiguous. */
static void write_bout112(int paused){
    extern unsigned mb_giant_draws107,mb_ledge_draws107;
    unsigned n=frames88.count;
    if(n && frames88.total){
#ifdef TRACK113
        char line[5120];
#else
        char line[2048];
#endif
        const char *prefix=paused?"pause-":"";
        unsigned fps=(unsigned)(100000000ull*n/frames88.total);
        int length;
        if(paused){
            length=snprintf(line,sizeof line,
                "[pause110] map=%u p1=%u p2=%u intervals=%u fps_x100=%u max_us=%u over20ms=%u load_us=%u to_first_us=%u over25ms=%u over33ms=%u avg_fence_us=%u avg_swap_us=%u avg_delay_req_us=%u software=%u\n",
                arena91,first91,second91,n,fps,frames88.worst,frames88.over20,frames88.load110,frames88.toFirst110,
                frames88.over25,frames88.over33,(unsigned)(frames88.fence/n),(unsigned)(frames88.swap/n),
                (unsigned)(frames88.sleep/n),frames88.software);
        }else{
            length=snprintf(line,sizeof line,"[battle88] intervals=%u fps_x100=%u max_us=%u over20ms=%u over25ms=%u over33ms=%u avg_fence_us=%u avg_swap_us=%u avg_delay_req_us=%u software=%u map=%u p1=%u p2=%u\n",
                n,fps,frames88.worst,frames88.over20,frames88.over25,frames88.over33,(unsigned)(frames88.fence/n),
                (unsigned)(frames88.swap/n),(unsigned)(frames88.sleep/n),frames88.software,arena91,first91,second91);
        }
        if(length>0 && (unsigned)length<sizeof line){
            unsigned room=sizeof line-length;
            int extra=snprintf(line+length,room,
                    "[%space108] over17241us=%u windows60=%u under58=%u min60_x100=%u\n",prefix,
                    frames88.over58,frames88.windows,frames88.low,
                    frames88.peak?(unsigned)(6000000000ull/frames88.peak):0u);
            if(extra>0 && (unsigned)extra<room)length+=extra;
            else line[length]=0;
        }
        if((frames88.heavy109 || first91==51 || second91==51) && length>0 && (unsigned)length<sizeof line){
            unsigned room=sizeof line-length;
            int extra=snprintf(line+length,room,
                "[%sfx109] mode=%u big_frames=%u over17241us=%u max_us=%u\n",prefix,
                frames88.mode109,frames88.heavy109,frames88.late109,frames88.peak109);
            if(extra>0 && (unsigned)extra<room)length+=extra;
            else line[length]=0;
        }
        if(!paused && frames88.toFirst110 && length>0 && (unsigned)length<sizeof line){
            unsigned room=sizeof line-length;
            int extra=snprintf(line+length,room,"[%sload110] load_us=%u to_first_us=%u\n",prefix,
                frames88.load110,frames88.toFirst110);
            if(extra>0 && (unsigned)extra<room)length+=extra;
            else line[length]=0;
        }
#ifdef TRACK111
        if(length>0 && (unsigned)length<sizeof line){
            unsigned room=sizeof line-length;
            const BattleSamples111 *v=&mb_samples111;
            int extra=snprintf(line+length,room,
                "[%scache111] card=%u card_us=%u card_peak=%u packed=%u decode_us=%u decode_peak=%u reuse=%u resident=%u windows=%u lost=%u\n"
                "[%sworst111] frame_us=%u present_us=%u card_us=%u decode_us=%u actor_us=%u map_us=%u\n"
                "[%scold112] actor_us=%llu map_us=%llu actor_peak=%u map_peak=%u both_peak=%u ahead=%u queued=%u lanes=%u\n"
                "[%slatefx112] actor_sum_us=%llu map_sum_us=%llu frame_us=%u actor_us=%u map_us=%u present_us=%u card_us=%u decode_us=%u\n",
                prefix,v->disk,v->disk_us,v->disk_peak,v->decoded,v->decode_us,v->decode_peak,
                v->restored,v->peak_resident,v->peak_windows,v->lost,
                prefix,v->gap,v->draw,v->read,v->decode,cold112.worst_actor,cold112.worst_map,
                prefix,(unsigned long long)cold112.actors,(unsigned long long)cold112.maps,
                cold112.peak_actor,cold112.peak_map,cold112.peak_both,v->ahead112,v->queued112,v->lanes112,
                prefix,(unsigned long long)cold112.late_actors,(unsigned long long)cold112.late_maps,
                cold112.fx_frame,cold112.fx_actor,cold112.fx_map,cold112.fx_present,cold112.fx_read,cold112.fx_decode);
            if(extra>0 && (unsigned)extra<room)length+=extra;
            else line[length]=0;
        }
#endif
        if(arena91==58 && length>0 && (unsigned)length<sizeof line){
            unsigned room=sizeof line-length;
            int extra=snprintf(line+length,room,"[%slayers107] giant=%u ledge=%u\n",prefix,
                               mb_giant_draws107,mb_ledge_draws107);
            if(extra>0 && (unsigned)extra<room)length+=extra;
            else line[length]=0;
        }
        if(length>0 && (unsigned)length<sizeof line){
#ifdef TRACK113
            unsigned sides=(first91==51u) | ((second91==51u)<<1);
            if(sides){
                length+=parc_report113(line+length,sizeof line-length,prefix,sides);
                line[length]=0;
            }
#endif
            if(!paused){fputs(line,stderr);fflush(stderr);}
            save_bout91(line,(unsigned)length);
        }
    }
}
static void paused_sample110(void){
    /* One write per sustained pause. Resuming resets only the pause timer. */
    if(frames88.pause110<20 && ++frames88.pause110==20)write_bout112(1);
}
static void report88(void){
    extern unsigned mb_giant_draws107,mb_ledge_draws107;
    write_bout112(0);
#ifdef TRACK111
#ifdef TRACK113
    if(first91==51u || second91==51u)memset(parc113,0,sizeof parc113);
#endif
    memset(&cold112,0,sizeof cold112);
    memset(&mb_samples111,0,sizeof mb_samples111);
    read_prev111=decode_prev111=0;
#endif
    mb_giant_draws107=mb_ledge_draws107=0;
    memset(&frames88,0,sizeof frames88);
}
/* Count completed result images, independently from combat. A deliberately
   retained display adds time to the following interval, never an extra FPS
   sample. Flush the two summaries after WinnerDemo, not during its entry. */
static void resultTime95(unsigned scene,unsigned now,unsigned stage,int gpu,int held,unsigned error){
    static struct {
        unsigned stage,images,previous,worst,late,cpu,kept,error;
        uint64_t elapsed;
    } r;
    if(scene==5){
        if(!r.images)r.stage=stage;
        if(error)r.error=error;
        if(held){++r.kept;return;}
        if(r.images++){
            unsigned dt=now-r.previous;
            r.elapsed+=dt;
            if(dt>r.worst)r.worst=dt;
            if(dt>33333)++r.late;
        }
        if(!gpu)++r.cpu;
        r.previous=now;
        return;
    }
    if(!r.images && !r.kept)return;
    report88();
    if(r.images>1 && r.elapsed){
        char line[252];
        int n=snprintf(line,sizeof line,
            "[result95] intervals=%u fps_x100=%u max_us=%u over33ms=%u software=%u held=%u last_error=%u map=%u\n",
            r.images-1,(unsigned)(100000000ull*(r.images-1)/r.elapsed),
            r.worst,r.late,r.cpu,r.kept,r.error,r.stage);
        if(n>0 && (unsigned)n<sizeof line)save_bout91(line,(unsigned)n);
    }
    if(resultFault100.w){
        char line[136];
        int n=snprintf(line,sizeof line,
            "[result100-missing] winner=%u holder=%08x w=%u h=%u guest=%u\n",
            resultFault100.id,resultFault100.slot,resultFault100.w,resultFault100.h,resultFault100.guest);
        if(n>0 && (unsigned)n<sizeof line)save_bout91(line,(unsigned)n);
        memset(&resultFault100,0,sizeof resultFault100);
    }
    memset(&r,0,sizeof r);
}
#endif
void mb_before_swap44(void){
    if(!combat44)return;
    combat44=0;
    unsigned now=mb_clock_us();
#ifdef TRACK113
    swap_start113=now;
#endif
    unsigned sleep=mb_pace39(now,1);
#if defined(__arm__) && defined(MB_GXM)
    /* Combat paces before the actual swap, consuming wait36 early. */
    extern unsigned mb_bg_idle121(X86Guest *,unsigned,unsigned);
    if(owner && sleep)sleep=mb_bg_idle121(owner,now,sleep);
    frames88.nap=sleep;
#endif
    if(sleep)sceKernelDelayThread(sleep);
}
#endif
static int in_select;
static int menu_observed;
static unsigned phase_shot=~0u,seen_phases;
static int mb_local_mode(unsigned id){
    return id==1 || id==5 || id==8 || id==10 || id==11 || id==12 || id==26;
}
static int mb_capture_frame(void)
{
    unsigned menu_delta=(unsigned)d9_frame_count-menu_start_frame;
    unsigned age36=(unsigned)d9_frame_count-local_since;
    static unsigned arcade37;
    if(local_scene==10 && (age36==30 || age36==120) && arcade37<3){++arcade37;return 1;}
    if(local_scene==5)return result_shots36<5 && (age36==16 || age36==96 || age36==165 || age36==260 || age36==525);
    return (mb_local_mode(local_scene) && local_shots<16 &&
            ((unsigned)d9_frame_count-local_since==16 || (unsigned)d9_frame_count-local_since==96 ||
             (local_scene==8 && (age36==64 || age36==128 || age36==170 || age36==222)) ||
             (local_scene==1 && (ko_age35==25 || ko_age35==100 || win_age35==45 || round_age34==55 || round_age34==112 || round_age34==165 || round_age34==211 || played_frames==32 || played_frames==240 || played_frames==600)))) ||
           (menu_observed && menu_delta==20u) ||
           (in_select && select_visits==1 && (unsigned)d9_frame_count==phase_shot &&
            (seen_phases & (1u<<12)));
}
static void mb_present(X86Guest *g)
{
    static int last_draw;
    unsigned char *fb=hle_fb_ptr();
    uint32_t sub=RD32(g,0x77C240u),ix=RD32(g,0x74D804u);
    uint32_t scene=RD32(g,0x55D1D0u);
    static uint32_t prev_sub=~0u,prev_ix=~0u,prev_scene=~0u;
    static unsigned transitions;
#if defined(__vita__) || defined(MB_TEST_MOVIE)
#if defined(__vita__) && defined(__arm__) && defined(MB_VITA)
    if(scene==25){extern void mb_park_title72(void);mb_park_title72();}
    else
#endif
    if(scene!=2 && scene!=8) { extern void mb_title_close(void); mb_title_close(); }
#endif
#ifdef __vita__
    extern void mb_save_tick(int);
    mb_save_tick(scene!=local_scene);
#endif
    if(scene!=local_scene){
#ifdef __vita__
        /* Catch a skipped/aborted result even when the guest bypasses
           its destructor. This invalidates only WinnerDemo-owned voices. */
        if(local_scene==5 || (scene==10 && RD32(g,0x562a74)==0x10)){
            extern void mb_stage_voice60(void);
            mb_stage_voice60();
        }
#endif
        if(scene==10 || (scene==1 && RD32(g,0x562a74)==0x10))
            fprintf(stderr,"[r65-arcade] scene=%u stage=%u line=%u cursor=%X\n",scene,RD32(g,0x74fd98),RD32(g,0x767e20),RD32(g,0x76e7f0));
        local_since=d9_frame_count;local_scene=scene;played_frames=round_age34=ko_age35=win_age35=0;
        fprintf(stderr,"[r65-mode-entry] frame=%d scene=%u mode=%X stage=%u owner=%u\n",
                d9_frame_count,scene,RD32(g,0x562a74),RD32(g,0x74fd98),RD8(g,0x55df0f));
    }
    if(scene==1){

        if(RD8(g,0x61e170) && RD16(g,0x61e178)==1001)++round_age34;
        else round_age34=0;
        unsigned phase35=RD8(g,0x562a6f);
        ko_age35=phase35==199?ko_age35+1:0;
        win_age35=phase35==4?win_age35+1:0;
        if((played_frames || RD32(g,0x74e770)==1) && played_frames<601)++played_frames;

    }
    if(scene==20 && !in_select){
        select_start=d9_frame_count;++select_visits;
        seen_phases=0;phase_shot=~0u;
    }
    /* Capture each phase once, after its entry animation. Avoid repeated
       blocking memory-card dumps on a stationary color picker. */
    if(scene==20 && select_visits<=2 && (unsigned)d9_frame_count-select_start>=96){
        unsigned p1=RD32(g,0x74d8ec),p2=RD32(g,0x74d910);
        unsigned bits=(p1<5?1u<<p1:0)|(p2<5?32u<<p2:0);
        if(RD32(g,0x773194)==1)bits|=1u<<12;
        if(bits & ~seen_phases){
            seen_phases|=bits;
            phase_shot=d9_frame_count+((bits&(1u<<12))?8u:(p1==0 && p2==0?32u:12u));
        }
    }
    in_select=scene==20;
    if(scene==25 && !menu_observed) {
        menu_observed=1;
        menu_start_frame=(unsigned)d9_frame_count;
    }
    if((sub!=prev_sub || scene!=prev_scene || ix!=prev_ix) && transitions<32) {
        fprintf(stderr,"[r65-scene] frame=%d scene=%u sub=%u next=%u count=%u target=%u resource=%08X\n",
                d9_frame_count,scene,sub,ix,RD32(g,0x77C23Cu),RD32(g,0x74D800u),RD32(g,0x77C24Cu));
        transitions++;prev_sub=sub;prev_ix=ix;prev_scene=scene;
    }
    if(scene==3 && (sub==1 || sub==2)) intro_seen=1;
    if(intro_seen && (scene!=3 || (sub!=1 && sub!=2))) mb_intro_finish(g,"guest switched scene");
#ifdef __vita__
    /* Release never reads back GPU frames for diagnostic captures. */
    const int probe=0;
#else
    int probe=mb_capture_frame() || d9_frame_count<=5 ||
              d9_frame_count==150 || d9_frame_count==160 || d9_frame_count==180 ||
              (intro_done && (unsigned)d9_frame_count-intro_end_frame<4u);
#endif
    unsigned nz0=0,nz1=0,nz2=0,h0=0,h1=0,h2=0;
    int software=d9_draw_count!=last_draw;
    last_draw=d9_draw_count;
    if (!fb) return;
#ifdef MB_GXM
    if(on_gpu && probe)mb_gpu_readback(fb);
#endif
    if (probe) h0=mb_fb_hash(fb,&nz0);
    d9_tex *rt=g_rt ? tex_find(g_rt) : NULL;
    if (g_last_lock && g_last_lock->w==640u && g_last_lock->h==480u)
        rt=g_last_lock;
    g_last_lock=NULL;
    const char *source=software?"draw":"retain";
#ifdef MB_GXM
    if(on_gpu){software=1;source="gpu";}
#endif
    /* Only import a full-sized rendered image if no draw touched the
       software surface. A blank or unrelated texture must not erase it. */
    if (!software && rt && rt->w==640 && rt->h==480 && rt->pitch==640*4) {
        const uint32_t *p=(const uint32_t*)mb_span(g,rt->pix_va,640u*480*4);
        if (p) {
            unsigned i=0;
            while (i<640u*480 && !(p[i]&0xffffffu)) i++;
            if (i<640u*480) {
                for (i=0;i<640u*480;i++) {
                    fb[3*i]=(unsigned char)(p[i]>>16);
                    fb[3*i+1]=(unsigned char)(p[i]>>8);
                    fb[3*i+2]=(unsigned char)p[i];
                }
                source="rt";
            }
        }
    }
    if (probe) { if(source[0]=='r' && source[1]=='t') h1=mb_fb_hash(fb,&nz1); else {h1=h0;nz1=nz0;} }
    if (probe) {
        h2=h1;nz2=nz1;
        fprintf(stderr,"[r65-draw] frame=%d total=%u xybad=%u alpha0=%u missing=%u uvbad=%u textured=%u onscreen=%u\n",
               d9_frame_count,r4_total,r4_bad_xy,r4_transparent,r4_missing,r4_bad_uv,r4_textured,r4_backbuffer);
        fprintf(stderr,"[fbcheck] frame=%d sub=%u scene=%u src=%s draws=%d raw=%08X/%u rt=%08X/%u final=%08X/%u esp=%08X\n",
                d9_frame_count,sub,RD32(g,0x55D1D0u),source,d9_draw_count,
                h0,nz0,h1,nz1,h2,nz2,g->r[4]);
    }
}
#ifdef MB_GXM
static inline void set_blend87(unsigned state,unsigned v){
        switch(state){
          case 206:separate34=v;break;
          case 207:alpha_src34=v;break;
          case 208:alpha_dst34=v;break;
          case 209:alpha_op34=v;break;
          case 171:blend_op=v;break;
          case 27:blend_enabled=v;break;
          case 19:blend_src=v;break;
          case 20:blend_dst=v;break;
        }
}
#endif
int d9_device_method(X86Guest *g, uint32_t m)
{
    if (m < 256u) g_devm_cnt[m]++;
    /* NODEBUGBAR：FUN_0040E100 在 DAT_00559545 != 0 时，每帧发出 1600 条
     * 绘制命令画一个"内存占用柱状图"调试覆盖层（绿色条 + 红色网格线），
     * 完全不参与游戏逻辑。实测它让每帧多出 1600 次命令构造，
     * 是当前最大的性能负担。把开关清 0 即可整段跳过。*/
    if (RD8(g, 0x00559545u)) {
        WR8(g, 0x00559545u, 0u);
        { static unsigned _nb = 0;
          if (_nb < 3u) { _nb++; fprintf(stderr, "[nodebugbar] 关闭调试柱状图\n"); } }
    }
    switch (m) {
    case 3: /* Healthy CPU renderer. Report device loss only after an actual loss. */
        ++d9_coop_checks;
        if(d9_coop_checks<=3u || !(d9_coop_checks%300u))
            fprintf(stderr,"[r2-device] ready=%u resets=%u depth_creates=%u present=%d\n",
                d9_coop_checks,d9_resets,d9_depth_creates,d9_frame_count);
        d9_ret(g,1,0);
        return 1;
    case 16: { /* Reset. The Vita backbuffer remains 640x480. */
        if(!mb_span(g,A(g,1),56)){d9_ret(g,2,MB_D3D_INVALID);return 1;}
        mb_depth_desc *next=depth_make(g,640,480,80,0,0);
        if(!next){d9_ret(g,2,0x8007000eu);return 1;}
        depth_bind(next); next->refs--;
        tex_bind(&g_cur_tex,0);g_cur_texp=NULL;
        for(unsigned k=0;k<3;k++) tex_bind(&g_rt_aux[k],0);
        tex_bind(&g_rt,d9_backbuffer(g));
        ++d9_resets;
        if(d9_resets<=5u)fprintf(stderr,"[r2-reset] count=%u site=%08X present=%d\n",d9_resets,g_x86_insn,d9_frame_count);
        d9_ret(g,2,0);return 1;
    }

    case 17:                      /* Present(src, dst, hwnd, dirty) */
#ifdef MB_GXM
        /* Time submission once per frame. A pair of kernel clock reads for
           every DrawPrimitiveUP used to scale with the number of sprites. */
#ifdef __vita__
        static int opening_seen37;
        if(!opening_seen37 && local_scene==3 && RD32(g,0x55d1d0)==2 && mb_gpu_ready){
            opening_seen37=1;
            extern void mb_opening37(void);
            mb_opening37();
            /* This Present still contains the old logo. Never flash it over
               the end of the OP. Let the first title Present replace it. */
            clearQueue96();
            deadline36=0;
            extern unsigned mb_title_block45;
            mb_title_block45=1;
            d9_frame_count++;
            d9_ret(g,5,0);
            return 1;
        }
#endif
#ifdef __vita__
        if(RD32(g,0x55d1d0)!=8){
            mb_early41=0;
            extern void mb_vs_release76(void);
            mb_vs_release76();
        }
        else if(mb_gpu_ready && (local_scene==20 || local_scene==10 || local_scene==9)){
            extern int mb_vs_active35(void);
            if(!mb_vs_active35()){
#if defined(__arm__)
                skin_select73(8);cast74(g);
                if(skinMode73)vsReady74=1; /* the early movie preroll would flash the other intro */
#endif
                mb_start41();
            }
        }
#endif
#ifdef __vita__
        combat44=RD32(g,0x55d1d0)==1;
#if defined(__arm__) && defined(MB_GXM)
        unsigned timingScene95=RD32(g,0x55d1d0);
        if(mb_timing88 && !combat44 && timingScene95!=5)report88();
        if(timingScene95!=5 && local_scene==5)
            resultTime95(timingScene95,0,0,0,0,0);
        if(combat44 && !paused110(g)){
            arena91=RD32(g,0x54ce90);
            frames88.mode109=RD32(g,0x562a74);
            first91=RD32(g,0x74d840);
            second91=RD32(g,0x74d86c);
        }
#ifdef TRACK111
        if(combat44){
            if(!mb_timing88){
                extern void mb_cg_status111(void);
                mb_cg_status111();
            }
            start_phase111=mb_clock_us();
        }
#endif
        mb_timing88=combat44;
#endif
#endif
        mb_border_state47(g);
#if defined(__vita__) && defined(__arm__)
        mb_arc_state67(g);
        unsigned next71=RD32(g,0x55d1d0);
        extern unsigned mb_page_busy71;
        extern void mb_page_start71(void);
        mb_page_busy71=0;
        /* Drive the picker dimmer from the real YES close, never a NO,
           style change or transition into stage select. */
        extern unsigned mb_picker_shade72;
        mb_picker_shade72=0;
        static unsigned pickerCancel85;
        unsigned resumePicker85=pickerCancel85 && next71==20 && local_scene==20 &&
                                RD32(g,0x773194)==0 && !RD32(g,0x77319c);
        pickerCancel85=0;
        if(next71==20 && RD32(g,0x773194)==3){
            unsigned box=RD32(g,0x77319c);
            if(box && mb_span(g,box,0xc8) && RD32(g,box)==0x53d440 &&
               RD32(g,box+0x84)==3){
                if(RD32(g,box+0xa0))pickerCancel85=1;
                else{
                    float t=mb_info_phase(g,box+0x8c);
                    mb_picker_shade72=(unsigned)(255.f*(1.f-t*t*(3.f-2.f*t)));
                }
            }
        }
        if(next71!=25){
            if(local_scene!=next71 || (next71!=2 && next71!=20 && next71!=12 && next71!=100))
                mb_menu_cancel71();
            /* 427403 clears the picker state before 427421 releases the
               dialog. Keep the last composed scanout for this one mixed
               Present only, without stopping the PC cursor or its input. */
            retireFrame71=resumePicker85 && mb_gpu_ready;
            if(local_scene==25 && mb_gpu_ready &&
                (next71==12 || next71==2 || next71==20 || next71==100)){
                retireFrame71=1;
                mb_page_start71();
                mb_menu_begin71(1);
            }
        }
        /* 0043790A switches 11 -> 25 before Present, after 004B9EA0
           released the rank layers. Hold the last complete rank frame
           while MainMenu loads. Attract-mode exits go to 2 or 3. */
        else if(mb_gpu_ready && (local_scene==2 || local_scene==20 || local_scene==12 || local_scene==100 ||
                (local_scene==11 && RD32(g,0x7673ec)==25))){
            retireFrame71=1;
            /* A closing picker or NETWORK already has its own fade.
               Do not sample the old red backdrop over a new menu. */
            if(local_scene!=20)mb_page_start71();
            mb_menu_begin71(local_scene!=2);
        }
#endif
        mb_gpu_present(g);
        if(!on_gpu){extern void mb_gpu_sync(void);mb_gpu_sync();}
#endif
        d9_frame_count++;
        if (d9_frame_count > 30) g_d9_title_on = 1;
        mb_present(g);
#ifdef MB_GXM
        if(!on_gpu)mb_info_software(g,hle_fb_ptr());
        infoOwner117=0;
#endif
        /* PRESENTHERE: Present（设备方法 17）每次执行都把游戏帧缓冲送上 Vita 屏幕。
         * 之前 pf_present 只挂在别的死代码路径上，从没被调用 → 用户一直黑屏。
         * hle_fb_ptr() 就是 PPM 里验证过的 640x480 RGB24（logo 870 色）。*/
        { extern int pf_present(const unsigned char *, int, int);
          static int _vp = 0;
          if (!_vp) { _vp = 1;
              fprintf(stderr, "[presenthere] 每帧 pf_present(hle_fb_ptr())\n");
              fflush(stderr); }
#ifdef MB_GXM
          if(!on_gpu)
#endif
          pf_present(hle_fb_ptr(), 640, 480); }
#ifdef __vita__
        unsigned scene37=RD32(g,0x55d1d0);
        unsigned now84=mb_clock_us();
#if defined(__arm__) && defined(MB_GXM)
        pickerTime93(g,scene37,now84,on_gpu);
        if(scene37==5)
            resultTime95(5,now84,RD32(g,0x54ce90),on_gpu,heldResult95,resultError95);
        resultError95=0;
        if(scene37==1){
            if(mb_loader_start110){
                unsigned dt=now84-mb_loader_start110;
                if(dt>=mb_loader_us110 && dt<180000000u){
                    frames88.load110=mb_loader_us110;
                    frames88.toFirst110=dt;
                }
                mb_loader_start110=0;
            }
            int active=!paused110(g);
#ifdef TRACK113
            if(active && (first91==51u || second91==51u)){
                if(first91==51u)parc_sample113(g,now84,0);
                if(second91==51u)parc_sample113(g,now84,1);
            }
#endif
            interval88(now84,active,on_gpu);
            if(active)frames88.pause110=0;
            else paused_sample110();
        }else if(scene37!=8)mb_loader_start110=0;
#endif
#if defined(__arm__)
        if(scene37==8){
            extern void mb_vs_cost84(unsigned);
            mb_vs_cost84(now84);
        }
#endif
        unsigned wait36=scene37==1 && !combat44?0:mb_pace39(now84,scene37);
        combat44=0;
#if defined(__arm__)
        extern unsigned mb_bg_idle121(X86Guest *,unsigned,unsigned);
        wait36=mb_bg_idle121(g,now84,wait36);
#endif
        if(wait36)sceKernelDelayThread(wait36);
#endif
        d9_ret(g, 5, 0);
        return 1;

    case 18: /* GetBackBuffer */
        { uint32_t pp=A(g,4), bb=d9_backbuffer(g);
          if (!bb || !mb_span(g,pp,4)) { d9_ret(g,5,0x8876086cu); return 1; }
          tex_find(bb)->refs++;
          WR32(g,pp,bb);
          d9_ret(g,5,0);
          return 1; }
    case 23: /* CreateTexture */
        { uint32_t pp=A(g,7);
          if (!mb_span(g,pp,4)) { d9_ret(g,9,0x8876086cu); return 1; }
          uint32_t obj=d9_tex_create(g,A(g,1),A(g,2));
          WR32(g,pp,obj);
          d9_ret(g,9,obj?0:0x8007000Eu);
          return 1; }

    case 37:                      /* SetRenderTarget(index, surface) */
        { unsigned slot=A(g,1);
          if(slot>3){ d9_ret(g,3,MB_D3D_INVALID); return 1; }
          if(slot) tex_bind(&g_rt_aux[slot-1],A(g,2));
          else tex_bind(&g_rt,A(g,2) ? A(g,2) : d9_backbuffer(g));
          static unsigned nrt;
          if(nrt++<15) fprintf(stderr,"[r65-rt] slot=%u surface=%08X primary=%08X\n",slot,A(g,2),g_rt);
          d9_ret(g,3,0); return 1; }

    case 38: /* GetRenderTarget(index, ppSurface) */
        { unsigned slot=A(g,1);
          uint32_t pp=A(g,2);
          if(slot>3 || !mb_span(g,pp,4)){d9_ret(g,3,MB_D3D_INVALID); return 1;}
          if(!slot && !g_rt) tex_bind(&g_rt,d9_backbuffer(g));
          uint32_t obj=slot ? g_rt_aux[slot-1] : g_rt;
          d9_tex *rt=tex_find(obj);
          if(rt) rt->refs++;
          WR32(g,pp,obj);
          d9_ret(g,3,rt?0:0x88760866u);return 1; }

    case 29: { /* CreateDepthStencilSurface(this,w,h,fmt,ms,q,discard,out,share) */
        uint32_t pp=A(g,7),w=A(g,1),h=A(g,2);
        if(!mb_span(g,pp,4)){d9_ret(g,9,MB_D3D_INVALID);return 1;}
        WR32(g,pp,0);
        if(!w||!h||w>4096u||h>4096u){d9_ret(g,9,MB_D3D_INVALID);return 1;}
        mb_depth_desc *ds=depth_make(g,w,h,A(g,3),A(g,4),A(g,5));
        if(ds) {
            WR32(g,pp,ds->va);
            ++d9_depth_creates;
            if(d9_depth_creates<=6u)
                fprintf(stderr,"[r2-depth] create=%u size=%ux%u obj=%08X esp=%08X\n",d9_depth_creates,w,h,ds->va,g->r[4]);
        }
        d9_ret(g,9,ds?0:0x8007000eu);return 1;
    }
    case 39: { /* SetDepthStencilSurface */
        uint32_t va=A(g,1);
        mb_depth_desc *ds=depth_find(va);
        if(va&&!ds){d9_ret(g,2,MB_D3D_INVALID);return 1;}
        depth_bind(ds);
        d9_ret(g,2,0);return 1;
    }
    case 40: { /* GetDepthStencilSurface */
        uint32_t pp=A(g,1);
        if(!mb_span(g,pp,4)){d9_ret(g,2,MB_D3D_INVALID);return 1;}
        if(bound_depth)bound_depth->refs++;
        WR32(g,pp,bound_depth?bound_depth->va:0);
        d9_ret(g,2,bound_depth?0:MB_D3D_MISSING);return 1;
    }

    case 41:                      /* BeginScene */
    case 42:                      /* EndScene */
        d9_ret(g, 1, 0);
        return 1;

#ifdef MB_GXM
    case 57: { /* D3DRS_BLENDOP, ALPHABLENDENABLE, SRCBLEND and DESTBLEND */
        uint32_t v=A(g,2);
        set_blend87(A(g,1),v);
        d9_ret(g,3,0);return 1;
    }
#endif
    case 65:                      /* SetTexture(stage, pTexture) */
        { uint32_t p = A(g, 2);
          if (A(g,1)!=0u) { d9_ret(g,3,0);return 1; }
          tex_bind(&g_cur_tex,p);
          g_cur_texp = p ? tex_find(p) : 0;
          /* SETTEX_COUNT：统计全部 SetTexture 调用与非空绑定次数。
           * 复位/解绑站点（0x4BE176）会把 pTexture 写成 0，量很大；
           * 真正的绑图应出现在别的调用点。*/
          { static unsigned _tot = 0, _nz = 0;
            _tot++;
            if (p) {
                _nz++;
                if (_nz <= 10u)
                    fprintf(stderr, "[settex+] #%u tex=0x%08X stage=%u insn=0x%08X\n",
                            _nz, p, A(g, 1), g_x86_insn);
            }
            if ((_tot % 4000u) == 0u)
                fprintf(stderr, "[settex] 累计 %u 次，其中非空绑定 %u 次\n", _tot, _nz);
            /* SETTEX_A34：把 A0..A4 全打出来，确认纹理指针到底在哪个位置 */
            { static unsigned _a = 0;
              if (_a < 8u) { _a++;
                  fprintf(stderr, "[setargs] A0=0x%08X A1=0x%08X A2=0x%08X A3=0x%08X A4=0x%08X insn=0x%08X\n",
                          A(g,0), A(g,1), A(g,2), A(g,3), A(g,4), g_x86_insn); } } }
          if (g_cur_texp && g_cur_texp->w && g_cur_texp->h) {
              static unsigned _st2 = 0;
              if (_st2 < 4u) { _st2++;
                  fprintf(stderr, "        w=%u h=%u pitch=%u pix=0x%08X\n",
                          g_cur_texp->w, g_cur_texp->h, g_cur_texp->pitch, g_cur_texp->pix_va); } } }
        d9_ret(g, 3, 0);   /* SETTEX_POP3：this + stage + pTexture = 3 */
        return 1;

    case 43:                      /* Clear(count, pRects, flags, color, z, stencil) */
        { uint32_t color = A(g, 4);
          if (!(A(g,3)&1u)) { d9_ret(g,7,0);return 1; }
          d9_clear_count++;
#ifdef MB_GXM
          if(mb_record(g,0,0,0,color)){ d9_ret(g,7,0);return 1; }
#endif
          mb_target out=mb_color_target(g);
          if(out.ptr && out.step==3) r2d_clear(out.ptr,(color>>16)&255,(color>>8)&255,color&255);
          else if(out.ptr){
              uint32_t *pix=(uint32_t*)out.ptr;
              if(color==0 || color==0xffffffffu)memset(pix,(int)(color&255u),(size_t)out.w*out.h*4);
              else for(int i=0;i<out.w*out.h;i++) pix[i]=color;
          } }
        d9_ret(g, 7, 0);
        return 1;

    /* DPU83：DrawPrimitiveUP(this, PrimitiveType, PrimitiveCount,
     *                       pVertexStreamZeroData, VertexStreamZeroStride)
     * 原版 draw_log 显示主路径是 prim=4(TRIANGLELIST) nv=4 pc=2 stride=32，
     * 而我们的直方图里 83 从未出现、84 有 16390 次 —— 说明游戏在我们这里
     * 走了另一条路径。这里把 83 补上，两条路径都能落到光栅化。*/
    case 83:
        { uint32_t prim = A(g, 1), pc = A(g, 2), pv = A(g, 3), st = A(g, 4);
          uint32_t nv = 0;
          if (prim == 5u) nv = pc + 2u;             /* TRIANGLESTRIP */
          else if (prim == 4u) nv = pc * 3u;        /* TRIANGLELIST */
          else if (prim == 6u) nv = pc + 2u;        /* TRIANGLEFAN */
          if (nv && pv && st) d9_draw_up(g, pv, nv, st);
          { static unsigned _d83 = 0;
            if (_d83 < 6u) { _d83++;
                fprintf(stderr, "[dpu83] prim=%u pc=%u nv=%u pv=0x%08X st=%u tex=0x%08X\n",
                        prim, pc, nv, pv, st, g_cur_tex); } } }
        d9_ret(g, 5, 0);
        return 1;

    case 84:                      /* DrawIndexedPrimitiveUP(src,type,minIdx,numV,primCount,pIdx,pVtx,stride) */
        /* DIUP_ARGS_FIX：DrawIndexedPrimitiveUP(this, baseVtx, minIdx, numV,
         *   primCount, pIndexData, indexFmt, pVertexData, stride)
         * A(g,i) = [esp+4+i*4]，A(g,0)=this，所以
         *   numV       = A(g,3)
         *   pVertexData= A(g,7)   ← 原来错写成 A(g,6)（那是索引格式 0x66）
         *   stride     = A(g,8)   ← 原来错写成 A(g,7)（那是顶点指针）*/
        { uint32_t nv = A(g, 3), pv = A(g, 7), st = A(g, 8);
          /* D3DPT_LINELIST. The game's packed count includes unrelated
             high bits. Command 8 writes its endpoints in vertex order. */
          if(A(g,1)==2u && !g_cur_tex && st==32u && nv>=2u && !(nv&1u)){
              const unsigned char *src=pv?mb_span(g,pv,(uint64_t)nv*32u):NULL;
              if(src){
#ifdef MB_GXM
                  if(!mb_record(g,pv,nv,st,LINE_TAG101))
#endif
                      sw_lines101(g,src,nv/2,32,0);
              }
          }else d9_draw_up(g,pv,nv,st); }
        d9_ret(g, 9, 0); /* this and eight arguments */
        return 1;

    default:
        { unsigned n = (m < sizeof D9_DEV_ARGC) ? D9_DEV_ARGC[m] : 2u;
          if (n < 1u) n = 1u;
          d9_ret(g, n, 0); }
        return 1;
    }
}

/* ---------- 统一入口 ---------- */
/* Depth-only surface methods. Color surfaces have their own dispatch table. */
int d9_surface_method(X86Guest *g, uint32_t m)
{
    static const unsigned char argc[]={3,1,1,2,5,4,2,2,1,1,1,3,2,4,1,2,2};
    unsigned n=(m<sizeof argc)?argc[m]:1;
    mb_depth_desc *ds=depth_find(A(g,0));
    if(!ds){d9_ret(g,n,MB_D3D_INVALID);return 1;}
    uint32_t result=0;
    switch(m){
    case 1: result=++ds->refs;break;
    case 2: result=--ds->refs;break;
    case 3:
        if(!mb_span(g,A(g,1),4))result=MB_D3D_INVALID;
        else WR32(g,A(g,1),device_va);
        break;
    case 10: result=1;break;
    case 12: {
        uint32_t p=A(g,1);
        if(!mb_span(g,p,32)){result=MB_D3D_INVALID;break;}
        uint32_t values[]={ds->format,1,2,0,ds->samples,ds->quality,ds->w,ds->h};
        for(unsigned i=0;i<8;i++)WR32(g,p+4*i,values[i]);
        break;
    }
    default: result=MB_D3D_INVALID;break;
    }
    d9_ret(g,n,result);return 1;
}

static inline unsigned word87(const unsigned char *p){
    unsigned v;memcpy(&v,p,4);return v;
}
static __attribute__((noinline,cold)) void repair_device87(X86Guest *g){
    /* VT0REASSERT: 设备包装对象 0x03D00200 的 vtable 字段被清零（§11.18），
     * 而写监视证明没有任何 WR32/memset 写它 —— 清零必然走了没被监视的路径
     * （疑似 memcpy/memmove 批量覆盖）。
     * 这里在每次 COM 调用时检查：若为 0 就重写回 0x03F00400（修复 + 记录时机）。*/
    if (RD32(g, 0x03D00200u) == 0u) {
        static unsigned _re = 0;
        if (_re < 10u) { _re++;
            fprintf(stderr, "[vt0reassert] 0x03D00200 被清零，重写 0x03F00400 insn=0x%08X esp=0x%08X\n",
                    g_x86_insn, g->r[4]);
            fflush(stderr); }
        WR32(g, 0x03D00200u, 0x03F00400u);
    }
    /* VT0REASSERT2: 本轮日志 [nfdiag] obj=0x03D00400 vt=0 —— 又一个对象的
     * vtable 被批量清零（0x4BCCBA 处调用垃圾 0x03D11300）。补两个已知对象。*/
    if (RD32(g, 0x03D00400u) == 0u) {
        static unsigned _re2 = 0;
        if (_re2 < 10u) { _re2++;
            fprintf(stderr, "[vt0reassert2] 0x03D00400 被清零，重写 0x03F00800 insn=0x%08X\n",
                    g_x86_insn);
            fflush(stderr); }
        WR32(g, 0x03D00400u, 0x03F00800u);
    }
    if (RD32(g, 0x03D00800u) == 0u) {
        static unsigned _re3 = 0;
        if (_re3 < 10u) { _re3++;
            fprintf(stderr, "[vt0reassert3] 0x03D00800 被清零，重写 0x03F01800 insn=0x%08X\n",
                    g_x86_insn);
            fflush(stderr); }
        WR32(g, 0x03D00800u, 0x03F01800u);
    }
    /* DEVKEEP：游戏会把设备全局 [0x76E7D4] 清零，导致 0x40E220 的渲染驱动
     * 在 `if (device == 0) return;` 处直接早退 —— 整局只上屏 5 帧。
     * 每次 COM 调用前检查并补回设备对象。 */
    if (RD32(g, 0x0076E7D4u) == 0u)
        /* DEVKEEP_FIX2: 0x2FE00100 是 PC 时代写死的旧地址（COM 对象基址自适应后
         * 应为 0x03D00000 一带）。Vita 客体内存只有 96MB，0x2FE00100 越界，
         * [0x2FE00100] 恒 0 → 设备虚表 0 → 槽 37 等调用全废（[vtcheck] 实锤）。
         * 正确对象 = 0x03D00200（OBJ+0x200，vt=0x03F00400，槽 idx 512+ 走设备方法）。*/
        WR32(g, 0x0076E7D4u, 0x03D00200u);

}
int d9_dispatch(X86Guest *g, uint32_t idx)
{
    /* A normal device is wholly inside primary RAM. Check the span once,
       still test every live pointer on every call. An empty slot MUST go
       through the original repair path before that call can be handled. */
    const uint8_t *ram=g->mem;
    if(!ram || g->mem_base || g->mem_size<0x03D00804u ||
       !word87(ram+0x03D00200u) || !word87(ram+0x03D00400u) ||
       !word87(ram+0x03D00800u) || !word87(ram+0x0076E7D4u))
        repair_device87(g);
#ifdef MB_GXM
    else if((idx==MB_TEX_IDX+1u || idx==MB_TEX_IDX+2u) && g->r[4]<=g->mem_size-8u){
        d9_tex *t=tex_find(word87(ram+g->r[4]+4u));
        unsigned refs=idx==MB_TEX_IDX+2u ? tex_release(t) : (t ? ++t->refs : 0);
        d9_ret(g,1,refs);return 1;
    }
    else if(!ram[0x559545]){
        unsigned method=idx-D9_DEV_BASE_IDX;
        if(method==41u || method==42u){
            ++g_devm_cnt[method];d9_ret(g,1,0);return 1;
        }
        if(method==57u && g->r[4]<=g->mem_size-16u){
            const uint8_t *args=ram+g->r[4];
            ++g_devm_cnt[57];set_blend87(word87(args+8),word87(args+12));
            d9_ret(g,3,0);return 1;
        }
    }
#endif
    if (idx >= D9_DEV_BASE_IDX && idx < D9_DEV_BASE_IDX + D9_DEV_MAX)
        return d9_device_method(g, idx - D9_DEV_BASE_IDX);
    if (idx>=MB_TEX_IDX && idx<MB_TEX_IDX+64u)
        return mb_texture_method(g,idx-MB_TEX_IDX,0);
    if (idx>=MB_SURF_IDX && idx<MB_SURF_IDX+64u)
        return mb_texture_method(g,idx-MB_SURF_IDX,1);
    if (idx >= D9_SURF_BASE_IDX && idx < D9_SURF_BASE_IDX + D9_SURF_MAX)
        return d9_surface_method(g, idx - D9_SURF_BASE_IDX);
    return 0;
}
