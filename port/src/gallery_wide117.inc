/* Compose a native panel from the authored contact-sheet elements. Horizontal
 * expansion belongs to the sky, tab rails and gaps. Covers, labels and
 * controls retain their own aspect ratios. No additional frame is allocated. */
static int wideGallery117(void){
#if (defined(__vita__) && defined(__arm__)) || defined(TEST_GALLERY_WIDE117)
    extern unsigned mb_fullscreen116(void);
    return !!mb_fullscreen116();
#else
    return 0;
#endif
}
static int shelfTab117,shelfRow117,shelfTotal117;
static unsigned listening117,elapsed117,duration117;
static const GalleryEntry59 *viewEntry117;
static int viewColor117;

static void galleryBackdrop117(ExtraCanvas60 v,int portrait){
    for(int y=0;y<v.h;y++){
        int d=((2*y+1)*480)/(2*v.h)-(portrait?215:230);
        unsigned c=portrait?blend48(0x110b22,0x463566,234-d*d/304):
                            blend48(0x0c0a23,0x442071,194-d*d/340);
        uint32_t *p=v.buf+y*v.pitch;
        for(int x=0;x<v.w;x++)p[x]=c;
    }
    if(portrait)return;
    unsigned r=7235;
    for(int i=0;i<685;i++){
        r=r*1664525u+1013904223u;int x=4+(r>>12)%(v.w-8);
        r=r*1664525u+1013904223u;int y=4+(r>>12)%(v.h-8);
        extraRule60(v,x,y,1,1,0xe4e0ff,52+(r>>25));
        if(i%31==0){
            extraRule60(v,x-1,y,3,1,0xac8dc4,160);
            extraRule60(v,x,y-1,1,3,0xac8dc4,160);
        }
    }
}
static int galleryScale117(int n){return (n*17+7)/15;}
static void galleryPart117(ExtraCanvas60 v,int l,int t,int w,int h,int x,int y,int dw,int dh){
    if(w<1 || h<1 || l<0 || t<0 || l+w>640 || t+h>480 || x<0 || y<0 ||
       dw<1 || dh<1 || x+dw>v.w || y+dh>v.h || dw>960)return;
    unsigned xs[960];
    for(int i=0;i<dw;i++)xs[i]=axisAlbum82(i,w,dw);
    for(int j=0;j<dh;j++){
        unsigned q=axisAlbum82(j,h,dh);
        const uint32_t *a=ui48->out+640*(t+(q>>8))+l,*b=(int)(q>>8)<h-1?a+640:a;
        uint32_t *d=v.buf+(y+j)*v.pitch+x;
        if(w==1){
            unsigned c=blend48(*a,*b,q&255);
            for(int i=0;i<dw;i++)d[i]=c;
            continue;
        }
        for(int i=0;i<dw;i++){
            int k=xs[i]>>8,n=k+1<w?k+1:k;
            unsigned u=blend48(a[k],a[n],xs[i]&255),b0=blend48(b[k],b[n],xs[i]&255);
            d[i]=blend48(u,b0,q&255);
        }
    }
}
/* Stretch only a clear interior column. Both groups keep their margins. */
static void galleryRail117(ExtraCanvas60 v,int l,int t,int w,int h,int cut,int x,int right){
    int y=galleryScale117(t),dh=galleryScale117(t+h)-y;
    int a=galleryScale117(cut-l),b=galleryScale117(l+w-cut);
    galleryPart117(v,l,t,cut-l,h,x,y,a,dh);
    galleryPart117(v,cut,t,1,h,x+a,y,right-x-a-b,dh);
    galleryPart117(v,cut,t,l+w-cut,h,right-b,y,b,dh);
}
static void galleryCenter117(ExtraCanvas60 v,int l,int t,int w,int h){
    int dw=galleryScale117(w),y=galleryScale117(t);
    galleryPart117(v,l,t,w,h,(v.w-dw)/2,y,dw,galleryScale117(t+h)-y);
}
/* The standard information sheet is the fallback for failed uploads. On a
 * native panel draw its masks again so the series and colour number follow
 * the outer edges instead of staying pinned to the picture's bounds. */
static void infoGlyph117(ExtraCanvas60 v,int x,int cy,unsigned k,unsigned ink){
    int w=glyph82[k].w,h=glyph82[k].h;
    const unsigned char *m=coverage82+glyph82[k].off;
    if(x<0 || x+w>v.w || cy-h/2<0 || cy+h-h/2>v.h)return;
    for(int j=0,n=0;j<h;j++){
        uint32_t *d=v.buf+(cy+j-h/2)*v.pitch+x;
        for(int i=0;i<w;i++,n++){
            unsigned a=((n&1)?m[n/2]&15:m[n/2]>>4)*17;
            if(a)d[i]=blend48(d[i],ink,a);
        }
    }
}
static void infoText117(ExtraCanvas60 v,int anchor,int cy,int align,const char *s,unsigned ink){
    int width=0;
    for(const char *p=s;*p;p++)width+=glyph82[latin82(*p,1)].step;
    int x=anchor-align*width/2;
    for(;*s;s++){
        int k=latin82(*s,1);
        infoGlyph117(v,x,cy,k,ink);
        x+=glyph82[k].step;
    }
}
static void galleryTabs117(ExtraCanvas60 v){
    int h=galleryScale117(55),side=galleryScale117(150);
    if(shelfTab117==4){
        /* The legacy fixed-pitch "001 / 117" overlaps the left flourish.
         * Typeset it in the same compact atlas as the other counters. */
        char s[24];
        snprintf(s,sizeof s,"%03d / %03d",shelfRow117,shelfTotal117);
        galleryPart117(v,0,0,49,55,0,0,galleryScale117(49),h);
        infoText117(v,62,32,0,s,gold82);
        galleryCenter117(v,170,0,300,55);
    }else{
        galleryPart117(v,0,0,150,55,0,0,side,h);
        galleryCenter117(v,150,0,340,55);
    }
    galleryPart117(v,490,0,150,55,v.w-side,0,side,h);
    for(int i=0;i<5;i++){
        int l=16+608*i/5,w=16+608*(i+1)/5-l;
        int x=18+(v.w-36)*i/5,r=18+(v.w-36)*(i+1)/5;
        int dw=galleryScale117(w-4),mid=(x+r-dw)/2;
        /* The selected tab's notch and the translated mask stay centred.
         * Only the empty portions either side are extended. */
        int dh=galleryScale117(98)-h;
        galleryPart117(v,l,55,1,43,x,h,1,dh);
        galleryPart117(v,l+1,55,1,43,x+1,h,mid-x-1,dh);
        galleryPart117(v,l+2,55,w-4,43,mid,h,dw,dh);
        galleryPart117(v,l+w-2,55,1,43,mid+dw,h,r-mid-dw,dh);
    }
}
static void galleryMusic117(ExtraCanvas60 v){
    galleryRail117(v,16,113,607,243,476,18,942);
    if(listening117 && duration117){
        galleryRail117(v,16,363,607,49,424,18,942);
        galleryRail117(v,16,418,607,14,424,18,942);
        extraRule60(v,18,467,924,7,0x160e2b,256);
        extraRule60(v,36,468,888,5,0x463566,256);
        extraRule60(v,36,468,(uint64_t)elapsed117*888/duration117,5,0xffdb9b,256);
    }else{
        extraRule60(v,18,411,924,79,0x160e2b,236);
        galleryCenter117(v,180,363,280,69);
    }
    extraRule60(v,18,496,924,39,0x0a071b,230);
    galleryCenter117(v,40,438,560,34);
}
static void paintShelf117(ExtraCanvas60 v){
    if(v.w!=960 || v.h!=544 || v.pitch<v.w)return;
    galleryBackdrop117(v,0);
    galleryTabs117(v);
    int tab=shelfTab117;
    if(tab==4){galleryMusic117(v);return;}
    int n=start59[tab+1]-start59[tab]-(shelfRow117/per82)*per82;
    if(n>per82)n=per82;
    if(tab==2){
        galleryCenter117(v,225,102,190,40);
        for(int i=0;i<n;i++)
            galleryPart117(v,14+204*i,148,204,192,14+315*i,158,302,284);
        galleryPart117(v,270,355,100,16,423,435,113,18);
    }else{
        for(int i=0;i<n;i++){
            int col=i%4,row=i/4;
            galleryPart117(v,13+154*col,103+138*row,152,138,
                           23+246*col,114+162*row,176,160);
        }
        galleryPart117(v,200,383,240,13,344,437,272,15);
    }
    galleryRail117(v,16,399,608,37,359,18,942);
    galleryCenter117(v,40,437,560,42);
}
static void bindShelf117(int tab,int row){
    if(!wideGallery117())return;
    shelfTab117=tab;shelfRow117=row;
    galleryPaint82=paintShelf117;
    pendingRoot60=(const unsigned char*)ui48->out;
}
static void presentShelf117(int tab,int row){
    bindShelf117(tab,row);
    show48();
    pendingRoot60=NULL;galleryPaint82=NULL;
}
static void galleryInfo117(ExtraCanvas60 v){
    if(!viewEntry117)return;
    int variants=viewEntry117->tab==3 && viewEntry117->bank==2;
    extraRule60(v,0,0,v.w,47,0x0d0a25,256);
    extraRule60(v,0,46,v.w,1,gold82,213);
    extraRule60(v,0,v.h-46,v.w,46,0x0d0a25,256);
    infoText117(v,20,23,0,viewEntry117->series,gold82);
    infoText117(v,v.w/2,23,1,viewEntry117->name,pearl82);
    if(variants){
        char label[16];
        snprintf(label,sizeof label,"%d / 4",viewColor117+1);
        infoText117(v,v.w-20,23,2,label,pearl82);
    }
    unsigned k=(variants?2:1)+7*extraLanguage60();
    if(k<sizeof crossAlbum109 && extraCross109())k=crossAlbum109[k];
    infoGlyph117(v,(v.w-glyph82[k].w)/2,v.h-23,k,pearl82);
}
