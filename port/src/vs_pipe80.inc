/* VS data path. A private worker owns this open file for the duration of a
 * single read and writes only to a bounded CPU ring. The registered guest
 * loader copies complete lanes and is the only writer to the GPU loan. */
#ifndef MB_PIPE80_TEST
#include <psp2/kernel/threadmgr/thread.h>
#include <psp2/kernel/error.h>
#include <psp2/kernel/threadmgr/semaphore.h>
#endif
extern int mb_loader_io44(void);
extern void mb_io_yield44(void);
extern void mb_io_wait80(void);
extern unsigned mb_io_timeout121(int retry);
enum { LANE80=256*1024, DEPTH80=3, PIPE80=LANE80*DEPTH80 };
typedef struct {
    unsigned size,checks,stop,hash,error,length[DEPTH80];
    int fd,room,ready,filled;
    unsigned char *ring;
} VsPipe80;
static __attribute__((noinline)) unsigned hash_lane110(unsigned h,const unsigned char *p,unsigned n){
    while(n>=8){
        h=(h^p[0])*16777619u;h=(h^p[1])*16777619u;
        h=(h^p[2])*16777619u;h=(h^p[3])*16777619u;
        h=(h^p[4])*16777619u;h=(h^p[5])*16777619u;
        h=(h^p[6])*16777619u;h=(h^p[7])*16777619u;
        p+=8;n-=8;
    }
    while(n--)h=(h^*p++)*16777619u;
    return h;
}
/* A cancelled loan must not leave a worker asleep on an empty slot
   even after a failed semaphore signal. A real timeout only retries. */
static int wait_slot110(VsPipe80 *p,int sem){
    while(!__atomic_load_n(&p->stop,__ATOMIC_ACQUIRE)){
        unsigned timeout=64000;
        int status=sceKernelWaitSema(sem,1,&timeout);
        if(status!=(int)SCE_KERNEL_ERROR_WAIT_TIMEOUT)return status;
    }
    return 0;
}
/* The file reader never waits on the cost of verifying a whole lane.
   Only byte-checked actor streams need the middle step. For those streams
   the same slot passes room -> reader -> filled -> verifier -> ready ->
   loader -> room. One producer and one verifier preserve file order. */
static int verify_lanes110(unsigned size,void *arg){
    (void)size;
    VsPipe80 *p=*(VsPipe80 **)arg;
    unsigned i=0,done=0,h=2166136261u;
    while(done<p->size){
        if(wait_slot110(p,p->filled)<0)goto failed;
        if(__atomic_load_n(&p->stop,__ATOMIC_ACQUIRE))return 0;
        unsigned n=__atomic_load_n(&p->length[i],__ATOMIC_ACQUIRE);
        unsigned want=p->size-done;
        if(want>LANE80)want=LANE80;
        h=hash_lane110(h,p->ring+i*LANE80,n);
        p->hash=h;
        if(sceKernelSignalSema(p->ready,1)<0)goto failed;
        if(n<want)break;
        done+=n;
        if(++i==DEPTH80)i=0;
    }
    return 0;
failed:
    __atomic_store_n(&p->error,1,__ATOMIC_RELEASE);
    return 0;
}
static int read_ahead80(unsigned size,void *arg){
    /* Kernel copies the pointer argument at thread start. Producer never
       accesses the guest state, newlib, metadata, or the destination. */
    (void)size;
    VsPipe80 *p=*(VsPipe80 **)arg;
    unsigned i=0,done=0,h=2166136261u;
    while(done<p->size){
        if(wait_slot110(p,p->room)<0)goto failed;
        if(__atomic_load_n(&p->stop,__ATOMIC_ACQUIRE))return 0;
        unsigned want=p->size-done,n=0;
        if(want>LANE80)want=LANE80;
        unsigned char *buf=p->ring+i*LANE80;
        while(n<want){
            int got=sceIoRead(p->fd,buf+n,want-n);
            if(got<=0 || (unsigned)got>want-n)break;
            n+=(unsigned)got;
        }
        if(p->checks && p->filled<=0){
            h=hash_lane110(h,buf,n);
            p->hash=h;
        }
        __atomic_store_n(&p->length[i],n,__ATOMIC_RELEASE);
        if(sceKernelSignalSema(p->filled>0?p->filled:p->ready,1)<0)goto failed;
        if(n<want)break;
        done+=n;
        if(++i==DEPTH80)i=0;
    }
    return 0;
failed:
    __atomic_store_n(&p->error,1,__ATOMIC_RELEASE);
    return 0;
}
/* -1 before any IO: use existing synchronous path. Otherwise return
 * the byte count. Only a complete read is eligible for publication. */
int mb_stream80(pal_file *f,unsigned size,unsigned char *dst,
                unsigned prefix,unsigned char *extra,unsigned *check,
                unsigned char **owner,unsigned char *expected){
    if(!f || size<2u*LANE80 || size>(128u<<20) || prefix>size ||
       (prefix && !dst) || (size>prefix && !extra) || !mb_loader_io44())return -1;
#ifndef MB_PIPE80_TEST
    extern unsigned int _get_vita_heap_size(void);
    size_t cap=_get_vita_heap_size(),used=mallinfo().uordblks;
    if(used>cap || cap-used<PIPE80+(6u<<20))return -1;
#endif
    VsPipe80 p={.size=size,.checks=check!=NULL,.fd=f->fd,.room=-1,.ready=-1};
    int thread=-1,result=-1,verifier=-1,started=0;
    p.ring=malloc(PIPE80);
    if(!p.ring)return -1;
    p.room=sceKernelCreateSema("mb_io_room",0,DEPTH80,DEPTH80,NULL);
    if(p.room<=0)goto close;
    p.ready=sceKernelCreateSema("mb_io_ready",0,0,DEPTH80,NULL);
    if(p.ready<=0)goto close;
    thread=sceKernelCreateThread("mb_prefetch",read_ahead80,0x10000101,0x10000,0,0,NULL);
    if(thread<=0)goto close;
    VsPipe80 *request=&p;
    /* Small and unchecked reads keep the original one-worker setup. If the
       optional stack or semaphore is unavailable the reader verifies inline. */
    if(check && size>=4u*LANE80){
        p.filled=sceKernelCreateSema("mb_io_filled",0,0,DEPTH80,NULL);
        if(p.filled>0){
            verifier=sceKernelCreateThread("mb_verify",verify_lanes110,0x10000101,0x4000,0,0,NULL);
            if(verifier<=0 || sceKernelStartThread(verifier,sizeof request,&request)<0){
                sceKernelDeleteSema(p.filled);p.filled=-1;
            }
        }
    }
    unsigned i=0,done=0;
    if(sceKernelStartThread(thread,sizeof request,&request)<0)goto cancel110;
    started=1;
    int retry=0;
    while(done<size){
        /* A short wait avoids switching stacks on a just-finishing read.
         * Otherwise animate the VS screen while the card is busy. */
        unsigned timeout=mb_io_timeout121(retry);
        if(sceKernelWaitSema(p.ready,1,&timeout)<0){
            if(__atomic_load_n(&p.error,__ATOMIC_ACQUIRE))break;
            retry=1;
            mb_io_wait80();
            if(owner && *owner!=expected)break;
            continue;
        }
        if(owner && *owner!=expected)break;
        retry=0;
        unsigned n=__atomic_load_n(&p.length[i],__ATOMIC_ACQUIRE);
        unsigned want=size-done;
        if(want>LANE80)want=LANE80;
        unsigned first=prefix>done?prefix-done:0;
        if(first>n)first=n;
        const unsigned char *in=p.ring+i*LANE80;
        if(first)memcpy(dst+done,in,first);
        if(n>first)memcpy(extra+(done+first-prefix),in+first,n-first);
        done+=n;
        if(sceKernelSignalSema(p.room,1)<0)break;
        if(n<want || done==size)break;
        if(++i==DEPTH80)i=0;
        mb_io_yield44();
        if(owner && *owner!=expected)break;
    }
cancel110:
    __atomic_store_n(&p.stop,1,__ATOMIC_RELEASE);
    sceKernelSignalSema(p.room,1); /* cancellation when the ring is full */
    if(p.filled>0){
        sceKernelSignalSema(p.filled,1);
        sceKernelWaitThreadEnd(verifier,NULL,NULL);
    }
    if(started){
        sceKernelWaitThreadEnd(thread,NULL,NULL);
        result=(int)done;
        if(check && done==size)*check=p.hash;
    }
close:
    if(verifier>0)sceKernelDeleteThread(verifier);
    if(thread>0)sceKernelDeleteThread(thread);
    if(p.filled>0)sceKernelDeleteSema(p.filled);
    if(p.ready>0)sceKernelDeleteSema(p.ready);
    if(p.room>0)sceKernelDeleteSema(p.room);
    free(p.ring);
    return result;
}
