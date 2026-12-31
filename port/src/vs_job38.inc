/* PC 0049ED90 creates the loader while 00438EA0 continues presenting VS.
 * Run only a single guest at once. The loader has its own native and guest
 * stack, registers, dispatch trace and FP environment, and shares game RAM.
 * Never yield in a CRT, GPU or file API. Switch at guest call boundaries.
 * No extra kernel modules or thread races on the D3D device. */
#if (defined(__vita__) && defined(__arm__)) || defined(MB_JOB39_TEST)
#ifndef MB_JOB39_TEST
#include <psp2/kernel/threadmgr/thread.h>
#include <psp2/kernel/threadmgr/semaphore.h>
#endif
typedef struct {
    uint32_t pc,cur,bt[64];
    int phase,depth,n;
} VsTrace38;
static struct {
    X86Guest guest;
    VsTrace38 trace;
    int ui,task;
    unsigned object,active,running,started,work,tick,limit,slices,phase;
    unsigned blocking,calls,peak,reads75;
    int thread;
    unsigned turn;
    unsigned hold54,holding54,idle54,slow54;
    unsigned draw84,sampled84;
    unsigned prevDraw120,ioCheckpoint120;
} vsjob38;
/* UI thread only. 1 = accepted while loading, 2 = retire the final VS
   packet. Never write a guest wait result or the worker's active flag. */
unsigned mb_vs_skip84;
/* Call after submission and before the limiter. Idle54 includes time
   asleep and therefore cannot tell us how expensive the draw was. */
void mb_vs_cost84(unsigned now){
    if(!vsjob38.active || vsjob38.running || vsjob38.sampled84==vsjob38.slices)return;
    vsjob38.sampled84=vsjob38.slices;
    unsigned draw=now-vsjob38.phase;
    if(draw<2500u)draw=2500u;
    if(draw>10000u)draw=10000u;
    /* A 30 Hz upload and its intervening repeat can differ by several
       milliseconds. Keep the slower of the two most recent submissions
       in budget through that repeat. Recover promptly after two lighter
       frames, including the end of a classic portrait dissolve. */
    unsigned recent=vsjob38.prevDraw120;
    vsjob38.prevDraw120=draw;
    if(recent>draw)draw=recent;
    unsigned prev=vsjob38.draw84;
    vsjob38.draw84=draw>prev ? draw : (prev+draw+1u)/2u;
}
static void vs_save38(VsTrace38 *t){
    t->pc=g_x86_insn;t->cur=g_x86_cur;t->phase=g_xc_phase;
    t->depth=g_depth;t->n=g_bt_n;memcpy(t->bt,g_bt,sizeof t->bt);
}
static void vs_restore38(const VsTrace38 *t){
    g_x86_insn=t->pc;g_x86_cur=t->cur;g_xc_phase=t->phase;
    g_depth=t->depth;g_bt_n=t->n;memcpy(g_bt,t->bt,sizeof t->bt);
}
/* Both ARM stacks must be registered with SceKernel. In particular,
 * sceIoLseek can pass SP as a result pointer. A separate guest ESP is fine.
 * The release/acquire handoff protects all shared guest, CRT and GPU state.
 * Signals are wakeups only. A delayed or saturated signal cannot grant a turn. */
static void vs_take39(int sem,unsigned owner){
    while(__atomic_load_n(&vsjob38.turn,__ATOMIC_ACQUIRE)!=owner){
        unsigned us=10000;
        sceKernelWaitSema(sem,1,&us);
    }
}
static void vs_give39(int sem,unsigned owner){
    __atomic_store_n(&vsjob38.turn,owner,__ATOMIC_RELEASE);
    sceKernelSignalSema(sem,1);
}
#ifndef MB_JOB39_TEST
unsigned mb_device44;
/* Scene 13 (attract) calls the battle worker without the VS presenter.
 * Permit checked pipelining only on its actual thread, only for the
 * finished battle's atlas warm-up. No guest handoff on this path. */
static int warm_owner111;
int mb_loader_io44(void){
    int owner=__atomic_load_n(&warm_owner111,__ATOMIC_ACQUIRE);
    if(owner>0)return sceKernelGetThreadId()==owner;
    return mb_device44 && vsjob38.running && !vsjob38.blocking && vsjob38.thread>0 &&
           sceKernelGetThreadId()==vsjob38.thread;
}
static void warm_sync111(X86Guest *g,unsigned obj,unsigned token){
    if(!mb_device44 || obj!=0x550014u || token!=0x690u)return;
    unsigned scene=RD32(g,0x55d1d0),stage=RD32(g,0x74fd98);
    if((scene!=8 && scene!=13 && scene!=1) || !stage || stage>=100 ||
       !RD32(g,0x767198))return;
    int me=sceKernelGetThreadId(),idle=0;
    if(me<=0 || !__atomic_compare_exchange_n(&warm_owner111,&idle,me,0,
                                              __ATOMIC_ACQ_REL,__ATOMIC_RELAXED))return;
    extern void mb_cg_warm44(void);
    mb_cg_warm44();
    __atomic_store_n(&warm_owner111,0,__ATOMIC_RELEASE);
    mb_loader_us110=(unsigned)sceKernelGetProcessTimeLow()-mb_loader_start110;
}
#endif
static void vs_load39(void){
    unsigned token=mb_battle_start(&vsjob38.guest,vsjob38.object,0);
#ifdef MB_JOB39_TEST
    (void)token;
#else
    if(mb_device44 && vsjob38.thread>0 && !vsjob38.blocking){
        extern void mb_cg_warm44(void);
        mb_cg_warm44();
        extern void mb_bg_prime76(X86Guest *);
        if(!vsjob38.blocking)mb_bg_prime76(&vsjob38.guest);
    }else if(vsjob38.blocking)warm_sync111(&vsjob38.guest,vsjob38.object,token);
#endif
    vsjob38.active=0;vs_loader38=NULL;
}
static int vs_entry39(unsigned size,void *args){
    (void)size;(void)args;
    vs_take39(vsjob38.task,1);
    vs_load39();
    vs_give39(vsjob38.ui,0);
    return 0;
}
static void vs_close39(int started){
    if(vsjob38.thread>0){
        if(started)sceKernelWaitThreadEnd(vsjob38.thread,NULL,NULL);
        sceKernelDeleteThread(vsjob38.thread);
    }
    if(vsjob38.task>0)sceKernelDeleteSema(vsjob38.task);
    if(vsjob38.ui>0)sceKernelDeleteSema(vsjob38.ui);
    vsjob38.thread=vsjob38.task=vsjob38.ui=-1;
}
static int vs_open39(void){
    int ret=vsjob38.ui=sceKernelCreateSema("mb_vs_ui",0,0,1,NULL);
    if(ret>0)ret=vsjob38.task=sceKernelCreateSema("mb_vs_load",0,0,1,NULL);
    if(ret>0)ret=vsjob38.thread=sceKernelCreateThread("mb_vs_worker",vs_entry39,
                                    0x10000100,0x100000,0,0,NULL);
    if(ret>0){
        ret=sceKernelStartThread(vsjob38.thread,0,NULL);
        if(ret==0)return 0;
    }
    vs_close39(0);
    return ret?ret:-1;
}
static void vs_slice38(int block){
    if(!vsjob38.active || vsjob38.running)return;
    VsTrace38 main;
    vs_save38(&main);vs_restore38(&vsjob38.trace);
    vsjob38.running=1;vsjob38.blocking=block;
    unsigned now=sceKernelGetProcessTimeLow();
    if(!vsjob38.slices)vsjob38.started=now;
    vsjob38.tick=now;
    vsjob38.ioCheckpoint120=0;
    /* The interval between slices includes Present and the frame limiter.
       Feeding that wait back into the budget starved slow cards (3 ms/tick).
       Keep making progress even when decoding exceeds one frame. */
    if(vsjob38.slices)vsjob38.idle54+=now-vsjob38.phase;
    if(vsjob38.hold54 && !block)++vsjob38.holding54;
    /* First slice assumes a 9.5 ms draw. Subsequent budgets use the
       measured pre-sleep cost, leaving 0.66 ms for the thread handoff.
       Never feed limiter sleep or a full storage stall back as draw work.
       An explicit skip can drain the queue at its previous rate. */
    unsigned drawn87=vsjob38.draw84 ? vsjob38.draw84 : 9500u;
    if(vsjob38.slow54 && !block){
        --vsjob38.slow54;
        drawn87=10000u;
    }
    vsjob38.limit=mb_vs_skip84 && !block?22000u:16000u-drawn87;
    ++vsjob38.slices;
    if(vsjob38.thread>0){
        vs_give39(vsjob38.task,1);
        vs_take39(vsjob38.ui,0);
    }else{
        /* Low memory: keep the first VS frame and execute exactly once on
           the game's registered stack. Never switch SP in user code. */
        vsjob38.blocking=1;
        vs_load39();
    }
    vsjob38.phase=(unsigned)sceKernelGetProcessTimeLow();
    unsigned used=vsjob38.phase-now;
    vsjob38.work+=used;
    if(used>vsjob38.peak)vsjob38.peak=used;
    if(vsjob38.hold54 && used>65000u)vsjob38.slow54=2;
    vsjob38.running=0;
    vs_save38(&vsjob38.trace);vs_restore38(&main);
    if(!vsjob38.active){
        fprintf(stderr,"[r65-stream] slices=%u work_ms=%u peak_ms=%u blocking=%d fallback=%d\n",
            vsjob38.slices,vsjob38.work/1000,vsjob38.peak/1000,block,vsjob38.thread<=0);
#ifndef MB_JOB39_TEST
        /* Include warm-up and the cooperative loader's last slice. */
        mb_loader_us110=vsjob38.phase-mb_loader_start110;
        extern void mb_measure40(const char*,int);
        char msg[224];
        int n=snprintf(msg,sizeof msg,"[r65-stream] slices=%u work_ms=%u wall_ms=%u peak_ms=%u blocking=%d fallback=%d hold=%u idle_ms=%u\n",
            vsjob38.slices,vsjob38.work/1000,(vsjob38.phase-vsjob38.started)/1000,
            vsjob38.peak/1000,block,vsjob38.thread<=0,vsjob38.holding54,vsjob38.idle54/1000);
        if(n>0 && n<(int)sizeof msg)mb_measure40(msg,n);
#endif
        vs_close39(1);
    }
}
static __attribute__((noinline)) void vs_yield38(void){
    if(vsjob38.blocking)return;
#ifdef MB_JOB39_TEST
    if(++vsjob38.calls&31u)return;
#else
    if(++vsjob38.calls&(mb_device44?3u:31u))return;
#endif
    if((unsigned)sceKernelGetProcessTimeLow()-vsjob38.tick<vsjob38.limit)return;
    vs_give39(vsjob38.ui,0);
    vs_take39(vsjob38.task,1);
}
/* Explicit safe point between complete file transfers. Only the loader owns
   this stack, and the UI is asleep until we restore its saved guest trace. */
void mb_io_yield44(void){
    if(!vsjob38.running || vsjob38.blocking || vsjob38.thread<=0)return;
    unsigned used=(unsigned)sceKernelGetProcessTimeLow()-vsjob38.tick;
    if(used<vsjob38.limit){
        /* Estimate one more complete transfer using two safe points on
           this slice. Let small chunks use the normal handoff margin.
           Never charge another slice's sleep or throttle a requested skip. */
        unsigned prior=vsjob38.ioCheckpoint120;
        vsjob38.ioCheckpoint120=used;
        unsigned left=vsjob38.limit-used;
        if(!prior || mb_vs_skip84 || left>=2200u || used-prior<=left+300u)return;
    }
    vs_give39(vsjob38.ui,0);
    vs_take39(vsjob38.task,1);
}
/* The next ordered lane is the only work the loader can consume. Waiting
   briefly for it can save an entire frame, but leave the UI its measured
   draw time and reserve 1.2 ms for copying the lane and switching stacks.
   Cold retries, warm-up and the first unsampled frame keep the short poll. */
unsigned mb_io_timeout121(int retry){
    if(!vsjob38.running || vsjob38.blocking || vsjob38.thread<=0)return 1500u;
    unsigned used=(unsigned)sceKernelGetProcessTimeLow()-vsjob38.tick;
    if(used>=vsjob38.limit || vsjob38.limit-used<=1200u)return 1u;
    unsigned budget=vsjob38.limit-used-1200u;
    unsigned cap=(retry || !vsjob38.draw84 || vsjob38.slow54)?1500u:5000u;
    return budget<cap?budget:cap;
}
/* A private request is in flight. Lend the guest back immediately instead
   of sitting on a cold card read until the normal CPU quota expires. */
void mb_io_wait80(void){
    if(!vsjob38.running || vsjob38.blocking || vsjob38.thread<=0)return;
    vs_give39(vsjob38.ui,0);
    vs_take39(vsjob38.task,1);
}
uint32_t mb_queue38(X86Guest *g,uint32_t obj,uint32_t tid){
    const unsigned top=MB_STACK_TOP-0x100000u;
    if(obj!=0x550014 || RD32(g,0x55d1d0)!=8 || !RD32(g,0x7b08d0) ||
       !mb_span(g,top-0x100000,0x100000) || g->r[4]<top+0x20000u){
        uint32_t token=mb_battle_start(g,obj,tid);
#ifndef MB_JOB39_TEST
        if(!vsjob38.active && !vsjob38.running && !vs_loader38)
            warm_sync111(g,obj,token);
#endif
        return token;
    }
    if(vsjob38.active)vs_slice38(1);
    mb_vs_skip84=0;
    memset(&vsjob38,0,sizeof vsjob38);
    vs_loader38=&vsjob38.guest;
#ifdef MB_SE
    /* Invalidate old combat voices before the new VS music is queued. */
    extern void mb_voice_reset(void);
#ifdef MB_JOB39_TEST
    mb_voice_reset();
#else
    extern unsigned mb_early41;
    if(!mb_early41)mb_voice_reset();
#endif
#endif
    vsjob38.guest=*g;vsjob38.guest.r[4]=top;
    vsjob38.object=obj;vsjob38.active=1;
    int err=vs_open39();
    if(tid && mb_span(g,tid,4))WR32(g,tid,0x690u);
    fprintf(stderr,"[r65-stream] queued stage=%u thread=%d status=%08X\n",RD32(g,0x74fd98),vsjob38.thread,(unsigned)err);
    return 0x690u;
}
int mb_wait38(uint32_t handle,uint32_t ms){
    if(handle!=0x690u || !vsjob38.active || vsjob38.running)return -1;
    if(ms)vs_slice38(1);
    return vsjob38.active?258:0;
}
#else
uint32_t mb_queue38(X86Guest *g,uint32_t obj,uint32_t tid){return mb_battle_start(g,obj,tid);}
int mb_wait38(uint32_t handle,uint32_t ms){return -1;}
#endif

