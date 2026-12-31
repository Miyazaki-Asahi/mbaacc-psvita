#include "label_keys50.inc"
#ifdef MB_VITA
extern unsigned mb_settings60(void);
extern int mb_language60(void);
static int uiLang50(void){return mb_language60();}
#elif defined(__vita__)
extern int mb_chinese50(void);
static int uiLang50(void){return mb_chinese50();}
#else
static int uiLang50(void){return 0;}
#endif
#ifndef UI_FILE50
#define UI_FILE50 "app0:/labels50.bin"
#endif
static int row50(unsigned k,unsigned row){
    static unsigned char pixels[576*16];
    static FILE *labels;
    static int english;
    if(english!=(uiLang50()==2)){
        if(labels)fclose(labels);
        labels=NULL;english=uiLang50()==2;
    }
    if(k>=uiExtra50+11 || row>=2)return 0;
    if(!labels){
        char sig[8];
        labels=fopen(english?"app0:/labels60.bin":UI_FILE50,"rb");
        if(!labels)return 0;
        if(fread(sig,1,8,labels)!=8 || memcmp(sig,"MBUI0050",8)){
            fclose(labels);labels=NULL;return 0;
        }
    }
    if(fseek(labels,8+k*sizeof pixels,SEEK_SET) || fread(pixels,1,sizeof pixels,labels)!=sizeof pixels)return 0;
    unsigned used=0;
    for(unsigned i=0;i<sizeof pixels;i++)used|=pixels[i];
    if(!used)return 0;
    uint32_t *dest=(uint32_t*)menu_rgba+row*(576*32);
    unsigned text=k==uiExtra50+8 || k==uiExtra50+9?0xffda9a:0xffffff;
    for(unsigned i=0;i<sizeof pixels;i++){
        unsigned a=pixels[i];
        dest[i*2]=text|(((a>>4)*17u)<<24);
        dest[i*2+1]=text|(((a&15)*17u)<<24);
    }
    return 1;
}


#ifdef MB_VITA
#define MB_HINT85
#include "option85data.inc"
#undef MB_HINT85
static void optionMessage85(unsigned k){
    unsigned id=k>=6?15+3*(k-6)+uiLang50():5*uiLang50()+k-1;
    unsigned w=hintBox85[id].w,h=hintBox85[id].h;
    const unsigned char *ink=hintInk85+hintBox85[id].off;
    uint32_t *p=(uint32_t*)menu_rgba+((32-h)/2)*576;
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
        unsigned i=y*w+x,b=ink[i>>1],a=(i&1)?b&15:b>>4;
        p[y*576+x]=(k==5?0xffbbbb:0xffffff)|(a*0x11000000u);
    }
}
#endif
