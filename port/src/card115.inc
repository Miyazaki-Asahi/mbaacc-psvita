/* Cold loader only. When the complete P_ARC archive doesn't fit, keep
 * independent, checked runs. Indexing stays in original CG strip numbers.
 * Two offsets per strip permit priority placement without relocating any
 * live data: high-priority runs survive a trim of the low end of the loan.
 * A gap is never a valid block. All misses use the original CG reader. */
#if defined(TILE_BANK48) && (defined(TRACK111) || defined(MB_AHEAD112_TEST))
typedef struct {unsigned first,count,from,bytes,hash;} Run115;
static const Run115 runs115[]={
#include "runs115.inc"
};
static int card115(pal_file *f,Stream50 *s,unsigned char *tail,unsigned left){
    enum { N115=sizeof runs115/sizeof runs115[0], ALIGN115=256u<<10 };
    if(!princess112(s) || victims49.base!=tail || s->data || left>=s->key.bytes)return 0;
    SceKernelFreeMemorySizeInfo info={sizeof info};
    unsigned floor=keep65(),room=0;
    /* Measured DAT only. Every large layer, the hard 16 MiB floor and
       another 4 MiB stay untouched. This block is first to yield to BG. */
    if(floor>=24u<<20 && floor<(48u<<20))floor-=4u<<20;
    if(sceKernelGetFreeMemorySize(&info)>=0 && info.size_cdram>0)room=(unsigned)info.size_cdram;
    pool50.room115=room;pool50.floor115=floor;
    unsigned want=room>floor?room-floor:0;
    unsigned need=(s->key.bytes-left+ALIGN115-1)&~(ALIGN115-1);
    if(want>need)want=need;
    want&=~(ALIGN115-1);
    int id=-1;
    void *ptr=NULL;
    while(want){
        id=sceKernelAllocMemBlock("MBA_actor",SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW,want,NULL);
        if(id>=0){
            if(sceKernelGetMemBlockBase(id,&ptr)>=0 && ptr)break;
            sceKernelFreeMemBlock(id);id=-1;ptr=NULL;
        }
        want=(want*3/4)&~(ALIGN115-1);
    }
    unsigned *index=NULL;
    unsigned char *extra=ptr;
    unsigned pos[N115],used=0,nr=0;
    for(unsigned j=0;j<N115;j++){
        const Run115 *r=runs115+j;
        pos[j]=~0u;
        if(r->bytes>left+want-used)continue;
        used+=r->bytes;pos[j]=used;++nr;
    }
    unsigned char *user=NULL,*heap=NULL;
    int block=-1;
    unsigned uj=N115,hj=N115,main=used,userStart=used,heapStart=used;
    if(!used)goto bad;
    /* Avoid leaving a near-complete set just short of its last runs.
       Keep two worker lanes, OS headroom and the entire shadow bank.
       The heap fallback is only for the low tier where KO won't fit in
       the first place, or above its normal reserve. No battle-time malloc. */
#if defined(TRACK111) || defined(MB_AHEAD113_TEST)
    if(used<s->key.bytes && sceKernelGetFreeMemorySize(&info)>=0 && info.size_user>0){
        for(unsigned j=0;j<N115;j++)if(pos[j]==~0u){
            unsigned n=(runs115[j].bytes+4095u)&~4095u;
            if(n>(2u<<20) || n+(3u<<20)>(unsigned)info.size_user)continue;
            block=sceKernelAllocMemBlock("MBA_strips",SCE_KERNEL_MEMBLOCK_TYPE_USER_RW,n,NULL);
            if(block<=0)break;
            void *mem=NULL;
            if(sceKernelGetMemBlockBase(block,&mem)<0 || !mem){sceKernelFreeMemBlock(block);break;}
            user=mem;uj=j;pos[j]=0;used+=runs115[j].bytes;++nr;
            break;
        }
    }
#endif
    heapStart=used;
    if(used<s->key.bytes && s->key.bytes-used<=(1280u<<10)){
#ifdef MB_AHEAD112_TEST
        unsigned avail=heap_probe111();
#else
        extern unsigned int _get_vita_heap_size(void);
        unsigned cap=_get_vita_heap_size(),busy=mallinfo().uordblks;
        unsigned avail=cap>busy?cap-busy:0;
#endif
        unsigned guard=avail<(34u<<20)?(32u<<20)+(512u<<10):(36u<<20);
        for(unsigned j=0;j<N115;j++)if(pos[j]==~0u && avail>=guard+runs115[j].bytes+32768u){
            heap=malloc(runs115[j].bytes);
            if(!heap)break;
            hj=j;pos[j]=0;used+=runs115[j].bytes;++nr;
            break;
        }
    }
    /* Each optional segment holds an entire run. No strip crosses one
       of these boundaries. Only the original GPU loan can split a strip. */
    unsigned loan=main>want?main-want:0;
    unsigned char *base=tail+(left-loan);
    index=calloc(2*s->chunks,sizeof *index);
    if(!index)goto bad;
    unsigned cursor=0;
    for(unsigned i=0;i<nr;i++){
        unsigned best=N115;
        for(unsigned j=0;j<N115;j++)
            if(pos[j]!=~0u && (best==N115 || runs115[j].from<runs115[best].from))best=j;
        if(best==N115)goto bad;
        const Run115 *r=runs115+best;
        if(r->first>=s->chunks || !r->count || r->count>s->chunks-r->first ||
           r->from<cursor || r->from>=s->key.bytes || r->bytes>s->key.bytes-r->from)goto bad;
        /* Read in ascending file order, regardless of memory placement.
           The normal loader checks the hash, every length, and cancellation
           after every yield. Publish nothing until the final run passes. */
        Stream50 part={0};
        part.key.off=s->key.off+r->from;
        part.key.bytes=r->bytes;part.key.hash=r->hash;part.chunks=r->count;
        unsigned at=main-pos[best],prefix=at<loan?loan-at:0;
        if(prefix>r->bytes)prefix=r->bytes;
        unsigned char *p=prefix?base+at:base;
        unsigned char *q=NULL;
        if(best==uj || best==hj){
            at=best==uj?userStart:heapStart;
            p=best==uj?user:heap;
            prefix=r->bytes;
        }else if(prefix<r->bytes)q=extra+(at+prefix-loan);
        if(!load_run115(f,&part,p,tail,prefix,q,!i || cursor!=r->from))goto bad;
        for(unsigned z=0;z<r->count;z++){
            index[r->first+z]=at+part.offsets[z];
            index[s->chunks+r->first+z]=at+part.offsets[z+1];
        }
        free(part.offsets);
        pos[best]=~0u;
        cursor=r->from+r->bytes;
    }
    s->data=base;s->loan65=loan;s->extra65=extra;s->uid65=id;
    s->user115=user;s->block115=block;s->userFrom115=userStart;
    s->heap115=heap;s->heapFrom115=heapStart;pool50.heap67+=used-heapStart;
    pool50.kept115=used;
    s->packed115=used;s->offsets=index;pool50.extra65+=want;
    return 1;
bad:
    free(index);free(heap);
    if(user)sceKernelFreeMemBlock(block);
    if(id>=0)sceKernelFreeMemBlock(id);
    return 0;
}
#endif
static inline unsigned end115(const Stream50 *s,unsigned k){
    return s->offsets[s->packed115?s->chunks+k:k+1];
}
static inline void copy115(unsigned char *out,const Stream50 *s,unsigned pos,unsigned n){
    if(s->packed115 && pos>=s->userFrom115){
        if(pos>=s->heapFrom115)memcpy(out,s->heap115+(pos-s->heapFrom115),n);
        else memcpy(out,s->user115+(pos-s->userFrom115),n);
    }else copy_parts65(out,s->data,s->loan65,s->extra65,pos,n);
}
