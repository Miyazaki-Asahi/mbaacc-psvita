#include <malloc.h>
/* pal_vita.c —— 平台抽象层的 PS Vita 实现
 *
 * 状态：骨架。**未在实机上编译/验证**（需要 vitaSDK 环境与硬件）。
 * 依赖：vitaSDK（psp2/io/fcntl.h, psp2/kernel/... , psp2/ctrl.h）
 *
 * 与 PC 版的差异（必须知道）：
 *   - Vita 没有 stdio 的宽字符/长路径支持，一律用 sceIo*；
 *   - 内存分「用户内存」和「CDRAM」，纹理/帧缓冲要显式分配；
 *   - 屏幕 960x544，游戏是 640x480，需要缩放或居中；
 *   - 没有线程感知的 CRT，线程要用 sceKernelCreateThread。
 */
#ifdef __vita__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <psp2/io/dirent.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/ctrl.h>
#include <psp2/display.h>
#include <psp2/kernel/sysmem.h>

#include "pal.h"

/* ---------------- 文件 ---------------- */
/* PAL83: select a logical stream only for compressed read-only assets.
   The physical descriptor continues to belong to the enclosing PAL file. */
typedef struct {
    unsigned size,pos;
    void *state;
    size_t (*read)(void *,unsigned,void *,unsigned);
    void (*close)(void *);
} Palm83;
struct pal_file { SceUID fd; Palm83 layer; int pack116; };
#define MB_PACK_STAT116 1
#include "cg83.inc"
#include "bg83.inc"

pal_file *pal_open(const char *path, const char *mode)
{
    int flags;
    SceUID fd;
    pal_file *p;

    if (!strcmp(mode, "rb"))      flags = SCE_O_RDONLY;
    else if (!strcmp(mode, "wb")) flags = SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC;
    else if (!strcmp(mode, "ab")) flags = SCE_O_WRONLY | SCE_O_CREAT | SCE_O_APPEND;
    else                          flags = SCE_O_RDONLY;

    fd = sceIoOpen(path, flags, 0777);
    if (fd < 0) return NULL;
    p = (pal_file *)malloc(sizeof(*p));
    if (!p) { sceIoClose(fd); return NULL; }
    p->fd = fd;
    p->layer=(Palm83){0};
    p->pack116=flags==SCE_O_RDONLY &&
        (!strcmp(path,"ux0:data/mbaacc/actors50.bin") || !strcmp(path,"app0:/saber63/SABER.CG.lz4"));
    if(flags==SCE_O_RDONLY){
        int rc=cg_path83(path)?cg_open83(&p->layer,path,fd):
               bg_path83(path)?bg_open83(&p->layer,fd):0;
        if(rc<0){sceIoClose(fd);free(p);return NULL;}
    }
    return p;
}

#if defined(__arm__)
#include "vs_pipe80.inc"
#endif
/* Yield only between reads on the existing loader stack. Newlib already
   gets that cooperation outside its FILE lock via vita_fread. */
static size_t read_layer83(Palm83 *p,void *dst,size_t n,int may_yield){
    extern int mb_loader_io44(void);
    extern void mb_io_yield44(void);
    if(!n || p->pos>=p->size)return 0;
    if(n>p->size-p->pos)n=p->size-p->pos;
    unsigned step=may_yield && n>65536u && mb_loader_io44()?65536u:(unsigned)n;
    size_t done=0;
    while(done<n){
        unsigned want=n-done>step?step:(unsigned)(n-done);
        size_t got=p->read(p->state,p->pos,(unsigned char *)dst+done,want);
        if(got>want)break;
        done+=got;p->pos+=(unsigned)got;
        if(got!=want || done==n)break;
        mb_io_yield44();
    }
    return done;
}

size_t pal_read(void *buf, size_t n, pal_file *f)
{
    int r;
    if (!f) return 0;
    if(f->layer.state)return read_layer83(&f->layer,buf,n,1);
    /* Split large synchronous loader reads at completed kernel calls.
       Other consumers, including audio and the UI, retain normal short reads. */
    extern int mb_loader_io44(void);
    if(n>65536u && mb_loader_io44()){
#if defined(__arm__)
        if(n>=2u*LANE80){
            int got=mb_stream80(f,n,buf,n,NULL,NULL,NULL,NULL);
            if(got>=0)return (size_t)got;
        }
#endif
        extern void mb_io_yield44(void);
        size_t done=0;
        while(done<n){
            unsigned want=n-done>65536u?65536u:(unsigned)(n-done);
            r=sceIoRead(f->fd,(char *)buf+done,want);
            if(r<=0)break;
            done+=(unsigned)r;
            if((unsigned)r<want || done>=n)break;
            mb_io_yield44();
        }
        return done;
    }
    r = sceIoRead(f->fd, buf, (unsigned)n);
    return (r < 0) ? 0u : (size_t)r;
}

size_t pal_write(const void *b, size_t n, pal_file *f)
{
    int r;
    if (!f) return 0;
    if(f->layer.state)return 0;
    r = sceIoWrite(f->fd, b, (unsigned)n);
    return (r < 0) ? 0u : (size_t)r;
}

int pal_seek(pal_file *f, int64_t off, int whence)
{
    int w = (whence == 1) ? SCE_SEEK_CUR : (whence == 2) ? SCE_SEEK_END : SCE_SEEK_SET;
    if (!f) return -1;
    if(f->layer.state){
        int64_t base=whence==1?f->layer.pos:whence==2?f->layer.size:0;
        if(whence<0 || whence>2 || off < -base || off > INT32_MAX-base)return -1;
        f->layer.pos=(unsigned)(base+off);
        return 0;
    }
    return (sceIoLseek(f->fd, (SceOff)off, w) < 0) ? -1 : 0;
}

int64_t pal_tell(pal_file *f)
{
    if (!f) return -1;
    if(f->layer.state)return f->layer.pos;
    return (int64_t)sceIoLseek(f->fd, 0, SCE_SEEK_CUR);
}

int64_t pal_size(pal_file *f)
{
    int64_t cur, sz;
    if (!f) return -1;
    if(f->layer.state)return f->layer.size;
    if(f->pack116 && (sz=cg_stat116(f->fd))>0)return sz;
    cur = pal_tell(f);
    if (cur < 0) return -1;
    sz = (int64_t)sceIoLseek(f->fd, 0, SCE_SEEK_END);
    if (sz < 0 || sceIoLseek(f->fd, (SceOff)cur, SCE_SEEK_SET) < 0) return -1;
    return sz;
}

int pal_eof(pal_file *f) { return f && f->layer.state && f->layer.pos>=f->layer.size; }   /* 由 pal_read 返回 0 判断 */

int pal_close(pal_file *f)
{
    int r;
    if (!f) return -1;
    if(f->layer.state)f->layer.close(f->layer.state);
    r = sceIoClose(f->fd);
    free(f);
    return r;
}

/* Guest CRT opens the same assets independently. Give it a real FILE
   so that fread/ftell, buffering and SEEK_END observe the logical bytes. */
static int cookie_read83(void *cookie,char *dst,int n){
    pal_file *f=cookie;
    if(n<=0)return 0;
    if(!f->layer.state)return sceIoRead(f->fd,dst,(unsigned)n);
    return (int)read_layer83(&f->layer,dst,(unsigned)n,0);
}
static fpos_t cookie_seek83(void *cookie,fpos_t off,int whence){
    if(pal_seek(cookie,off,whence))return (fpos_t)-1;
    return (fpos_t)pal_tell(cookie);
}
static int cookie_close83(void *cookie){return pal_close(cookie);}
FILE *mb_asset_open83(const char *path,const char *mode){
    if(!path || !mode)return NULL;
    if((strcmp(mode,"rb") && strcmp(mode,"r")) || !(cg_path83(path) || bg_path83(path)))
        return fopen(path,mode);
    pal_file *f=pal_open(path,"rb");
    if(!f)return NULL;
    FILE *s=funopen(f,cookie_read83,NULL,cookie_seek83,cookie_close83);
    if(!s)pal_close(f);
    return s;
}

int pal_exists(const char *path)
{
    SceIoStat st;
    return sceIoGetstat(path, &st) >= 0;
}

int pal_remove(const char *path) { return sceIoRemove(path); }

/* ---------------- 目录 ---------------- */
struct pal_dir { SceUID fd; char buf[1024]; };

pal_dir *pal_dir_open(const char *path)
{
    SceUID fd = sceIoDopen(path);
    pal_dir *d;
    if (fd < 0) return NULL;
    d = (pal_dir *)malloc(sizeof(*d));
    if (!d) { sceIoDclose(fd); return NULL; }
    d->fd = fd;
    return d;
}

int pal_dir_next(pal_dir *d, char *name, size_t n, int *is_dir)
{
    SceIoDirent ent;
    if (!d) return 0;
    memset(&ent, 0, sizeof(ent));
    if (sceIoDread(d->fd, &ent) <= 0) return 0;
    if (!strcmp(ent.d_name, ".") || !strcmp(ent.d_name, "..")) return pal_dir_next(d, name, n, is_dir);
    snprintf(name, n, "%s", ent.d_name);
    if (is_dir) *is_dir = SCE_S_ISDIR(ent.d_stat.st_mode) ? 1 : 0;
    return 1;
}

void pal_dir_close(pal_dir *d)
{
    if (!d) return;
    sceIoDclose(d->fd);
    free(d);
}

int pal_is_dir(const char *path)
{
    SceIoStat st;
    if (sceIoGetstat(path, &st) < 0) return 0;
    return SCE_S_ISDIR(st.st_mode) ? 1 : 0;
}

/* ---------------- 时间 ---------------- */
uint32_t pal_time_ms(void)
{
    return (uint32_t)(sceKernelGetProcessTimeWide() / 1000ull);
}

uint64_t pal_ticks_us(void)
{
    return (uint64_t)sceKernelGetProcessTimeWide();
}

/* ---------------- 内存 ---------------- */
/* TODO: 用 sceKernelAllocMemBlock 分配 CDRAM 给纹理/帧缓冲；
 *       普通 malloc 走 vitaSDK 的堆即可。这里先转发到 malloc。 */
void *pal_alloc(size_t n) { return malloc(n); }

void *pal_alloc_aligned(size_t n, size_t align)
{
    void *p = NULL;
    if (align <= 8) return malloc(n);
    p = memalign(align, n); if (!p) return NULL;
    return p;
}

void pal_free(void *p) { free(p); }
size_t pal_page_size(void) { return 4096; }

/* ---------------- 视频 / 输入 ---------------- */
/* TODO: GXM 或 vitaGL 后端。当前为占位：
 *   - 分配 960x544 的显示缓冲；
 *   - pal_present 把 640x480 RGB24 缩放/居中拷进去并 sceDisplaySetFrameBuf。 */
/* ---- SCE_DISPLAY_BACKEND ----
 * 最小可行的视频后端：直接把 640x480 RGB24 居中画进 Vita 的 960x544 帧缓冲，
 * 不做缩放（1:1 像素，四周留黑边）。不需要 GXM/shader，最不容易出错。
 * 后续若需要全屏拉伸或 60fps 的更优路径，再换 GXM 纹理四边形。*/
#define VITA_FB_W 960
#define VITA_FB_H 544

static void  *g_vfb[2];
static int    g_vfb_idx;
static int    g_vfb_inited;

int pal_video_init(int w, int h)
{
    int i;
    (void)w; (void)h;
    if (g_vfb_inited) return 0;
    /* CDRAM_FB: 之前用 memalign（普通堆）当帧缓冲 —— Vita 的显示帧缓冲
     * 必须分配在 CDRAM（显存），否则 sceDisplaySetFrameBuf 不显示任何内容
     * （用户一直看到的黑屏就是这个原因）。*/
    /* CDRAM_ALIGN: 上次 CDRAM 分配失败 0x80024309 —— CDRAM 块需要 256KB 对齐，
     * 而 960*544*4 = 2,088,960 不是 256KB 的整数倍，且 opt=NULL 时对齐只有 4KB。
     * 这里把尺寸对齐到 256KB 并用 SceKernelAllocMemBlockOpt 显式给 256KB 对齐。*/
    for (i = 0; i < 2; i++) {
        SceKernelAllocMemBlockOpt _opt;
        SceSize _sz = (SceSize)((VITA_FB_W * VITA_FB_H * 4u + 0x3FFFFu) & ~0x3FFFFu);
        SceUID _blk;
        memset(&_opt, 0, sizeof(_opt));
        _opt.size = sizeof(_opt);
        _opt.alignment = 256u * 1024u;
        _blk = sceKernelAllocMemBlock("vfb", SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW,
                                      _sz, &_opt);
        if (_blk < 0) {
            fprintf(stderr, "[vfb] CDRAM 分配失败 0x%08X sz=0x%X\n", (unsigned)_blk, _sz);
            return -1;
        }
        sceKernelGetMemBlockBase(_blk, &g_vfb[i]);
        memset(g_vfb[i], 0, (size_t)VITA_FB_W * VITA_FB_H * 4u);
    }
    fprintf(stderr, "[vfb] CDRAM 帧缓冲 vfb0=%p vfb1=%p\n", g_vfb[0], g_vfb[1]);
    g_vfb_idx = 0;
    { SceDisplayFrameBuf fb;
      memset(&fb, 0, sizeof(fb));
      fb.size        = sizeof(fb);
      fb.base        = g_vfb[0];
      fb.pitch       = VITA_FB_W;
      fb.pixelformat = SCE_DISPLAY_PIXELFORMAT_A8B8G8R8;
      fb.width       = VITA_FB_W;
      fb.height      = VITA_FB_H;
      sceDisplaySetFrameBuf(&fb, SCE_DISPLAY_SETBUF_IMMEDIATE);
    }
    g_vfb_inited = 1;
    return 0;
}

#ifdef __ARM_NEON
#include <arm_neon.h>
#endif
__attribute__((noinline)) void mb_present_row(uint8_t *d,const uint8_t *src,int n){
#ifdef __ARM_NEON
    for(;n>=8;n-=8,src+=24,d+=32){
        uint8x8x3_t p=vld3_u8(src);
        uint8x8x4_t rgba={{p.val[0],p.val[1],p.val[2],vdup_n_u8(255)}};
        vst4_u8(d,rgba);
    }
#endif
    for(;n>0;n--,src+=3,d+=4){
        uint32_t px=0xff000000u|src[0]|(src[1]<<8)|(src[2]<<16);
        memcpy(d,&px,4);
    }
}

void pal_present(const uint8_t *rgb24, int w, int h)
{
    uint8_t *dst;
    int ox, oy, y;
    if (!g_vfb_inited || !rgb24 || w <= 0 || h <= 0) return;
    if (w > VITA_FB_W) w = VITA_FB_W;
    if (h > VITA_FB_H) h = VITA_FB_H;

    ox = (VITA_FB_W - w) / 2;
    oy = (VITA_FB_H - h) / 2;
    dst = (uint8_t *)g_vfb[g_vfb_idx];

    if(w==640 && h==480){
        extern unsigned mb_fullscreen116(void);
        unsigned full=mb_fullscreen116();
        unsigned width=full?960:724,height=full?544:543,edge=(960-width)/2;
        static uint16_t xs[960],ys[544];
        static unsigned prior;
        if(prior!=width){
            /* A software fallback has no layers. Keep its central
             * 480 columns at the original scale. Remap the margins only. */
            for(unsigned x=0;x<width;x++){
                unsigned t=(2*x+1)*320/width;
                if(full){
                    if(x<208)t=(2*x+1)*40/208;
                    else if(x>=752)t=639-(2*(959-x)+1)*40/208;
                    else t=80+(2*(x-208)+1)*15/34;
                }
                xs[x]=3*t;
            }
            for(unsigned j=0;j<height;j++)ys[j]=(2*j+1)*240/height;
            prior=width;
        }
        for(y=0;y<(int)height;y++){
            const uint8_t *p=rgb24+1920*ys[y];
            uint32_t *row=(uint32_t*)dst+960*y+edge;
            if(!full){memset(row-edge,0,118*4);memset(row+724,0,118*4);}
            if(y && ys[y]==ys[y-1]){memcpy(row,row-960,width*4);continue;}
            for(unsigned x=0;x<width;x++){
                const uint8_t *q=p+xs[x];
                row[x]=0xff000000u|q[0]|(q[1]<<8)|(q[2]<<16);
            }
        }
        if(!full){
            memset(dst+4*960*543,0,4*960);
            extern void mb_rails_cpu49(uint32_t *);
            mb_rails_cpu49((uint32_t*)dst);
        }
    }else for (y = 0; y < h; y++) {
        const uint8_t *src = rgb24 + (size_t)y * (size_t)w * 3u;
        uint8_t *d = dst + ((size_t)(oy + y) * VITA_FB_W + (size_t)ox) * 4u;
        mb_present_row(d,src,w);
    }

    { SceDisplayFrameBuf fb;
      memset(&fb, 0, sizeof(fb));
      fb.size        = sizeof(fb);
      fb.base        = dst;
      fb.pitch       = VITA_FB_W;
      fb.pixelformat = SCE_DISPLAY_PIXELFORMAT_A8B8G8R8;
      fb.width       = VITA_FB_W;
      fb.height      = VITA_FB_H;
      sceDisplaySetFrameBuf(&fb, SCE_DISPLAY_SETBUF_NEXTFRAME);
    }
    g_vfb_idx ^= 1;
}

int pal_poll_quit(void) { return 0; }

void pal_input(uint8_t keys[256])
{
    static SceCtrlData pad;
    if (!keys) return;
    memset(keys, 0, 256);
    memset(&pad, 0, sizeof(pad));
    if (sceCtrlPeekBufferPositive(0, &pad, 1) <= 0 || (pad.buttons&SCE_CTRL_INTERCEPTED)) return;
    /* SCE_CTRL_* 位 → DInput 语义（这里只映射方向键与两个按钮，供引擎使用）*/
    extern unsigned mb_ui_keys109(unsigned);
    pad.buttons=mb_ui_keys109(pad.buttons);
    if (pad.buttons & SCE_CTRL_UP)    keys[0x26] = 0x80;
    if (pad.buttons & SCE_CTRL_DOWN)  keys[0x28] = 0x80;
    if (pad.buttons & SCE_CTRL_LEFT)  keys[0x25] = 0x80;
    if (pad.buttons & SCE_CTRL_RIGHT) keys[0x27] = 0x80;
    if (pad.buttons & SCE_CTRL_CIRCLE)keys[0x0D] = 0x80;
    if (pad.buttons & SCE_CTRL_CROSS) keys[0x1B] = 0x80;
    if (pad.buttons & SCE_CTRL_START) keys[0x0D] = 0x80;
}

/* ---------------- 日志 ---------------- */
void pal_log(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
}

int pal_is_vita(void) { return 1; }

#endif /* __vita__ */


/* VITA_LOG_REDIRECT：把 stderr 重定向到 ux0:data/mbaacc/rebuild_log.txt。
 * 引擎里所有诊断都走 fprintf(stderr, ...)，Vita 上没有控制台，
 * 不重定向就完全看不到任何信息。*/
/* VITA_LOG_FN：既保留构造函数（尽早生效），也导出给 main 调用一次
 * （构造函数在极早期执行时文件系统可能未就绪）。*/
/* VITA_NO_CTOR：绝不能放在构造函数里 —— 构造函数在 CRT 初始化阶段执行，
 * 那时 SceIofilemgr 还没就绪，sceIoMkdir/freopen 会直接崩掉，
 * 表现为"还没进 main 就 C1-2609-7"（实测卡上既没有 log.txt 也没有 boot_marker.txt）。
 * 改为由 main() 第一行显式调用。*/
void vita_log_redirect(void)
{
    sceIoMkdir("ux0:data",0777);
    sceIoMkdir("ux0:data/mbaacc",0777);
    FILE *lf=freopen("ux0:data/mbaacc/rebuild_log.txt","w",stderr);
    if(lf){
        /* Set the buffer exactly once, before the first write. */
        static char log40[64*1024];
        setvbuf(lf,log40,_IOFBF,sizeof log40);
        fputs("[log] MELTY BLOOD R119\n",lf);
        fflush(lf);
    }
}
