/* Re.ACT's STORY script owns two windows and two face slots. The
 * compressed book keeps the same page IDs used by saved chapter flags. */
#include "dramadata78.inc"
#ifndef MB_READER_TEST
extern void mb_story_se78(unsigned);
#define MB_CHARA78 "app0:/story78.bin"
#else
#ifndef MB_CHARA78
#define MB_CHARA78 "build/story78.bin"
#endif
#ifdef TEST_SE78
extern void mb_story_se78(unsigned);
#else
#define mb_story_se78(id) ((void)0)
#endif
#endif

/* Both source bitmaps are 512x512 BGR bottom-up and have their own
 * file header. Only the short GC sequence needs this memory. */
enum { tileSize78=786488 };
static unsigned char *stand78;
static unsigned loan78;
static void dropStand78(void){
    if(stand78)release51(stand78,&loan78);
    stand78=NULL;
}
static int openStand78(void){
    if(stand78)return 1;
    FILE *f=fopen(MB_CHARA78,"rb");
    if(!f)return 0;
    stand78=allocate51(tileSize78*2,&loan78);
    int ok=stand78 && load48(f,0,stand78,2*tileSize78) &&
        !memcmp(stand78,"BM",2) && !memcmp(stand78+tileSize78,"BM",2);
    fclose(f);
    if(!ok)dropStand78();
    return ok;
}
static void character78(unsigned opacity){
    if(!opacity || !openStand78())return;
    for(unsigned j=0;j<480;j++){
        const unsigned char *src=stand78+54+1536*(511-j);
        uint32_t *dst=ui48->out+640*j+64;
        for(unsigned i=0;i<512;i++,src+=3){
            unsigned a=src[tileSize78];
            if(!a)continue;
            unsigned rgb=src[0]|(src[1]<<8)|(src[2]<<16);
            dst[i]=blend48(dst[i],rgb,((a+(a>>7))*opacity)>>8);
        }
    }
}

/* The PC blits a 512px window at x=64. The nonempty span of its
 * supplied mask lies inside columns 80..507 of WINDOW00_M. */
static void storyPane78(unsigned row){
    panel49(0,144,row==1?22:320,428,128,row==2);
}
static void layout78(Line49 *line,const MbPage48 *p){
    unsigned rows=1,n=0,wide=0;
    for(unsigned i=0;i<line->len;i++){
        if(line->buf[i]==65535){n=0; ++rows;}
        else if(++n>wide)wide=n;
    }
    if(!ui48->bookGlyphs60){
        /* WI is the starting position. Only script newlines wrap the
         * Chinese text, including thirteen rows longer than 23 cells. */
        line->pitch=26;
        return;
    }
    if(!p->win)return;
    line->left=line->x=156;
    line->advance=wide<=23?18:414/wide;
    line->pitch=rows>5?104/(rows-1):26;
    if(rows>5)line->y=p->win==1?25:323;
    if(ui48->bookLanguage60==2 && rows>=5 && !(p->flags&2)){
        /* Both panes are 128 px tall. Reserve 24 px for the page mark. */
        line->y=p->win==1?24:322;
        line->pitch=100/(rows-1);
    }
}
/* Render the actual 4-bit book mask. The inactive row gets gray ink.
 * A second pass keeps the 2px black shadow behind each glyph. */
static void ink78(int x,int y,unsigned k,unsigned width,unsigned color){
    if(k>=(ui48->bookGlyphs60?ui48->bookGlyphs60:7724) ||
       !width || width>18 || x<0 || y<0 || x+(int)width>638 || y>460)return;
    const unsigned char *src=ui48->font+162*k;
    for(int pass=1;pass>=0;--pass){
        for(int j=0;j<18;j++){
            uint32_t *row=ui48->out+640*(y+j)+x+pass*1282;
            for(unsigned i=0;i<width;i++){
                unsigned col=width==18?i:i*18/width;
                unsigned a=((src[9*j+col/2]>>(col&1?0:4))&15)*17;
                if(a)row[i]=blend48(row[i],pass?0:color,a+(a>>7));
            }
        }
    }
}
static void text78(Line49 *line,unsigned end,unsigned color){
    while(line->pos<end){
        unsigned k=line->buf[line->pos++];
        if(k==65535){line->x=line->left;line->y+=line->pitch;continue;}
        ink78(line->x,line->y,k&0x7fff,line->advance,color);
        line->x+=line->advance;
    }
}

/* Keep the original MP boundaries without reallocating or rereading
 * the previous lines. Only localized reflow needs scaled offsets. */
static unsigned nextStop78(const MbPage48 *p,const Line49 *s){
    if(p->flags&3)return s->len;
    if(ui48->bookLanguage60){
        /* The localized book carries exact MP offsets (Chinese) and
         * sentence ends (English) on bit 15 of the last cell. */
        for(unsigned j=s->pos;j<s->len;j++){
            unsigned word=s->buf[j];
            if(word!=65535 && (word&0x8000))return j+1;
        }
        return s->len;
    }
    unsigned pg=p-mbPages48,lo=0,hi=sizeof append78/sizeof *append78;
    while(lo<hi){
        unsigned m=(lo+hi)/2;
        if(append78[m].page<pg)lo=m+1;else hi=m;
    }
    for(;lo<sizeof append78/sizeof *append78 && append78[lo].page==pg;lo++){
        unsigned stop=append78[lo].end;
        if(ui48->bookGlyphs60)stop=(stop*s->len+p->len/2)/p->len;
        if(stop>s->pos && stop<s->len)return stop;
    }
    return s->len;
}
static uint32_t behind78[24*24];
static unsigned markerAt78;
static void icon78(int x,int y,unsigned kind,unsigned frame){
    if(x>616)x=616;
    if(y>456)y=456;
    if(x<0 || y<0)return;
    markerAt78=640*y+x;
    const unsigned char *alpha=cursor78[(frame>>3)%3][kind];
    for(unsigned j=0;j<24;j++){
        uint32_t *row=ui48->out+markerAt78+j*640;
        memcpy(behind78+j*24,row,96);
        for(int k=0;k<24;k++){
            unsigned a=*alpha++;
            if(a)row[k]=blend48(row[k],0xffffff,a);
        }
    }
}
static void mark78(const MbPage48 *p,const Line49 *s,unsigned stop,unsigned frame){
    if(!stop || s->pos<stop)return;
    int x=s->left,y=s->y;
    unsigned i=stop;
    while(i && s->buf[i-1]==65535){--i;y-=s->pitch;}
    while(i && s->buf[--i]!=65535)x+=s->advance;
    unsigned kind=stop==s->len;
    for(unsigned j=0;j<sizeof override78/sizeof *override78;j++)
        if(override78[j].page==p-mbPages48 && override78[j].final==kind){kind^=1;break;}
    icon78(x,y,kind,frame);
}
static void unmark78(void){
    for(unsigned j=0;j<24;j++)
        memcpy(ui48->out+markerAt78+j*640,behind78+j*24,96);
}

/* GB 1/2 fold each 16px column/row toward its own midpoint. Leave
 * the newly revealed parts untouched. Source and target never alias. */
static unsigned pixel78(unsigned c){
    return 0xff000000u|((c&0xf800)<<8)|((c&0x7e0)<<5)|((c&31)<<3);
}
static void shutters78(const uint16_t *old,unsigned a,int horizontal){
    for(int i=0;i<(horizontal?30:40);i++){
        int d=horizontal?(int)a*40-(32-i)*255:((int)a+48)*48-(48-i)*255;
        int w=d/(horizontal?120:144);
        if(w<=0)continue;
        if(w>16)w=16;
        int dest=i*16+(16-w)/2;
        for(int j=0;j<w;j++){
            int from=i*16+j*16/w;
            if(horizontal){
                uint32_t *p=ui48->out+(dest+j)*640;
                for(int x=0;x<640;x++)p[x]=pixel78(old[from*640+x]);
            }else for(int y=0;y<480;y++)ui48->out[y*640+dest+j]=pixel78(old[y*640+from]);
        }
    }
}
static void shake78(int dx,int dy,const uint32_t *image){
    for(int j=0;j<480;j++){
        int sy=j-dy;
        uint32_t *p=ui48->out+j*640;
        for(int i=0;i<640;i++){
            int sx=i-dx;
            if((unsigned)sx>=640 || (unsigned)sy>=480)p[i]=0xff000000u;
            else p[i]=image?image[sy*640+sx]:pixel78(ui48->scene[sy*640+sx]);
        }
    }
}

/* Special GB 42,10,3. The shipped 8-bit mask has an inverted grayscale
 * palette and bottom-up scan lines. Load only for these two transitions. */
static uint8_t *fadeMap78(void){
    FILE *f=fopen(MB_CHARA78,"rb");
    if(!f)return NULL;
    uint8_t *mask=malloc(640*480);
    if(mask && !load48(f,2*tileSize78+1078,mask,640*480)){free(mask);mask=NULL;}
    fclose(f);
    return mask;
}
static void masked78(const uint16_t *old,const uint8_t *mask,int weight){
    for(unsigned y=0;y<480;y++){
        const uint8_t *m=mask+(479-y)*640;
        for(unsigned x=0;x<640;x++){
            unsigned i=y*640+x;
            int a=weight-256+m[x];
            if(a>0)ui48->out[i]=a>=255?pixel78(old[i]):blend48(ui48->out[i],pixel78(old[i]),a);
        }
    }
}
static int fold78(int at,int i,int step){
    int w=(i-step)/2;
    if(w>=4)return at;
    if((at&3)>=w)return -1;
    return (at&~3)+(at&3)*4/w;
}
/* FS dissolves only its 128x172 face cell. The other window, lettering
 * and speaker stay on screen. The archive omits the empty 8px border. */
static void disappear78(const Event49 *e,unsigned rem,const uint16_t *columns){
    const unsigned y0=e->id>=2048?304:8;
    int a=(int)(rem*255/e->frames);
    for(int y=0;y<156;y++){
        int sy=e->fx==5?fold78(y,(y+8)/4+20,53-53*rem/e->frames):y;
        int opacity=255;
        if(e->fx==1)opacity=a;
        if(e->fx==3){
            int lo=a>127?2*a-255:0,hi=a>127?255:2*a;
            opacity=lo+(hi-lo)*(y+8)/171;
        }
        unsigned row=(y0+y)*640+32;
        for(int x=0;x<112;x++){
            int sx=e->fx==4?fold78(x,(x+8)/4+10,42-42*rem/e->frames):x;
            unsigned pos=columns?(y0+y)*640+columns[x+32]:row+x;
            unsigned bg=pixel78(ui48->scene[pos]);
            if(rem && sx>=0 && sy>=0){
                unsigned c=ui48->portrait50[sy*112+sx],alpha=(c>>24)*opacity/255;
                if(alpha)bg=alpha==255?c:blend48(bg,c,alpha);
            }
            ui48->out[row+x]=bg;
        }
    }
}

/* Window state is captured at each effect command, before the next MD.
 * This keeps the previous speaker visible through flashes and shake. */
static void layer78(const Layer78 *l){
    if(!l->mask)return;
    if(l->mask&1)box48(0,0,640,480,0,128);
    if(l->mask&2)storyPane78(1);
    if(l->mask&4)storyPane78(2);
    portrait49(0,l->top,24,0);
    portrait49(0,l->bottom,24,296);
    const unsigned ids[]={l->narration,l->first,l->second};
    for(unsigned i=0;i<3;i++){
        unsigned pg=ids[i];
        if(pg>=4295)continue;
        Line49 line;
        const MbPage48 *p=mbPages48+pg;
        if(prepare49(&line,p,0)){
            layout78(&line,p);
            text78(&line,line.len,l->active==pg?0xffffff:0x808080);
        }
    }
}
#ifdef MB_READER_TEST
#define mb_fade78(tick) ((void)0)
#else
extern void mb_fade78(unsigned tick);
#endif
