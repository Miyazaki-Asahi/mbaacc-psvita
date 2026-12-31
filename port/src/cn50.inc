/* Private Chinese glyph codes are not Unicode. Keep the matching font and
   script table together. One immutable read, shared by all UI renderers. */
#if defined(__vita__) || defined(MB_CN_TEST)
#ifndef MB_EN_PATH
#define MB_EN_PATH "app0:/en60.bin"
#endif
#ifndef MB_CN_PATH
#define MB_CN_PATH "app0:/cn50.bin"
#endif
extern int mb_chinese50(void);
#ifdef MB_VITA
extern int mb_language60(void);
#define scriptLanguage60 mb_language60
#else
#define scriptLanguage60 mb_chinese50
#endif
typedef struct {char key[32];uint32_t offset,length;} CnEntry50;
typedef struct {char magic[8];uint32_t count,first,fonts,size,sum,reserved;} CnHeader50;
static CnHeader50 *bank50;
static int cn_open50(void){
    static int busy,last;
    int lang=scriptLanguage60();
    if(last!=lang){free(bank50);bank50=NULL;busy=0;last=lang;}
    if(bank50)return 1;
    if(busy)return 0;
    busy=1;
    FILE *fp=fopen(lang==2?MB_EN_PATH:MB_CN_PATH,"rb");
    if(!fp)return 0;
    CnHeader50 h,*b=NULL;
    if(fread(&h,1,sizeof h,fp)!=sizeof h || memcmp(h.magic,"AACCN050",8) ||
       h.count!=224 || h.first!=sizeof h+sizeof(CnEntry50)*h.count ||
       h.fonts!=2794694 || h.size<h.first+h.fonts || h.size>4000000)goto done;
    b=malloc(h.size);
    if(!b)goto done;
    *b=h;
    if(fread(b+1,1,h.size-sizeof h,fp)!=h.size-sizeof h || fgetc(fp)!=EOF)goto done;
    unsigned sum=2166136261u;
    const unsigned char *raw=(unsigned char*)b;
    for(unsigned i=sizeof h;i<h.size;i++)sum=(sum^raw[i])*16777619u;
    if(sum!=h.sum || memcmp(raw+h.first,"\006\045\030\000\030\000\002\004",8))goto done;
    const CnEntry50 *e=(CnEntry50*)(b+1);
    unsigned at=h.first+h.fonts;
    for(unsigned i=0;i<h.count;i++){
        if(!e[i].key[0] || e[i].key[31] || (i && strcmp(e[i-1].key,e[i].key)>=0) ||
           !e[i].length || e[i].length>=65536 || e[i].offset!=at || e[i].length>h.size-at)goto done;
        at+=e[i].length;
    }
    if(at==h.size){bank50=b;b=NULL;}
done:
    free(b);fclose(fp);
    return bank50!=NULL;
}
const unsigned char *mb_cn_glyph50(unsigned key){
    if(key<0x8100u || key>=0xffffu || !cn_open50())return NULL;
    const unsigned char *font=(unsigned char*)bank50+bank50->first;
    unsigned off=8+2*(key-0x8100u),id=font[off]|(font[off+1]<<8);
    return id<9478?font+8+0xfdfe + id*288:NULL;
}
unsigned char *mb_cn_script50(const char *name,unsigned *size){
    if(!scriptLanguage60() || !name || !size || !cn_open50())return NULL;
    const CnEntry50 *e=(CnEntry50*)(bank50+1);
    unsigned l=0,r=bank50->count;
    while(l<r){
        unsigned m=(l+r)/2;
        int cmp=strcmp(name,e[m].key);
        if(cmp<0)r=m;
        else if(cmp>0)l=m+1;
        else{
            unsigned char *p=malloc(e[m].length);
            if(!p)return NULL;
            memcpy(p,(const unsigned char*)bank50+e[m].offset,e[m].length);
            *size=e[m].length;
            return p;
        }
    }
    return NULL;
}
/* The PC rasterizer consumes 24px FNT cells synchronously. Present just the
   current line in guest memory. Don't overwrite the original Japanese FNT,
   which OPTION and non-translated interface screens still reference. */
void mb_cn_bind50(X86Guest *g,unsigned result){
    extern uint32_t hle_heap_alloc_noreuse(uint32_t);
    if(!scriptLanguage60() || !cn_open50())return;
    uint32_t at=result?g->r[1]:RD32(g,0x76e7f0);
    if(!at)return;
    enum {start50=8+0xfdfe, cap50=start50+128*288};
    static unsigned temp;
    if(!temp)temp=hle_heap_alloc_noreuse(cap50);
    unsigned char *font=temp?mb_span(g,temp,cap50):NULL;
    if(!font)return;
    memset(font+8,0xff,0xfdfe);
    memcpy(font,(unsigned char*)bank50+bank50->first,8);
    unsigned count=0;
    for(unsigned j=0;j<128;j++){
        const unsigned char *s=mb_span(g,at+2*j,2);
        if(!s || !s[0] || s[0]=='\\' || (result && s[0]=='\r'))break;
        if(!result && s[0]=='\r' && s[1]=='\n')continue;
        unsigned key=256*s[0]+s[1];
        const unsigned char *mask=mb_cn_glyph50(key);
        if(!mask)return;
        unsigned off=8+2*(key-0x8100u);
        if(font[off+1]!=255)continue;
        font[off]=count;font[off+1]=0;
        memcpy(font+start50+count*288,mask,288);count++;
    }
    if(count){
        font[0]=count;font[1]=0;
        g->r[0]=temp;
    }
}
#endif

