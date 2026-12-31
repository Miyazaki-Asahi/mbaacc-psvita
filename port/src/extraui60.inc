/* One layout for the 640x480 reader and the Vita's windowed and native panels.
 * Render the selectable overlay again at display density on GXM. There
 * is no extra resident framebuffer or intermediate texture allocation. */
#include "extrauidata60.inc"
static int extraCross109(void){
#if defined(__vita__) || defined(CONFIRM_PATH109) || defined(TEST_CROSS109)
    extern unsigned mb_cross109(void);
    return mb_cross109()!=0;
#else
    /* Standalone host canvas tests have no settings module. */
    return 0;
#endif
}
static int extraLanguage60(void){
#if defined(MB_READER_TEST) && !defined(TEST_EXTRA60)
    return mb_chinese50()?1:2;
#else
    extern int mb_language60(void);
    int lang=mb_language60();
    return (unsigned)lang<=2?lang:2;
#endif
}
typedef struct {uint32_t *buf;int w,h,pitch;} ExtraCanvas60;
static const unsigned char *pendingRoot60;
/* One synchronous gallery upload may use the same native slot.
 * No pointer to the viewer's image survives show48(). */
static void (*galleryPaint82)(ExtraCanvas60);
static int choice60,locale60;
static void extraRule60(ExtraCanvas60 v,int x,int y,int w,int h,unsigned ink,unsigned a){
    if(x<0 || y<0 || x+w>v.w || y+h>v.h)return;
    for(int j=0;j<h;j++){
        uint32_t *line=v.buf+(y+j)*v.pitch+x;
        for(int i=0;i<w;i++)line[i]=blend48(line[i],ink,a);
    }
}
static void extraText60(ExtraCanvas60 v,int cx,int cy,unsigned key,unsigned ink){
    if(key<sizeof crossExtra109 && extraCross109())key=crossExtra109[key];
    const unsigned *m=extraGlyph60[key];
    const uint8_t *a=extraAtlas60+m[0];
    int w=v.w==960?(int)m[1]:(m[1]*v.w+362)/724,h=(m[2]*v.h+271)/543;
    int x=cx-w/2,y=cy-h/2;
    if(x<0 || y<0 || x+w>v.w || y+h>v.h)return;
    for(int j=0;j<h;j++){
        uint32_t *p=v.buf+(y+j)*v.pitch+x;
        unsigned row=((2*j+1)*m[2]/(2*h))*m[1];
        for(int i=0;i<w;i++){
            unsigned pos=row+(2*i+1)*m[1]/(2*w);
            unsigned t=a[pos>>1];
            t=(pos&1)?(t&15):(t>>4);
            if(t)p[i]=blend48(p[i],ink,17*t);
        }
    }
}
/* The game plate is 118 useful ABGR pixels in a 120-wide texture. Use
 * the exact same links as the left/right gutters, mirrored about centre. */
static void extraChains60(void){
#if defined(__vita__) && defined(__arm__) && !defined(MB_READER_TEST)
    extern const uint32_t *mb_extra_chain60(void);
    const uint32_t *plate=mb_extra_chain60();
    if(!plate)return;
#else
    static uint32_t pixels[120*544];
    FILE *f=fopen("build/plain65.bin","rb");
    if(!f)return;
    int got=load48(f,0,pixels,sizeof pixels);
    fclose(f);
    if(!got)return;
    const uint32_t *plate=pixels;
#endif
    for(int y=0;y<480;y++){
        uint32_t *line=ui48->out+y*640;
        const uint32_t *src=plate+120*((y*544+272)/480);
        for(int x=0;x<100;x++){
            unsigned c=src[x+5];
            c=((c&255)<<16)|(c&0xff00)|((c>>16)&255);
            unsigned a=x<70?212:(100-x)*7;
            line[x]=blend48(line[x],c,a);
            line[639-x]=blend48(line[639-x],c,a);
        }
    }
}
static void extraHeading60(ExtraCanvas60 v){
    int x=(v.w==960?724:v.w)*96/640,y=v.h*32/480;
    extraText60(v,x+1,y+2,0,0x05051c);
    extraText60(v,x,y,0,0xffffff);
}
static void extraRows60(ExtraCanvas60 v,int cur,int lang){
    /* Same left anchoring, translucent red focus and window rules as
       MAIN MENU. Derive every position from the active output pitch. */
    for(int j=0;j<6;j++){
        int active=cur==j,y=v.h*(78+50*j)/480,h=v.h*34/480,mid=y+h/2;
        if(active){
            for(int i=0;i<v.w;i+=4){
                int f=256-(i*255/v.w);
                extraRule60(v,i,y,4,h,0xf20c13,238*f/256);
                extraRule60(v,i,y,4,1,0xff7e89,f*124/256);
                extraRule60(v,i,y+h-1,4,1,0xff9388,f*88/256);
            }
        }
        int key=j==5?28+8*lang:6+7*lang+j;
        int x=(v.w==960?724:v.w)*82/640+(extraGlyph60[key][1]*(v.w==960?724:v.w)+362)/1448;
        extraText60(v,x+1,mid+2,key,0x060508);
        extraText60(v,x,mid,key,active?0xffffff:0xeff2f8);
    }
    int top=v.h*402/480;
    extraRule60(v,0,top,v.w,v.h-top-10,0x000510,185);
    extraRule60(v,0,top,v.w,1,0xe6f8ff,230);
    extraRule60(v,0,v.h-11,v.w,1,0xe6f8ff,216);
    extraText60(v,v.w/2,v.h*436/480,11+7*lang,0xfffaff);
}
static void extraIndex52(int cur){
    choice60=cur;
    locale60=extraLanguage60();
    extraRows60((ExtraCanvas60){ui48->out,640,480,640},cur,locale60);
    pendingRoot60=(const unsigned char *)ui48->out;
}
#if (defined(__vita__) && defined(__arm__)) || defined(TEST_EXTRA60)
/* A single-use request. A failed native reservation retries with the
 * complete 640-wide reader sheet, as does the ordinary software path. */
int mb_take_root60(const unsigned char *p){
    if(!pendingRoot60 || pendingRoot60!=p)return 0;
    pendingRoot60=NULL;
    return ui48 && p==(const unsigned char *)ui48->out && (galleryPaint82 || ui48->bg==0x786351);
}
void mb_draw_root60(unsigned char *out,unsigned stride){
    int wide=stride==960*4;
    ExtraCanvas60 v={(uint32_t*)out,wide?960:724,wide?544:543,(int)(stride/4)};
    if(galleryPaint82){galleryPaint82(v);return;}
    uint16_t col[960];
    for(int x=0;x<v.w;x++)col[x]=(x*640+320)/v.w;
    for(int y=0;y<v.h;y++){
        uint32_t *line=v.buf+y*v.pitch;
        const uint16_t *src=ui48->scene+640*((y*480+240)/v.h);
        for(int x=0;x<v.w;x++){
            unsigned c=src[col[x]];
            line[x]=0xff000000|((c&0xf800)<<8)|((c&0x7e0)<<5)|((c&31)<<3);
        }
    }
    extraHeading60(v);
    extraRows60(v,choice60,locale60);
}
#endif

