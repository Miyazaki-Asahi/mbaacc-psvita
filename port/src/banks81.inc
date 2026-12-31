/* R81 menu images: random-access independent LZ4 blocks. Only the modal
 * menu thread owns these handles. No unpacked files or per-frame reads. */
#include "banklz83.inc"
typedef struct Bank81 {
    struct Bank81 *next;
    FILE *f;
    unsigned total,art,first,tail,at,cache;
    unsigned char packed[BANK_PAGE81],plain[BANK_PAGE81];
    BankEntry81 index[];
} Bank81;
static Bank81 *banks81;
static Bank81 *findBank81(FILE *f){
    for(Bank81 *b=banks81;b;b=b->next)if(f==b->f)return b;
    return NULL;
}
static FILE *openBank81(const char *path,const char *sig,unsigned total,unsigned art){
    /* Expected sizes are generated constants, not allocation requests from disk. */
    if(!art || total<art || total>(128u<<20))return NULL;
    FILE *f=fopen(path,"rb");
    if(!f)return NULL;
    unsigned h[8];
    Bank81 *b=NULL;
    if(fseek(f,0,SEEK_END))goto bad;
    long size=ftell(f);
    if(size<32 || size>(long)total || fseek(f,0,SEEK_SET) || fread(h,1,32,f)!=32)goto bad;
    /* Original PC/host test input, or an unpacked development install. */
    if(!memcmp(h,sig,8) && size==(long)total){
        if(fseek(f,0,SEEK_SET))goto bad;
        return f;
    }
    unsigned count=(art+BANK_PAGE81-1)/BANK_PAGE81,bytes=count*sizeof(BankEntry81);
    unsigned pos=32+bytes;
    if(memcmp(h,"BKLZ4081",8) || memcmp(h+2,sig,8) || h[4]!=total || h[5]!=art ||
       h[6]!=(unsigned)size || h[6]<=pos+total-art || h[6]>=total)goto bad;
    b=malloc(sizeof(*b)+bytes);
    if(!b || fread(b->index,1,bytes,f)!=bytes || checkBank81(b->index,bytes)!=h[7])goto bad;
    b->first=pos;
    for(unsigned i=0;i<count;i++){
        unsigned end=b->index[i].end;
        if(end<=pos || end-pos>BANK_PAGE81 || end-pos>art-i*BANK_PAGE81)goto bad;
        pos=end;
    }
    if(pos!=h[6]-(total-art))goto bad;
    b->total=total;b->art=art;b->tail=pos;b->at=b->first;b->cache=~0u;
    b->f=f;b->next=banks81;banks81=b;
    return f;
bad:
    free(b);fclose(f);return NULL;
}
static void closeBank81(FILE *f){
    if(!f)return;
    for(Bank81 **slot=&banks81;*slot;slot=&(*slot)->next){
        if((*slot)->f==f){
            Bank81 *b=*slot;*slot=b->next;free(b);break;
        }
    }
    fclose(f);
}
static int exactBank81(Bank81 *b,unsigned pos,void *dst,unsigned n){
    /* Consecutive blocks are physically adjacent, including the raw tail. */
    if((b->at!=pos && fseek(b->f,(long)pos,SEEK_SET)) || fread(dst,1,n,b->f)!=n){
        b->at=~0u;return 0;
    }
    b->at=pos+n;return 1;
}
static int readBank81(Bank81 *b,unsigned off,void *dst,unsigned size){
    if(off>b->total || size>b->total-off || (size && !dst))return 0;
    unsigned char *out=dst;
    while(size && off<b->art){
        unsigned i=off/BANK_PAGE81,skip=off%BANK_PAGE81,bytes=b->art-i*BANK_PAGE81;
        if(bytes>BANK_PAGE81)bytes=BANK_PAGE81;
        if(i!=b->cache){
            unsigned pos=i?b->index[i-1].end:b->first,n=b->index[i].end-pos;
            if(!exactBank81(b,pos,b->packed,n) || checkBank81(b->packed,n)!=b->index[i].hash)return 0;
            b->cache=~0u;
            if(n==bytes)memcpy(b->plain,b->packed,n);
            else if(!bankLZ81(b->packed,n,b->plain,bytes))return 0;
            b->cache=i;
        }
        unsigned n=bytes-skip;
        if(n>size)n=size;
        memcpy(out,b->plain+skip,n);
        off+=n;out+=n;size-=n;
    }
    return !size || exactBank81(b,b->tail+(off-b->art),out,size);
}

