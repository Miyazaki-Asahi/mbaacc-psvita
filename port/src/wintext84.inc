/* Both legacy game banks own their own actor tables, including alternate
 * slots and silent quotes. English replaces only the verified row's masks
 * and encoded string. The original voice, artwork and timing stay intact. */
extern int mb_language60(void);
typedef struct {
    uint8_t unit,cols[4];
    const char *letters;
} WinText84;
#include "winwords84.inc"
_Static_assert(sizeof mbText84/sizeof *mbText84==winVoices49+1,"Re.ACT English victory cues");
_Static_assert(sizeof acText84/sizeof *acText84==sizeof arcRows73/sizeof *arcRows73,"Ver.B English victory rows");

#if defined(MB_VITA) || defined(TEST_WINZH85)
#include "winzh85.inc"
#define COUNT85(x) (sizeof(x)/sizeof((x)[0]))
extern const unsigned char *mb_cn_glyph50(unsigned);
_Static_assert(COUNT85(mbWin85)==COUNT85(mbText84),"ReACT victory index");
_Static_assert(COUNT85(acWin85)==COUNT85(acText84),"Ver.B victory index");

static void winCaption85(unsigned char *font,const WinText84 *line){
    /* Resolve at the original victory selection, never on the HUD hot path.
       Use pointer equality so unrelated tables need no pointer arithmetic. */
    const char *quote=NULL;
    for(unsigned i=0;i<COUNT85(mbText84);i++)if(line==mbText84+i){quote=mbWin85[i];break;}
    if(!quote)for(unsigned i=0;i<COUNT85(acText84);i++)if(line==acText84+i){quote=acWin85[i];break;}
    if(!quote)return;
    const unsigned char *cells[96];
    const unsigned char *src=(const unsigned char*)quote;
    unsigned n=0,j=0;
    while(src[j]){
        unsigned k=256u*src[j]+src[j+1];
        j+=2;
        if(j>=arcText64Size)return;
        if(k==0x81a1)continue;
        if(n==96 || !(cells[n]=mb_cn_glyph50(k)))return;
        n++;
    }
    if(!n)return;
    /* Keep the old quote intact if the matching font could not be loaded. */
    unsigned char *out=font+arcFont64Size;
    memset(font+8,255,0xfdfe);
    memset(out,0,arcText64Size);
    font[0]=(unsigned char)n;font[1]=0;
    n=0;
    for(unsigned i=0;i<j;i+=2){
        unsigned k=256u*src[i]+src[i+1];
        if(k==0x81a1){out[i]=0x81;out[i+1]=0xa1;continue;}
        unsigned key=0x8890+n;
        unsigned off=8+2*(key-0x8100);
        font[off]=(unsigned char)n;font[off+1]=0;
        memcpy(font+arcFontData64+288*n,cells[n],288);
        out[i]=key>>8;out[i+1]=(unsigned char)key;
        n++;
    }
}
#undef COUNT85
#endif

static void winCaption84(unsigned char *font,const WinText84 *line){
#if defined(MB_VITA) || defined(TEST_WINZH85)
    if(mb_language60()==1){winCaption85(font,line);return;}
#endif
    if(mb_language60()!=2)return;
    unsigned char *text=font+arcFont64Size;
    const unsigned char *src=(const unsigned char *)line->letters;
    const unsigned unit=line->unit,stride=12/unit;
    unsigned index=0;
    memset(font+8,255,0xfdfe);
    memset(text,0,arcText64Size);
    for(unsigned row=0;row<4 && line->cols[row];row++){
        if(row){*text++=0x81;*text++=0xa1;}
        for(unsigned col=0;col<line->cols[row];col++,index++){
            /* A complete 24x24 FONTL mask, never half a PC text token.
             * The book generator pads only the final cell of a line. */
            unsigned char *dst=font+arcFontData64+288*index;
            for(unsigned c=0;c<unit;c++){
                unsigned code=*src++-1;
                const unsigned char *glyph=unit==2?winAlpha284[code]:winAlpha384[code];
                for(unsigned y=0;y<24;y++)
                    memcpy(dst+12*y+stride*c,glyph+y*stride,stride);
            }
            unsigned key=0x8890+index,off=8+2*(key-0x8100);
            font[off]=(unsigned char)index;font[off+1]=0;
            *text++=key>>8;*text++=(unsigned char)key;
        }
    }
    font[0]=(unsigned char)index;font[1]=0;
}
