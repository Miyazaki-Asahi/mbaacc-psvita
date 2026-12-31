#ifndef MB_BANK_CODEC83
#define MB_BANK_CODEC83
#include "lz70.inc"
enum { BANK_PAGE81=32768 };
typedef struct { unsigned end,hash; } BankEntry81;
static unsigned checkBank81(const void *data,unsigned n){
    const unsigned char *p=data;
    unsigned h=2166136261u;
    while(n>=4){unsigned x;memcpy(&x,p,4);h=(h^x)*16777619u;p+=4;n-=4;}
    while(n--)h=(h^*p++)*16777619u;
    return h;
}
static int bankExt81(const unsigned char **p,const unsigned char *end,unsigned *n){
    unsigned c;
    do{
        if(*p>=end)return 0;
        c=*(*p)++;
        *n+=c;
        if(*n>BANK_PAGE81)return 0;
    }while(c==255);
    return 1;
}
static int bankLZ81(const unsigned char *p,unsigned n,unsigned char *dst,unsigned bytes){
    if(!n || !bytes || n>bytes || bytes>BANK_PAGE81)return 0;
    const unsigned char *end=p+n;
    unsigned used=0;
    while(p<end){
        unsigned token=*p++,literal=token>>4;
        if(literal==15 && !bankExt81(&p,end,&literal))return 0;
        if(literal>(unsigned)(end-p) || literal>bytes-used)return 0;
        if(literal)lz_literal70(dst+used,p,literal,(unsigned)(end-p),bytes-used);
        used+=literal;p+=literal;
        if(p==end)return used==bytes;
        if(end-p<2)return 0;
        unsigned back=p[0]+256u*p[1];p+=2;
        if(!back || back>used)return 0;
        unsigned match=(token&15)+4;
        if(match==19 && !bankExt81(&p,end,&match))return 0;
        if(match>bytes-used)return 0;
        lz_match70(dst+used,back,match,bytes-used);
        used+=match;
    }
    return 0;
}
#endif
