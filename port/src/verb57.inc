/* Act Cadenza's 60 Hz menu clock is independent of Vita presentation.
 * The moving overlays outlive the RLE that backs the static scene. */
#include <math.h>
enum { cardWords57=256*80, scrollWords57=2048*32,
       tailWords57=cardWords57+scrollWords57 };
static unsigned profileWidth57,nextConfirm57;
static uint16_t *nameB57(void){return layer57(verbEnd56);}
static uint16_t *bannerB57(void){return nameB57()+cardWords57;}
static unsigned ticksB57(unsigned elapsed){
    return (unsigned)(((uint64_t)elapsed*60)/1000000);
}
static unsigned timerB57(unsigned tick){
    unsigned left=tick<6059?6059-tick:0;
    return (left/60)*100+(left%60)*100/60;
}
/* 00409996 clears pad input on timeout, then confirms at 30-tick
 * intervals. Detect crossings, even when no display lands on that tick. */
static unsigned timedKeyB57(unsigned t,unsigned raw){
    if(t<6059 || ui48->missing==2)return raw;
    if(t<nextConfirm57)return 0;
    nextConfirm57=6079+((t-6079)/30+1)*30;
    return SCE_CTRL_CIRCLE;
}
static void clockStamp57(unsigned off,int x,int y,int w,int h){
    const uint16_t *p=layer57(off);
    if(h==32){paintStamp54(p,x,y,w,32,256);return;}
    for(int i=0;i<h;i++)
        paintStamp54(p+(i*32/h)*w,x,y+(32-h)/2+i,w,1,256);
}
static void clockB57(unsigned tick){
    if(tick<80)return;
    unsigned t=timerB57(tick);
    int h=tick>=84?32:(int)(tick-79)*32/5;
    int num[5]={t/1000,(t/100)%10,10,(t/10)%10,t%10};
    static const int x[5]={280,296,316,324,340};
    clockStamp57(verbLimit56,272+mid118(),44,96,h);
    for(int i=0;i<5;i++)clockStamp57(verbDigits56+24*32*2*num[i],x[i]+mid118(),70,24,h);
}
/* 004053F0. Inverse-map each rotating ring in fixed point. The ring
 * atlases carry red intensities, with the blue city visible through them. */
static void ringB57(unsigned off,int size,int angle,int tilt){
    const uint16_t *p=layer57(off);
    float r=angle*0.01745329252f;
    int cs=(int)(cosf(r)*4096),sn=(int)(sinf(r)*4096),half=size/2;
    int height=tilt==1?28:half;
    for(int j=-height;j<height;j++){
        int dy=tilt==1?(j*748)/256:j;
        int wx=1;
        int u=(half<<12)-half*cs*wx+dy*sn,v=(half<<12)+half*sn*wx+dy*cs;
        uint32_t *d=row118(80+j)+320+mid118();
        for(int i=-half;i<half;i++,u+=cs*wx,v-=sn*wx){
            if((unsigned)(u>>12)>=(unsigned)size || (unsigned)(v>>12)>=(unsigned)size)continue;
            unsigned q=p[(v>>12)*size+(u>>12)];
            unsigned a=(q>>12)*((q>>8)&15);
            if(!a)continue;
            unsigned c=d[i],red=((c>>16)&255)+a;
            if(tilt==1){
                unsigned g=((c>>8)&255)+a*3/5,b=(c&255)+a*4/5;
                d[i]=0xff000000u|((red>255?255:red)<<16)|((g>255?255:g)<<8)|(b>255?255:b);
            }else d[i]=(c&0xff00ffffu)|((red>255?255:red)<<16);
        }
    }
}
static void titleB57(unsigned t){
    int r=t%360;
    ringB57(verbRingC56,112,6*r,0);
    ringB57(verbRingA56,80,90+r,0);
    ringB57(verbRingB56,160,4*r,1);
    paintStamp54(layer57(verbTop56),0,16,320,32,256);
    paintStamp54(layer57(verbBot56),320+mid118()*2,16,320,32,256);
    const uint16_t *logo=layer57(verbLogo56);
    for(int y=0;y<32;y++)for(int x=0;x<208;x++){
        unsigned s=logo[y*208+x];
        if(!(s>>12))continue;
        uint32_t *d=row118(y+12)+x+216+mid118();
        unsigned a=(s>>12)*17,red=(*d>>16&255)+((s>>8&15)*a>>4);
        unsigned g=(*d>>8&255)+((s>>4&15)*a>>4),b=(*d&255)+((s&15)*a>>4);
        *d=0xff000000u|((red>255?255:red)<<16)|((g>255?255:g)<<8)|(b>255?255:b);
    }
    if(pane56!=2 && moon57<0)paintStamp54(layer57(verbHead56),236+mid118(),272,168,32,256);
    clockB57(t);
}
static void barsB57(unsigned t){
    const uint16_t *bar=layer57(verbBar56);
    for(int side=0;side<2;side++){
        unsigned delay=side?60:20;
        if(t<delay)continue;
        int x=side?width118()-32:16;
        int off=(int)(((t-delay)*5/2)%1024);
        for(int j=0;j<480;j++){
            int row=off-j;
            if((unsigned)row>=512)continue;
            paintStamp54(bar+16*row,x,side?479-j:j,16,1,224);
        }
    }
}
static void scrollB57(unsigned age){
    if(age<=17 || actor57==99)return;
    unsigned progress=age-17;
    if(progress*2>=256+profileWidth57)return;
    strip56(bannerB57(),256-(int)progress*2,252,2048,32,progress>=60?256:progress*256/60);
}

/* The small Hantei4 clips use their own local colour palettes. Read all
 * planes once per change. Two independent timelines share the maid slot. */
enum { idleBytes57=256*1024 };
typedef struct {
    uint32_t end;
    int16_t x,y;
    uint16_t w,h;
    uint32_t pos;
} IdleFrame57;
static unsigned char *idlePtr57[2];
static unsigned idleCount57[2];
static int idleRead57(int pick){
    unsigned char *dst=(unsigned char *)(bannerB57()+scrollWords57);
    unsigned used=0;
    idleCount57[0]=idleCount57[1]=0;
    for(int j=0;j<(pick==4?2:1);j++){
        const unsigned *entry=verbIdle57[pick==4?5+j:pick];
        unsigned n=entry[2],bytes=entry[1],head=36*1024+n*sizeof(IdleFrame57);
        if(!n || n>64 || bytes<=head || bytes>idleBytes57-used ||
           !load48(bank57,entry[0],dst+used,bytes))return 0;
        const IdleFrame57 *f=(const IdleFrame57 *)(dst+used+36*1024);
        unsigned end=0;
        for(unsigned i=0;i<n;i++,f++){
            if(f->end<=end || !f->w || !f->h || f->w>192 || f->h>192 ||
               f->pos<head || f->pos>=bytes || f->w*f->h>bytes-f->pos)return 0;
            end=f->end;
        }
        idlePtr57[j]=dst+used;idleCount57[j]=n;
        used+=(bytes+3u)&~3u;
    }
    return 1;
}
static void standB57(unsigned age){
    if(actor57==99 || !age)return;
    int stride=width118();
    unsigned alpha=age>=16?256:age*16;
    for(int j=actor57==4?1:0;j>=0;j--){
        unsigned n=idleCount57[j];
        if(!n)continue;
        unsigned char *data=idlePtr57[j];
        const uint32_t *pal=(const uint32_t *)data+256*variant57;
        const IdleFrame57 *f=(const IdleFrame57 *)(data+36*1024);
        unsigned t=age%f[n-1].end;
        while(t>=f->end)f++;
        const unsigned char *p=data+f->pos;
        int left=60+(actor57==4?(j?-24:24):0)+2*f->x;
        int top=448+2*f->y;
        for(int y=0;y<f->h;y++)for(int x=0;x<f->w;x++){
            unsigned k=*p++;
            int l=left+2*x,b=top+2*y;
            if(!k || (unsigned)l>=(unsigned)stride-1 || (unsigned)b>=479u)continue;
            uint32_t *d=row118(b)+l,c=pal[k];
            if(alpha==256)d[0]=d[1]=d[stride]=d[stride+1]=c;
            else for(int s=0;s<2;s++,d+=stride){
                d[0]=blend48(d[0],c,alpha);d[1]=blend48(d[1],c,alpha);
            }
        }
    }
}
static void overlayB57(unsigned now){
    unsigned t=1+ticksB57(now-entry57),age=ticksB57(now-changed57);
    barsB57(t);
    titleB57(t);
    if(t>=80 && moon57<0)scrollB57(age<t-62?age:t-62);
    for(int x=-(int)((2*t)%544);x<width118();x+=544)
        strip56(layer57(verbRule56),x,448,544,8,256);
    /* Delay the first pose with the counter and caption. A change
     * after the entrance has only the local 16-tick preparation. */
    if(t>=80 && age>16)standB57(age-16<t-79?age-16:t-79);
    if(actor57!=99)paintStamp54(nameB57(),8,380,256,80,age<16?16*age:256);
}


/* COLORSELECT00 has 16 px rows. The selected card extends 32 px
 * farther right; each following page reveals only its number and chip.
 * The AC palette is not the AACC palette for the same numeric slot. */
static void colorPanel84(unsigned pulse){
    if((unsigned)actor57>=25 || (unsigned)variant57>=36)return;
    for(int page=5;page>=0;--page){
        int col=(variant57/6+page)%6;
        unsigned opacity=page?130:256;
        for(int row=0;row<(page?6:7);row++){
            int i=6*col+row;
            int active=!page && (row==6?wild84:(!wild84 && variant57==i));
            int x=-120+4*row+22*page+(active?32:0),y=192+16*row+2*page;
            strip56(vbBars84+(active?0:row==6?2:1)*256*16,x,y,256,16,opacity);
            if(row==6){
                paintStamp54(vbRandom84,x+148,y,80,16,opacity);
                continue;
            }
            int tx=x+(page?224:204);
            unsigned swatch=vbPalette84[actor57][i];
            for(int j=0;j<10;j++)box48(x+224+j/4,y+3+j,19,1,swatch,opacity);
            for(int j=0;j<16;j++){
                const uint16_t *digits=vbDigits84+(page?16+j:j)*160;
                paintStamp54(digits+((i+1)/10)*16,tx,y+j,16,1,page?158:256);
                paintStamp54(digits+((i+1)%10)*16,tx+10,y+j,16,1,page?158:256);
            }
        }
    }
    /* Keep the white caption above the rear card stack. */
    paintStamp54(layer57(verbHead56),236+mid118(),272,168,32,256);
    paintStamp54(vbTitle84,36,168,128,24,256);
    int shift=pulse/128;
    for(int j=0;j<24;j++){
        paintStamp54(vbArrows84+j*64,164-shift,168+j,32,1,256);
        paintStamp54(vbArrows84+j*64+32,196+shift,168+j,32,1,256);
    }
}
