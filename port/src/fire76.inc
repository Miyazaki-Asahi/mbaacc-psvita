/* The R75 trace on BG26 shows the stage arriving as a 41 KiB split
 * DAT. About 110 VS frames remained after actor loading. Use that time
 * for sequential reads on an independent handle. The guest and display
 * never wait, join or share the worker's stack or file position. */
#if (defined(__vita__) && defined(__arm__)) || defined(MB_FIRE76_TEST)
#define FIRE76 1
#ifndef MB_FIRE76_TEST
#include <psp2/kernel/threadmgr/thread.h>
#include <psp2/io/fcntl.h>
#endif
extern uint32_t hle_heap_size(uint32_t);
static unsigned hash36(const unsigned char *,unsigned);
enum { FIRE_N76=9, OPEN76=0, READY76=1, CLOSED76=2, OFFSET76=4252, SIZE76=20382192 };
/* Boundaries between complete rows, relative to the CG header. First
 * the two backdrops and first foreground cel, then the rear track and
 * foreground in display order. Small groups return raw memory early. */
static const struct {unsigned from,end,mask;} fireRanges76[FIRE_N76]={
    {20272,7842824,7}, {16681616,18063280,0xf000},
    {7842824,9819288,0x18}, {9819288,11795752,0x60},
    {18063280,19198088,0x70000}, {11795752,13742520,0x180},
    {13742520,15712840,0x600}, {15712840,16681616,0x800},
    {19198088,SIZE76,0x380000}
};
typedef struct {int id;unsigned char *data;} FireBlock76;
static struct {
    unsigned busy,dat,state[FIRE_N76];
    char path[320];
    FireBlock76 slot[FIRE_N76];
} fireJob76;
static struct {
    const Atlas *atlas;
    unsigned done;
    FireBlock76 block[FIRE_N76];
} fireCache76;
static int fire_open76(unsigned j){
    return __atomic_load_n(&fireJob76.state[j],__ATOMIC_ACQUIRE)==OPEN76;
}
static int fire_read76(unsigned size,void *arg){
    (void)size;(void)arg;
    if(!__atomic_load_n(&fireJob76.busy,__ATOMIC_ACQUIRE) || !fire_open76(0))goto finish;
    int fd=sceIoOpen(fireJob76.path,SCE_O_RDONLY,0);
    if(fd<0)goto finish;
    unsigned char hdr[0x4f30];
    if(sceIoLseek(fd,0,SCE_SEEK_END)!=OFFSET76+SIZE76+16384 ||
       sceIoPread(fd,hdr,sizeof hdr,OFFSET76)!=sizeof hdr ||
       hash36(hdr,sizeof hdr)!=0x3d69b072u)goto close;
    for(unsigned j=0;j<FIRE_N76 && fire_open76(j);j++){
        unsigned from=fireRanges76[j].from,n=fireRanges76[j].end-from;
        unsigned bytes=(n+0x3ffffu)&~0x3ffffu;
        SceKernelFreeMemorySizeInfo info={sizeof info};
        if(sceKernelGetFreeMemorySize(&info)<0 || info.size_cdram<0 ||
           (unsigned)info.size_cdram<bytes+(24u<<20))break;
        int id=sceKernelAllocMemBlock("MBA_fire",SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW,bytes,NULL);
        if(id<0)break;
        void *dst=NULL;
        unsigned got=0,open=OPEN76;
        if(sceKernelGetMemBlockBase(id,&dst)>=0 && dst){
            while(got<n && fire_open76(j)){
                unsigned want=n-got;
                if(want>65536u)want=65536u;
                if(sceIoPread(fd,(unsigned char *)dst+got,want,OFFSET76+from+got)!=(int)want)break;
                got+=want;
            }
        }
        if(got==n){
            fireJob76.slot[j]=(FireBlock76){id,dst};
            if(__atomic_compare_exchange_n(&fireJob76.state[j],&open,READY76,0,
                                           __ATOMIC_RELEASE,__ATOMIC_RELAXED))continue;
        }
        sceKernelFreeMemBlock(id);
        break;
    }
close:
    sceIoClose(fd);
finish:
    __atomic_store_n(&fireJob76.busy,0,__ATOMIC_RELEASE);
    return sceKernelExitDeleteThread(0);
}
/* Closing an unpublished slot makes the reader free its own block,
 * including when cancellation races the very last 64 KiB transfer.
 * Once published, only the guest may consume or release the block. */
static void fire_take76(Atlas *a){
    if(!fireJob76.dat)return;
    unsigned bytes=0;
    for(unsigned j=0;j<FIRE_N76;j++){
        if(__atomic_exchange_n(&fireJob76.state[j],CLOSED76,__ATOMIC_ACQ_REL)!=READY76)continue;
        if(a){
            fireCache76.atlas=a;
            fireCache76.block[j]=fireJob76.slot[j];
            bytes+=fireRanges76[j].end-fireRanges76[j].from;
        }else sceKernelFreeMemBlock(fireJob76.slot[j].id);
    }
    fireJob76.dat=0;
    if(a){
        char msg[84];
        int n=snprintf(msg,sizeof msg,"[r76-fire] prefetched=%u total=%u\n",bytes,SIZE76-0x4f30);
        if(n>0 && n<(int)sizeof msg)mb_measure40(msg,n);
    }
}
void mb_bg_prime76(X86Guest *g){
    fire_take76(NULL);
    if(!g || RD32(g,0x55d1d0)!=8 || RD32(g,0x74fd98)!=26 || RD32(g,0x54ce90)!=26 ||
       fireCache76.atlas || __atomic_load_n(&fireJob76.busy,__ATOMIC_ACQUIRE))return;
    unsigned dat=RD32(g,0x767198),need=OFFSET76+0x4f30+16384+332;
    const unsigned char *p=dat && hle_heap_size(dat)>=need?mb_span(g,dat,need):NULL;
    if(!p || memcmp(p,"bgmake",6) || le(p+28)!=OFFSET76 || le(p+32)!=0x4f30 ||
       hash36(p+OFFSET76,0x4f30)!=0x3d69b072u)return;
    const unsigned char *desc=p+need-332;
    if(le(desc)!=0x3947424du || le(desc+4)!=OFFSET76 || le(desc+8)!=SIZE76 ||
       !desc[12] || desc[331])return;
    int id=sceKernelCreateThread("mb_fire",fire_read76,0x10000101,0x10000,0,0,NULL);
    if(id<=0)return;
    memcpy(fireJob76.path,desc+12,sizeof fireJob76.path);
    fireJob76.dat=dat;
    for(unsigned j=0;j<FIRE_N76;j++)__atomic_store_n(&fireJob76.state[j],OPEN76,__ATOMIC_RELAXED);
    __atomic_store_n(&fireJob76.busy,1,__ATOMIC_RELEASE);
    if(sceKernelStartThread(id,0,NULL)<0){
        sceKernelDeleteThread(id);
        fireJob76.dat=0;
        __atomic_store_n(&fireJob76.busy,0,__ATOMIC_RELEASE);
    }
}
static void fire_attach76(Atlas *a,unsigned dat,const unsigned char *desc){
    if(!fireJob76.dat)return;
    int same=dat==fireJob76.dat && desc && !strcmp(fireJob76.path,(const char*)desc+12) &&
        a->file_off49==OFFSET76 && a->size==SIZE76 && hash36(a->memory,0x4f30)==0x3d69b072u;
    fire_take76(same?a:NULL);
}
static const unsigned char *fire_view76(const Atlas *a,unsigned pos,unsigned n){
    if(fireCache76.atlas==a)for(unsigned j=0;j<FIRE_N76;j++){
        const unsigned char *p=fireCache76.block[j].data;
        unsigned start=fireRanges76[j].from,end=fireRanges76[j].end;
        if(p && pos>=start && pos<end && n<=end-pos)return p+(pos-start);
    }
    return NULL;
}
/* A consumed group is immediately disposable. Under CDRAM pressure
 * discard even unread raw bytes before shedding any packed actor. */
static int fire_free76(unsigned j){
    FireBlock76 *b=fireCache76.block+j;
    if(!b->data)return 0;
    sceKernelFreeMemBlock(b->id);
    b->data=NULL;
    return 1;
}
static int fire_shed76(void){
    for(unsigned j=0;j<FIRE_N76;j++)if(fire_free76(j))return 1;
    return 0;
}
static void fire_used76(const Atlas *a,unsigned index){
    if(fireCache76.atlas!=a || index>=22)return;
    fireCache76.done|=1u<<index;
    for(unsigned j=0;j<FIRE_N76;j++)
        if(!(fireRanges76[j].mask&~fireCache76.done))fire_free76(j);
}
static void fire_dispose76(const Atlas *a){
    if(fireCache76.atlas==a){
        while(fire_shed76()){}
        fireCache76.atlas=NULL;
        fireCache76.done=0;
    }
    fire_take76(NULL);
}
#else
static int fire_shed76(void){return 0;}
#endif
