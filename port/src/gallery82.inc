/* Contact sheets for EXTRA. Only the current eight covers are resident,
 * in existing scene scratch. A missing, old or damaged optional bank is
 * recoverable: use named tiles and let the original viewers run normally. */
#include "gallerytext82.inc"
#ifndef GALLERY_FILE82
#define GALLERY_FILE82 LIB_PATH59 "gallery82.bin"
#endif
enum { per82=8, poster82=140*105, film82=192*144, gold82=0xffdd98, pearl82=0xfff6e8 };
_Static_assert(sizeof(ui48->scene)>=2*per82*poster82 && sizeof(ui48->scene)>=2*3*film82,
               "gallery page exceeds scene cache");
static unsigned shelfBits82;
static void covers82(int tab,int first,int n){
    const unsigned tag=0x4c820000u+start59[tab]+first;
    if(ui48->bg==tag)return;
    ui48->bg=tag;shelfBits82=0;
    FILE *f=fopen(GALLERY_FILE82,"rb");
    if(!f)return;
    unsigned head[4],dir[COUNT50(entries59)][2];
    const unsigned begin=sizeof head+sizeof dir;
    if(load48(f,0,head,sizeof head) && head[0]==0x32384c47 && head[1]==COUNT50(entries59) &&
       head[2]>=begin && head[2]<=begin+sizeof(entries59)/sizeof(*entries59)*2*film82 &&
       load48(f,sizeof head,dir,sizeof dir) && head[3]==checkBank81(dir,sizeof dir)){
        unsigned words=tab==2?film82:poster82;
        for(int j=0;j<n;j++){
            int ix=start59[tab]+first+j;
            if(!available59(entries59[ix].lock))continue;
            unsigned off=dir[ix][0],len=2*words;
            uint16_t *dst=ui48->scene+j*words;
            if(off>=begin && off<=head[2] && len<=head[2]-off &&
               load48(f,off,dst,len) && checkBank81(dst,len)==dir[ix][1])shelfBits82|=1u<<j;
        }
    }
    fclose(f);
}
static void typeset82(int x,int y,unsigned k,unsigned ink){
    unsigned w=glyph82[k].w,h=glyph82[k].h;
    if(x<0 || y<0 || w>640-x || h>480-y)return;
    const unsigned char *m=coverage82+glyph82[k].off;
    for(unsigned j=0,n=0;j<h;j++){
        unsigned *d=ui48->out+x+(y+j)*640;
        for(unsigned i=0;i<w;i++,n++){
            unsigned a=((n&1)?m[n/2]&15:m[n/2]>>4)*17;
            if(a)d[i]=blend48(d[i],ink,a);
        }
    }
}
static void albumPhrase82(int x,int y,int key,unsigned ink){
    unsigned k=key+7*extraLanguage60();
    if(k<sizeof crossAlbum109 && extraCross109())k=crossAlbum109[k];
    typeset82(x-glyph82[k].w/2,y-glyph82[k].h/2,k,ink);
}
static int latin82(unsigned char ch,int large){
    if(ch>='a' && ch<='z')ch-=32;
    return 21+(large?64:0)+(ch>=32 && ch<96?ch-32:'?'-32);
}
static void title82(int x,int y,int w,const char *name,int large,unsigned ink){
    int span=0,n=0;
    for(const char *s=name;*s;s++){
        int step=glyph82[latin82(*s,large)].step;
        if(span+step>w)break;
        span+=step;n++;
    }
    x+=(w-span)/2;
    for(int j=0;j<n;j++){
        int k=latin82(name[j],large);
        typeset82(x,y-(int)glyph82[k].h/2,k,ink);
        x+=glyph82[k].step;
    }
}
static void diamond82(int x,int y,int r,unsigned ink){
    for(int i=-r;i<=r;i++){
        int n=r-(i<0?-i:i);
        box48(x-n,y+i,n*2+1,1,ink,256);
    }
}
static void rule82(int x,int y,int w,int h,int ink){
    box48(x,y,w,1,ink,256);box48(x,y+h-1,w,1,ink,256);
    box48(x,y,1,h,ink,256);box48(x+w-1,y,1,h,ink,256);
}
static void crescent82(int x,int y,int r,unsigned ink){
    for(int j=-r;j<=r;j++)for(int i=-r;i<=r;i++){
        int a=i+r/2,b=j+r/3;
        if(i*i+j*j<=r*r && a*a+b*b>r*r)
            ui48->out[(y+j)*640+x+i]=0xff000000u|ink;
    }
}
/* Sixteen positions of the terminator on a lit sphere. The page number
 * selects the phase. Do not stamp the old diamond inside the dark limb. */
static void moonPage85(int tab,int page){
    int phase=(2+page+tab*3)&15, waxing=phase<=8;
    int q=waxing?phase:16-phase;
    static const int cosine[]={256,237,181,98,0,-98,-181,-237,-256};
    for(int j=-14;j<=14;j++)for(int i=-14;i<=14;i++){
        int d=i*i+j*j;
        if(d>196)continue;
        int limb=14;
        while(limb*limb+j*j>196)limb--;
        int v=(waxing?i:-i)*256-cosine[q]*limb;
        int w=v<=-128?0:v>=128?256:v+128;
        unsigned c=blend48(0x433b69,gold82,w);
        unsigned *p=ui48->out+(27+j)*640+33+i;
        *p=blend48(*p,c,d>169?(197-d)*9:256);
    }
}
static void libraryTitle65(int tab){
    if(tab!=4 || !galleryPaint82)pendingRoot60=NULL;
    /* Midnight sky, deterministic starlight and an unbroken top rail. */
    for(int j=0;j<480;j++){
        int y=j-230;
        unsigned c=blend48(0x0c0a23,0x442071,194-y*y/340);
        unsigned *dst=ui48->out+j*640;
        for(int i=0;i<640;i++)dst[i]=c;
    }
    unsigned r=29783;
    for(int i=0;i<490;i++){
        r=r*1664525u+1013904223u;int x=4+(r>>12)%632;
        r=r*1664525u+1013904223u;int y=4+(r>>12)%472;
        if(i%31==0)diamond82(x,y,1,0xac8dc4);
        else spot51(x,y,0xe4e0ff,52+(r>>25));
    }
    for(int i=0;i<2;i++){
        int x=i?412:157;
        box48(x,29,71,1,0x9d78ae,256);
        diamond82(i?412:228,29,3,gold82);
        diamond82(i?484:156,29,1,0x9d78ae);
    }
    mask59(320,28,0,pearl82);

    box48(16,55,608,37,0x0d0a21,202);
    box48(16,55,608,1,0x765889,256);
    box48(16,92,608,1,0x9871ac,256);
    for(int i=0;i<5;i++){
        int x=16+608*i/5,w=16+608*(i+1)/5-x;
        if(i==tab){
            for(int j=0;j<36;j++)box48(x,56+j,w,1,blend48(0x46266f,0x855492,j*7),256);
            box48(x,91,w,2,gold82,256);
            diamond82(x+w/2,92,4,gold82);
        }else if(i>0 && i!=tab+1)box48(x,64,1,20,0x554264,256);
        mask59(x+w/2,73,i==4?10:i+1,i==tab?pearl82:0xc4bada);
    }
}
static void lock82(int x,int y,unsigned ink){
    for(int i=0;i<8;i++){
        int u=7-i,w=u>6?3:u>4?5:u>2?6:7;
        box48(x-w,y-12+i,2*w+1,1,ink,256);
    }
    box48(x-4,y-9,9,7,0x282340,256);
    box48(x-10,y-4,21,15,ink,256);
    diamond82(x,y+2,2,0x241f3d);box48(x-1,y+3,3,4,0x241f3d,256);
}
static void posterFrame82(int tab,int slot,int chosen,const GalleryEntry59 *e){
    int op=tab==2,open=available59(e->lock),visible=open && (shelfBits82&(1u<<slot));
    int w=op?192:140,h=op?144:105;
    int x=op?20+slot*204:19+154*(slot%4),y=op?154:109+138*(slot/4);
    int mid=x+w/2,base=y+h,caption=op?36:23;
    unsigned frame=chosen?gold82:open?0x947ba9:0x65597a;
    if(chosen){
        rule82(x-4,y-4,w+8,h+caption+8,0xbd7c71);
        rule82(x-3,y-3,w+6,h+caption+6,gold82);
        rule82(x-2,y-2,w+4,h+caption+4,pearl82);
    }
    rule82(x-1,y-1,w+2,h+caption+2,frame);
    if(visible){
        const uint16_t *p=ui48->scene+slot*w*h;
        for(int j=0;j<h;j++){
            unsigned *d=ui48->out+(y+j)*640+x;
            for(int i=0;i<w;i++){
                unsigned c=*p++;
                d[i]=0xff000000|((c&0xf800)<<8)|((c&0x7e0)<<5)|((c&31)<<3);
            }
        }
    }else{
        for(int j=0;j<h;j++){
            int v=j-h/2;
            unsigned c=blend48(0x100e25,0x342851,225-v*v/24);
            box48(x,y+j,w,1,c,256);
        }
        int cy=y+h/2;
        for(int k=0;k<2;k++){
            box48(mid-53+72*k,cy,35,1,0x72547f,256);
            diamond82(mid-53+106*k,cy,2,0x9377a3);
        }
        if(open)crescent82(mid,cy,14,0xc3a5e7);
        else lock82(mid,cy,chosen?gold82:0x9884ae);
    }
    if(open && (tab==1 || op)){
        box48(x+w-24,base-23,24,23,0x110b26,184);
        for(int j=-6;j<=6;j++)box48(x+w-16,base-12+j,12-2*(j<0?-j:j),1,pearl82,256);
    }
    box48(x,base,w,caption,chosen?gold82:open?0x191331:0x131127,256);
    title82(x,base+caption/2+1,w,e->name,op,chosen?0x22162b:open?pearl82:0xaaa0be);
    if(chosen){
        diamond82(x-2,y-2,4,pearl82);
        diamond82(x+w+1,y-2,4,pearl82);
    }
}
static void shelf59(int tab,int row,int err){
    int count=start59[tab+1]-start59[tab],page=row/per82,pages=(count+per82-1)/per82;
    int first=page*per82,n=count-first,unlocked=0;
    if(n>per82)n=per82;
    const GalleryEntry59 *all=entries59+start59[tab],*e=all+row;
    for(int i=0;i<count;i++)unlocked+=available59(all[i].lock);
    covers82(tab,first,n);
    libraryTitle65(tab);moonPage85(tab,page);
    char num[24];
    snprintf(num,sizeof num,"%02d / %02d",unlocked,count);
    title82(48,28,82,num,1,gold82);
    snprintf(num,sizeof num,"%02d / %02d",page+1,pages);
    title82(531,28,95,num,1,pearl82);
    if(tab==2)albumPhrase82(320,122,3,0xd9c8ee);
    for(int i=0;i<n;i++)posterFrame82(tab,i,first+i==row,all+first+i);
    if(pages>1){
        for(int i=0;i<pages;i++){
            int x=320+13*i-13*(pages-1)/2;
            diamond82(x,389,i==page?4:2,i==page?gold82:0x9174af);
        }
    }else for(int i=0;i<count;i++)diamond82(301+i*19,362,i==row?5:2,i==row?gold82:0x9174af);
    box48(16,399,608,37,0x100c27,195);
    box48(16,399,608,1,0x745984,256);
    title82(21,418,92,e->series,1,gold82);
    diamond82(118,418,2,0xa88db1);
    title82(126,418,230,e->name,1,pearl82);
    if(err || !available59(e->lock))mask59(490,418,err?7:6,err?0xff9f93:0xd6c8e8);
    else if(tab==1){
        albumPhrase82(419,418,5,pearl82);
        title82(474,418,132,"START  ED",0,gold82);
    }else albumPhrase82(490,418,tab==2?5:6,pearl82);
    albumPhrase82(320,457,0,0xe1d6fa);
}
static void info82(const GalleryEntry59 *e,int row,int color){
    (void)row;
    int variants=e->tab==3 && e->bank==2;
    box48(0,0,640,40,0x0d0a25,214);
    box48(0,40,640,1,gold82,213);
    title82(15,20,154,e->series,1,gold82);
    title82(180,20,280,e->name,1,pearl82);
    if(variants){
        char label[16];
        snprintf(label,sizeof label,"%d / 4",color+1);
        title82(537,20,88,label,1,pearl82);
    }
    box48(0,440,640,40,0x0d0a25,214);
    albumPhrase82(320,460,variants?2:1,pearl82);
}
static int move82(int row,int n,int tab,unsigned k){
    if(k&(SCE_CTRL_SQUARE|SCE_CTRL_TRIANGLE)){
        int pages=(n+per82-1)/per82;
        int page=(row/per82+(k&SCE_CTRL_TRIANGLE?1:pages-1))%pages;
        int next=page*per82+row%per82;
        return next<n?next:n-1;
    }
    int delta=tab==2?1:4;
    if(k&SCE_CTRL_LEFT)return (row+n-1)%n;
    if(k&SCE_CTRL_RIGHT)return (row+1)%n;
    if(k&SCE_CTRL_DOWN)return row+delta<n?row+delta:row%delta;
    if(k&SCE_CTRL_UP)return row>=delta?row-delta:row+(n-1-row)/delta*delta;
    return row;
}

/* Scale the AACC PNG from its original alpha bounds exactly once, before
 * releasing png_decode's buffer. MBAC and MB already composite their RLE
 * into the logical surface. Sample that surface directly at panel density.
 * UI overlays use the logical view so a low-memory retry remains complete. */
typedef struct {
    int want,w,l,t,sw,sh;
    unsigned char *png;
    int info;
} PortraitView82;
static PortraitView82 viewSource82;
static unsigned sampleAlbum82(const unsigned char *p,unsigned bg){
    unsigned a=p[3];
    return a?blend48(bg,(p[0]<<16)|(p[1]<<8)|p[2],a+(a==255)):bg;
}
static unsigned axisAlbum82(int i,int n,int dim){
    int x=((2*i+1)*n*128)/dim-128;
    return x<0?0:x>(n-1)*256?(n-1)*256:x;
}
static void paintView99(ExtraCanvas60 canvas,const PortraitView82 *p,int bands){
    if(canvas.w<=0 || canvas.w>960 || canvas.h<=0 || canvas.pitch<canvas.w)return;
    int sw=p->png?p->sw:640,sh=p->png?p->sh:480;
    int dw=canvas.w,dh=canvas.h;
    if(canvas.w==960 && !p->png){
        /* Preserve the whole 4:3 composition. The viewer extends the backdrop
         * separately to the panel edges, with no crop of the source. */
        dw=(canvas.h*4+1)/3;
    }
    if(p->png){
        /* Identical logical margins and round-to-nearest on both surfaces. */
        int limit=(canvas.w*628+320)/640;
        dh=(canvas.h*470+240)/480;
        if(sw*dh>sh*limit){dw=limit;dh=(sh*dw+sw/2)/sw;}
        else dw=(sw*dh+sh/2)/sh;
        if(dw<1)dw=1;
        if(dh<1)dh=1;
        for(int y=0;y<canvas.h;y++){
            int dy=y*480/canvas.h-215;
            unsigned col=blend48(0x110b22,0x463566,234-dy*dy/304);
            uint32_t *row=canvas.buf+y*canvas.pitch;
            for(int x=0;x<canvas.w;x++)row[x]=col;
        }
    }
    unsigned xs[960];
    for(int x=0;x<dw;x++)xs[x]=axisAlbum82(x,sw,dw);
    for(int y=0;y<dh;y++){
        uint32_t *dst=canvas.buf+(y+(canvas.h-dh)/2)*canvas.pitch+(canvas.w-dw)/2;
        unsigned yv=axisAlbum82(y,sh,dh);
        int iy=yv>>8,iy2=iy+1<sh?iy+1:iy;
        if(bands && iy>40 && iy2<440)continue;
        if(p->png){
            const unsigned char *a=p->png+4*((p->t+iy)*p->w+p->l),*b=a+4*(iy2-iy)*p->w;
            unsigned bg=*dst;
            for(int x=0;x<dw;x++){
                int k=xs[x]>>8,n=k+1<sw?k+1:k;
                if(!(a[k*4+3]|a[n*4+3]|b[k*4+3]|b[n*4+3]))continue;
                unsigned top=blend48(sampleAlbum82(a+k*4,bg),sampleAlbum82(a+n*4,bg),xs[x]&255);
                unsigned low=blend48(sampleAlbum82(b+k*4,bg),sampleAlbum82(b+n*4,bg),xs[x]&255);
                dst[x]=blend48(top,low,yv&255);
            }
        }else{
            const uint32_t *a=ui48->out+640*iy,*b=ui48->out+640*iy2;
            for(int x=0;x<dw;x++){
                int k=xs[x]>>8,n=k+1<sw?k+1:k;
                unsigned top=blend48(a[k],a[n],xs[x]&255),low=blend48(b[k],b[n],xs[x]&255);
                dst[x]=blend48(top,low,yv&255);
            }
        }
    }
}

#include "gallery_wide117.inc"
static void paintAlbum82(ExtraCanvas60 canvas){
    if(canvas.w==960){
        if(!viewSource82.png)galleryBackdrop117(canvas,viewSource82.want);
        paintView99(canvas,&viewSource82,0);
        if(viewSource82.info)galleryInfo117(canvas);
        return;
    }
    paintView99(canvas,&viewSource82,0);
    /* Keep all unoccluded pixels in the original PNG pass. Only the
     * header and footer (including their filter footprint) need the UI. */
    if(viewSource82.png && viewSource82.info){
        const PortraitView82 overlay={0};
        paintView99(canvas,&overlay,1);
    }
}
