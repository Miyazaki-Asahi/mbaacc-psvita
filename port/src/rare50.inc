/* The stock PC table omits CharaNo_026 and has no G_CHAOS animation set.
 * Install the missing 0x84 record in the original 004189C0 pointer vector
 * only for Ver.B's scripted encounter. 004188E0 owns all entries if the
 * PC scene is destroyed before this module gets control again. */
#ifndef RARE_PATH50
#define RARE_PATH50 "ux0:data/mbaacc/extra50/rare/"
#endif
static const struct {const char *path;unsigned id,bytes,required;} rareFiles50[]={
#include "raredata50.inc"
};
static unsigned rareActor50,rareOwned50;
extern void hle_heap_free(uint32_t);
static unsigned rareSlot50(X86Guest *g,unsigned id){
    unsigned v=RD32(g,0x55df18);
    if(!v || !mb_span(g,v,16) || !RD32(g,v) || RD32(g,v+12)<=id)return 0;
    unsigned b=RD32(g,v+4);
    return b && mb_span(g,b,4*(id+1))?b+id*4:0;
}
static void rareReset50(X86Guest *g){
    rareActor50=0;
    if(!rareOwned50)return;
    unsigned slot=rareSlot50(g,26);
    if(slot && RD32(g,slot)==rareOwned50 && RD32(g,rareOwned50)==26){
        WR32(g,slot,0);
        hle_heap_free(rareOwned50);
    }
    rareOwned50=0;
}
static void rarePrepare50(X86Guest *g){
    rareReset50(g);
    unsigned cpu=session48.enemy;
    if(session48.kind!=3 || session48.player!=25 || (cpu!=26 && cpu!=27))return;
    unsigned slot=rareSlot50(g,cpu);
    if(!slot)return;
    unsigned obj=RD32(g,slot);
    if(obj){
        if(!mb_span(g,obj,0x84)||RD32(g,obj)!=cpu||
           memcmp(mb_span(g,obj+0x34,8),cpu==26?"DAMIEN":"G_CHAOS",cpu==26?7:8))return;
    }else if(cpu!=26)return;
    for(unsigned i=0;i<sizeof rareFiles50/sizeof *rareFiles50;i++){
        if(rareFiles50[i].id!=cpu || !rareFiles50[i].required)continue;
        FILE *f=fopen(rareFiles50[i].path,"rb");
        int ok=f && !fseek(f,0,SEEK_END) && ftell(f)==(long)rareFiles50[i].bytes;
        if(f)fclose(f);
        if(!ok)return;
    }
    if(!obj){
        obj=hle_heap_alloc(0x84);
        unsigned char *p=obj?mb_span(g,obj,0x84):NULL;
        if(!p){if(obj)hle_heap_free(obj);return;}
        memset(p,0,0x84);
        WR32(g,obj,26);
        memcpy(p+4,"DAMIEN",7);memcpy(p+0x34,"DAMIEN",7);
        p[0x54]='0';WR32(g,obj+0x74,~0u);WR32(g,obj+0x78,~0u);
        WR32(g,slot,obj);rareOwned50=obj;
    }
    rareActor50=cpu;
}
const char *mb_rare_file50(const char *path){
    if(!path)return NULL;
    unsigned owner=session48.kind==3 && session48.enemy==rareActor50 ? rareActor50 : 0;
#ifdef MB_VITA
    /* Local VS, training and a cold replay do not enter the Ver.B
     * campaign. Resolve only the exact G_CHAOS project and WAV names.
     * The DAMIEN table and campaign ownership stay private. */
    if(!owner && !session48.kind)owner=27;
#endif
    if(!owner)return NULL;
    const char *base=path;
    for(const char *p=path;*p;p++)if(*p=='/' || *p=='\\')base=p+1;
    for(unsigned i=0;i<sizeof rareFiles50/sizeof *rareFiles50;i++){
        if(rareFiles50[i].id!=owner)continue;
        const char *a=base,*b=rareFiles50[i].path+sizeof(RARE_PATH50)-1;
        for(;*b && *a;a++,b++){
            int c=*a;if(c>='a' && c<='z')c-=32;
            if(c!=*b)break;
        }
        if(!*b && !*a)return rareFiles50[i].path;
    }
    return NULL;
}
