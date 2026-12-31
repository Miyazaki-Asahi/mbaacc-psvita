/* Small language-specific type masks for labels baked into the CN art.
 * The two HP masks stay hot across animation frames. Everything else is
 * streamed on page or selection changes through the existing tile buffer. */
enum { HERO_LABELS60=122, HERO_INK60=0xfff2cb, HERO_BOARD60=0x171229 };
static FILE *heroLabels60;
static ArtHero53 heroMask60[HERO_LABELS60];
static unsigned heroHot60[2],heroMessage60;
static uint8_t heroName60[2][180*26/2];
static void closeLabels60(void){
    if(heroLabels60)fclose(heroLabels60);
    heroLabels60=NULL;
}
static void openLabels60(void){
#if defined(MB_VITA) || defined(TEST_HERO60)
    extern int mb_language60(void);
    int lang=mb_language60();
    if(lang!=0 && lang!=2)return;
#ifdef TEST_HERO60
    FILE *f=fopen("build/heroine60.bin","rb");
#else
    FILE *f=fopen("app0:/heroine60.bin","rb");
#endif
    if(!f)return;
    char sig[8];
    if(!load48(f,0,sig,8) || memcmp(sig,"HERO60UI",8) ||
       !load48(f,8+(lang==2?sizeof heroMask60:0),heroMask60,sizeof heroMask60) ||
       fseek(f,0,SEEK_END))goto bad;
    long size=ftell(f);
    if(size<=0 || size>8388608)goto bad;
    for(unsigned i=0;i<HERO_LABELS60;i++){
        const ArtHero53 *p=heroMask60+i;
        if(!p->w || p->w>640 || (p->w&1) || !p->h || p->h>480 ||
           p->pos>(unsigned)size || p->h*p->w/2>(unsigned)size-p->pos)goto bad;
    }
    heroHot60[0]=heroHot60[1]=0;
    heroLabels60=f;
    return;
bad:
    fclose(f);
#endif
}
static void stampHero60(unsigned id,int x,int y,unsigned color){
    if(!heroLabels60 || id>=HERO_LABELS60)return;
    const ArtHero53 *p=heroMask60+id;
    int w=p->w,h=p->h;
    if(x<0 || x+w>width118() || y<0 || y+h>480)return;
    int name=id>=14 && id<27 && w*h/2<=sizeof heroName60[0];
    int slot=id>=20;
    uint8_t *buf=name?heroName60[slot]:(uint8_t*)ui48->tile;
    int step=sizeof ui48->tile*2/w;
    for(int row=0;row<h;row+=step){
        int n=step<h-row?step:h-row;
        if(!name || heroHot60[slot]!=id){
            if(!load48(heroLabels60,p->pos+row*w/2,buf,n*w/2)){
                if(name)heroHot60[slot]=0;
                ui48->missing=2;return;
            }
            if(name)heroHot60[slot]=id;
        }
        for(int j=0;j<n;j++){
            uint32_t *dst=row118(row+y+j)+x;
            const uint8_t *src=buf+j*w/2;
            for(int col=0;col<w;col+=2){
                unsigned b=*src++;
                if(!b)continue;
                if(b>>4)dst[col]=blend48(dst[col],color,(b>>4)*17);
                if(b&15)dst[col+1]=blend48(dst[col+1],color,(b&15)*17);
            }
        }
    }
}
#ifdef MB_READER_TEST
static void heroMenuLabels60(unsigned pos){root117(1,pos);}
#endif
static void heroInfoLabels60(unsigned page){
    if(page<7){
        box48(0,0,width118(),480,HERO_BOARD60,256);
        stampHero60(58+page,34+mid118(),59,0xffffff);
    }else if(page<13){
        box48(0,34,width118(),42,HERO_BOARD60,256);
        box48(0,421,width118(),42,HERO_BOARD60,256);
        stampHero60(65+page-7,30+mid118(),38,HERO_INK60);
        int last=page==12,left=last?20:186,top=last?139:168;
        box48(left+mid118(),top,615-left,last?201:144,0xfaf6ed,256);
        stampHero60(106+(page-7)*2,(last?33:190)+mid118(),top+2,0x602944);
        stampHero60(107+(page-7)*2,(last?33:190)+mid118(),top+34,0x372439);
    }
}
static void heroWheelLabels60(unsigned at){
    box48(0,365,640,115,HERO_BOARD60,256);
    stampHero60(32+2*at,10,367,0xffd354);
    stampHero60(33+2*at,10,397,HERO_INK60);
}
static void heroButton60(unsigned id,int x,int y,int w,int h,int on){
    if(!id || id>5)return;
    box48(x,y,w,h,on?0xffda79:0xa5c9e6,256);
    box48(x+2,y+2,w-4,h-4,on?0x255895:0x0c2546,256);
    box48(x+3,y+3,w-6,h/2-4,on?0x5991bf:0x234579,223);
    stampHero60(13+id,x+(w-180)/2,y+(h-26)/2,on?0xffeaa8:0xffffff);
}
static void heroPreviewText60(unsigned cue){
    for(unsigned i=0;i<COUNT50(heroCue53);i++)if(heroCue53[i].art==cue){
        box48(0,420,width118(),60,HERO_BOARD60,256);
        stampHero60(71+i,3+mid118(),423,HERO_INK60);
        return;
    }
}
