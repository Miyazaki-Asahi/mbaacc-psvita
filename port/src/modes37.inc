/* Bundle small, read-only ext files in one stream to avoid costly
 * directory walks. The folder number is part of the key. */
#if defined(__vita__) || defined(MB_FAST_TEST)
typedef struct {char key[52];uint32_t pos,size,sum;} Record37;
static pal_file *file37;
static Record37 *index37;
static unsigned count37;
/* The original header, record offsets and boot sequence through LOGO00
 * are still in place. Only the random-access suffix is block-compressed.
 * Keep the same 64 KiB scratch area as the original streaming window. */
#include "banklz83.inc"
enum { COLD_END83=12245987, FILE_END83=97989022, ART83=FILE_END83-COLD_END83,
       COUNT83=(ART83+BANK_PAGE81-1)/BANK_PAGE81, FIRST83=32+8*COUNT83 };
static unsigned char window37[BANK_PAGE81*2];
static BankEntry81 *index83;
static unsigned cursor83,cache83;
static int openModes83(int64_t bytes){
    unsigned header[8];
    if(bytes<=COLD_END83+FIRST83 || bytes>=FILE_END83 ||
       pal_seek(file37,COLD_END83,0)<0 || pal_read(header,32,file37)!=32 ||
       memcmp(header,"BKLZ4081",8) || memcmp(header+2,"\211PNG\r\n\032\n",8) ||
       header[4]!=ART83 || header[5]!=ART83 || header[6]!=bytes-COLD_END83)return 0;
    unsigned n=sizeof(BankEntry81)*COUNT83,pos=FIRST83;
    index83=malloc(n);
    if(!index83 || pal_read(index83,n,file37)!=n || checkBank81(index83,n)!=header[7])return 0;
    for(unsigned j=0;j<COUNT83;j++){
        unsigned end=index83[j].end;
        if(end<=pos || end-pos>BANK_PAGE81 || end-pos>ART83-j*BANK_PAGE81)return 0;
        pos=end;
    }
    cursor83=COLD_END83+FIRST83;cache83=~0u;
    return pos==header[6];
}
static int span83(unsigned pos,unsigned n,unsigned char *out){
    if((cursor83!=pos && pal_seek(file37,pos,0)<0) || pal_read(out,n,file37)!=n){
        cursor83=~0u;return 0;
    }
    cursor83=pos+n;return 1;
}
static int slice83(unsigned pos,unsigned n,unsigned char *out){
    if(pos>FILE_END83 || n>FILE_END83-pos)return 0;
    if(pos<COLD_END83)return n<=COLD_END83-pos && span83(pos,n,out);
    pos-=COLD_END83;
    unsigned char *plain=window37+BANK_PAGE81;
    while(n){
        unsigned j=pos/BANK_PAGE81,skip=pos%BANK_PAGE81,bytes=ART83-j*BANK_PAGE81;
        if(bytes>BANK_PAGE81)bytes=BANK_PAGE81;
        unsigned take=bytes-skip;
        if(take>n)take=n;
        if(j!=cache83){
            unsigned off=j?index83[j-1].end:FIRST83,len=index83[j].end-off;
            /* Whole aligned pages can stream straight to the destination.
               Keep the previous cached partial page valid in this case. */
            unsigned char *dst=take==bytes?out:plain;
            if(dst==plain)cache83=~0u;
            unsigned char *block=len==bytes?dst:window37;
            if(!span83(COLD_END83+off,len,block) || checkBank81(block,len)!=index83[j].hash)return 0;
            if(len!=bytes && !bankLZ81(block,len,dst,bytes))return 0;
            if(dst==plain)cache83=j;
        }
        if(j==cache83)memcpy(out,plain+skip,take);
        n-=take;pos+=take;out+=take;
    }
    return 1;
}


/* Small entries are contiguous in the recorded cold-start order. Keep just
 * one 64 KiB window, and bypass it on large texture reads. */
static unsigned bytes52;
static int slice52(unsigned pos,unsigned n,unsigned char *p){
    if(index83)return slice83(pos,n,p);
    unsigned char *window=window37;
    static unsigned at,used;
    if(n>24576)return pal_seek(file37,pos,0)>=0 && pal_read(p,n,file37)==n;
    if(pos<at || pos-at>used || n>used-(pos-at)){
        unsigned span=bytes52-pos;
        if(span>sizeof window37)span=sizeof window37;
        used=0;
        if(span<n || pal_seek(file37,pos,0)<0 || pal_read(window,span,file37)!=span)return 0;
        at=pos;used=span;
    }
    memcpy(p,window+(pos-at),n);return 1;
}
static const Record37 *lookup52(const char *path){
    const char *name=NULL;
    for(const char *s=path;*s;s++)if(*s=='/' || *s=='\\')name=s+1;
    if(!name || name-path<6 || (name[-6]!='/' && name[-6]!='\\') ||
       memcmp(name-5,"000",3) || !strchr("237",name[-2]) || strlen(name)>46)return NULL;
    char key[52]={0};memcpy(key,name-5,4);key[4]='/';
    for(unsigned i=0;name[i];i++)key[i+5]=(name[i]>='a' && name[i]<='z')?name[i]-32:name[i];
    static int tried;
    if(!tried){
        tried=1;
        unsigned char header[12];
        file37=pal_open("app0:/modes37.bin","rb");
        if(!file37 || pal_read(header,12,file37)!=12)goto fail;
        int packed=!memcmp(header,"MB83FAST",8);
        if(!packed && memcmp(header,"MB37FAST",8))goto fail;
        unsigned n;memcpy(&n,header+8,4);if(!n || n>3600)goto fail;
        index37=malloc(n*sizeof(*index37));
        if(!index37 || pal_read(index37,n*sizeof(*index37),file37)!=n*sizeof(*index37))goto fail;
        int64_t bytes=pal_size(file37);
        if(packed){
            if(n!=2612 || !openModes83(bytes))goto fail;
            bytes=FILE_END83;
        }
        for(unsigned j=0;j<n;j++){
            Record37 *r=index37+j;
            if(r->key[51] || (j && strcmp(r[-1].key,r->key)>=0) || !r->size ||
               (packed && r->pos<COLD_END83 && r->size>COLD_END83-r->pos) ||
               r->size>=2097152 || r->pos<12+64*n || (int64_t)r->pos+r->size>bytes)goto fail;
        }
        if(bytes<=0 || bytes>256*1024*1024)goto fail;
        bytes52=(unsigned)bytes;count37=n;
        fprintf(stderr,"[r65-fast] files=%u\n",n);
    }
    unsigned lo=0,hi=count37;
    while(lo<hi){
        unsigned mid=(lo+hi)/2;
        const Record37 *r=index37+mid;
        int cmp=strcmp(key,r->key);
        if(cmp<0)hi=mid;
        else if(cmp>0)lo=mid+1;
        else return r;
    }
    return NULL;
fail:
    if(file37)pal_close(file37);
    free(index83);index83=NULL;
    free(index37);file37=NULL;index37=NULL;return NULL;
}

/* The release archive places the startup group first, in physical order.
   Decode remains on the game thread. A dedicated descriptor reads contiguous
   spans and checks every original FNV before a slot becomes visible. */
#if (defined(__vita__) && defined(__arm__)) || defined(MB_BOOT53_TEST)
#ifndef MB_BOOT53_TEST
#include <psp2/kernel/threadmgr.h>
#endif
enum { COLD_SLOTS53=3, COLD_BLOCK53=1120*1024, COLD_MAX53=256 };
typedef struct {
    const Record37 *entry[COLD_MAX53];
    unsigned start[COLD_MAX53+1],group[COLD_MAX53],n,groups;
    unsigned char valid[COLD_MAX53];
    unsigned want,ready,cancel,done,hits,bytes,waits,reads,elapsed;
    int thread,owner;
    unsigned char *buffer;
} Cold53;
static Cold53 cold53;
#define COLD_LOAD53(x) __atomic_load_n(&(x),__ATOMIC_ACQUIRE)
#define COLD_POST53(x,y) __atomic_store_n(&(x),(y),__ATOMIC_RELEASE)
static unsigned digest53(const unsigned char *p,unsigned size){
    unsigned h=2166136261u;
    for(unsigned i=0;i<size;i++)h=(h^p[i])*16777619u;
    return h;
}
static int cold_worker53(unsigned argc,void *arg){
    (void)argc;(void)arg;
    Cold53 *c=&cold53;
    unsigned begin=pal_time_ms();
    pal_file *fp=pal_open("app0:/modes37.bin","rb");
    if(fp && pal_seek(fp,c->entry[0]->pos,0)>=0){
        for(unsigned g=0;g<c->groups;g++){
            while(g>=COLD_LOAD53(c->want)+COLD_SLOTS53 && !COLD_LOAD53(c->cancel))
                sceKernelDelayThread(2000);
            if(COLD_LOAD53(c->cancel))break;
            unsigned j=c->start[g],end=c->start[g+1],pos=c->entry[j]->pos;
            const Record37 *last=c->entry[end-1];
            unsigned n=last->pos+last->size-pos;
            unsigned char *p=c->buffer+(g%COLD_SLOTS53)*COLD_BLOCK53;
            c->reads++;
            if(pal_read(p,n,fp)!=n)break;
            for(;j<end;j++){
                const Record37 *r=c->entry[j];
                c->valid[j]=digest53(p+(r->pos-pos),r->size)==r->sum;
            }
            COLD_POST53(c->ready,g+1);
        }
    }
    if(fp)pal_close(fp);
    c->elapsed=pal_time_ms()-begin;
    COLD_POST53(c->done,1);
    return 0;
}
void mb_cold_close53(void){
    Cold53 *c=&cold53;
    int owner=COLD_LOAD53(c->owner);
    if(!owner || owner!=sceKernelGetThreadId())return;
    /* If a card read is still in the kernel, leave its allocation with
       the worker. Subsequent calls reap it only once the read returns. */
    int first=!COLD_LOAD53(c->cancel);
    COLD_POST53(c->cancel,1);
    if(first){
        unsigned start=pal_time_ms();
        while(!COLD_LOAD53(c->done) && pal_time_ms()-start<40u)sceKernelDelayThread(500);
    }
    if(!COLD_LOAD53(c->done))return;
    COLD_POST53(c->owner,0);
    sceKernelWaitThreadEnd(c->thread,NULL,NULL);
    sceKernelDeleteThread(c->thread);
    free(c->buffer);c->buffer=NULL;
    extern void mb_measure40(const char *,int);
    char line[176];
    int n=snprintf(line,sizeof line,
        "[r65-cold] entries=%u spans=%u reads=%u hits=%u bytes=%u wait_ms=%u worker_ms=%u\n",
        c->n,c->groups,c->reads,c->hits,c->bytes,c->waits,c->elapsed);
    if(n>0 && n<(int)sizeof line)mb_measure40(line,n);
}
void mb_cold_begin53(void){
    Cold53 *c=&cold53;
    if(c->buffer)return;
    const Record37 *first=lookup52("ext/0003/EXFADE08.BMP");
    const Record37 *last=lookup52("ext/0003/LOGO00.BMP");
    if(!first || !last || first->pos>=last->pos || last->pos-first->pos>(16u<<20))return;
    if(index83 && last->pos+last->size!=COLD_END83)return;
    memset(c,0,sizeof(*c));
    unsigned pos=first->pos,span=0;
    while(pos<=last->pos){
        const Record37 *r=NULL;
        for(unsigned i=0;i<count37;i++)if(index37[i].pos==pos){r=index37+i;break;}
        if(!r || r->size>COLD_BLOCK53 || c->n>=COLD_MAX53)return;
        if(!span || span+r->size>COLD_BLOCK53){c->start[c->groups++]=c->n;span=0;}
        c->group[c->n]=c->groups-1;c->entry[c->n++]=r;
        span+=r->size;pos+=r->size;
    }
    if(!c->n || c->entry[c->n-1]!=last)return;
    c->start[c->groups]=c->n;
    c->buffer=malloc(COLD_BLOCK53*COLD_SLOTS53);
    if(!c->buffer)return;
    c->thread=sceKernelCreateThread("mb_bootio",cold_worker53,0x10000101,0x8000,0,0,NULL);
    if(c->thread<0 || sceKernelStartThread(c->thread,0,NULL)<0){
        if(c->thread>=0)sceKernelDeleteThread(c->thread);
        free(c->buffer);c->buffer=NULL;
    }else COLD_POST53(c->owner,sceKernelGetThreadId());
}
static int cold_take53(const Record37 *r,unsigned char *p){
    Cold53 *c=&cold53;
    int owner=COLD_LOAD53(c->owner);
    if(!owner || owner!=sceKernelGetThreadId())return 0;
    extern int d9_frame_count;
    if(d9_frame_count>0 || COLD_LOAD53(c->cancel)){mb_cold_close53();return 0;}
    unsigned j=0;
    while(j<c->n && c->entry[j]!=r)++j;
    if(j==c->n)return 0;
    unsigned g=c->group[j];
    /* Do not rewind a recycled block. Non-sequential reads are independent. */
    if(g<COLD_LOAD53(c->want))return 0;
    COLD_POST53(c->want,g);
    if(g>=COLD_LOAD53(c->ready)){
        unsigned begin=pal_time_ms();
        while(g>=COLD_LOAD53(c->ready) && !COLD_LOAD53(c->done) &&
              c->waits+pal_time_ms()-begin<180u)sceKernelDelayThread(500);
        c->waits+=pal_time_ms()-begin;
        /* Budget the entire cold run, not each probe of a slow path. */
        if(g>=COLD_LOAD53(c->ready) &&
           (c->waits>=180u || COLD_LOAD53(c->done))){
            COLD_POST53(c->cancel,1);mb_cold_close53();return 0;
        }
    }
    int hit=g<COLD_LOAD53(c->ready) && c->valid[j];
    if(hit){
        unsigned pos=c->entry[c->start[g]]->pos;
        memcpy(p,c->buffer+(g%COLD_SLOTS53)*COLD_BLOCK53+(r->pos-pos),r->size);
        ++c->hits;c->bytes+=r->size;
    }
    if(j+1==c->n)mb_cold_close53();
    return hit;
}
#undef COLD_POST53
#undef COLD_LOAD53
#endif
static int fetch52(const Record37 *r,unsigned char *p){
#if (defined(__vita__) && defined(__arm__)) || defined(MB_BOOT53_TEST)
    if(cold_take53(r,p))return 1;
#endif
    /* A simultaneous lookup can use the original loose-file route
       instead of sharing the descriptor and scratch with another caller. */
    static unsigned busy83;
    if(__atomic_exchange_n(&busy83,1,__ATOMIC_ACQUIRE))return 0;
    int ok=slice52(r->pos,r->size,p);
    __atomic_store_n(&busy83,0,__ATOMIC_RELEASE);
    if(!ok)return 0;
    unsigned h=2166136261u;
    for(unsigned i=0;i<r->size;i++)h=(h^p[i])*16777619u;
    return h==r->sum;
}
/* KO frames and logos have fixed-size destinations. These calls run on
 * the scene thread alongside the original reads (outside the mixer). */
int mb_fast_read52(const char *path,void *out,unsigned len){
    if(!path || !out || !len)return 0;
    const Record37 *r=lookup52(path);
    return r && len==r->size && fetch52(r,out);
}
unsigned char *mb_select_file52(const char *path,unsigned *size,unsigned limit){
    const Record37 *r=lookup52(path);
    if(!r || r->size>limit)return NULL;
    unsigned char *p=malloc(r->size);
    if(!p)return NULL;
    if(!fetch52(r,p)){free(p);return NULL;}
    *size=r->size;return p;
}
static unsigned char *fast37(const char *path,unsigned *size){
    const Record37 *r=lookup52(path);
    if(!r)return NULL;
    unsigned char *p=malloc(r->size+16);
    if(!p)return NULL;
    if(!fetch52(r,p)){free(p);return NULL;}
    memset(p+r->size,0,16);*size=r->size;return p;
}
#endif

