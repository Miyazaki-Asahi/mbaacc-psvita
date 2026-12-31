/* Optional preloaded CG strips. The 72-byte sprite rows, tile coordinates,
 * palette and alpha remain owned by the existing PC-script atlas. This is
 * only a second, lossless representation of the original CG pixel ranges.
 * Tail ownership is the existing fenced loan. Losing it must never leave a
 * pointer into GXM memory. No allocations or file reads on a packed hit. */
#if (defined(__vita__) && defined(__arm__)) || defined(MB_CG50_TEST)
#define ACTORS50 1
#ifdef MB_CG50_TEST
#define PATH50 "build/actors50.bin"
#else
#define PATH50 "ux0:data/mbaacc/actors50.bin"
#endif
typedef struct {uint32_t size,header,table,off,bytes,hash;} Key50;
typedef struct {
    Key50 key;
    unsigned chunks,*offsets;
    const unsigned char *data;
    unsigned char *shadow51;
    unsigned released51,saved51;
    /* Bytes [0,loan65) share the fenced uploader. The suffix, when
       present, has a separate unmapped CDRAM block owned by this atlas. */
    unsigned loan65;
    unsigned char *extra65;
    int uid65;
    unsigned saber66,large112;
    unsigned char *user115,*heap115;
    unsigned userFrom115,heapFrom115;
    int block115;
    unsigned packed115; /* bytes in the optional sparse layout, zero for dense */
    unsigned pad114; /* protected prefix in unused split-block alignment */
} Stream50;
static Stream50 stream50[MB_CG_SLOTS];
static struct {
    unsigned char *bounce;
    unsigned hits,bytes,loaded,reads,returned51,saved51,lost51,extra65,heap67,reuse111;
    unsigned room115,floor115,kept115;
} pool50;
/* Read by the GPU lender only on the initial borrow. */
unsigned mb_cg_hint50;
static unsigned hash36(const unsigned char *,unsigned);
static void release_extra65(Stream50 *s){
    if(s->extra65){
        if(s->uid65<0)free(s->extra65);
        else sceKernelFreeMemBlock(s->uid65);
    }
    if(s->user115)sceKernelFreeMemBlock(s->block115);
    free(s->heap115);
    s->user115=s->heap115=NULL;
    s->extra65=NULL;s->pad114=0;s->packed115=0;
}
static void forget50(unsigned j){
    release_extra65(stream50+j);
    free(stream50[j].offsets);
    memset(stream50+j,0,sizeof stream50[j]);
}
#if (defined(__vita__) && defined(__arm__)) || defined(MB_PERF66_TEST)
static void free_fx66(void);
#endif
#if defined(TRACK111) || defined(MB_AHEAD112_TEST)
static void stop112(void);
#endif
static void drop50(void){
#if defined(TRACK111) || defined(MB_AHEAD112_TEST)
    stop112();
#endif
#if (defined(__vita__) && defined(__arm__)) || defined(MB_PERF66_TEST)
    free_fx66();
#endif
    for(unsigned j=0;j<MB_CG_SLOTS;j++){
        Stream50 *s=stream50+j;
        if(s->shadow51)warm44[j].n45=warm44[j].bytes/WINDOW;
        s->shadow51=NULL;s->released51=s->saved51=0;
        free(s->offsets);s->offsets=NULL;s->data=NULL;
        release_extra65(s);s->loan65=0;
    }
    if(pool50.loaded){
        char msg[104];
        int n=snprintf(msg,sizeof msg,"[r65-actors] loaded=%u bytes=%u hits=%u raw_reads=%u\n",
            pool50.loaded,pool50.bytes,pool50.hits,pool50.reads);
        if(n>0 && n<(int)sizeof msg)mb_measure40(msg,n);
    }
    if(pool50.returned51){
        char msg[112];
        int n=snprintf(msg,sizeof msg,"[r65-trim] given=%u saved=%u lost=%u\n",
                       pool50.returned51,pool50.saved51,pool50.lost51);
        if(n>0 && n<(int)sizeof msg)mb_measure40(msg,n);
    }
    free(pool50.bounce);memset(&pool50,0,sizeof pool50);
}
static void key50(Atlas *a,const unsigned char *hdr,const unsigned char *table,unsigned start){
    if(a<atlases || a>=atlases+MB_CG_SLOTS)return;
    Stream50 *s=stream50+(a-atlases);
    s->key=(Key50){a->size,hash36(hdr,0x4f30),hash36(table,a->size-start),0,0,0};
    s->chunks=(start+WINDOW-1)/WINDOW;
}
static int exact50(pal_file *f,void *buf,unsigned bytes){
    while(bytes){
        size_t n=pal_read(buf,bytes,f);
        if(!n || n>bytes)return 0;
        buf=(unsigned char *)buf+n;bytes-=n;
    }
    return 1;
}
#include "perf66.inc"
static pal_file *directory50(unsigned mask){
    pal_file *f=pal_open(PATH50,"rb");
    if(!f)return NULL;
    uint32_t hdr[4];
    Key50 dir[128];
    if(!exact50(f,hdr,16) || memcmp(hdr,"ACG50B01",8) || !hdr[2] || hdr[2]>128 ||
       hdr[3]!=pal_size(f) || pal_seek(f,16,0)<0 || !exact50(f,dir,sizeof dir))goto fail;
    mb_cg_hint50=0;
    for(unsigned i=0;i<MB_CG_SLOTS;i++)if(mask&(1u<<i)){
        Stream50 *s=stream50+i;
        if(s->saber66)continue;
        s->key.bytes=0;
        if(!s->chunks || s->key.size!=atlases[i].size)continue;
        for(unsigned j=0;j<hdr[2];j++){
            const Key50 *q=dir+j;
            if(q->off<16+sizeof dir || q->off>=hdr[3] || q->bytes>hdr[3]-q->off ||
               q->bytes<5*s->chunks || memcmp(q,&s->key,12))continue;
            /* P_ARC alone is 28,378,766 compressed bytes. Request the
               usual capped loan and test the actual overflow at preload.
               Unsupported sizes keep the old raw-strip recovery path. */
            if(q->bytes>(32u<<20)){
                mb_cg_hint50+=24u<<20;
                break;
            }
            s->key=*q;mb_cg_hint50+=q->bytes;break;
        }
    }
    if(mb_cg_hint50 && (pool50.bounce=malloc(WINDOW+512)))return f;
fail:
    mb_cg_hint50=0;pal_close(f);return NULL;
}
/* Compact bounded LZ4 block decoder. Reject incomplete literals, matches
 * outside the current block and zero offsets before writing beyond a strip. */
#include "lz70.inc"
static int extend50(const unsigned char **p,const unsigned char *end,unsigned *n){
    unsigned b;
    do{
        if(*p==end || *n>WINDOW)return 0;
        b=*(*p)++;*n+=b;
    }while(b==255);
    return *n<=WINDOW;
}
static int decode50(const unsigned char *p,unsigned size,unsigned char *dst,unsigned bytes){
    const unsigned char *end=p+size;
    unsigned used=0;
    /* Short LZ4 tokens dominate the large battle effects. A full token
       reads <=50 bytes (2-byte header, 46 literals, LE16 offset), writes <=64
       bytes (46 literals + at most 18 match bytes). Use ordered unaligned
       word transfers, never LDM/STM, and leave the exact tail to C. */
    unsigned char *out=dst;
#if defined(__arm__) && defined(__thumb2__) && defined(__ARM_NEON)
    const unsigned char *last=size>=50?end-50:p;
    unsigned char *room=bytes>=64?dst+bytes-64:dst;
#endif
    for(;;){
#if defined(__arm__) && defined(__thumb2__) && defined(__ARM_NEON)
        /* Guard the complete burst. Max input is 2+46+2, max output
           46+18. Post-literal history must include the entire distance.
           Loads/stores of a repeated match are ordered by 4-byte groups
           at distances below 16. Wider matches can use vector transfers.
           Longer extensions and the exact tail remain in the C decoder. */
        unsigned tag111,n111,back111,tmp111,pos111;
        __asm__ volatile(
            "1: cmp %[p],%[last]\n\t"
            "bhs 9f\n\t"
            "cmp %[d],%[room]\n\t"
            "bhs 9f\n\t"
            "ldrb %[m],[%[p]]\n\t"
            "cmp %[m],#15\n\t"
            "bhs 5f\n\t"
            "ldrh %[b],[%[p],#1]\n\t"
            "sub %[t],%[d],%[base]\n\t"
            "cmp %[b],#4\n\t"
            "blo 9f\n\t"
            "cmp %[b],%[t]\n\t"
            "bhi 9f\n\t"
            "adds %[p],#3\n\t"
            "sub %[b],%[d],%[b]\n\t"
            "ldr %[t],[%[b]]\n\t"
            "str %[t],[%[d]]\n\t"
            "cmp %[m],#0\n\t"
            "bne 2f\n\t"
            "adds %[d],#4\n\t"
            "b 1b\n\t"
            "5: cmp %[m],#240\n\t"
            "bhs 6f\n\t"
            "lsrs %[n],%[m],#4\n\t"
            "add %[pos],%[p],%[n]\n\t"
            "ldrh %[b],[%[pos],#1]\n\t"
            "and %[m],%[m],#15\n\t"
            "cmp %[m],#15\n\t"
            "beq 9f\n\t"
            "cmp %[b],#4\n\t"
            "blo 9f\n\t"
            "sub %[t],%[d],%[base]\n\t"
            "add %[t],%[n]\n\t"
            "cmp %[b],%[t]\n\t"
            "bhi 9f\n\t"
            "adds %[p],#1\n\t"
            "vld1.8 {d0,d1},[%[p]]\n\t"
            "vst1.8 {d0,d1},[%[d]]\n\t"
            "add %[d],%[n]\n\t"
            "add %[p],%[pos],#3\n\t"
            "b 3f\n\t"
            /* One-byte extended literal, 15..46 bytes. */
            "6: ldrb %[n],[%[p],#1]\n\t"
            "and %[m],%[m],#15\n\t"
            "cmp %[n],#31\n\t"
            "bhi 9f\n\t"
            "cmp %[m],#15\n\t"
            "beq 9f\n\t"
            "adds %[n],#15\n\t"
            "add %[pos],%[p],%[n]\n\t"
            "ldrh %[b],[%[pos],#2]\n\t"
            "cmp %[b],#4\n\t"
            "blo 9f\n\t"
            "sub %[t],%[d],%[base]\n\t"
            "add %[t],%[n]\n\t"
            "cmp %[b],%[t]\n\t"
            "bhi 9f\n\t"
            "adds %[p],#2\n\t"
            "vld1.8 {d0-d3},[%[p]]!\n\t"
            "cmp %[n],#32\n\t"
            "bls 7f\n\t"
            "vld1.8 {d4,d5},[%[p]]\n\t"
            "add %[t],%[d],#32\n\t"
            "vst1.8 {d4,d5},[%[t]]\n\t"
            "7: vst1.8 {d0-d3},[%[d]]\n\t"
            "add %[d],%[n]\n\t"
            "add %[p],%[pos],#4\n\t"
            "3: cmp %[b],#16\n\t"
            "sub %[b],%[d],%[b]\n\t"
            "blo 8f\n\t"
            "vld1.8 {d0,d1},[%[b]]\n\t"
            "vst1.8 {d0,d1},[%[d]]\n\t"
            "cmp %[m],#12\n\t"
            "bls 4f\n\t"
            "b 10f\n\t"
            "8: ldr %[t],[%[b]]\n\t"
            "str %[t],[%[d]]\n\t"
            "cmp %[m],#0\n\t"
            "beq 4f\n\t"
            "2: ldr %[t],[%[b],#4]\n\t"
            "str %[t],[%[d],#4]\n\t"
            "cmp %[m],#4\n\t"
            "bls 4f\n\t"
            "ldr %[t],[%[b],#8]\n\t"
            "str %[t],[%[d],#8]\n\t"
            "cmp %[m],#8\n\t"
            "bls 4f\n\t"
            "ldr %[t],[%[b],#12]\n\t"
            "str %[t],[%[d],#12]\n\t"
            "cmp %[m],#12\n\t"
            "bls 4f\n\t"
            "10: ldrh %[t],[%[b],#16]\n\t"
            "strh %[t],[%[d],#16]\n\t"
            "4: add %[d],%[m]\n\t"
            "adds %[d],#4\n\t"
            "b 1b\n\t"
            "9:"
            :[p]"+&r"(p),[d]"+&r"(out),[m]"=&r"(tag111),[n]"=&r"(n111),[b]"=&r"(back111),
             [pos]"=&r"(pos111),[t]"=&r"(tmp111)
            :[last]"r"(last),[room]"r"(room),[base]"r"(dst):"d0","d1","d2","d3","d4","d5","memory","cc");
#endif
        used=(unsigned)(out-dst);
        if(p==end)return 0;
        unsigned tag=*p++,n=tag>>4;
        if(n==15 && !extend50(&p,end,&n))return 0;
        if(n>(unsigned)(end-p) || n>bytes-used)return 0;
        /* Vita variable-length memcpy and memset route through kernel
           veneers. Keep short tokens inline, including the very common
           zero-length literal. Wide writes stay inside the declared output
           block and only the first n bytes become valid history. */
        if(n){
            lz_literal70(dst+used,p,n,(unsigned)(end-p),bytes-used);
            used+=n;p+=n;
        }
        if(p==end)return used==bytes;
        if(end-p<2)return 0;
        unsigned back=p[0]+256u*p[1];p+=2;
        if(!back || back>used)return 0;
        n=(tag&15)+4;
        if(n==19 && !extend50(&p,end,&n))return 0;
        if(n>bytes-used)return 0;
        lz_match70(dst+used,back,n,bytes-used);
        out=dst+used+n;
    }
}
/* Offsets and compressed blocks can both cross the split. Never form
 * a pointer beyond either physical allocation, including a zero-byte
 * prefix. The CPU never reads a GXM-reclaimed prefix through this helper. */
static void copy_parts65(unsigned char *out,const unsigned char *base,unsigned prefix,
                         const unsigned char *extra,unsigned pos,unsigned n){
    unsigned first=pos<prefix?prefix-pos:0;
    if(first>n)first=n;
    if(first)memcpy(out,base+pos,first);
    if(n>first)memcpy(out+first,extra+(pos+first-prefix),n-first);
}
static int load_run115(pal_file *f,Stream50 *s,unsigned char *dst,unsigned char *tail,
                        unsigned prefix,unsigned char *extra,int seek){
    if(seek && pal_seek(f,s->key.off,0)<0)return 0;
    unsigned *offsets=malloc((s->chunks+1)*sizeof(unsigned));
    if(!offsets)return 0;
    unsigned h=2166136261u,done=0,bytes=s->key.bytes,i=0,off=0;
#if (defined(__vita__) && defined(__arm__)) || defined(MB_PIPE80_TEST)
    extern int mb_stream80(pal_file *,unsigned,unsigned char *,unsigned,unsigned char *,
                           unsigned *,unsigned char **,unsigned char *);
    int loaded=mb_stream80(f,bytes,dst,prefix,extra,&h,&victims49.base,tail);
    if(loaded>=0){
        if((unsigned)loaded!=bytes || victims49.base!=tail)goto bad;
        done=bytes;
    }
#endif
    while(done<bytes){
        /* pal_read may yield internally above 64 KiB. Keep this read
           atomic with respect to returning the loan and its bounce
           buffer, then yield explicitly and re-check ownership below. */
        unsigned n=bytes-done;if(n>65536u)n=65536u;
        if(!exact50(f,pool50.bounce,n) || victims49.base!=tail)goto bad;
        for(unsigned j=0;j<n;j++)h=(h^pool50.bounce[j])*16777619u;
        unsigned first=done<prefix?prefix-done:0;
        if(first>n)first=n;
        if(first)memcpy(dst+done,pool50.bounce,first);
        if(n>first)memcpy(extra+(done+first-prefix),pool50.bounce+first,n-first);
        done+=n;
        mb_io_yield44();
        if(victims49.base!=tail)goto bad;
    }
    if(h!=s->key.hash)goto bad;
    for(;i<s->chunks;i++){
        if(bytes-off<5)goto bad;
        unsigned n;
        copy_parts65((unsigned char *)&n,dst,prefix,extra,off,4);
        if(!n || n>WINDOW+512 || n>bytes-off-4)goto bad;
        offsets[i]=off;off+=4+n;
    }
    if(off!=bytes)goto bad;
    offsets[i]=off;s->offsets=offsets;s->data=dst;
    s->loan65=prefix;s->extra65=extra;
    return 1;
bad:
    free(offsets);return 0;
}
static int load_parts65(pal_file *f,Stream50 *s,unsigned char *dst,unsigned char *tail,
                        unsigned prefix,unsigned char *extra){
    return load_run115(f,s,dst,tail,prefix,extra,1);
}
static int load50(pal_file *f,Stream50 *s,unsigned char *dst,unsigned char *tail){
    return load_parts65(f,s,dst,tail,s->key.bytes,NULL);
}
/* The VS worker has finished reading this DAT but the stage atlas is
 * not installed yet. Count every distinct row eligible for bg_surface47,
 * including hidden animations. Never shrink the 16 MiB safety floor or
 * the additional 8 MiB reserved for other surfaces. Use the full 24 MiB
 * stage budget for unknown, malformed, missing or mismatched DATs. */
#ifdef TILE_BANK48
/* When a large stage DAT does not fit in the guest heap, only the
 * header and descriptor survive in guest memory. Before the GPU loan,
 * read the same 16-byte dimension records that keep65 would see for a
 * contiguous DAT. No allocation on a battle tick. Only publish a budget
 * after all rows and the original file size have been verified. */
#if (defined(__vita__) && defined(__arm__)) || defined(MB_CG65_TEST)
static struct {unsigned dat,stage,reserve;} split76;
/* Synchronous battle loading (attract and retries) also publishes the
   matching DAT before warm_sync111. Recheck scene and identity after I/O. */
static inline int princess112(const Stream50 *s);
static int warm_scene115(X86Guest *g){
    unsigned scene=RD32(g,0x55d1d0);
    if(scene==8)return 1;
    if(scene==13 || scene==1){
        for(unsigned i=0;i<MB_CG_SLOTS;i++)if(princess112(stream50+i))return 1;
    }
    return 0;
}
static void measure_split76(void){
    extern X86Guest *g_valid_guest;
    extern uint32_t hle_heap_size(uint32_t);
    X86Guest *g=g_valid_guest;
    split76.reserve=0;
    if(mb_cg_hint50<=(24u<<20) || !g || !warm_scene115(g))return;
    unsigned stage=RD32(g,0x74fd98);
    if(!stage || stage!=RD32(g,0x54ce90))return;
    unsigned dat=RD32(g,0x767198),n=dat?hle_heap_size(dat):0;
    const unsigned char *p=n>=36 && n<=(32u<<20)?mb_span(g,dat,n):NULL;
    if(!p || memcmp(p,"bgmake",6) || le(p+32)!=0x4f30)return;
    unsigned start=le(p+28);
    if(start<36 || start>n || n-start<0x4f30+16384+332)return;
    const unsigned char *b=p+start,*desc=b+0x4f30+16384;
    if(le(desc)!=0x3947424du || le(desc+4)!=start || !desc[12] || desc[331] ||
       memcmp(b,"BMP Cutter3",11))return;
    unsigned bytes=le(desc+8),table=le(b+0x4f24),sum=0,count=0;
    if(bytes>(32u<<20)-start || table<0x4f30 || table>=bytes ||
       (bytes-table)%24 || bytes-table>=65535u*24)return;
    pal_file *file=pal_open((const char*)desc+12,"rb");
    if(!file)return;
    if(pal_size(file)!=(int64_t)start+bytes+16384)goto done;
    for(unsigned i=0;i<3000;i++){
        unsigned off=le(b+0x2044+4*i);
        if(off==~0u)continue;
        unsigned char r[16];
        if(off<0x4f30 || off>table || table-off<72 || ++count>128 ||
           pal_seek(file,start+off+48,0)<0 || !exact50(file,r,sizeof r))goto done;
        unsigned w=le(r+8)-le(r)+1,h=le(r+12)-le(r+4)+1;
        if(!w || !h || w>2048 || h>2048)goto done;
        unsigned size=4*w*h;
        if(!(w&7u) && size>=(512u<<10)){
            sum+=(size+0x3ffffu)&~0x3ffffu;
            if(sum>=(24u<<20))goto done;
        }
        if(!(count&3u)){
            mb_io_yield44();
            if(!warm_scene115(g) || RD32(g,0x767198)!=dat ||
               RD32(g,0x54ce90)!=stage || hle_heap_size(dat)!=n)goto done;
        }
    }
    if(count){
        split76.dat=dat;
        split76.stage=stage;
        split76.reserve=(24u<<20)+sum;
    }
done:
    pal_close(file);
}
#endif
static unsigned keep65(void){
#if (defined(__vita__) && defined(__arm__)) || defined(MB_CG65_TEST)
    extern X86Guest *g_valid_guest;
    extern uint32_t hle_heap_size(uint32_t);
    X86Guest *g=g_valid_guest;
    if(!g || !warm_scene115(g) || !RD32(g,0x74fd98) ||
       RD32(g,0x74fd98)!=RD32(g,0x54ce90))return BANK_KEEP48;
    unsigned dat=RD32(g,0x767198),n=dat?hle_heap_size(dat):0;
    const unsigned char *p=n>=36 && n<=(32u<<20)?mb_span(g,dat,n):NULL;
    if(!p || memcmp(p,"bgmake",6))return BANK_KEEP48;
    unsigned start=le(p+28),bytes=le(p+32);
    if(bytes==0x4f30 && split76.reserve && split76.dat==dat &&
       split76.stage==RD32(g,0x74fd98))return split76.reserve;
    if(start<36 || start>n || bytes<=0x4f30 || bytes>n-start ||
       n-start-bytes<16384)return BANK_KEEP48;
    const unsigned char *b=p+start;
    unsigned table=le(b+0x4f24),sum=0,count=0;
    if(memcmp(b,"BMP Cutter3",11) || table<0x4f30 || table>=bytes)return BANK_KEEP48;
    for(unsigned i=0;i<3000;i++){
        unsigned off=le(b+0x2044+4*i);
        if(off==~0u)continue;
        if(off<0x4f30 || off>table || table-off<72)return BANK_KEEP48;
        const unsigned char *r=b+off;
        unsigned w=le(r+56)-le(r+48)+1,h=le(r+60)-le(r+52)+1;
        if(!w || !h || w>2048 || h>2048)return BANK_KEEP48;
        ++count;
        unsigned size=4*w*h;
        if((w&7u) || size<(512u<<10))continue;
        sum+=(size+0x3ffffu)&~0x3ffffu;
        if(sum>=(24u<<20))return BANK_KEEP48;
    }
    if(count)return (24u<<20)+sum;
#endif
    return BANK_KEEP48;
}
#endif
/* A stage request wins under CDRAM fragmentation or memory pressure.
 * Split streams occupy the bottom of the loan. When their unmapped
 * blocks are released, turn that prefix back into a raw strip cache,
 * leaving all complete packed streams at the top intact. */
static int shed65(void){
#ifdef FX_CDRAM71
    /* Release the optional KO cache before any actor on fragmentation. */
    if(fx66.block){free_fx66();return 1;}
#endif
    unsigned char *edge=NULL;
    int freed=0;
    if(!victims49.base || !victims49.owners)return 0;
    for(unsigned i=0;i<MB_CG_SLOTS;i++){
        Stream50 *s=stream50+i;
        if(!s->extra65 || s->uid65<0)continue;
        if(s->loan65 && s->data)edge=(unsigned char *)s->data+s->loan65;
        if(s->shadow51)warm44[i].n45=warm44[i].bytes/WINDOW;
        s->shadow51=NULL;s->released51=s->saved51=0;
        free(s->offsets);s->offsets=NULL;s->data=NULL;
        release_extra65(s);s->loan65=0;freed=1;
    }
    if(edge && edge>victims49.base){
        unsigned count=(unsigned)(edge-victims49.base)/WINDOW;
        if(count>MAX49)count=MAX49;
        memset(victims49.entries,0,sizeof victims49.entries);
        victims49.count=count;
    }
    return freed;
}
/* Only on the loader and only for a whole validated archive.
 * Until all reads, yields, bounds and hash checks succeed the optional
 * block is local. A lost loan cannot expose half a stream to a draw. */
/* The last large stream need not be abandoned if only its high end
 * misses the GPU lender. Bound combined heap residency, preserve the
 * stage/FX allowance and keep the same loader cancellation checks. */
static int suffix112(pal_file *f,Stream50 *s,unsigned char *tail,unsigned left){
#if defined(TRACK111) || defined(MB_AHEAD112_TEST)
    if(s->key.bytes<=left || left<2*WINDOW || pool50.heap67>=(24u<<20))return 0;
    unsigned n=s->key.bytes-left;
    if(n>(24u<<20)-pool50.heap67)return 0;
#ifdef MB_AHEAD112_TEST
    unsigned room=heap_probe111();
#else
    extern unsigned int _get_vita_heap_size(void);
    unsigned cap=_get_vita_heap_size(),used=mallinfo().uordblks;
    unsigned room=cap>used?cap-used:0;
#endif
    if(room<n+(37u<<20))return 0;
    unsigned char *ram=malloc(n);
    if(!ram)return 0;
    if(!load_parts65(f,s,tail,tail,left,ram)){free(ram);return 0;}
    s->uid65=-1;pool50.heap67+=n;return 1;
#else
    (void)f;(void)s;(void)tail;(void)left;return 0;
#endif
}
static inline int princess112(const Stream50 *s){
    return s->key.size==66474356u && s->key.header==3892652888u &&
           s->key.table==2736516513u && s->key.bytes==28378766u &&
           s->key.hash==0xa03f99abu && s->chunks==673;
}
static int overflow65(pal_file *f,Stream50 *s,unsigned char *tail,unsigned left,unsigned reserve){
    const unsigned final112=reserve!=0;
#ifdef TILE_BANK48
    if(s->key.bytes<=left)return 0;
    unsigned need=(s->key.bytes-left+0x3ffffu)&~0x3ffffu;
    SceKernelFreeMemorySizeInfo info={sizeof info};
    if(sceKernelGetFreeMemorySize(&info)<0 || info.size_cdram<0)return 0;
    unsigned floor=keep65(),room=(unsigned)info.size_cdram;
    unsigned regular114=0;
#if (defined(__vita__) && defined(__arm__)) || defined(MB_CG65_TEST)
    /* The measured split-stage budget includes 8 MiB above the hard
       floor. R75 already permits the last revocable stream to borrow
       4 MiB there. Use that same ceiling when the stream fits but GXM
       would reclaim the jabs and dashes at its front. With an unknown
       stage, retain the original reserve. Never grow a live allocation. */
    if(final112 && split76.reserve==floor && floor>=24u<<20 &&
       princess112(s) && room>=floor-(4u<<20)+need){
        regular114=room>floor+need ? room-floor-need : 0;
        floor-=4u<<20;
    }
#endif
    if(room<floor+need){
#if (defined(__vita__) && defined(__arm__)) || defined(MB_CG65_TEST)
        /* R75 P_ARC plus SION with a compact BG59 DAT can be less than
           4 MiB short after the heap spill attempt. Only this revocable
           CDRAM cache may borrow half of the discretionary 8 MiB. Keep
           all measured large layers, 4 MiB of slack and the 16 MiB hard
           floor. A stage allocation still takes priority via shed65. */
        if(!split76.reserve || split76.reserve!=floor ||
           room<(floor-(4u<<20))+need)return final112 && suffix112(f,s,tail,left);
        floor-=4u<<20;
        reserve=0;
#else
        return final112 && suffix112(f,s,tail,left);
#endif
    }
    /* R67 BG56 returned 53 strips to GXM, displacing 1,277,952 bytes
       past the 40-way bank. Leave the low end available for that return
       while loading the last split archive. Round down to a multiple of
       both 96 KiB (strip) and 256 KiB (CDRAM block). Keep the original
       stage budget and at least one strip in the shared prefix. */
    unsigned spare=room-floor-need;
    if(reserve>spare)reserve=spare;
    if(left<=WINDOW)reserve=0;
    else if(reserve>left-WINDOW)reserve=left-WINDOW;
    reserve=reserve/(8*WINDOW)*(8*WINDOW);
    int id=sceKernelAllocMemBlock("MBA_actor",SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW,need+reserve,NULL);
    /* A fragmented device may only fit the former smaller loan. */
    regular114=regular114/(8*WINDOW)*(8*WINDOW);
    if(id<0 && regular114 && regular114<reserve){
        reserve=regular114;
        id=sceKernelAllocMemBlock("MBA_actor",SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW,need+reserve,NULL);
    }
    if(id<0 && reserve){
        reserve=0;
        id=sceKernelAllocMemBlock("MBA_actor",SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW,need,NULL);
    }
    if(id<0)return final112 && suffix112(f,s,tail,left);
    void *p=NULL;
    if(sceKernelGetMemBlockBase(id,&p)<0 || !p ||
       !load_parts65(f,s,tail+reserve,tail,left-reserve,p)){
        sceKernelFreeMemBlock(id);return 0;
    }
    s->uid65=id;pool50.extra65+=need+reserve;
#if defined(TRACK111) || defined(MB_AHEAD112_TEST)
    /* The split suffix was rounded up to a 256 KiB CDRAM boundary.
       After validation, mirror the front into those otherwise unused
       bytes while the loader still owns both regions. This also avoids
       copying that range on the live frame that returns it to GXM. */
    if(princess112(s) && s->loan65 && s->loan65<s->key.bytes){
        unsigned filled=s->key.bytes-s->loan65,allocated=need+reserve;
        if(filled<allocated && allocated-filled<(256u<<10)){
            unsigned pad=allocated-filled;
            if(pad>s->loan65)pad=s->loan65;
            memcpy(s->extra65+filled,s->data,pad);
            s->pad114=pad;
        }
    }
#endif
    return 1;
#else
    (void)f;(void)s;(void)tail;(void)left;(void)reserve;
    return 0;
#endif
}
/* BG59 with Saber and P_ARC needs more compressed storage than the loan
 * plus the CDRAM left after reserving every map layer. A small complete
 * archive may live in the separately reserved libc arena. No stage
 * reservations are touched. Keep 32 MiB for the game and 4 MiB for FX.
 * Allocation failure leaves the original priority and raw fallback intact. */
#if (defined(__vita__) && defined(__arm__)) || defined(MB_SPILL67_TEST)
static unsigned char *spare67(unsigned mask,unsigned left,unsigned n){
    enum { MAX67=20u<<20, MARGIN67=36u<<20 };
    if(n>left || n>MAX67-pool50.heap67)return NULL;
    unsigned pending=n;
    for(unsigned i=0;i<MB_CG_SLOTS;i++)if(mask&(1u<<i))pending+=stream50[i].key.bytes;
    if(pending<=left)return NULL;
    SceKernelFreeMemorySizeInfo info={sizeof info};
    if(sceKernelGetFreeMemorySize(&info)<0 || info.size_cdram<0)return NULL;
    unsigned keep=keep65(),room=(unsigned)info.size_cdram;
    if(room<keep || pending-left<=room-keep || pending-left-(room-keep)>MAX67-pool50.heap67)return NULL;
#ifdef MB_SPILL67_TEST
    extern unsigned spare_test67(void);
    unsigned available=spare_test67();
#else
    extern unsigned int _get_vita_heap_size(void);
    size_t size=_get_vita_heap_size(),used=(size_t)mallinfo().uordblks;
    unsigned available=used<size?(unsigned)(size-used):0;
#endif
    if(available<MARGIN67+n)return NULL;
    return malloc(n);
}
#endif
#include "card115.inc"
/* Only defer a dense, already budgeted atlas that ends the pack scan.
 * For example V_SION -> EFFECT -> P_ARC would rewind by 196 MB. Keep
 * the same location in the fenced loan, even if P_ARC uses a split or
 * sparse layout. No new allocation, second file handle or worker. */
static int last116(unsigned mask,const Stream50 *s){
    int earlier=0;
    for(unsigned i=0;i<MB_CG_SLOTS;i++)if(mask&(1u<<i)){
        const Stream50 *other=stream50+i;
        if(!other->key.bytes || other->saber66)continue;
        if(other->key.off>=s->key.off)return 0;
        earlier=1;
    }
    return earlier;
}
/* Fill smallest complete atlases first. Any unused portion remains
 * available to the R49 cache. Check ownership after every loader yield. */
static void preload50(pal_file *f,pal_file *local,unsigned mask,unsigned bytes){
    unsigned char *tail=victims49.base;
    unsigned left=bytes,heldAt=0;
    Stream50 *held=NULL;
    while(mask && victims49.base==tail){
        unsigned best=MB_CG_SLOTS,n=~0u;
        for(unsigned i=0;i<MB_CG_SLOTS;i++)if(mask&(1u<<i)){
            Stream50 *s=stream50+i;
            if(s->key.bytes && s->key.bytes<=n){best=i;n=s->key.bytes;}
        }
        if(best==MB_CG_SLOTS)break;
        mask&=~(1u<<best);
        Stream50 *s=stream50+best;
        pal_file *source=s->saber66?local:f;
        if(!source)continue;
#if (defined(__vita__) && defined(__arm__)) || defined(MB_SPILL67_TEST)
        unsigned char *ram=spare67(mask,left,n);
        if(ram){
            if(!load_parts65(source,s,ram,tail,0,ram)){free(ram);continue;}
            s->uid65=-1;pool50.heap67+=n;
        }else
#endif
        if(!held && !s->saber66 && n<=left && last116(mask,s)){
            held=s;
            heldAt=(left-=n);
            continue;
        }else if(!(n<=left?load50(source,s,tail+left-n,tail):overflow65(source,s,tail,left,mask?0:64*WINDOW))){
#if defined(TILE_BANK48) && (defined(TRACK111) || defined(MB_AHEAD112_TEST))
            if(!card115(source,s,tail,left))continue;
            n=s->packed115;
#else
            continue;
#endif
        }
        ++pool50.loaded;pool50.bytes+=n;left-=s->loan65;
    }
    if(held && victims49.base==tail){
        if(load50(f,held,tail+heldAt,tail)){
            ++pool50.loaded;pool50.bytes+=held->key.bytes;
        }else if(victims49.base==tail && heldAt==left){
            /* Only return a failed reservation contiguous with free space.
               The raw CG fallback remains valid even with a hole. */
            left+=held->key.bytes;
        }
    }
    if(f)pal_close(f);
    if(local)pal_close(local);
    if(victims49.base!=tail)return;
    victims49.count=left/WINDOW;
    if(victims49.count>MAX49)victims49.count=MAX49;
    if(!pool50.loaded){free(pool50.bounce);pool50.bounce=NULL;}
    char msg[112];
    int n=snprintf(msg,sizeof msg,"[r65-actors] resident=%u bytes=%u strips=%u extra=%u heap=%u\n",
        pool50.loaded,pool50.bytes,victims49.count,pool50.extra65,pool50.heap67);
    if(n>0 && n<(int)sizeof msg)mb_measure40(msg,n);
}
/* Reclaim only the prefix needed for the current GXM submission. The
 * source remains the original CG. Preserve the affected compressed bytes
 * in spare normal-RAM ways belonging to that same actor if space allows.
 * A displaced block with no spare way simply misses and reads its CG. */
unsigned mb_cg_trim51(unsigned char *base,unsigned loan,unsigned need){
    if(!base || base!=victims49.base || !need || need>=loan || !victims49.owners)return 0;
    unsigned give=((need+WINDOW-1)/WINDOW)*WINDOW;
    if(give>=loan || loan-give<2*WINDOW)return 0;
    unsigned char *edge=base+give;
    unsigned cut=give/WINDOW;
    if(cut>victims49.count)cut=victims49.count;
    victims49.count-=cut;
    if(victims49.count)memmove(victims49.entries,victims49.entries+cut,
                              victims49.count*sizeof(victims49.entries[0]));
    unsigned saved=0,lost=0;
    for(unsigned i=0;i<MB_CG_SLOTS;i++){
        Stream50 *s=stream50+i;
        if(!s->data || !s->loan65 || edge<=s->data)continue;
        unsigned stop=(unsigned)(edge-s->data);
        if(stop>s->loan65)stop=s->loan65;
        if(stop<=s->released51)continue;
        if(!s->released51 && warm44[i].n45 && warm44[i].windows45){
            /* The five base ways are independent allocations. Retire all
               supplemental ways before using that area for packed bytes. */
            unsigned first=atlases[i].ways37,n=warm44[i].n45;
            for(unsigned k=first;k<first+n;k++){
                atlases[i].len37[k]=0;atlases[i].age37[k]=0;
            }
            warm44[i].n45=0;
            s->shadow51=warm44[i].windows45;
        }
        unsigned cap=s->pad114+(s->shadow51?warm44[i].bytes:0);
        unsigned limit=stop<cap?stop:cap;
        if(limit>s->saved51){
            unsigned start=s->saved51>s->pad114?s->saved51:s->pad114;
            if(limit>start)
                memcpy(s->shadow51+(start-s->pad114),s->data+start,limit-start);
            saved+=limit-s->saved51;
            s->saved51=limit;
        }
        if(stop>cap)lost+=stop-(cap>s->released51?cap:s->released51);
        s->released51=stop;
    }
    victims49.base=edge;
#ifdef TRACK111
    if(mb_timing88)mb_samples111.lost+=lost;
#endif
    pool50.returned51+=give;pool50.saved51+=saved;pool50.lost51+=lost;
    return give;
}
#include "ahead112.inc"
static int inflate50(Stream50 *s,unsigned base,unsigned char *out,unsigned n){
    unsigned k=base/WINDOW;
    if(k>=s->chunks)return 0;
#ifdef AHEAD112
    if((live112 || nopen112) && mb_timing88 && n==WINDOW){
        unsigned char *cached112=opening_block112(s,k);
        int done=cached112!=NULL;
        if(done){memcpy(out,cached112,n);++mb_samples111.ahead112;++stats113[4];}
        else if(live112)done=take112(s,k,out);
        if(live112 && s->large112 && s->data && k+2<s->chunks){
            /* Give the worker a lead while this thread handles the first
               cold blocks. Stay entirely inside the registered loan. */
            plan112(s,k+2,4);
        }
        if(done){++pool50.hits;return 1;}
    }
#endif
    unsigned p=s->offsets[k]+4,len=end115(s,k)-p;
    if(!len || len>WINDOW+512)return 0;
    unsigned first=0;
    if(p<s->released51){
        first=s->released51-p;
        if(first>len)first=len;
        if(p+first>s->saved51)return 0;
        if(s->pad114)
            copy_parts65(pool50.bounce,s->extra65+(s->key.bytes-s->loan65),
                         s->pad114,s->shadow51,p,first);
        else memcpy(pool50.bounce,s->shadow51+p,first);
    }
    if(first<len)copy115(pool50.bounce+first,s,p+first,len-first);
#ifdef TRACK111
    unsigned start=mb_timing88?(unsigned)sceKernelGetProcessTimeLow():0;
#endif
    if(!decode50(pool50.bounce,len,out,n)){s->data=NULL;return 0;}
#ifdef TRACK111
    if(start)count111(&mb_samples111.decoded,&mb_samples111.decode_us,&mb_samples111.decode_peak,start);
#endif
    ++pool50.hits;return 1;
}
/* The file-backed fallback shares the exact checked decoder with loaded strips. */
int mb_unpack_cg83(const unsigned char *src,unsigned n,unsigned char *dst,unsigned size){
    return n && n<=WINDOW+512 && size && size<=WINDOW && decode50(src,n,dst,size);
}
#endif
