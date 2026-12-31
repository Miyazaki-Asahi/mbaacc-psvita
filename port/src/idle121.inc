/* AKIHA09 and the other arcade Dust of Osiris scripts queue BG44
 * while BG43 is still live. Only a fragmented heap requires the split
 * DAT. Borrow at most one spare CDRAM block until the new map draws.
 * Read via PAL, so packaged and loose stages use identical offsets. */
#if defined(__vita__) && defined(__arm__)
#include <psp2/kernel/processmgr.h>
#define BG_IDLE121 1
enum { CHUNK121=65536, OFF121=7544, CG121=6997480, END121=OFF121+CG121,
       RAW121=(END121+0x3ffff)&~0x3ffff, HEAD121=0x4f30,
       DESC121=OFF121+HEAD121+16384 };
static struct {
    unsigned dat,prior,got,paused,drawn,age;
    int uid;
    unsigned char *bytes;
    pal_file *fp;
    Atlas *atlas;
    char path[320];
} warm121;
static int drop121(void){
    int had=warm121.bytes!=NULL;
    if(warm121.fp)pal_close(warm121.fp);
    if(had)sceKernelFreeMemBlock(warm121.uid);
    memset(&warm121,0,sizeof warm121);
    return had;
}
/* Never infer availability from a pending ID or guest pointer alone. */
static const unsigned char *split121(X86Guest *g,unsigned dat){
    if(!dat || hle_heap_size(dat)<DESC121+332)return NULL;
    const unsigned char *p=mb_span(g,dat,DESC121+332);
    if(!p || memcmp(p,"bgmake",6) || le(p+28)!=OFF121 || le(p+32)!=HEAD121 ||
       le(p+DESC121)!=0x3947424du || le(p+DESC121+4)!=OFF121 ||
       le(p+DESC121+8)!=CG121 || !p[DESC121+12] || p[DESC121+331])return NULL;
    return p;
}
static int start121(const unsigned char *p){
    /* Preserve the ordinary 16 MiB safety floor plus 7 MiB. BG43
       releases its surfaces before BG44 allocates any new layers. Never shed a live actor for this. */
    SceKernelFreeMemorySizeInfo info={sizeof info};
    if(sceKernelGetFreeMemorySize(&info)<0 || info.size_cdram<RAW121+(23<<20))return 0;
    int id=sceKernelAllocMemBlock("MBA_GI",SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW,RAW121,NULL);
    if(id<0)return 0;
    void *base=NULL;
    if(sceKernelGetMemBlockBase(id,&base)<0 || !base){sceKernelFreeMemBlock(id);return 0;}
    warm121.uid=id;warm121.bytes=base;
    memcpy(warm121.path,p+DESC121+12,sizeof warm121.path);
    warm121.fp=pal_open(warm121.path,"rb");
    return warm121.fp && pal_size(warm121.fp)==END121+16384;
}
static int same121(const unsigned char *p){
    const unsigned char *b=warm121.bytes;
    return !memcmp(p,b,32) && le(b+32)==CG121 &&
           !memcmp(p+OFF121,b+OFF121,HEAD121) &&
           !memcmp(p+DESC121+12,warm121.path,sizeof warm121.path);
}
static unsigned left121(unsigned now,unsigned wait){
    unsigned spent=(unsigned)sceKernelGetProcessTimeLow()-now;
    return spent<wait?wait-spent:0;
}
unsigned mb_bg_idle121(X86Guest *g,unsigned now,unsigned wait){
    if(warm121.atlas){
        if(warm121.drawn || (wait && ++warm121.age>=8) || RD32(g,0x750830)!=warm121.dat ||
           RD32(g,0x74fea0)!=warm121.atlas->owner || RD32(g,0x74fd98)!=44 ||
           RD32(g,0x562a74)!=16 || (RD32(g,0x55d1d0)!=1 && RD32(g,0x55d1d0)!=9)){
            drop121();
            return left121(now,wait);
        }
        return wait;
    }
    if(!warm121.dat && RD32(g,0x7676cc)!=44)return wait;
    unsigned dat=RD32(g,0x767198),old=RD32(g,0x750830),scene=RD32(g,0x55d1d0);
    if(!dat || !old || old==dat || (scene!=1 && scene!=9) || RD32(g,0x562a74)!=16 ||
       RD32(g,0x7676cc)!=44 || RD32(g,0x54ce90)!=44 || RD32(g,0x74fd98)!=43 ||
       RD32(g,0x54ce94)!=43 || !RD32(g,0x76e7f0) ||
       (warm121.dat && (warm121.dat!=dat || warm121.prior!=old))){
        if(!warm121.dat)return wait;
        drop121();
        return left121(now,wait);
    }
    if(warm121.paused || warm121.got==END121 || wait<6500)return wait;
    const unsigned char *p=split121(g,dat);
    if(!p || (!warm121.bytes && !start121(p)))goto fail;
    warm121.dat=dat;warm121.prior=old;
    if(left121(now,wait)<6000)return left121(now,wait);
    unsigned n=END121-warm121.got;
    if(n>CHUNK121)n=CHUNK121;
    if(pal_read(warm121.bytes+warm121.got,n,warm121.fp)!=n)goto fail;
    warm121.got+=n;
    if(warm121.got==CHUNK121 && !same121(p))goto fail;
    if(warm121.got==END121){pal_close(warm121.fp);warm121.fp=NULL;}
    /* A slow card gets no more synchronous work after an overrun. */
    unsigned left=left121(now,wait);
    if(!left)warm121.paused=1;
    return left;
fail:
    drop121();warm121.paused=1;warm121.dat=dat;warm121.prior=old;
    return left121(now,wait);
}
static void attach121(X86Guest *g,Atlas *a,unsigned dat){
    if(!warm121.dat || warm121.atlas)return;
    const unsigned char *p=dat==warm121.dat && warm121.got?split121(g,dat):NULL;
    if(!p || !a->file || a->file_off49!=OFF121 || a->size!=CG121 ||
       RD32(g,0x7676cc)!=44 || RD32(g,0x54ce90)!=44 || RD32(g,0x562a74)!=16 ||
       !same121(p)){drop121();return;}
    if(warm121.fp){pal_close(warm121.fp);warm121.fp=NULL;}
    warm121.atlas=a;
}
static const unsigned char *view121(unsigned pos,unsigned n){
    if(pos>=CG121 || n>CG121-pos || OFF121+pos+n>warm121.got)return NULL;
    return warm121.bytes+OFF121+pos;
}
#endif
