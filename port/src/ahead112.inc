/* Single producer (battle loader, then the game thread) and one decoder.
 * Never lend the decoder a GPU pointer, guest pointer, stream or live file.
 * The only shared payloads are private copies in the bounded mailboxes.
 * The producer can always decode synchronously instead of waiting. */
#if defined(TRACK111) || defined(MB_AHEAD112_TEST)
#define AHEAD112 1
#ifndef MB_AHEAD112_TEST
#include <psp2/kernel/threadmgr/thread.h>
#include <psp2/kernel/threadmgr/semaphore.h>
#endif
enum { DEPTH112=10, FREE112=0, PENDING112, WORK112, DONE112 };
typedef struct {
    unsigned state,block,len,stamp;
    int uid113;
    Key50 key;
    unsigned char *buf;
} Lane112;
static Lane112 lanes112[DEPTH112];
static unsigned live112,clock112;
/* First visible blocks for heavy P_ARC HA6 attacks (320/312/332,
 * 346, 341, 133 and 129). These disjoint runs are expensive before a
 * sequential predictor has any history. Only enable for the verified
 * archive. All pixels come from the current match's data. */
static const unsigned short starts112[]={
    240,241,242,243,244, 538,539,540,541,542,543,544,
    434,435,436,437, 105,106, 596,597, 257,258,259,260,
    /* P_ARC.HA6 starting cels for actions 1-5,7-10 and 310. These
       strips use reclaimable cache space. Action 4 crosses blocks 16/17. */
    1,5,7,16,17,18,29,31,35,545,217
};
static unsigned char *opening112;
static unsigned nopen112,normal115;
enum { HOT113=24, STARTS113=sizeof starts112/sizeof *starts112 };
/* The game thread snapshots this after loader handoff. A match can
   already have returned its loan before writing the final report. */
static unsigned stats113[5];
void mb_cg_status113(unsigned out[5]){memcpy(out,stats113,sizeof stats113);}
static unsigned user113(void){
    SceKernelFreeMemorySizeInfo info={sizeof info};
    return sceKernelGetFreeMemorySize(&info)>=0 && info.size_user>0 ? (unsigned)info.size_user : 0;
}
static int decode_open113(Stream50 *s,unsigned k,unsigned char *to){
    if(k+1>=s->chunks || !s->data || !s->offsets || !pool50.bounce || s->released51)return 0;
    unsigned from=s->offsets[k]+4,sz=end115(s,k)-from;
    if(!sz || sz>WINDOW+512 || from>s->key.bytes || sz>s->key.bytes-from)return 0;
    copy115(pool50.bounce,s,from,sz);
    return decode50(pool50.bounce,sz,to,WINDOW);
}
static void open112(unsigned mask,unsigned available){
    if(opening112)return;
    for(unsigned j=0;j<MB_CG_SLOTS;j++){
        Stream50 *s=stream50+j;
        if(!(mask&(1u<<j)) || !s->data || !princess112(s) || s->released51)continue;
        if(available<(36u<<20)+WINDOW+4096){
            /* A partial actor takes the strips formerly used to preheat
               jabs. If the small bank cannot hold both, pin the ten
               ordinary starts separately, above the game and KO reserve. */
            unsigned bytes=10*WINDOW;
            if(s->packed115 && available>=(35u<<20)+bytes+4096 &&
               (opening112=malloc(bytes))){
                for(;normal115<10;normal115++)
                    if(!decode_open113(s,starts112[HOT113+normal115],opening112+normal115*WINDOW))break;
                stats113[3]=normal115;
            }
            return;
        }
        unsigned limit=(available-(36u<<20)-4096)/WINDOW;
        if(limit>HOT113)limit=HOT113;
        while(limit && !(opening112=malloc(limit*WINDOW)))limit/=2;
        for(unsigned i=0;i<limit;i++){
            if(!decode_open113(s,starts112[i],opening112+i*WINDOW))break;
            ++nopen112;
        }
        stats113[3]=nopen112;
        return;
    }
}
/* Warm the remaining verified attack starts after grow_windows111 and
   balance62 have settled. Never replace live contents or keep borrowed
   pointers. Protected ways become normal LRU entries on first use or
   after 4096 view accesses; trim/dispose still invalidate them normally. */
static int get(Atlas *,uint32_t,void *,uint32_t);
static void seed113(unsigned mask){
    for(unsigned j=0;j<MB_CG_SLOTS;j++){
        Stream50 *s=stream50+j;
        if(!(mask&(1u<<j)) || !princess112(s) || s->released51 || !atlases[j].file)continue;
        Atlas *a=atlases+j;
        WarmBank44 *w=warm44+j;
        unsigned ways=a->ways37+(w->windows45?w->n45:0);
        if(!a->win || !a->ways37 || ways<5 || ways>48 || a->stamp37>~0u-4096)continue;
        unsigned budget=ways/2;
        /* Bound file traffic even when this actor did not fit in RAM.
           A virtual CG may hold just one decompressed page at a time. */
        if(!s->data && budget>5)budget=5;
        /* Compressed streams may also reuse the existing GPU victim
           pages if *all* actors fit. Fill the end first (trim takes the
           front), keep at least 3/4 free, and use age zero so these yield
           before any normal victim. Decode in a free CPU way, not VRAM. */
        unsigned tail=victims49.count;
        unsigned extra=pool50.reuse111 && tail>=16 ? tail/4 : 0;
        /* A file-backed P_ARC cannot use the packed worker. Stage only
           the verified opening strips into empty shared slots during
           loading. Keep the 5 original action-320 strips in the primary
           cache and bound the additional reads to 11 x 96 KiB. */
        if(!s->data && !a->memory && tail>=16){
            extra=tail/4;
            if(extra>STARTS113-HOT113)extra=STARTS113-HOT113;
            while(tail && victims49.entries[tail-1].owner)--tail;
            if(extra>tail/4)extra=tail/4;
        }
        /* With a small shared tail, keep the common jabs in the
           primary CPU ways that survive a trim. Borrow at most as many
           ways as the tail can give back to action 320, so its five
           leading blocks still fit. Do not displace any live page. */
        unsigned normals=(!nopen112 && s->data)?(extra<5?extra:5):0;
        if(s->packed115 && !nopen112 && !normal115 && ways>=20){
            /* Keep common attacks beside the leading large effect.
               At least eight ordinary LRU slots remain unreserved. */
            normals=10;
            budget=ways-8;
            if(budget>22)budget=22;
        }
        if(normals>budget)normals=budget;
        for(unsigned step=nopen112;step<STARTS113 && (budget || extra);step++){
            unsigned i=step;
            if(step<normals)i=HOT113+step;
            else if(step<HOT113+normals)i=step-normals;
            if(!budget && i>=5 && i<HOT113)continue;
            if(!s->data && !budget && i<HOT113)continue;
            if(i>=HOT113 && i<HOT113+normal115)continue;
            unsigned k=starts112[i],slot=ways;
            int present=0;
            for(unsigned z=0;z<ways;z++){
                if(!a->len37[z]){if(slot==ways)slot=z;}
                else if(a->off37[z]==k*WINDOW)present=1;
            }
            if(present)continue;
            if(slot==ways)break;
            unsigned char *p=slot<a->ways37 ? a->win+slot*WINDOW : w->windows45+(slot-a->ways37)*WINDOW;
            unsigned char *base114=victims49.base;
            if(!budget && (!tail || tail>victims49.count || victims49.entries[tail-1].owner))break;
            if(s->data){
                if(s->packed115 && !end115(s,k))continue;
                if(!decode_open113(s,k,p))break;
            }else if(!get(a,k*WINDOW,p,WINDOW/2) ||
                     !get(a,k*WINDOW+WINDOW/2,p+WINDOW/2,WINDOW/2))break;
            if(budget){
                a->len37[slot]=WINDOW;
                a->off37[slot]=k*WINDOW;
                a->age37[slot]=a->stamp37+4096;
                --budget;
            }else{
                if(!base114 || victims49.base!=base114 || tail>victims49.count ||
                   victims49.entries[tail-1].owner)break;
                --tail;
                memcpy(victims49.base+tail*WINDOW,p,WINDOW);
                victims49.entries[tail].base=k*WINDOW;
                victims49.entries[tail].len=WINDOW;
                victims49.entries[tail].owner=j+1;
                victims49.entries[tail].age=0;
                --extra;
            }
            ++stats113[3];
        }
    }
}
static unsigned char *opening_block112(const Stream50 *s,unsigned k){
    if(normal115 && princess112(s))
        for(unsigned i=0;i<normal115;i++)if(starts112[HOT113+i]==k)return opening112+i*WINDOW;
    if(nopen112 && princess112(s))
        for(unsigned i=0;i<nopen112;i++)if(starts112[i]==k)return opening112+i*WINDOW;
    return NULL;
}
static int bell112=-1;
static inline unsigned state112(const Lane112 *p){
    return __atomic_load_n(&p->state,__ATOMIC_ACQUIRE);
}
static void drain112(void){
    static unsigned cursor;
    for(unsigned i=0;i<DEPTH112;i++){
        Lane112 *p=&lanes112[cursor];
        cursor=cursor+1==DEPTH112?0:cursor+1;
        unsigned expect=PENDING112;
        if(!__atomic_compare_exchange_n(&p->state,&expect,WORK112,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE))continue;
        int ok=decode50(p->buf+WINDOW,p->len,p->buf,WINDOW);
        __atomic_store_n(&p->state,ok?DONE112:FREE112,__ATOMIC_RELEASE);
    }
}
static int reader112(unsigned n,void *arg){
    (void)n;(void)arg;
    while(sceKernelWaitSema(bell112,1,NULL)>=0)drain112();
    return 0;
}
/* A cancelled job may finish one independent block. The producer collects
 * that last buffer on the next load. No joins, writes or waits on eviction. */
static void stop112(void){
    live112=0;
    free(opening112);opening112=NULL;nopen112=normal115=0;
    for(unsigned i=0;i<DEPTH112;i++){
        Lane112 *p=&lanes112[i];
        if(!p->buf)continue;
        unsigned expect=PENDING112;
        if(!__atomic_compare_exchange_n(&p->state,&expect,FREE112,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE)
           && expect==WORK112)continue;
        if(p->uid113>0)sceKernelFreeMemBlock(p->uid113);
        else free(p->buf);
        p->buf=NULL;p->uid113=0;
        __atomic_store_n(&p->state,FREE112,__ATOMIC_RELEASE);
    }
}
/* Private decoder lanes never alias an upload, application or LRU
   buffer. Try the user pool only for a small fallback when the libc
   budget cannot support the worker. Keep the OS margin plus 512 KiB. */
static int user_lane113(Lane112 *p){
#if defined(TRACK111) || defined(MB_AHEAD113_TEST)
    unsigned n=2*WINDOW+4096;
    if(user113()<(2u<<20)+(512u<<10)+n)return 0;
    int id=sceKernelAllocMemBlock("MBA_fx_lane",SCE_KERNEL_MEMBLOCK_TYPE_USER_RW,n,NULL);
    if(id<=0)return 0;
    void *base=NULL;
    if(sceKernelGetMemBlockBase(id,&base)<0 || !base){
        sceKernelFreeMemBlock(id);return 0;
    }
    p->uid113=id;p->buf=base;
    return 1;
#else
    (void)p;return 0;
#endif
}
static void start112(unsigned freeBytes){
    stop112();
    memset(stats113,0,sizeof stats113);
    stats113[0]=freeBytes;stats113[1]=user113();
    if(!pool50.loaded)return;
    unsigned limit=freeBytes>(36u<<20)+4096?(freeBytes-(36u<<20)-4096)/(2*WINDOW+512):0;
    for(unsigned j=0;j<DEPTH112;j++){
        Lane112 *p=lanes112+j;
        if(p->buf)continue;
        if(live112<limit)p->buf=malloc(2*WINDOW+512);
        if(!p->buf && (live112>=2 || !user_lane113(p)))break;
        ++live112;
    }
    if(live112<2){stats113[2]=(unsigned)-1;stop112();return;}
    stats113[2]=1;
    if(bell112>=0)return;
    int sem=sceKernelCreateSema("mb_fx_wake",0,0,1,NULL);
    if(sem<0){stats113[2]=(unsigned)-2;stop112();return;}
    bell112=sem;
    int thread=sceKernelCreateThread("mb_fx_decode",reader112,0x10000101,0x8000,0,0,NULL);
    if(thread<0 || sceKernelStartThread(thread,0,NULL)<0){
        stats113[2]=(unsigned)(thread<0?-3:-4);
        if(thread>=0)sceKernelDeleteThread(thread);
        sceKernelDeleteSema(sem);bell112=-1;stop112();
    }
}
static inline int same112(const Lane112 *p,const Stream50 *s,unsigned k){
    return p->block==k && !memcmp(&p->key,&s->key,sizeof p->key);
}
static int take112(const Stream50 *s,unsigned k,unsigned char *out){
    for(unsigned i=0;i<DEPTH112;i++){
        Lane112 *p=lanes112+i;
        if(state112(p)!=DONE112 || !same112(p,s,k))continue;
        memcpy(out,p->buf,WINDOW);
        __atomic_store_n(&p->state,FREE112,__ATOMIC_RELEASE);
        ++mb_samples111.ahead112;
        return 1;
    }
    return 0;
}
static int queue112(Stream50 *s,unsigned k){
    /* The final block can be shorter, preserve the original exact tail. */
    if(k+1>=s->chunks || !s->data || !s->offsets || opening_block112(s,k))return 0;
    unsigned from=s->offsets[k]+4,len=end115(s,k)-from;
    if(!len || len>WINDOW+512 || from<s->released51)return 0;
    Lane112 *pick=NULL;
    unsigned age=0;
    for(unsigned i=0;i<DEPTH112;i++){
        Lane112 *p=lanes112+i;
        unsigned state=state112(p);
        if(state!=FREE112 && same112(p,s,k))return 0;
        if(state==FREE112 && p->buf){pick=p;age=~0u;}
        else if(state==DONE112 && clock112-p->stamp>=age){
            pick=p;age=clock112-p->stamp;
        }
    }
    if(!pick)return 0;
    pick->key=s->key;pick->block=k;pick->len=len;pick->stamp=++clock112;
    copy115(pick->buf+WINDOW,s,from,len);
    __atomic_store_n(&pick->state,PENDING112,__ATOMIC_RELEASE);
    return 1;
}
static void plan112(Stream50 *s,unsigned k,unsigned count){
    unsigned added=0;
    /* Retain the nearest completed page across the next plan. */
    if(live112 && count>=live112)count=live112-1;
    for(unsigned i=0;i<count;i++)added+=queue112(s,k+i);
    if(added){
        /* A full binary semaphore means the consumer already has a wake. */
        sceKernelSignalSema(bell112,1);
        if(mb_timing88)mb_samples111.queued112+=added;
    }
}
/* Find the longest contiguous run of real raw BGRA strips (one row
 * header of separation is normal). Start the first few blocks at load,
 * regardless of which side or which mode owns that attack. */
static void prime112(unsigned mask){
    if(!live112 || nopen112)return;
    unsigned longest=0,first=0;
    Stream50 *pick=NULL;
    for(unsigned i=0;i<MB_CG_SLOTS;i++){
        Atlas *a=atlases+i;
        Stream50 *s=stream50+i;
        if(!(mask&(1u<<i)) || !s->data || !a->tiles)continue;
        unsigned from=0,end=0;
        for(unsigned j=1;j<=a->used;j++){
            const Tile *t=a->tiles+j;
            if(t->kind!=1)continue;
            if(!end || t->off<end || t->off-end>72)from=t->off;
            end=t->off+4*a->tile*a->tile*t->w*t->h;
            if(end-from>longest){longest=end-from;first=from;pick=s;}
        }
    }
    if(pick && longest>=4*WINDOW)plan112(pick,first/WINDOW,5);
}
#endif
