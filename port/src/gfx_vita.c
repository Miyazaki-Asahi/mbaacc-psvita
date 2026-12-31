/* GXM display and texture cache. The game still owns the ordering, transforms,
   animation, input and texture contents. Only validated frames
   are submitted to the display, with all other cases handled by d3d9_host. */
#include "vita2d.h"
#include <psp2/ctrl.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
/* This is a standard application. The optional system shell display path
   in the local MIT library is unavailable and must never be selected. */
int _sceSharedFbOpen(int a){return -1;}
int sceSharedFbClose(int a){return -1;}
int sceSharedFbGetInfo(int a,void *p){return -1;}
int sceSharedFbBegin(int a,void *p,void *q){return -1;}
int sceSharedFbEnd(int a){return -1;}
int sceAppMgrGetBudgetInfo(void *p){return -1;}

int mb_gpu_ready;
extern unsigned char mb_field117[1024];
extern float mb_scale117,mb_x117,mb_y117;
static SceUID arena_uid=-1;
static unsigned char *arena;
static unsigned capacity,used,pass;
static int wideRadio53,terminal117=-1;
unsigned mb_intro117,mb_winner117,mb_score117,mb_freeze117;
unsigned mb_dialog120;
unsigned char mb_fx117[1024];
static float hpDrift117[2];
static int curtain117,freezeDest117=-1,heldWide117;
#define NSLOTS 1026
/* A paused match can still prepare/draw ROUND. Give that atlas its own
 * arena entry even when the prompt has fallen back to the arena. Leave
 * the public texture and render target numbering unchanged. */
enum { ROUND_SLOT77=NSLOTS, CACHE_COUNT77=NSLOTS+1 };
typedef struct {
    vita2d_texture tex;
    unsigned offset,bytes,stamp;
    const void *pixels;
    unsigned width,height;
} Cached;
static Cached cache[CACHE_COUNT77];
static unsigned spriteEpoch80[CACHE_COUNT77],poolEpoch80;
/* Record only byte-identical, contiguous uploads. During mb_submit
   their sources remain pinned by the same rule as story_send73. */
#define CPU_STAGED88
static unsigned char linearSource88[CACHE_COUNT77];
static unsigned uploaded,hits;
static unsigned direct_ready47,direct_bytes47,failures47,peak47,far47;
static unsigned char from_bg47[CACHE_COUNT77];
extern int mb_bg_direct47(unsigned,const unsigned char *);
extern void mb_bg_enable47(void);
extern void mb_measure40(const char *,int);
/* D3D9 uses independent RGB and alpha factors for the Round targets.
 * vita2d's normal/add presets cannot express the alpha-only erase pass.
 * Reuse the linked library's own shader binaries and vertex layouts. */
extern SceGxmFragmentProgram *_vita2d_colorFragmentProgram,*_vita2d_textureFragmentProgram,*_vita2d_textureTintFragmentProgram;
extern SceGxmVertexProgram *_vita2d_colorVertexProgram,*_vita2d_textureVertexProgram;
static SceGxmShaderPatcherId heatIds82[2];
static int heatCapture82;
static SceGxmFragmentProgram *alpha34[4];
static unsigned alpha_ready34,alpha_mode34;
/* D3D SRCALPHA,ONE (5,2) weights both sprite alpha and vertex opacity.
 * libvita2d's additive preset 0f111111 uses ONE,ONE, which turns even a
 * nearly invisible RingEff texel pure white and blows out the stage fog. */
static SceGxmFragmentProgram *add38[3];
static unsigned add_ready38;
static SceGxmFragmentProgram *erase42[2];
static unsigned erased42;
/* 004C0690 selects one of seven tuples from 0054CC50. Additional
   groups are reverse-subtract, multiply, exact copy and clear. */
static SceGxmFragmentProgram *extra46[4][3];
static unsigned active46;
static void make_alpha34(void){
    SceGxmShaderPatcher *p=vita2d_get_shader_patcher();
    if(!p)return;
    SceGxmFragmentProgram *fp[]={_vita2d_colorFragmentProgram,_vita2d_textureFragmentProgram,_vita2d_textureTintFragmentProgram};
    SceGxmShaderPatcherId ids[3];
    for(int i=0;i<4;i++){
        int j=i==3?0:i;
        if(i<3){
            if(!fp[j])return;
            const SceGxmProgram *f=sceGxmFragmentProgramGetProgram(fp[j]);
            if(!f || sceGxmShaderPatcherRegisterProgram(p,f,ids+j)<0)return;
        }
        const SceGxmProgram *v=sceGxmVertexProgramGetProgram(j?_vita2d_textureVertexProgram:_vita2d_colorVertexProgram);
        SceGxmBlendInfo b={0};
        b.colorMask=i==3?SCE_GXM_COLOR_MASK_A:SCE_GXM_COLOR_MASK_ALL;
        b.colorFunc=b.alphaFunc=SCE_GXM_BLEND_FUNC_ADD;
        b.colorSrc=i==3?SCE_GXM_BLEND_FACTOR_ZERO:SCE_GXM_BLEND_FACTOR_SRC_ALPHA;
        b.colorDst=i==3?SCE_GXM_BLEND_FACTOR_ONE:SCE_GXM_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        b.alphaSrc=i==3?SCE_GXM_BLEND_FACTOR_ZERO:SCE_GXM_BLEND_FACTOR_SRC_ALPHA;
        b.alphaDst=i==3?SCE_GXM_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA:SCE_GXM_BLEND_FACTOR_ONE;
        if(!v || sceGxmShaderPatcherCreateFragmentProgram(p,ids[j],SCE_GXM_OUTPUT_REGISTER_FORMAT_UCHAR4,
            SCE_GXM_MULTISAMPLE_NONE,&b,v,&alpha34[i])<0 || !alpha34[i])return;
        if(i==0 || i==2)heatIds82[i!=0]=ids[j];
        ++alpha_ready34;
    }
    for(int j=0;j<3;j++){
        const SceGxmProgram *v=sceGxmVertexProgramGetProgram(j?_vita2d_textureVertexProgram:_vita2d_colorVertexProgram);
        SceGxmBlendInfo b={0};
        b.colorMask=SCE_GXM_COLOR_MASK_ALL;
        b.colorFunc=b.alphaFunc=SCE_GXM_BLEND_FUNC_ADD;
        b.colorSrc=b.alphaSrc=SCE_GXM_BLEND_FACTOR_SRC_ALPHA;
        b.colorDst=b.alphaDst=SCE_GXM_BLEND_FACTOR_ONE;
        if(!v || sceGxmShaderPatcherCreateFragmentProgram(p,ids[j],SCE_GXM_OUTPUT_REGISTER_FORMAT_UCHAR4,
            SCE_GXM_MULTISAMPLE_NONE,&b,v,&add38[j])<0 || !add38[j])return;
        ++add_ready38;
    }
    /* PC 004B3FD2 selects mode 6 in 0054CC50. 004B4007 submits a
       textured alpha mask on each portrait. Retain destination RGB and
       multiply destination alpha by (1 - sampled alpha * vertex alpha). */
    for(int j=1;j<=2;++j){
        const SceGxmProgram *v=sceGxmVertexProgramGetProgram(_vita2d_textureVertexProgram);
        SceGxmBlendInfo b={0};
        b.colorMask=SCE_GXM_COLOR_MASK_A;
        b.colorFunc=b.alphaFunc=SCE_GXM_BLEND_FUNC_ADD;
        b.colorSrc=b.alphaSrc=SCE_GXM_BLEND_FACTOR_ZERO;
        b.colorDst=SCE_GXM_BLEND_FACTOR_ONE;
        b.alphaDst=SCE_GXM_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        if(!v || sceGxmShaderPatcherCreateFragmentProgram(p,ids[j],SCE_GXM_OUTPUT_REGISTER_FORMAT_UCHAR4,
           SCE_GXM_MULTISAMPLE_NONE,&b,v,&erase42[j-1])<0 || !erase42[j-1])return;
        ++erased42;
    }
    for(unsigned group=0;group<4;group++){
        SceGxmBlendInfo b={0};
        b.colorMask=SCE_GXM_COLOR_MASK_ALL;
        b.colorFunc=group==0?SCE_GXM_BLEND_FUNC_REVERSE_SUBTRACT:SCE_GXM_BLEND_FUNC_ADD;
        b.alphaFunc=SCE_GXM_BLEND_FUNC_ADD;
        b.colorSrc=group==0?SCE_GXM_BLEND_FACTOR_SRC_ALPHA:
                   group==1?SCE_GXM_BLEND_FACTOR_DST_COLOR:
                   group==2?SCE_GXM_BLEND_FACTOR_ONE:SCE_GXM_BLEND_FACTOR_ZERO;
        b.colorDst=group==0?SCE_GXM_BLEND_FACTOR_ONE:SCE_GXM_BLEND_FACTOR_ZERO;
        b.alphaSrc=group<2?SCE_GXM_BLEND_FACTOR_SRC_ALPHA:b.colorSrc;
        b.alphaDst=group<2?SCE_GXM_BLEND_FACTOR_ONE:SCE_GXM_BLEND_FACTOR_ZERO;
        unsigned j=0;
        for(;j<3;j++){
            const SceGxmProgram *v=sceGxmVertexProgramGetProgram(j?_vita2d_textureVertexProgram:_vita2d_colorVertexProgram);
            if(!v || sceGxmShaderPatcherCreateFragmentProgram(p,ids[j],SCE_GXM_OUTPUT_REGISTER_FORMAT_UCHAR4,
               SCE_GXM_MULTISAMPLE_NONE,&b,v,&extra46[group][j])<0 || !extra46[group][j])break;
        }
        if(j==3)active46|=1u<<group;
    }
}
void mb_alpha34(unsigned mode){alpha_mode34=mode;}


#include "viewport116.inc"
#include "sides47.inc"
#include "hud63.inc"
#if defined(__vita__) && defined(__arm__)
#include "cutin68.inc"
#include "pages74.inc"
#include "skin73.inc"
#include "roundbank74.inc"
#endif
#if defined(__vita__) && defined(__arm__)
const uint32_t *mb_extra_chain60(void){
    if(!sides47.ready || !plain65)return NULL;
    return (const uint32_t*)vita2d_texture_get_datap(plain65);
}
#endif
void mb_gpu_boot(void){
    SceCtrlData pad={0};
    if(sceCtrlPeekBufferPositive(0,&pad,1)>0 && (pad.buttons&(SCE_CTRL_LTRIGGER|SCE_CTRL_RTRIGGER|SCE_CTRL_SELECT))==(SCE_CTRL_LTRIGGER|SCE_CTRL_RTRIGGER|SCE_CTRL_SELECT)){
        fprintf(stderr,"[r65-gpu] L+R+SELECT software\n");return;
    }
    fprintf(stderr,"[r65-gpu] starting\n");fflush(stderr);
    if(!vita2d_init_advanced(1024*1024) || !vita2d_get_context() || !vita2d_get_current_fb())return;
    for(unsigned m=32;m>=8;m-=4){
        unsigned n=m<<20;
        SceUID a=sceKernelAllocMemBlock("MBA_gfx",SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW,n,NULL);
        if(a<0)continue;
        void *p=NULL;
        if(sceKernelGetMemBlockBase(a,&p)>=0 && p && !sceGxmMapMemory(p,n,SCE_GXM_MEMORY_ATTRIB_READ|SCE_GXM_MEMORY_ATTRIB_WRITE)){
            arena=p;arena_uid=a;capacity=n;break;
        }
        sceKernelFreeMemBlock(a);
    }
    if(arena){
        make_alpha34();
        fprintf(stderr,"[r65-fx] srcalpha+one=%u/3\n",add_ready38);
        fprintf(stderr,"[r65-alpha] programs=%u/4 mask=%u/2\n",alpha_ready34,erased42);
        vita2d_set_vblank_wait(1);
        rails_boot47();
        mb_bg_enable47();
        direct_ready47=1;
        mb_gpu_ready=1;
    }
    fprintf(stderr,"[r65-gpu] enabled=%d cache_mb=%u\n",mb_gpu_ready,capacity>>20);
}
/* Keep the prompt coverage mask out of the streaming arena. UI pixels
 * are white with coverage in A, so RGBA and BGRA layouts agree. Updating
 * a mask cannot evict the title movie, a fighter, or an offscreen target. */
static vita2d_texture *prompt49;
static int fight72;
#ifdef MB_GXM
static void ink91(void *,unsigned,const unsigned char *,unsigned,unsigned,unsigned);
static int doublePrompt91;
#endif
static int prompt_bound49;
static const unsigned char *prompt_source49;
static void story_ink72(void *out,const unsigned char *p,unsigned length){
    const uint32_t *src=(const uint32_t*)p;
    uint32_t *dst=(uint32_t*)out;
    for(unsigned k=0;k<length;k++){
        unsigned a=src[k]>>24;
        a+=(a*(255u-a)+512u)>>10;
        dst[k]=0xffffffu|(a<<24);
    }
}
static int mask_bind72(const unsigned char *src,unsigned h){
    /* Keep independent backing when switching between menu and story.
       Only allocate the 96px reserve if a large frame filled the arena. */
    static vita2d_texture *masks[3];
    unsigned width=h==120?672:576;
    vita2d_texture **slot=masks+(h==120?2:h==96);
    prompt_bound49=0;
    if(!direct_ready47 || !src)return 0;
    if(!*slot){
#ifdef MB_GXM
        if(h==64 && capacity>=(16u<<20)){
            *slot=vita2d_create_empty_texture(width*2,h*2);
            doublePrompt91=(*slot!=NULL);
        }
#endif
        if(!*slot)*slot=vita2d_create_empty_texture(width,h);
        if(!*slot)return 0;
    }
    if(full116)vita2d_texture_set_filters(*slot,SCE_GXM_TEXTURE_FILTER_POINT,SCE_GXM_TEXTURE_FILTER_POINT);
    else vita2d_texture_set_filters(*slot,SCE_GXM_TEXTURE_FILTER_LINEAR,SCE_GXM_TEXTURE_FILTER_LINEAR);
    if(prompt_source49!=src || prompt49!=*slot){
        void *out=vita2d_texture_get_datap(*slot);
        if(!out)return 0;
        if(h==96 || h==120)story_ink72(out,src,width*h);
#ifdef MB_GXM
        else if(doublePrompt91)ink91(out,width*8,src,width*4,width,h);
#endif
        else memcpy(out,src,576*64*4);
        prompt_source49=src;
    }
    prompt49=*slot;
    prompt_bound49=1;
    return 1;
}
int mb_mask_upload49(const unsigned char *src){return mask_bind72(src,64);}
int mb_story_upload86(const unsigned char *src){return mask_bind72(src,120);}
int mb_story_upload72(const unsigned char *src){return mask_bind72(src,96);}
void mb_gpu_dirty(unsigned i){
    if(i==NSLOTS-1)prompt_source49=NULL;
    if(i<NSLOTS)cache[i].pixels=NULL;
}
/* Overlap GXM execution with the next guest update. Only touch the
   upload arena after the fence, including readback and software transitions. */
static int submitted;
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
#include <psp2/kernel/processmgr.h>
unsigned mb_fence88,mb_swap88,mb_timing88;
static inline void wait88(void){
    if(!mb_timing88){vita2d_wait_rendering_done();return;}
    unsigned tick=sceKernelGetProcessTimeLow();
    vita2d_wait_rendering_done();
    mb_fence88+=sceKernelGetProcessTimeLow()-tick;
}
#else
#define wait88 vita2d_wait_rendering_done
#endif
void mb_gpu_sync(void){
    if(submitted){wait88();submitted=0;}
}
/* Borrow only a fenced, contiguous tail between passes. The loader and
   display thread run on alternating turns; neither can submit a texture
   while the other owns the guest. The full arena remains available on
   demand, including a first frame larger than all prior frames. */
static unsigned loan49;
/* Only arena-backed slots belong here. The uploader is single-threaded
   after the previous pass fence. Keep the slot IDs in address order,
   with disjoint intervals. After a wrap, find the first intersection in
   log N instead of rescanning all 1027 possible slots for each pinned
   texture crossed. No extra texture memory or change to eviction order. */
static unsigned short runs91[CACHE_COUNT77];
static unsigned count91;
static unsigned first91(unsigned start){
    unsigned lo=0,hi=count91;
    while(lo<hi){
        unsigned mid=(lo+hi)>>1;
        const Cached *p=cache+runs91[mid];
        if(p->offset+p->bytes<=start)lo=mid+1;
        else hi=mid;
    }
    return lo;
}
static void cut91(unsigned lo,unsigned hi){
    if(lo>=hi)return;
    if(hi<count91)memmove(runs91+lo,runs91+hi,(count91-hi)*sizeof(*runs91));
    count91-=hi-lo;
}
static void untrack91(Cached *item){
    if(!item->bytes)return;
    unsigned k=first91(item->offset);
    if(k<count91 && cache+runs91[k]==item)cut91(k,k+1);
}
static void track91(unsigned slot){
    unsigned at=count91,off=cache[slot].offset;
    if(at && cache[runs91[at-1]].offset>off){
        at=first91(off);
        memmove(runs91+at+1,runs91+at,(count91-at)*sizeof(*runs91));
    }
    runs91[at]=(unsigned short)slot;
    ++count91;
}
static void invalidate91(unsigned pos,unsigned end){
    unsigned lo=first91(pos),hi=lo;
    while(hi<count91){
        Cached *item=cache+runs91[hi];
        if(item->offset>=end)break;
        item->pixels=NULL;item->bytes=0;
        ++hi;
    }
    cut91(lo,hi);
}

unsigned char *mb_gpu_tail49(unsigned *bytes){
    *bytes=0;
    if(!arena || !direct_ready47 || capacity<(24u<<20) || loan49)return NULL;
    mb_gpu_sync();
    unsigned split=16u<<20;
#if (defined(__vita__) && defined(__arm__)) || defined(MB_CG50_TEST)
    /* R49 measured < 6 MiB per peak upload. Only lend past the original
       limit when the complete compressed actors actually need the space.
       Keep at least 8 MiB for ordinary transfers and the full reclamation
       path before an oversized submission. */
    extern unsigned mb_cg_hint50;
    if(mb_cg_hint50>capacity-split){
        unsigned need=(mb_cg_hint50+0xfffffu)&~0xfffffu;
        split=need>=capacity-(8u<<20)?8u<<20:capacity-need;
    }
#endif
    invalidate91(split,~0u);
    *bytes=loan49=capacity-split;
    capacity=split;
    if(used>capacity)used=0;
    return arena+capacity;
}
void mb_gpu_return49(void){
    capacity+=loan49;
    loan49=0;
}
#if (defined(__vita__) && defined(__arm__)) || defined(MB_CG51_TEST)
static int grow51(unsigned minimum){
    if(!loan49 || minimum<=capacity || minimum>capacity+loan49)return 0;
    extern unsigned mb_cg_trim51(unsigned char *,unsigned,unsigned);
    unsigned give=mb_cg_trim51(arena+capacity,loan49,minimum-capacity);
    if(!give)return 0;
    loan49-=give;capacity+=give;return 1;
}
#endif
static int restore_tail49(void){
    if(!loan49)return 0;
    /* Invalidate all raw strips before the uploader reclaims their bytes. */
    extern void mb_cg_drop49(void);
    mb_cg_drop49();
    mb_gpu_return49();
    return 1;
}
/* Conservative end offsets for all cache entries and for this frame.
   Only skip a scan when the whole candidate is past the last range.
   The wrapped, fragmented and borrowed-tail paths keep the full checks. */
static unsigned extent58,pinnedEnd58;
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
#include "portraits82.inc"
#include "edscale103.inc"
#include "vsscale106.inc"
static unsigned extraBytes82;
/* The VS renderer may use only the arena left by the fight loader. */
unsigned mb_vs_room106(void){return capacity;}
static uint32_t cells82[2*136*184];
static void faces_fill82(unsigned char *,unsigned);
extern unsigned char mb_detail64[NSLOTS-2];
extern unsigned mb_pickerBase93;
/* With the 8/12 MiB startup arenas even the unscaled two-player layers
   can be too large. Keep only overflow sheets in GPU-readable main RAM.
   This list is never used by games with room for all original sources. */
typedef struct { unsigned slot,bytes; SceUID uid; void *data; } PickerBlock93;
static PickerBlock93 spare93[24];
static unsigned spareCount93,spareBytes93;
static int freePicker93(unsigned k){
    PickerBlock93 *b=&spare93[k];
    if(sceGxmUnmapMemory(b->data)<0)return 0;
    if(from_bg47[b->slot]==2){cache[b->slot].pixels=NULL;from_bg47[b->slot]=0;}
    sceKernelFreeMemBlock(b->uid);
    spareBytes93-=b->bytes;
    *b=spare93[--spareCount93];
    return 1;
}
static void retirePicker93(void){
    /* Called after the display fence, before incrementing pass. */
    for(unsigned k=spareCount93;k;){
        PickerBlock93 *b=&spare93[--k];
        Cached *c=cache+b->slot;
        if(mb_pickerBase93 && from_bg47[b->slot]==2 && c->stamp==pass)continue;
        freePicker93(k);
    }
}
static void *pickerBlock93(unsigned slot,unsigned size){
    for(unsigned i=0;i<spareCount93;i++)if(spare93[i].slot==slot){
        if(spare93[i].bytes>=size)return spare93[i].data;
        if(cache[slot].stamp==pass || !freePicker93(i))return NULL;
        break;
    }
    size=(size+4095u)&~4095u;
    if(spareCount93>=sizeof spare93/sizeof *spare93 || size>(12u<<20)-spareBytes93)return NULL;
    SceUID uid=sceKernelAllocMemBlock("MBA_pick",SCE_KERNEL_MEMBLOCK_TYPE_USER_RW_UNCACHE,size,NULL);
    if(uid<0)return NULL;
    void *p=NULL;
    if(sceKernelGetMemBlockBase(uid,&p)<0 || !p || sceGxmMapMemory(p,size,SCE_GXM_MEMORY_ATTRIB_READ)<0){
        sceKernelFreeMemBlock(uid);
        return NULL;
    }
    spare93[spareCount93++]=(PickerBlock93){slot,size,uid,p};
    spareBytes93+=size;
    return p;
}
#endif
void mb_gpu_prepare(void){
    mb_gpu_sync();
#if defined(__vita__) && defined(__arm__) && defined(MB_VITA)
    extern unsigned mb_fullscreen116(void);
    terminal117=freezeDest117=-1;mb_intro117=mb_winner117=mb_score117=mb_freeze117=0;
    mb_dialog120=0;
    extern int mb_caption121[4];
    mb_caption121[0]=mb_caption121[1]=-1;
    hpDrift117[0]=hpDrift117[1]=0;
    full116=!!mb_fullscreen116();
    if(full116){
        sides47.step[0]=sides47.step[1]=0;
        memset(mb_field117,0,1024);
        memset(mb_fx117,0,1024);
        mb_scale117=1.f;mb_x117=mb_y117=0;
    }
    else
#endif
    plates_prepare47();
#if defined(__vita__) && defined(__arm__)
    arc_prepare67();
#endif
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
    if(spareCount93)retirePicker93();
    extraBytes82=0;
#endif
    ++pass;direct_bytes47=uploaded=hits=0;
    pinnedEnd58=pass?0:extent58;
}
/* A pass is still in validation here, before the first scene starts.
   Examine all live ranges before invalidating any previous-frame entry. */
static unsigned wraps,skips,packs;
static int room_from(unsigned start,unsigned size,unsigned *where){
    if(start>capacity-size)return 0;
    if(start<pinnedEnd58){
        for(unsigned k=first91(start);k<count91;k++){
            const Cached *o=cache+runs91[k];
            if(o->offset>=start+size)break;
            if(o->stamp!=pass)continue;
            ++skips;start=o->offset+o->bytes;
            if(start>capacity-size)return 0;
            if(start>=pinnedEnd58)break;
        }
    }
    *where=start;return 1;
}

#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
/* A large battle upload may wrap into a cold part of the ring before
 * the remaining stage or trail packets have been validated. Try another
 * interval first if the queue still references a resident texture there.
 * A queue reference is a hint, never a frame stamp or an extra pin.
 * Restart at zero once, then retain the original safe allocation if the
 * full pending working set cannot be protected without compaction. */
extern const unsigned short *mb_pending113(void);
static __attribute__((noinline)) unsigned avoid113(unsigned pos,unsigned bytes){
    const unsigned short *pending=mb_pending113();
    unsigned start=pos;
    for(unsigned round=0;round<2;round++){
        for(unsigned k=first91(start);k<count91;k++){
            unsigned id=runs91[k];
            const Cached *o=cache+id;
            if(o->offset>=start+bytes)break;
            if(o->stamp!=pass && !(id<NSLOTS-2 && o->pixels && pending[id]))continue;
            start=o->offset+o->bytes;
            if(start>capacity-bytes)break;
        }
        if(start<=capacity-bytes)return start;
        if(!pos)break;
        start=0;
    }
    return pos;
}
/* Only compact the lightest contiguous group that frees enough room.
 * For [lo,hi) the usable interval runs from the preceding entry's end
 * to the next entry's start. Both boundaries move forward at most n
 * times. Keep the original all-live fallback supplied by pack_live. */
static __attribute__((noinline)) void gap113(unsigned n,unsigned size,unsigned *first,unsigned *end){
    unsigned lo=0,left=0,occupied=0,best=capacity+1;
    for(unsigned hi=0;;hi++){
        unsigned right=hi==n?capacity:cache[runs91[hi]].offset;
        while(right-left>=size+occupied){
            if(occupied<best){
                best=occupied;*first=lo;*end=hi;
            }
            if(lo==hi)return;
            const Cached *o=cache+runs91[lo++];
            left=o->offset+o->bytes;
            occupied-=o->bytes;
        }
        if(hi==n)break;
        occupied+=cache[runs91[hi]].bytes;
    }
}
#endif
static int setup_linear93(Cached *item,void *pixels,unsigned w,unsigned h){
    if(sceGxmTextureInitLinear(&item->tex.gxm_tex,pixels,SCE_GXM_TEXTURE_FORMAT_A8R8G8B8,w,h,1)<0)return 0;
    sceGxmTextureSetUAddrMode(&item->tex.gxm_tex,SCE_GXM_TEXTURE_ADDR_CLAMP);
    sceGxmTextureSetVAddrMode(&item->tex.gxm_tex,SCE_GXM_TEXTURE_ADDR_CLAMP);
    /* The composite movie / reader surface is stretched from 640x480
       (or 384x288). Never filter the native 724x543 EXTRA root here. */
    int reader64=item==cache+1024 && ((w==384 && h==288) || (w==448 && h==336));
    if(!full116 && (reader64 || item==cache+NSLOTS-1 || item==cache+ROUND_SLOT77))vita2d_texture_set_filters(&item->tex,SCE_GXM_TEXTURE_FILTER_LINEAR,SCE_GXM_TEXTURE_FILTER_LINEAR);
    else vita2d_texture_set_filters(&item->tex,SCE_GXM_TEXTURE_FILTER_POINT,SCE_GXM_TEXTURE_FILTER_POINT);
    return 1;
}
static int setup_cached(Cached *item,unsigned pos,unsigned w,unsigned h){
    return setup_linear93(item,arena+pos,w,h);
}
/* Fragmentation only: move pinned entries left in increasing source order.
   All earlier submitted GPU work has been fenced in mb_gpu_prepare. */
static int pack_live(unsigned size,unsigned *where){
    unsigned live=0,n=0;
    for(unsigned j=0;j<count91;j++){
        Cached *o=cache+runs91[j];
        if(o->stamp==pass)live+=o->bytes;
        if(live>capacity-size)return 0;
    }
    /* Keep the cold direct-map invalidation of the original compactor. */
    for(unsigned k=0;k<CACHE_COUNT77;k++)if(cache[k].stamp!=pass){
        cache[k].pixels=NULL;cache[k].bytes=0;
    }
    for(unsigned j=0;j<count91;j++)
        if(cache[runs91[j]].bytes)runs91[n++]=runs91[j];
    count91=n;
    unsigned first=0,end=n;
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
    /* Menus and transitions can fragment the ring just like a battle.
       Choose the smallest movable interval in both cases. */
    gap113(n,size,&first,&end);
#endif
    unsigned pos=first?cache[runs91[first-1]].offset+cache[runs91[first-1]].bytes:0;
    for(unsigned j=first;j<end;j++){
        Cached *o=cache+runs91[j];
        if(pos!=o->offset){
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
            /* CDRAM reads can stall the display thread on a large sprite.
               The current packet pins the identical, contiguous CPU copy
               until submission. Never read a stale, filtered, rounded or
               GPU-owned source, even if the texture ID was recycled. */
            unsigned id=runs91[j];
            uintptr_t src=(uintptr_t)o->pixels,lo=(uintptr_t)arena;
            if(id<NSLOTS-2 && o->pixels && linearSource88[id] && mb_pending113()[id] &&
               o->bytes==o->width*o->height*4u &&
               (src>=lo+capacity+loan49 || (src<lo && lo-src>=o->bytes)))
                memcpy(arena+pos,o->pixels,o->bytes);
            else
#endif
                memmove(arena+pos,arena+o->offset,o->bytes);
            if(!setup_cached(o,pos,o->width,o->height)){
                cut91(j,j+1);o->pixels=NULL;o->bytes=0;return 0;
            }
            o->offset=pos;
        }
        pos+=o->bytes;
    }
    extent58=pinnedEnd58=end<n?cache[runs91[n-1]].offset+cache[runs91[n-1]].bytes:pos;
    ++packs;*where=pos;return 1;
}
static int upload_error(const char *why,unsigned i,unsigned w,unsigned h){
    static unsigned failures;
    if(direct_ready47 && (++failures47<=4 || failures47%120==0)){
        char msg[160];
        int n=snprintf(msg,sizeof msg,"[r65-upload] pass=%u reason=%s slot=%u w=%u h=%u cap=%u direct=%u\n",pass,why,i,w,h,capacity,direct_bytes47);
        if(n>0 && n<(int)sizeof msg)mb_measure40(msg,n);
    }
    if(++failures<=6 || !(failures%120)){
        unsigned live=0;
        for(unsigned k=0;k<CACHE_COUNT77;k++)if(cache[k].stamp==pass)live+=cache[k].bytes;
        fprintf(stderr,"[r65-upload] reason=%s slot=%u size=%ux%u pinned=%u cursor=%u capacity=%u\n",why,i,w,h,live,used,capacity);
    }
    return 0;
}
/* Give indexed VS frames their own cache identity. Conversion runs only
   after the display fence and allocation/compaction. The decoder does
   not keep a pointer into the movable upload arena. */
#ifdef MB_GXM
static const unsigned char movieTag58;
static int movieKey58=-1;
#endif
int mb_gpu_upload(unsigned i,const unsigned char *p,unsigned w,unsigned h,unsigned pitch){
#ifdef __vita__
    /* A direct story/credits upload reclaims the common slot from the
       prompt texture, including a cache hit after returning from a menu. */
    if(i==NSLOTS-1)prompt_bound49=0;
#endif
    if(i>=CACHE_COUNT77 || !p || !w || !h || w>4096 || h>4096 || pitch<w*4)return upload_error("format",i,w,h);
#if defined(__vita__) && defined(__arm__)
    extern int mb_take_root60(const unsigned char *);
    extern void mb_draw_root60(unsigned char *,unsigned);
    int nativeRoot60=i==NSLOTS-2 && w==640 && h==480 && mb_take_root60(p);
    extern int mb_reader117(const unsigned char *);
    extern void mb_paint_reader117(unsigned char *,unsigned);
    int rich117=full116 && !wideRadio53 && i==NSLOTS-2 && w==640 && h==480 &&
                !nativeRoot60 && mb_reader117(p);
    if(nativeRoot60){w=full116?960:724;h=full116?544:543;}
    else if(rich117)w=848;
#endif
    Cached *item=cache+i;
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
    /* The selector's two-sided source set alone exceeds 8 MiB.
       Other scenes keep their existing upload and scaling policy. */
    unsigned grow82=0,original82=0,extra91=0;
    int text91=i==NSLOTS-1 && !fight72 && pitch==w*4 &&
       ((w==576 && h==96) || (w==672 && h==120)) && p!=(const unsigned char*)cells82;
    /* ED markers exist only during a validated script submission. Keep ample
       room for transitions with two simultaneous background textures. */
    unsigned ed103=i<NSLOTS-2?mb_detail64[i]:0;
    int plate103=(ed103==5 || ed103==6) && !fight72 && !mb_pickerBase93 && !loan49 &&
        ((ed103==5 && w==640 && h==480) || (ed103==6 && (w==256 || w==512) && h==256));
    int vs106=ed103==7 && !fight72 && !mb_pickerBase93 &&
              (w==256 || w==512) && h==512 && pitch==4*w;
    if((text91 || (i<NSLOTS-2 && (vs106 || plate103 || mb_detail64[i]==2 || mb_detail64[i]==3 ||
       (mb_detail64[i]==1 && w<=512 && h<=512)) && !(skinMode73 && skinSlot73[i]))) &&
       w<=1024 && h<=1024 && !(w&7) && !(pitch&3) && !((uintptr_t)p&3)){
        original82=w*h*4;
        unsigned reserve=vs106 ? 6u<<20 : plate103 ? (ed103==5 ? 16u<<20 : 12u<<20) : 8u<<20;
        if(mb_pickerBase93){
            /* Keep headroom for both seats on either side of color confirm.
               Use the same scale for both, even if their draw order flips.
               Two 512-square faces at 2x require 6 MiB extra in total. */
            reserve=mb_pickerBase93>(16u<<20)?mb_pickerBase93:16u<<20;
            if(capacity<reserve+(6u<<20))reserve=capacity;
            else if(i<NSLOTS-2 && mb_detail64[i]==1){
                /* Never let an early font page take the second seat's share. */
                reserve+=6u<<20;
            }else if(i>=NSLOTS-2 || mb_detail64[i]!=2 || w!=512 || h!=512)
                reserve=capacity;
        }
        unsigned room=capacity>reserve?capacity-reserve:0;
        int pinned=item->stamp==pass && item->bytes;
        /* 3x only on static UI sheets. Never borrow from fighter storage
           or scale up a battle upload to fit a changing free budget. */
        int large=!mb_pickerBase93 && !text91 && !fight72 && !loan49 && mb_detail64[i]!=3 && !plate103 && !vs106 &&
                  w<=512 && h<=512 && capacity>=(24u<<20);
        if(pinned ? item->width==3*w && item->height==3*h :
           (large && 8*original82+extraBytes82<=room)){
            grow82=3;extra91=8*original82;
        }else if(pinned ? item->width==2*w && item->height==2*h :
           (3*original82+extraBytes82<=room && original82<=2u*1024*1024)){
            grow82=2;extra91=3*original82;
        }
        if(grow82){w*=grow82;h*=grow82;}
    }
#endif
    const unsigned stride=((w+7)&~7u)*4;
    unsigned size=(h*stride+255u)&~255u;
    if(pitch!=stride)linearSource88[i]=0;
    if(item->pixels==p && item->width==w && item->height==h && (item->bytes || from_bg47[i])){
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
        if(grow82 && item->stamp!=pass)extraBytes82+=extra91;
#endif
        if(from_bg47[i] && item->stamp!=pass)direct_bytes47+=size;
        if(item->bytes && pinnedEnd58<item->offset+item->bytes)pinnedEnd58=item->offset+item->bytes;
        item->stamp=pass;++hits;return 1;
    }
    if((item->bytes || from_bg47[i]) && item->stamp==pass)return upload_error("modified",i,w,h);
    ++spriteEpoch80[i];linearSource88[i]=0;
    from_bg47[i]=0;
    /* A complete linear background allocated in mapped CDRAM can be
       sampled directly. Its lifetime and GPU fence belong to cg_stream.
       Keep it out of both allocation and compaction in the upload arena. */
    if(direct_ready47 && i<NSLOTS && pitch==stride && mb_bg_direct47(i,p)){
        untrack91(item);
        if(sceGxmTextureInitLinear(&item->tex.gxm_tex,p,SCE_GXM_TEXTURE_FORMAT_A8R8G8B8,w,h,1)>=0){
            sceGxmTextureSetUAddrMode(&item->tex.gxm_tex,SCE_GXM_TEXTURE_ADDR_CLAMP);
            sceGxmTextureSetVAddrMode(&item->tex.gxm_tex,SCE_GXM_TEXTURE_ADDR_CLAMP);
            vita2d_texture_set_filters(&item->tex,SCE_GXM_TEXTURE_FILTER_POINT,SCE_GXM_TEXTURE_FILTER_POINT);
            item->stamp=pass;item->pixels=p;item->width=w;item->height=h;
            item->bytes=0;item->offset=0;from_bg47[i]=1;direct_bytes47+=size;
            return 1;
        }
        item->bytes=0;item->pixels=NULL;
    }
#if (defined(__vita__) && defined(__arm__)) || defined(MB_CG51_TEST)
    if(size>capacity)grow51(size);
#endif
    if(size>capacity)restore_tail49();
    if(size>capacity)return upload_error("oversize",i,w,h);
    unsigned pos=item->offset;
    if(item->bytes<size){
        if(!room_from(used,size,&pos)){
            ++wraps;
            if(!room_from(0,size,&pos) && !pack_live(size,&pos)){
                int room=0;
#if (defined(__vita__) && defined(__arm__)) || defined(MB_CG51_TEST)
                if(loan49){
                    unsigned need=size;
                    for(unsigned k=0;k<CACHE_COUNT77;k++)if(cache[k].stamp==pass)need+=cache[k].bytes;
                    if(grow51(need))room=room_from(0,size,&pos) || pack_live(size,&pos);
                }
#endif
                if(!room && (!restore_tail49() || (!room_from(0,size,&pos) && !pack_live(size,&pos)))){
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
                    if(mb_pickerBase93>capacity && i<NSLOTS-2 && !grow82 && pitch==stride){
                        void *block=pickerBlock93(i,size);
                        if(block && setup_linear93(item,block,w,h)){
                            memcpy(block,p,pitch*h);
                            untrack91(item);
                            item->bytes=item->offset=0;
                            item->pixels=p;item->width=w;item->height=h;item->stamp=pass;
                            from_bg47[i]=2;linearSource88[i]=1;
                            direct_bytes47+=size;uploaded+=size;
                            return 1;
                        }
                    }
#endif
                    return upload_error("full",i,w,h);
                }
            }
        }
        if(pos<extent58){
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
            if(fight72)pos=avoid113(pos,size);
#endif
            invalidate91(pos,pos+size);
        }
        used=pos+size;
    }
    /* Reuse only a still allocated, fenced, identically laid out texture.
       A dirty video frame always refreshes pixels, even at the same address. */
    int same=item->bytes==size && item->offset==pos && item->width==w && item->height==h;
    untrack91(item);
    item->pixels=NULL;item->bytes=0;
    if(!same && !setup_cached(item,pos,w,h))return upload_error("gxm",i,w,h);
    unsigned char *out=arena+pos;
#if defined(__vita__) && defined(__arm__)
#ifdef MB_GXM
    if(p==(const unsigned char*)cells82){
        faces_fill82(out,stride);
    }else if(grow82){
        if(text91)ink91(out,stride,p,pitch,w/2,h/2);
        else if(grow82==3)resample91(out,stride,p,pitch,w/3,h/3,i<NSLOTS-2 && mb_detail64[i]==2);
        else if(plate103 && ed103==5)edScale103(out,stride,p,pitch,w/2,h/2);
        else if(vs106)vsScale106(out,stride,p,pitch,w/2,h/2);
        else if(plate103 && ed103==6)portrait90(out,stride,p,pitch,w/2,h/2);
        else if(mb_detail64[i]==3)winner88(out,stride,p,pitch,w/2,h/2);
        else if(mb_detail64[i]==2 && w>=256 && h>=256)portrait90(out,stride,p,pitch,w/2,h/2);
        else enlarge82(out,stride,p,pitch,w/2,h/2);
        extraBytes82+=extra91;
    }else
#endif
    if(p==announceTag74 || p==announceTag74+1){
        if(i!=ROUND_SLOT77 || !decode_round74(out,size))return 0;
    }else if(p==&pageTag74){
        if(size!=640u*1536*4 || !read_vs74(out)){item->pixels=NULL;return 0;}
    }else if(nativeRoot60)mb_draw_root60(out,stride);
    else if(rich117)mb_paint_reader117(out,stride);
    else if(skinMode73 && legacy_texture73(i,p==&movieTag58,out,h*stride)){}

    else
#endif
#ifdef MB_GXM
    if(p==&movieTag58){
        extern int mb_title_bgra(int,unsigned char *,int);
        if(!mb_title_bgra(1000000+movieKey58,out,stride))return 0;
    }else
#endif
    /* The story page contains straight-alpha white ink. A black RGB
       value underneath transparent pixels gives bilinear text a dark
       fringe. Rebuild coverage on upload, leaving the PC mask intact. */
    if(i==NSLOTS-1 && ((w==576 && h==96) || (w==672 && h==120)) && pitch==stride){
        story_ink72(out,p,w*h);
    }else if(stride==pitch){
        memcpy(out,p,pitch*h);
        linearSource88[i]=(i<NSLOTS-2 && !(w&7));
    }
    else for(unsigned j=0;j<h;++j)memcpy(out+stride*j,p+pitch*j,w*4);
    item->offset=pos;item->bytes=size;item->stamp=pass;
    track91(i);
    item->pixels=p;item->width=w;item->height=h;
    if(pinnedEnd58<pos+size)pinnedEnd58=pos+size;
    if(extent58<pos+size)extent58=pos+size;
    uploaded+=stride*h;return 1;
}

#ifdef MB_GXM
#if defined(__vita__) && defined(__arm__)
int mb_gpu_scene74(unsigned v,unsigned a,unsigned b){
    if(!v || v>2 || submitted || a>=52 || b>=52 ||
       !pair74[52*(v-1)+a][0] || !pair74[52*(v-1)+b][0])return 0;
    if(activeTheme74!=v || a!=activePair74[0] || b!=activePair74[1]){
        mb_gpu_dirty(NSLOTS-2);
        activeTheme74=v;activePair74[0]=a;activePair74[1]=b;
    }
    return mb_gpu_upload(NSLOTS-2,&pageTag74,640,1536,2560);
}
#endif
int mb_gpu_vs58(int key){
    if(key<0 || submitted)return 0;
#if defined(__vita__) && defined(__arm__)
    if(skinMode73)key=0; /* Pan with UVs; reuse a single transfer. */
#endif
    if(key!=movieKey58){
        mb_gpu_dirty(NSLOTS-2);
        movieKey58=key;
    }
    return mb_gpu_upload(NSLOTS-2,&movieTag58,640,480,2560);
}
#endif

typedef struct { float x,y,z,rhw;uint32_t c,s;float u,v; } D9Vertex;
static unsigned abgr(uint32_t a){
    return (a&0xff00ff00u)|((a&255u)<<16)|((a>>16)&255u);
}
/* The PC builds the Round/Finish artwork in independent textures and reads
 * them back as sprites. Keep those surfaces separate from the 4:3 viewport. */
#define MB_NTARGETS 4
typedef struct { vita2d_texture *tex; unsigned w,h; } RoundSurface;
static RoundSurface surfaces[MB_NTARGETS];
static int current_surface=-1;
static unsigned portraitTargets90;
/* 0040DC50 produces a transition surface only once. Keep its original
 * GXM texture (no framebuffer readback) outside the transient RT pool.
 * Its draw id is distinct from both the round atlas and the HEAT slots. */
enum { ROUND_DRAW77=NSLOTS+MB_NTARGETS, RESULT_DRAW95=ROUND_DRAW77+1 };
static RoundSurface resultSurface95;
int mb_keep_result95(unsigned k){
    if(k>=MB_NTARGETS || current_surface!=-1 || !surfaces[k].tex)return 0;
    RoundSurface old=resultSurface95;
    resultSurface95=surfaces[k];
    heldWide117=full116 && freezeDest117==(int)k;
    surfaces[k]=old;
    portraitTargets90&=~(1u<<k);
    return RESULT_DRAW95;
}
static void releaseResult95(void){
    if(!resultSurface95.tex)return;
    mb_gpu_sync();
    vita2d_free_texture(resultSurface95.tex);
    resultSurface95=(RoundSurface){0};heldWide117=0;
}
int mb_surface_get(unsigned k,unsigned w,unsigned h){
    if(k>=MB_NTARGETS || !w || !h || w>2048 || h>1024 || (w&7))return 0;
    RoundSurface *s=surfaces+k;
    if(s->tex && s->w==w && s->h==h)return 1;
    if(s->tex){vita2d_free_texture(s->tex);s->tex=NULL;}
    portraitTargets90&=~(1u<<k);
    s->tex=vita2d_create_empty_texture_rendertarget(w,h,SCE_GXM_TEXTURE_FORMAT_A8B8G8R8);
    if(!s->tex)return 0;
    s->w=w;s->h=h;
    vita2d_texture_set_filters(s->tex,SCE_GXM_TEXTURE_FILTER_POINT,SCE_GXM_TEXTURE_FILTER_POINT);
    return 1;
}
void mb_surface_release(void){
    if(current_surface!=-1)return;
    releaseResult95();
    for(unsigned k=0;k<MB_NTARGETS;k++){
        if(!surfaces[k].tex)continue;
        mb_gpu_sync();
        vita2d_free_texture(surfaces[k].tex);surfaces[k].tex=NULL;
    }
}
/* A frame's resources are uploaded before any render target is opened.
 * The linked vita2d_start_drawing resets the vertex pool unconditionally,
 * whereas start_drawing_advanced(NULL, flags) begins the same display scene
 * without recycling vertices. Keep one pool epoch for the whole battle
 * submission. At most 4096 source quads * 6 * 20 = 480 KiB, no gradient
 * expansion in battle. Reserve another 512 KiB for rails/HUD/final copy.
 * Each producer explicitly orders its fragment writes before the next
 * scene's vertex fetch. mb_gpu_prepare still waits for the previous frame
 * before cache invalidation, resizing RTs, or resetting this pool. */
static int group72;
static unsigned chain116;
/* The queue has been validated and all uploads are complete. The caller
   checks space for all draws, including expanded gradients. A new scene
   always starts with the conservative fence policy. */
void mb_surface_chain116(void){chain116=1;}
void mb_surface_begin(unsigned k,unsigned color,int clear){
    ++poolEpoch80;
    current_surface=(int)k;
    if(clear)portraitTargets90&=~(1u<<k);
    unsigned flags=0;
    if(fight72 || chain116){
        if(group72)flags=SCE_GXM_SCENE_VERTEX_WAIT_FOR_DEPENDENCY;
        else{
            vita2d_pool_reset();
            group72=vita2d_pool_free_space()>=1024u*1024u;
        }
        if(group72)flags|=SCE_GXM_SCENE_FRAGMENT_SET_DEPENDENCY;
    }
    vita2d_start_drawing_advanced(surfaces[k].tex,flags);
    if(clear){vita2d_set_clear_color(abgr(color));vita2d_clear_screen();}
}
void mb_surface_end(void){
    vita2d_end_drawing();
    if(!group72)wait88();
    current_surface=-1;
}


void mb_gpu_begin(unsigned color){
    ++poolEpoch80;
    chain116=0;
    if(group72){
        vita2d_start_drawing_advanced(NULL,SCE_GXM_SCENE_VERTEX_WAIT_FOR_DEPENDENCY);
        group72=0;
    }else vita2d_start_drawing();
    vita2d_set_clear_color(abgr(color)|0xff000000u);
    vita2d_clear_screen();
}
/* vita2d's textured API uses a single tint. Interpolate nonuniform
   alpha across axis-aligned fades by strips, retaining the UV endpoints.
   Match and VS overlays use this on otherwise opaque render targets. */
static unsigned fade36;
#include "layout117.h"
#include "fit117.inc"
#include "anchor117.inc"
int mb_map_wide120(void){
    return full116 && scene117==10 && !wideRadio53 && !heatCapture82 &&
           (current_surface<0 || final117());
}
/* The scene flag changes before the last battle queue is presented.
   Reuse the combat layout for that single populated source, not on
   the next frame which really does contain WinnerDemo. */
void mb_finish_fight117(int src,int dst){
    mb_terminal117(src);
    if(terminal117<0)return;
    freezeDest117=dst;
    scene117=1;fight72=1;fade36=0;
}
void mb_layer36(unsigned scene){
    if(scene!=5 && resultSurface95.tex)releaseResult95();
    chain116=0;
    scene117=scene;
    fight72=scene==1;
    fade36=scene==11 || scene==12 || scene==5 || scene==8 || scene==20 || scene==25 || scene==26 || scene==100 || scene==2;
    /* Retain GPU completion fences. Avoid waiting for another vblank
       on a frame which already has a software deadline. */
    static int wait37=1;
    int wait=0;
    if(wait37!=wait){vita2d_set_vblank_wait(wait);wait37=wait;}
}
/* Draw IDs immediately following NSLOTS belong to the four render
 * targets. Map the private atlas after them, for both draw paths. */

static inline vita2d_texture *gpu_source77(int id){
    if(id==NSLOTS-1 && prompt_bound49)return prompt49;
    if(id<NSLOTS)return &cache[id].tex;
    if(id==ROUND_DRAW77)return &cache[ROUND_SLOT77].tex;
    if(id==RESULT_DRAW95)return resultSurface95.tex;
    return surfaces[id-NSLOTS].tex;
}

#if defined(__vita__) && defined(MB_GXM)
#if defined(__ARM_NEON)
#include <arm_neon.h>
#endif
/* A tint uniform is constant over a whole GXM draw. For the moving
   SEL aperture, modulate the original matte at each source row before
   filtering instead. One 128 x <=48 scratch tile per feather, maximum
   4 per frame. Neither the atlas nor queued vertices are rewritten. */
static int aperture90(const D9Vertex *v,float sx,float sy,float ox){
    const Cached *page=&cache[NSLOTS-2];
    if(activeTheme74!=2 || page->pixels!=&pageTag74 ||
       page->bytes!=640*1536*4 || v[1].x-v[0].x!=124.f ||
       (v[0].c&v[3].c&0xffffffu)!=0xffffffu)return 0;
    int n=(int)(v[2].y-v[0].y);
    int u0=(int)(v[0].u*640+.5f),u1=(int)(v[1].u*640+.5f);
    int x=(u0<u1?u0:u1)-1,y=(int)(v[0].v*1536+.5f);
    if(n<=0 || n>48 || (x!=384 && x!=512) ||
       (u0>u1?u0-u1:u1-u0)!=124 || y<752 || y+n>1536 ||
       (int)(v[2].v*1536+.5f)!=y+n)return 0;
    unsigned char *tile=vita2d_pool_memalign(n*512+6*sizeof(vita2d_texture_vertex),64);
    if(!tile)return 0;
    vita2d_texture tex={0};
    if(sceGxmTextureInitLinear(&tex.gxm_tex,tile,SCE_GXM_TEXTURE_FORMAT_A8R8G8B8,128,n,1)<0)return 0;
    sceGxmTextureSetUAddrMode(&tex.gxm_tex,SCE_GXM_TEXTURE_ADDR_CLAMP);
    sceGxmTextureSetVAddrMode(&tex.gxm_tex,SCE_GXM_TEXTURE_ADDR_CLAMP);
    if(full116)vita2d_texture_set_filters(&tex,SCE_GXM_TEXTURE_FILTER_POINT,SCE_GXM_TEXTURE_FILTER_POINT);
    else vita2d_texture_set_filters(&tex,SCE_GXM_TEXTURE_FILTER_LINEAR,SCE_GXM_TEXTURE_FILTER_LINEAR);
    unsigned a=v[0].c>>24,b=v[3].c>>24;
    const unsigned char *src=arena+page->offset+(640*y+x)*4;
    for(int i=0;i<n;i++,src+=640*4){
        unsigned k=(a*(2*n-2*i-1)+b*(2*i+1)+n)/(2*n);
        unsigned char *dst=tile+512*i;
#if defined(__ARM_NEON)
        uint8x8_t gain=vdup_n_u8(k);
        for(unsigned j=0;j<512;j+=32){
            uint8x8x4_t rgba=vld4_u8(src+j);
            uint16x8_t t=vmull_u8(rgba.val[3],gain);
            rgba.val[3]=vraddhn_u16(t,vrshrq_n_u16(t,8));
            vst4_u8(dst+j,rgba);
        }
#else
        for(unsigned j=0;j<512;j+=4){
            memcpy(dst+j,src+j,3);
            dst[j+3]=(src[j+3]*k+127)/255;
        }
#endif
    }
    static const unsigned char order[]={0,1,2,2,1,3};
    vita2d_texture_vertex *p=(vita2d_texture_vertex *)(tile+n*512);
    for(unsigned i=0;i<6;i++){
        unsigned index=order[i];
        float u=((index&1?u1:u0)-x)*(1.f/128);
        p[i]=(vita2d_texture_vertex){ox+v[index].x*sx,v[index].y*sy,.5f,u,index>>1};
    }
    vita2d_draw_array_textured(&tex,SCE_GXM_PRIMITIVE_TRIANGLES,p,6,0xffffffffu);
    return 1;
}
#endif
static int mb_gradient36(int id,const D9Vertex *v,float sx,float sy,float ox,float oy){
    if(v[0].x!=v[2].x || v[1].x!=v[3].x || v[0].y!=v[1].y || v[2].y!=v[3].y)return 0;
    int axis=v[0].c==v[2].c && v[1].c==v[3].c?1:
             v[0].c==v[1].c && v[2].c==v[3].c?2:0;
    if(!axis || v[0].c==v[3].c)return 0;
    float size=axis==1?v[1].x-v[0].x:v[2].y-v[0].y;
    if(size<1 && size> -1)return 0;
#if defined(__vita__) && defined(MB_GXM)
    if(id==NSLOTS-2 && axis==2 && aperture90(v,sx,sy,ox))return 1;
#endif
    unsigned a=v[0].c>>24,b=v[3].c>>24;
    static const unsigned char q[]={0,1,2,2,1,3};
    vita2d_texture_vertex *strip=vita2d_pool_memalign(16*6*sizeof(*strip),8);
    if(!strip)return 0;
    for(int j=0;j<16;j++){
        unsigned alpha=(a*(31-2*j)+b*(2*j+1)+16)/32;
        if(!alpha)continue;
        vita2d_texture_vertex *p=strip+6*j;
        for(int i=0;i<6;i++){
            const D9Vertex *l=&v[q[i]&~axis],*r=l+axis;
            float t=(j+!!(q[i]&axis))*(1.f/16);
            p[i]=(vita2d_texture_vertex){ox+(l->x+(r->x-l->x)*t)*sx,oy+(l->y+(r->y-l->y)*t)*sy,.5f,
                l->u+(r->u-l->u)*t,l->v+(r->v-l->v)*t};
        }
        unsigned tint=alpha<<24;
        for(int k=0;k<24;k+=8){
            unsigned l=(v[0].c>>k)&255,r=(v[3].c>>k)&255;
            tint|=((l*(31-2*j)+r*(2*j+1)+16)>>5)<<k;
        }
        vita2d_draw_array_textured(gpu_source77(id),
            SCE_GXM_PRIMITIVE_TRIANGLES,p,6,abgr(tint));
    }
    return 1;
}
/* Only the two radio episodes set this during a synchronous frame upload.
 * The reader's decoded 16:9 image occupies rows 60..419 of the 4:3 canvas. */

void mb_radio_wide53(int on){wideRadio53=on;}
#include "mask80.inc"  /* R112 attack flash paths */
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
/* Alternating battle FX textures often prevent strip batching.
 * A single solid tint has no gradient, specular mask or filter change.
 * Keep texture aliasing, transparent pixels and all four UVs unchanged. */
static __attribute__((noinline)) void layers97(int,const D9Vertex *,unsigned);
/* Only GAUGE00 combines a portrait socket, a plain rail, GUARD and a
   timer socket in the same quad. Split within the constant-colour rail.
   Retain the original UV endpoints, winding, colour and blend mode. */
static __attribute__((noinline)) void frameRails117(int id,const D9Vertex *v,unsigned count){
    unsigned first=0;
    for(unsigned i=0;i<count;i++){
        const D9Vertex *q=v+i*4;
        if(q[0].y!=18.f || q[3].y!=114.f || q[3].x-q[0].x!=320.f ||
           q[1].x!=q[3].x || q[2].x!=q[0].x)continue;
        if(first<i)layers97(id,v+4*first,i-first);
        int right=q[0].x>=320.f;
        float delta=q[0].x-(right?320.f:0.f);
        hpDrift117[right]=delta;
        float inner=delta*(1760.f/(17.f*320.f)),outer=right?1760.f/17.f:-1760.f/17.f;
        float cut[4]={0.f,right?168.f:146.f,right?174.f:152.f,320.f};
        D9Vertex strip[12];
        for(unsigned j=0;j<3;j++)for(unsigned k=0;k<4;k++){
            int a=j+(k&1),row=k&2;
            D9Vertex *d=strip+4*j+k;*d=q[k];
            d->x=q[0].x+cut[a]+((a<2)!=right?outer:inner);
            d->u=q[row].u+(q[row+1].u-q[row].u)*(cut[a]*(1.f/320.f));
        }
        layers97(id,strip,3);
        first=i+1;
    }
    if(first<count)layers97(id,v+4*first,count-first);
}
#if defined(__ARM_NEON)
/* xy and uv are adjacent pairs in both vertex formats. Keep the original
   triangle order, including mirrored strips and per-quad HUD origins.
   Use the same two rounded operations as the Cortex-A9 scalar path. */
static inline __attribute__((always_inline)) void quad119(vita2d_texture_vertex *d,
        const D9Vertex *s,float sx,float sy,float ox,float oy,int strip){
    _Static_assert(sizeof(*d)==20 && sizeof(*s)==32,"vertex layout");
    float32x2_t scale={sx,sy},origin={ox,oy};
    float32x2_t a=vmla_f32(origin,vld1_f32(&s[0].x),scale);
    float32x2_t b=vmla_f32(origin,vld1_f32(&s[1].x),scale);
    float32x2_t c=vmla_f32(origin,vld1_f32(&s[2].x),scale);
    float32x2_t e=vmla_f32(origin,vld1_f32(&s[3].x),scale);
    /* A triangle list shares two vertices. Keep their UVs in
       registers across the two stores, as for their transformed xy. */
    float32x2_t uv0=vld1_f32(&s[0].u),uv1=vld1_f32(&s[1].u);
    float32x2_t uv2=vld1_f32(&s[2].u),uv3=vld1_f32(&s[3].u);
    #define VERT119(i,j,xy) do { \
        vst1_f32(&d[i].x,xy);d[i].z=.5f; \
        vst1_f32(&d[i].u,uv##j); \
    } while(0)
    VERT119(0,0,a);VERT119(1,1,b);VERT119(2,2,c);
    if(strip){VERT119(3,3,e);}
    else {VERT119(3,2,c);VERT119(4,1,b);VERT119(5,3,e);}
    #undef VERT119
}
#endif
void mb_gpu_draw(int id,const D9Vertex *v,unsigned count){
    extern unsigned char mb_detail64[NSLOTS-2];
    if(full116 && fight72 && (unsigned)id<NSLOTS-2 && mb_role117[id]==GAUGE117 &&
       place117(id) && (count>1 || (count && v[0].y==18.f))){
        frameRails117(id,v,count);return;
    }
    if(count!=1 || !fight72 || (unsigned)id>=NSLOTS-2 || alpha_mode34>1 ||
       wideRadio53 || mb_detail64[id] || v->s ||
       v[0].c!=v[1].c || v[0].c!=v[2].c || v[0].c!=v[3].c){
        if(count>1 && full116 && dialogPlate120(id)){
            /* Keep adjacent like quads batched. Only a change between
               full plate and inset in the same texture needs a split. */
            int plate=fullQuad117(v);
            unsigned first=0;
            for(unsigned j=1;j<count;j++){
                int next=fullQuad117(v+4*j);
                if(next==plate)continue;
                layers97(id,v+4*first,j-first);
                first=j;plate=next;
            }
            v+=4*first;count-=first;
        }
        layers97(id,v,count);
        return;
    }
    unsigned c=v[0].c;
    if(!(c>>24))return;
    vita2d_texture_vertex *p=vita2d_pool_memalign(4*sizeof(*p),8);
    if(!p)return;
    const int off=current_surface>=0 && !heatCapture82;
    const View116 *port=&views116[current_surface<0?full116:0];
    float sx=off?960.f/surfaces[current_surface].w:port->sx;
    float sy=off?544.f/surfaces[current_surface].h:port->sy;
    float ox=off?0.f:port->x,oy=0;
    if(full116){fit117(id,v,count,&sx,&sy,&ox,&oy);
        if(place117(id))anchor117(id,v,&sx,&ox);}
#if defined(__ARM_NEON)
    quad119(p,v,sx,sy,ox,oy,1);
#else
    #pragma GCC unroll 4
    for(unsigned k=0;k<4;k++)
        p[k]=(vita2d_texture_vertex){ox+v[k].x*sx,oy+v[k].y*sy,.5f,v[k].u,v[k].v};
#endif
    unsigned add=alpha_mode34==1 && add_ready38==3;
    SceGxmFragmentProgram *old[3];
    if(add){
        old[0]=_vita2d_colorFragmentProgram;old[1]=_vita2d_textureFragmentProgram;old[2]=_vita2d_textureTintFragmentProgram;
        _vita2d_colorFragmentProgram=add38[0];_vita2d_textureFragmentProgram=add38[1];_vita2d_textureTintFragmentProgram=add38[2];
    }
    vita2d_draw_array_textured(gpu_source77(id),SCE_GXM_PRIMITIVE_TRIANGLE_STRIP,p,4,abgr(c));
    if(add){
        _vita2d_colorFragmentProgram=old[0];_vita2d_textureFragmentProgram=old[1];_vita2d_textureTintFragmentProgram=old[2];
    }
}
static void layers97(int id,const D9Vertex *v,unsigned count){
#else
void mb_gpu_draw(int id,const D9Vertex *v,unsigned count){
#endif
    /* Combine consecutive strips with matching texture and modulation
       into a single triangle list. Keep the original order and UV axes. */
    const int off=current_surface>=0 && !heatCapture82;
    SceGxmFragmentProgram *old[3];
    unsigned special=off && alpha_ready34==4 && (alpha_mode34==2 || alpha_mode34==3);
    /* A texture erase belongs only on the off-screen portrait. Never
       let a missing target or shader turn it into an opaque black draw. */
    unsigned erase=alpha_mode34==4;
    if(erase && (!off || id<0 || erased42!=2))return;
    special|=erase;
    unsigned additive=alpha_mode34==1 && add_ready38==3;
    unsigned group=alpha_mode34-5u;
    unsigned extra=group<4 && (active46&(1u<<group));
    if(special || additive || extra){
        old[0]=_vita2d_colorFragmentProgram;old[1]=_vita2d_textureFragmentProgram;old[2]=_vita2d_textureTintFragmentProgram;
        _vita2d_colorFragmentProgram=additive?add38[0]:alpha34[alpha_mode34==2?3:0];
        _vita2d_textureFragmentProgram=erase?erase42[0]:additive?add38[1]:alpha34[1];
        _vita2d_textureTintFragmentProgram=erase?erase42[1]:additive?add38[2]:alpha34[2];
        if(extra){
            _vita2d_colorFragmentProgram=extra46[group][0];
            _vita2d_textureFragmentProgram=extra46[group][1];
            _vita2d_textureTintFragmentProgram=extra46[group][2];
        }
    }
    D9Vertex finalQuad117[4];
    int held117=full116 && count==1 && heldWide117 && id==RESULT_DRAW95 &&
        scene117==5 && resultSurface95.w==1024 && fullQuad117(v);
    if(full116 && count==1 && (held117 || (!off && terminal117>=0 && id==NSLOTS+terminal117) ||
          (freezeDest117>=0 && fullQuad117(v) && ((current_surface==freezeDest117 &&
            id==NSLOTS+terminal117) || (!off && id==NSLOTS+freezeDest117))) ||
          ((introSurface117(id-NSLOTS) || victory117(id-NSLOTS)) && v[0].x==0.f && v[3].x==640.f &&
           v[0].u<.002f && v[3].u>.624f && v[3].u<.626f))){
        /* Read only the extended area of this frame's terminal pass.
           Do not mutate the queued guest mesh or reusable RT metadata. */
        for(unsigned k=0;k<4;k++){
            finalQuad117[k]=v[k];
            finalQuad117[k].u=v[k].x>320.f?(14400.f/17.f)/(held117?resultSurface95.w:surfaces[id-NSLOTS].w):0.f;
        }
        v=finalQuad117;
    }
    const int radio=wideRadio53 && !off;
    /* The radio picture occupies 960x540 at 1.5x. Smooth only this
       presentation. The same slot immediately returns to point-sampled
       text and sprite sheets, even after a failed vertex allocation. */
    int radioFilter60=radio && id==NSLOTS-2,vsAtlas90=0;
#if defined(__vita__) && defined(MB_GXM)
    /* Smooth registered portraits at fractional scales only. Point
       filtering remains the default on battle tiles, FX and sprites. */
    extern unsigned char mb_detail64[NSLOTS-2];
    vsAtlas90=id==NSLOTS-2 && cache[id].width==640 && cache[id].height==1536;
    if(vsAtlas90 || (id==NSLOTS-2 && cache[id].width==640 && cache[id].height==480))radioFilter60=1;
    unsigned detail64=(unsigned)id<NSLOTS-2?mb_detail64[id]:0;
    if(detail64 && !erase && !extra && !additive)radioFilter60=1;
    /* The last 640x480 -> 724x543 pass can reintroduce repeated scan
       lines even when the original texture was sampled linearly. */
    if(!fight72 && !erase && count){
        int target=id>=NSLOTS && id<NSLOTS+MB_NTARGETS &&
                   (portraitTargets90 & (1u<<(id-NSLOTS)));
        if(off && (detail64 || id==NSLOTS-1 || vsAtlas90 || target))
            portraitTargets90|=1u<<current_surface;
        if(target && !off && !extra && !additive)radioFilter60=1;
    }
#endif
    /* Fullscreen uses the already upscaled atlas or exact native page.
       Avoid a second blur on high contrast text and pixel-art edges. */
    if(full116){
        /* Sample a reduced portrait or animated original VS bank once.
           Never smooth the composite screen or the native type layer. */
        radioFilter60=vsAtlas90 || (scene117==8 && id==NSLOTS-2 &&
                    cache[id].width==592 && cache[id].height==336);
#if defined(__vita__) && defined(MB_GXM)
        if(detail64>=2 && detail64<=7 && !erase && !extra && !additive &&
           (cache[id].width>512 || cache[id].height>512))radioFilter60=1;
#endif
    }
    if(radioFilter60)vita2d_texture_set_filters(gpu_source77(id),SCE_GXM_TEXTURE_FILTER_LINEAR,SCE_GXM_TEXTURE_FILTER_LINEAR);
    const View116 *port=&views116[current_surface<0?full116:0];
    float sx=off?960.f/surfaces[current_surface].w:radio?1.5f:port->sx;
    float sy=off?544.f/surfaces[current_surface].h:radio?1.5f:port->sy;
    float ox=off || radio?0.f:port->x;
    float oy=radio?-88.f:0.f;
    if(radio && full116){
        sx=sy=544.f/360.f;
        ox=(960.f-640.f*sx)*.5f;oy=-60.f*sy;
    }
    if(full116)fit117(id,v,count,&sx,&sy,&ox,&oy);
    int layout=full116 && place117(id);
    if(full116 && curtain117 && id<0 && !off){
        layout=0;sx=1.5f;ox=0;
    }
    while(count){
        unsigned n=1,c=v[0].c;
        if(id>=0){
            if(!extra && (fade36 || vsAtlas90) && v[0].c!=v[3].c){
                float gx=sx,go=ox;
                if(layout)anchor117(id,v,&gx,&go);
                if(mb_gradient36(id,v,gx,sy,go,oy)){v+=4;--count;continue;}
            }
            /* Keep the first vertex on alpha ties. Fully opaque sprites
               cannot be beaten. Partial, flat tints dominate effect trails. */
            if(c<0xff000000u){
                unsigned c1=v[1].c,c2=v[2].c,c3=v[3].c;
                if((c1>>24)>(c>>24))c=c1;
                if((c2>>24)>(c>>24))c=c2;
                if((c3>>24)>(c>>24))c=c3;
            }
#if defined(__vita__) && defined(__arm__)
            int fx87=fight72 && id<NSLOTS-2 && !radioFilter60;
            unsigned spec=fx87?v[0].s:0;
            if(spec && (v[0].s!=v[1].s || v[0].s!=v[2].s || v[0].s!=v[3].s ||
               v[0].c!=v[1].c || v[0].c!=v[2].c || v[0].c!=v[3].c))spec=0;
            while(n<count && n<128 && v[4*n].c==c && v[4*n+1].c==c &&
                  v[4*n+2].c==c && v[4*n+3].c==c && (!fx87 ||
                  (v[4*n].s==spec && v[4*n+1].s==spec && v[4*n+2].s==spec && v[4*n+3].s==spec)))n++;
#else
            while(n<count && n<128 && v[4*n].c==c && v[4*n+1].c==c && v[4*n+2].c==c && v[4*n+3].c==c)n++;
#endif
            if((c>>24) || (extra && group>=1)){
                /* For a single fighting sprite the PC's 0,1,2,3 strip
                   gives the same 012 / 213 triangles as the list. */
                unsigned strip96=0;
#if defined(__vita__) && defined(__arm__)
                /* Same winding and interpolants for the two triangles of
                   a lone UI/portrait quad. No duplicated vertices. */
                strip96=n==1;
#endif
                unsigned vertices96=strip96?4:6*n;
                vita2d_texture_vertex *p=vita2d_pool_memalign(vertices96*sizeof(*p),8);
                if(!p)break;
                /* A strip has four unique vertices. Transform each once;
                   duplicate only the two shared outputs for the list. */
                for(unsigned j=0;j<n;j++){
                    const D9Vertex *s=v+j*4;
                    vita2d_texture_vertex *d=p+j*6;
                    float gx=sx,go=ox;
                    if(layout)anchor117(id,s,&gx,&go);
#if defined(__vita__) && defined(__arm__) && defined(__ARM_NEON)
                    quad119(d,s,gx,sy,go,oy,strip96);
#else
                    #define TX64(k) (vita2d_texture_vertex){go+s[k].x*gx,oy+s[k].y*sy,.5f,s[k].u,s[k].v}
                    d[0]=TX64(0);d[1]=TX64(1);d[2]=TX64(2);
                    if(strip96)d[3]=TX64(3);
                    else {d[3]=d[2];d[4]=d[1];d[5]=TX64(3);}
                    #undef TX64
#endif
                }
                vita2d_texture *source=gpu_source77(id);
#if defined(__vita__) && defined(__arm__)
                if(spec)source=flash87(id,spec,&c);
#endif
                vita2d_draw_array_textured(source,strip96?SCE_GXM_PRIMITIVE_TRIANGLE_STRIP:SCE_GXM_PRIMITIVE_TRIANGLES,p,vertices96,abgr(c));
            }
        }else{
            n=count>128?128:count;
            vita2d_color_vertex *p=vita2d_pool_memalign(6*n*sizeof(*p),8);
            if(!p)break;
            for(unsigned j=0;j<n;j++){
                vita2d_color_vertex *d=p+6*j;
                const D9Vertex *s=v+4*j;
                float gx=sx,go=ox;
                if(layout)anchor117(id,s,&gx,&go);
                else if(full116 && introSurface117(current_surface) && s[0].x==0.f && s[3].x==640.f){
                    go=0;gx=960.f/surfaces[current_surface].w*(45.f/34.f);
                }
                #define COLOR116(k) (vita2d_color_vertex){go+s[k].x*gx,oy+s[k].y*sy,.5f,abgr(s[k].c)}
                d[0]=COLOR116(0);d[1]=COLOR116(1);d[2]=COLOR116(2);
                d[3]=d[2];d[4]=d[1];d[5]=COLOR116(3);
                #undef COLOR116
            }
            vita2d_draw_array(SCE_GXM_PRIMITIVE_TRIANGLES,p,6*n);
        }
        count-=n;v+=n*4;
    }
    if(radioFilter60)vita2d_texture_set_filters(gpu_source77(id),SCE_GXM_TEXTURE_FILTER_POINT,SCE_GXM_TEXTURE_FILTER_POINT);
    if(special || additive || extra){
        _vita2d_colorFragmentProgram=old[0];_vita2d_textureFragmentProgram=old[1];_vita2d_textureTintFragmentProgram=old[2];
    }
}
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
#include "faces82.inc"
#endif
void mb_gpu_curtain117(const D9Vertex *v,unsigned count){
    curtain117=1;
    mb_gpu_draw(-1,v,count);
    curtain117=0;
}
void mb_gpu_round77(const D9Vertex *v,unsigned count){
    mb_gpu_draw(ROUND_DRAW77,v,count);
}
/* A compact filtered approximation of the PC TecBloom_Fill / Make
   pair. Read only the completed portrait RT, never the final screen.
   Over weights 1/(k+1) give each sample equal contribution at opacity
   1. Keep gradients, intermediate copies and all later text untouched. */
int mb_winner_blur43(int id,const D9Vertex *v,unsigned y,unsigned height,unsigned inset){
    if(id<NSLOTS || id>=NSLOTS+MB_NTARGETS || id-NSLOTS==current_surface)return 0;
    RoundSurface *s=&surfaces[id-NSLOTS];
    if(!s->tex || s->w<640 || s->h<480 || height<16 || y>480 || height>480-y)return 0;
    const D9Vertex *tl=NULL,*br=NULL;
    unsigned mask=0;
    for(int k=0;k<4;k++){
        float x=v[k].x,z=v[k].y;
        int right=x>320,bottom=z>240;
        float dx=x-640*right,dy=z-480*bottom;
        if(!(dx>=-1 && dx<=1 && dy>=-1 && dy<=1) || v[k].c!=v[0].c)return 0;
        mask|=1u<<(right+2*bottom);
        if(!right && !bottom)tl=v+k;
        if(right && bottom)br=v+k;
    }
    if(mask!=15 || !tl || !br || (v[0].c&0xffffffu)!=0xffffffu || !(v[0].c>>24))return 0;
    float du=(br->u-tl->u)/640.f,dv=(br->v-tl->v)/480.f;
    if(!(du*s->w>.98f && du*s->w<1.02f && dv*s->h>.98f && dv*s->h<1.02f))return 0;
    static const signed char offsets[9][2]={
        {0,0},{5,5},{-5,-5},{5,-5},{-5,5},
        {10,1},{-10,-1},{1,-10},{-1,10}
    };
    /* Limit the blur to inside the two original horizontal border rules.
       Clamp source UVs to texel centres rather than the 1024px padding. */
    unsigned top=y+8,bottom=y+height-8;
    /* Match the *actual* portrait copy. An expanded scene has 847
       complete texels. Ordinary guest targets still contain only 640.
       Offset the destination explicitly so partial-height taps do not
       inherit a second fullscreen transform from the copy path. */
    const int wide=full116 && victory117(id-NSLOTS) && s->w>=848 &&
                   v[0].x==0.f && v[3].x==640.f && v[0].u<.002f &&
                   v[3].u>.624f && v[3].u<.626f;
    const float width=wide?14400.f/17.f:640.f,margin=wide?1760.f/17.f:0.f;
    const float limit=wide?846.5f:639.5f;
    /* Classic plates use the rounded 104-unit side extension. Keep
       samples inside their bounds without compressing the background. */
    const float left=inset?(float)inset+(wide?margin-104.f:0.f):0.f;
    vita2d_texture_set_filters(s->tex,SCE_GXM_TEXTURE_FILTER_LINEAR,SCE_GXM_TEXTURE_FILTER_LINEAR);
    for(unsigned k=0;k<9;k++){
        float ox=offsets[k][0]*.5f,oy=offsets[k][1]*.5f;
        unsigned fade=v[0].c>>24;
        unsigned a=(fade+(k>>1))/(k+1);
        D9Vertex quad[4];
        for(int j=0;j<4;j++){
            float px=(j&1)?width-left:left,py=(j&2)?(float)bottom:(float)top;
            float x=px+ox;
            if(x<.5f)x=.5f;
            if(x>limit)x=limit;
            quad[j]=(D9Vertex){px-margin,py,0,1,(a<<24)|0xabababu,0,
                               wide?x/s->w:tl->u+du*x,tl->v+dv*(py+oy)};
        }
        mb_gpu_draw(id,quad,1);
    }
    vita2d_texture_set_filters(s->tex,SCE_GXM_TEXTURE_FILTER_POINT,SCE_GXM_TEXTURE_FILTER_POINT);
    return 1;
}
#if defined(__vita__) && defined(__arm__)
#include "fade71.inc"
#endif
void mb_gpu_end(int frame,unsigned quads){
    /* Native frame or edge-to-edge. Always keep overlays above the game. */
    if(!wideRadio53){
#if defined(__vita__) && defined(__arm__)
        arc_draw67();
        if(entering71 || extraAlpha71 || mb_picker_shade72)menu_blend71();
#endif
        if(!full116)rails_draw47();
#ifdef MB_VITA
        hud_draw63();
#endif
        if(!full116)vita2d_draw_rectangle(118,543,724,1,0xff000000);
    }
    vita2d_end_drawing();
    extern void mb_before_swap44(void);
    mb_before_swap44();
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
    unsigned begin88=mb_timing88?sceKernelGetProcessTimeLow():0;
#endif
    vita2d_swap_buffers();
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
    if(mb_timing88)mb_swap88+=sceKernelGetProcessTimeLow()-begin88;
#endif
    submitted=1;
    (void)frame;(void)quads;
}
void mb_gpu_readback(unsigned char *dst){
    mb_gpu_sync();
    const unsigned char *fb=vita2d_get_current_fb();
    if(!fb || !dst)return;
    /* Read CDRAM once per row in contiguous bursts, then decimate in cache. */
    unsigned char row[960*4] __attribute__((aligned(16)));
    for(unsigned y=0;y<480;y++){
        if(full116){
            memcpy(row,fb+4*((2*y+1)*17/30)*960,sizeof row);
            for(unsigned x=0;x<640;x++){const unsigned char *s=row+4*((3520+(2*x+1)*17)/30);*dst++=s[0];*dst++=s[1];*dst++=s[2];}
            continue;
        }
        memcpy(row,fb+4*(((2*y+1)*181/320)*960+118),724*4);
        for(unsigned x=0;x<640;x++){const unsigned char *s=row+4*((2*x+1)*181/320);*dst++=s[0];*dst++=s[1];*dst++=s[2];}
    }
}
