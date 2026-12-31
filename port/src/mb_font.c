/* R1. This shortcut is scoped to the font loader. Use its original buffer
 * and caller-owned result, including glyphs such as < > and <=>. */
#include "x86rt.h"
#include "mb_psvmem.h"
#include "cn50.inc"
void f_0040D040(X86Guest *g);
void f_0040CF10(X86Guest *g);
void f_0041CFA0(X86Guest *g);
void f_004E0EB7(X86Guest *g);
void mb_font_index(X86Guest *g) {
    if(RD32(g,g->r[4])!=0x41d003u){ f_0040D040(g);return; }
    g->r[0]=0; g->r[4]+=4;
}
static uint32_t font_value(X86Guest *g,uint32_t data,uint32_t sec,uint32_t key){
    if(!data||!sec||!key)return 0;
    unsigned int ns=0,nk=0;
    while(ns<32 && RD8(g,sec+ns))ns++;
    while(nk<64 && RD8(g,key+nk))nk++;
    if(!ns||ns==32||!nk||nk==64||!mb_span(g,sec,ns+1)||!mb_span(g,key,nk+1))return 0;
    int match=0;
    for(unsigned i=0;i<16384;){
        unsigned start=i;
        while(i<16384 && RD8(g,data+i) && RD8(g,data+i)!='\n')i++;
        unsigned end=i;
        if(end>start && RD8(g,data+end-1)=='\r')--end;
        if(end>start && RD8(g,data+start)=='[') {
            if(match)break;
            match=(end-start==ns+2 && RD8(g,data+end-1)==']' &&
                mb_span(g,data+start+1,ns) && !memcmp(mb_span(g,data+start+1,ns),mb_span(g,sec,ns),ns));
        }else if(match && end-start>nk && mb_span(g,data+start,nk) &&
                 !memcmp(mb_span(g,data+start,nk),mb_span(g,key,nk),nk)) {
            unsigned p=start+nk;
            while(p<end && (RD8(g,data+p)==' '||RD8(g,data+p)=='\t'))p++;
            if(p<end && RD8(g,data+p)=='='){
                ++p;
                while(p<end && (RD8(g,data+p)==' '||RD8(g,data+p)=='\t'))p++;
                return p<end?data+p:0;
            }
        }
        if(i==16384 || !RD8(g,data+i))break;
        ++i;
    }
    return 0;
}
void mb_font_lookup(X86Guest *g) {
    uint32_t caller=RD32(g,g->r[4]);
    if(caller<0x41d054u||caller>0x41d1cbu){f_0040CF10(g);return;}
    g->r[0]=font_value(g,RD32(g,g->r[1]+4),g->r[3],g->r[0]);
    g->r[4]+=4;
}
void mb_font_atoi(X86Guest *g) {
    uint32_t caller=RD32(g,g->r[4]);
    if((caller<0x41d05eu||caller>0x41d1d9u) && (caller<0x418f54u||caller>0x4190e6u) && (caller<0x46b9a6u||caller>0x46c5beu)){f_004E0EB7(g);return;}
    uint32_t p=RD32(g,g->r[4]+4),v=0;
    unsigned n=0,c=RD8(g,p);
    while(n<64 && (c==32||(c>=9&&c<=13))) c=RD8(g,p+(++n));
    int negative=(c=='-');
    if(negative||c=='+')c=RD8(g,p+(++n));
    while(n<64 && c>='0' && c<='9'){
        v=v*10+(c-'0');c=RD8(g,p+(++n));
    }
    g->r[0]=negative?0u-v:v;g->r[4]+=4;
}
void mb_font_init(X86Guest *g){
    uint32_t sp=g->r[4]; unsigned loaded=0;
    fprintf(stderr,"[font] begin sp=%08X\n",sp);
    f_0041CFA0(g);
#ifdef MB_VITA
    extern void mb_font_capture(X86Guest *);
    mb_font_capture(g);
#endif
    for(unsigned i=0;i<3;i++){
        uint32_t a=0x55d664+i*0x420,handle=RD32(g,a+24),obj=handle?RD32(g,handle):0;
        uint32_t tex=obj?RD32(g,obj+8):0,surf=obj?RD32(g,obj+12):0;
        fprintf(stderr,"[font] page=%u size=%ux%u cell=%ux%u handle=%08X tex=%08X surface=%08X\n",
            i,RD32(g,a-4),RD32(g,a),RD32(g,a+4),RD32(g,a+8),handle,tex,surf);
        if(tex&&surf)++loaded;
    }
    fprintf(stderr,"[font] end bound=%u/3 stack_delta=%d\n",loaded,(int)(g->r[4]-sp));
}
#include "menu80.inc"
