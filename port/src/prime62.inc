/* Look ahead three timestamps on an independent VS or title file descriptor.
 * Only the presenter touches the movie clock, PL_MPEG, guest memory, GXM
 * and the displayed frame. A late or failed worker is never required
 * to present the selected picture. Published raw planes are hash-checked. */
#ifndef MB_PRIME_TEST62
#include <psp2/kernel/threadmgr/thread.h>
#include <psp2/kernel/threadmgr/semaphore.h>
#include <psp2/io/fcntl.h>
#endif
enum { BGRA67=640*480*4, NLOOK62=3, WORK62=NLOOK62*TITLE_RAW+TITLE_MAX, BUSY62=-2, READING62=-3 };
static struct {
    int thread,sem,fd,request,tag[NLOOK62];
    unsigned hits,calls,ready;
    int limit67,held67;
    unsigned colorHits67;
    uint8_t *ram,*color67;
} prime62;
/* Loop slots have just one immutable payload per movie. Both readers
 * decode into private scratch, so a UI miss never waits on a slow pread.
 * Claim a slot only AFTER validating its decompressed picture. A racing
 * publisher or reader skips state 2, never touching a partial memcpy. */
static void cacheLoop117(unsigned k,const uint8_t *packed,unsigned n){
    if(!loop44 || k<159 || k>=199)return;
    unsigned char *slot=valid44+(k-159),empty=0;
    if(!__atomic_compare_exchange_n(slot,&empty,2,0,__ATOMIC_ACQ_REL,__ATOMIC_RELAXED))return;
    memcpy(loop44+(title_offsets[k]-title_offsets[159]),packed,n);
    __atomic_store_n(slot,1,__ATOMIC_RELEASE);
}
static void upcoming62(int req){
    int step=(req&512)?-1:1;
    /* Request 1024 preloads 0..2 during a visit to the main menu. */
    int k=req==1024?-1:req&511;
    for(int j=0;j<NLOOK62;j++){
        if(__atomic_load_n(&prime62.request,__ATOMIC_ACQUIRE)!=req)return;
        k+=step;
        if(k<0 || k>=prime62.limit67 || (step<0 && k<159))return;
        unsigned lane=k%NLOOK62;
        int *t=&prime62.tag[lane],old=__atomic_load_n(t,__ATOMIC_ACQUIRE);
        if(old==k || old< -1)continue;
        const uint8_t *block=NULL;
        if(prime62.limit67==300 && loop44 && k>=159 && k<199){
            if(__atomic_load_n(&valid44[k-159],__ATOMIC_ACQUIRE)==1)
                block=loop44+(title_offsets[k]-title_offsets[159]);
        }
        if(!__atomic_compare_exchange_n(t,&old,BUSY62,0,__ATOMIC_ACQ_REL,__ATOMIC_RELAXED))continue;
        unsigned n=title_offsets[k+1]-title_offsets[k];
        uint8_t *raw=prime62.ram+lane*TITLE_RAW;
        if(!block){
            uint8_t *tmp=prime62.ram+NLOOK62*TITLE_RAW;
            if(sceIoPread(prime62.fd,tmp,n,title_offsets[k])==(int)n)block=tmp;
        }
        int good=block && picture74(k,block,n,raw,1,prime62.fd) && mb_hash58(raw)==title_checks[k];
        if(good && prime62.limit67==300)cacheLoop117(k,block,n);
        if(good && prime62.color67){
            /* The converter is pure. Describe only this private, verified
             * YUV buffer, never the presenter's mutable title_frame. */
            plm_frame_t frame={0};
            frame.width=640;frame.height=480;
            frame.y=(plm_plane_t){640,480,raw};
            frame.cb=(plm_plane_t){320,240,raw+307200};
            frame.cr=(plm_plane_t){320,240,raw+384000};
            frame_bgra67(&frame,prime62.color67+lane*BGRA67,2560);
        }
        if(good)++prime62.ready;
        __atomic_store_n(t,good?k:-1,__ATOMIC_RELEASE);
        if(!good)return;
    }
}
static int prime_thread62(unsigned size,void *arg){
    (void)size;(void)arg;
    for(;;){
        int err=sceKernelWaitSema(prime62.sem,1,NULL);
        int req=__atomic_load_n(&prime62.request,__ATOMIC_ACQUIRE);
        if(req<0 || err<0)return 0;
        upcoming62(req);
    }
}
static void stop_prime62(void){
    if(!prime62.ram)return;
    if(prime62.thread>0){
        __atomic_store_n(&prime62.request,-1,__ATOMIC_RELEASE);
        sceKernelSignalSema(prime62.sem,1);
        sceKernelWaitThreadEnd(prime62.thread,NULL,NULL);
        sceKernelDeleteThread(prime62.thread);
#ifndef MB_PRIME_TEST62
        extern void mb_measure40(const char *,int);
        char msg[136];
        int len=snprintf(msg,sizeof msg,"[r65-prime] hits=%u changes=%u prepared=%u bytes=%u color=%u\n",
                         prime62.hits,prime62.calls,prime62.ready,(unsigned)WORK62+(prime62.color67?NLOOK62*BGRA67:0),prime62.colorHits67);
        if(len>0 && len<(int)sizeof msg)mb_measure40(msg,len);
#endif
    }
    if(prime62.sem>0)sceKernelDeleteSema(prime62.sem);
    if(prime62.fd>=0)sceIoClose(prime62.fd);
    free(prime62.color67);free(prime62.ram);
    memset(&prime62,0,sizeof prime62);
}
static void start_prime62(void){
    if(prime62.ram)return;
    int color=1;
#ifndef MB_PRIME_TEST62
    extern unsigned int _get_vita_heap_size(void);
    size_t cap=_get_vita_heap_size(),margin=WORK62+(32u<<20);
    size_t used=(size_t)mallinfo().uordblks;
    if(cap<margin || used>cap-margin)return;
    color=cap-margin-used>=NLOOK62*BGRA67;
#endif
    prime62.ram=malloc(WORK62);
    if(!prime62.ram)return;
    if(color)prime62.color67=malloc(NLOOK62*BGRA67);
    prime62.limit67=vs_mode35?300:TITLE_N;
    prime62.request=-1;
    for(int j=0;j<NLOOK62;j++)prime62.tag[j]=-1;
    prime62.fd=sceIoOpen(vs_mode35?MB_VS_CACHE:MB_TITLE_CACHE,SCE_O_RDONLY,0);
#ifndef MB_PRIME_TEST62
    if(prime62.fd<0 && !vs_mode35)prime62.fd=sceIoOpen("app0:/title32.bin",SCE_O_RDONLY,0);
#endif
    if(prime62.fd<0)goto fail;
    prime62.sem=sceKernelCreateSema("mb_vs_read",0,0,1,NULL);
    if(prime62.sem<=0)goto fail;
    int id=sceKernelCreateThread("mb_vs_prime",prime_thread62,0x10000101,0x10000,0,0,NULL);
    if(id<=0)goto fail;
    if(sceKernelStartThread(id,0,NULL)<0){sceKernelDeleteThread(id);goto fail;}
    prime62.thread=id;
    return;
fail:
    stop_prime62();
}
static int ready_prime62(int idx){
    if(!prime62.ram)return 0;
    if(prime62.held67){
        int prior=prime62.held67-1;
        __atomic_store_n(&prime62.tag[prior%NLOOK62],prior,__ATOMIC_RELEASE);
        prime62.held67=0;
    }
    int *t=&prime62.tag[idx%NLOOK62],old=idx;
    ++prime62.calls;
    if(!__atomic_compare_exchange_n(t,&old,READING62,0,__ATOMIC_ACQ_REL,__ATOMIC_RELAXED))return 0;
    memcpy(mem32,prime62.ram+(idx%NLOOK62)*TITLE_RAW,TITLE_RAW);
    /* The next look-ahead can reuse this lane immediately. Retain the
       acquired tag until the first color copy or a new timestamp. */
    if(prime62.color67)prime62.held67=idx+1;
    else __atomic_store_n(t,idx,__ATOMIC_RELEASE);
    ++prime62.hits;
    return 1;
}
/* Subsequent copies can reacquire an intact lane. A newer request may
 * own it. The original verified YUV conversion remains valid in that case. */
static int ready_bgra67(int idx,uint8_t *out,int pitch){
    if(!prime62.color67 || idx<0 || idx>=prime62.limit67)return 0;
    int lane=idx%NLOOK62,*t=&prime62.tag[lane],old=idx;
    if(prime62.held67==idx+1)prime62.held67=0;
    else if(!__atomic_compare_exchange_n(t,&old,READING62,0,__ATOMIC_ACQ_REL,__ATOMIC_RELAXED))return 0;
    const uint8_t *pixels=prime62.color67+lane*BGRA67;
    if(pitch==2560)memcpy(out,pixels,BGRA67);
    else for(unsigned y=0;y<480;y++)memcpy(out+(size_t)y*pitch,pixels+2560*y,2560);
    __atomic_store_n(t,idx,__ATOMIC_RELEASE);
    ++prime62.colorHits67;
    return 1;
}
static void ask_prime62(int idx,int prior){
    if(!prime62.ram)return;
    int backward=prime62.limit67==300 && idx>=159 && idx<=198 && prior>idx;
    __atomic_store_n(&prime62.request,idx+(backward?512:0),__ATOMIC_RELEASE);
    sceKernelSignalSema(prime62.sem,1);
}
