/* Script-driven Re.ACT presentation. Draw the scene once, then append only
 * the new glyphs. No reads or portrait decoding during the type-on effect. */
#include "storyboard49.inc"
/* The supplied Re.ACT clip shows the skyline in ARC_START even though
 * this installation's script points GB 5 at the school. Match the clip
 * during the white fade as well as on the three dialogue pages. */
static unsigned arcBackdrop84(unsigned id){
    return session48.kind==1 && !session48.round && session48.player==1 && id==85?84:id;
}
static unsigned scene49(const MbPage48 *p){
    if(p->bg==65535)return 80+session48.stage;
    if(p->flags&1)return arcBackdrop84(80+p->bg);
    return p->bg>=81 && p->bg<=100?4096+p->bg:p->bg;
}
static void panel49(int kind,int x,int y,int w,int h,int lower){
    if(!ui48->windows49){
        box48(x,y,w,h,kind?0:0x05003c,kind?160:104);
        return;
    }
    const uint8_t *data=ui48->windows49+kind*(4+64*256);
    uint32_t ink;memcpy(&ink,data,4);data+=4;
    for(int j=0;j<h;j++){
        int v=kind?j*256/h:lower*128+j*128/h;
        const uint8_t *row=data+64*v;
        uint32_t *dst=ui48->out+(y+j)*640+x;
        for(int i=0;i<w;i++){
            unsigned a=row[i*64/w];
            dst[i]=blend48(dst[i],ink,kind?a*3/4:a);
        }
    }
}
static void portrait49(unsigned arc,unsigned value,int x,int y){
    if(value>=2048)return;
    unsigned id=value/64,pose=value%64;
    if(arc && pose>=12 && !ui48->offsets[128+2048+value])pose-=12;
    /* The PC draws the full 128 x 172 cell at FI(x,y), including
       8 transparent pixels on each edge. R48/R49 data remains readable. */
    if(ui48->offsets[4223]==0x3530424du)face48(arc,id,pose,x-14,y+8,156);
    else face48(arc,id,pose,x-10,y+14,148);
}
typedef struct {uint16_t buf[512];int x,y,left,advance,pitch;unsigned pos,len,arc;} Line49;
static int prepare49(Line49 *line,const MbPage48 *p,unsigned layout){
    line->pos=0;line->arc=0;line->len=p->len;line->advance=18;line->pitch=24;
    unsigned rows=0,columns=0;
    if(ui48->bookGlyphs60){
        unsigned page=(unsigned)(p-mbPages48);
        if(page>=bookPages60)return 0;
        const uint16_t *entry=(const uint16_t*)(ui48->font+162*ui48->bookGlyphs60+page*8);
        unsigned offset=entry[0]|((unsigned)entry[1]<<16);
        line->len=entry[2];rows=entry[3]&255;columns=entry[3]>>8;
        unsigned total=ui48->bookEnd60-ui48->bookStart60;
        if(line->len>512 || offset>total || 2*line->len>total-offset ||
           !load48(ui48->book,ui48->bookStart60+offset,line->buf,2*line->len))return 0;
        /* The high bit marks the last pair of letters in a sentence,
           in the English book or a supplied Chinese MP cue. 0xffff remains a hard wrap. */
        unsigned mask=ui48->bookLanguage60 && !(p->flags&2)?0x7fff:0xffff;
        for(unsigned i=0;i<line->len;i++)
            if(line->buf[i]!=65535 && (line->buf[i]&mask)>=ui48->bookGlyphs60)return 0;
    }else if(p->len>256 || !load48(ui48->book,p->off,line->buf,p->len*2))return 0;
    if(!p->win){
        line->x=64;line->y=24;
        if(rows){
            line->y=24+(17-(int)rows)*12;
            if(columns>28)line->advance=512/columns;
        }
    }
    else if(layout==2){line->x=156;line->y=184;}
    else if(layout==1){line->x=p->win==1?156:28;line->y=p->win==1?80:296;}
    else{line->x=156;line->y=p->win==1?32:336;}
    line->left=line->x;
    return 1;
}
/* The supplied STORY book contains 25/26-character rows. Fit their 18 px
 * glyphs into a narrower cell, preserving every source column and the
 * authored line breaks. The normal 18 px renderer handles every arcade row. */
static void narrow54(int x,int y,unsigned k,unsigned width){
    if(!width || width>=18 || k>=7724 || x<0 || x+(int)width>=640 || y<0 || y>461)return;
    const unsigned char *src=ui48->font+162*k;
    for(int j=0;j<18;j++){
        unsigned pos=0;
        for(unsigned i=0;i<width;i++){
            unsigned sum=0,end=(i+1)*18;
            while(pos<end){
                unsigned col=pos/width,next=(col+1)*width;
                if(next>end)next=end;
                sum+=((src[j*9+col/2]>>(col%2?0:4))&15)*(next-pos);
                pos=next;
            }
            if(!sum)continue;
            unsigned a=(sum*17+9)/18;
            uint32_t *dst=ui48->out+640*(y+j)+x+i;
            dst[641]=blend48(dst[641],0x050611,a);*dst=blend48(*dst,0xfffaf6,a);
        }
    }
}
/* A Re.ACT arcade page has two independent clocks. Text advances from
 * the voice start. The original standby loop keeps running across pages. */
typedef struct {
    uint32_t image[112*156];
    uint16_t title[128*32];
    unsigned off,name;
} ArcPlane60;
static ArcPlane60 *arcPlanes60;
static FILE *arcNames60;

/* The AC_FACE 112x156 tile includes the old translucent rectangle
 * (a=94) and two trim rules. Unmatte those only for arcade speech. */
static void arcadeFace56(unsigned who,int side,int active,FILE *names){
    if(who>=2048)return;
    unsigned id=who/64,pose=who%64,slot=128+2048+id*64;
    unsigned off=ui48->offsets[slot+pose];
    if(!off && pose>=12)off=ui48->offsets[slot+pose-12];
    if(!off)off=ui48->offsets[slot];
    if(!off)return;
    if(ui48->offsets[4223]!=0x3530424du){
        face48(1,id,pose,side?448:0,288,192);
    }else{
        ArcPlane60 *plane=arcPlanes60?arcPlanes60+side:NULL;
        uint32_t *image=plane?plane->image:ui48->portrait50;
        if(!plane || plane->off!=off){
            if(plane)plane->off=0;
            if(!load48(ui48->art,off,image,sizeof ui48->portrait50))return;
            if(plane)plane->off=off;
        }
        drawFace99(image,132,184,side?504:135,296,side?1:-1,1,active);
    }
    if(id==24)id=19;
    if(bookLabel60(id,side?445:195,nameY55+6,active?0xffffff:0x686868)){
        for(int i=0;i<256;i++){
            unsigned fade=i<=78?256:(256-i)*256/178;
            box48(side?639-i:i,lineY55,1,2,active?0xffffff:0x707070,fade);
        }
        return;
    }
    ArcPlane60 *plane=arcPlanes60?arcPlanes60+side:NULL;
    if(!plane){name56(names,selactorNames54+id*8192,side,active);return;}
    if(plane->name!=id+1){
        plane->name=0;
        if(!load48(names,selactorNames54+id*8192,plane->title,sizeof plane->title))return;
        plane->name=id+1;
    }
    stampName60(plane->title,side,active);
}
/* Re.ACT and Ver.B put the current speaker on the left. This layer is
 * independent of the AA bottom portraits and the two Story text panes. */
#include "scenes84.inc"
static void dialogue84(int top){
    frameFaces82=0;
    for(int y=0;y<192;y++)box48(0,y+top,640,1,0x00000b,stripeAlpha84[y]*229/255);
}
static void arcadeLayers60(const MbPage48 *p,const Cue49 *cue){
    if(session48.kind==1){
        int pair=cue->layout==1;
        if(!pair){
            dialogue84(144);
            portrait49(1,cue->top,24,144);
        }else{
            dialogue84(32);dialogue84(248);
            portrait49(1,cue->top,24,40);
            portrait49(1,cue->bottom,488,256);
        }
        return;
    }
    int face=(p->win==1?cue->top:cue->bottom)<2048;
    stageCast56(colorMB56,3);
    panelAacc54(winY55,face?p->win:0);
    if(face){
        frameFaces82=2;
        FILE *names=arcNames60 || ui48->bookGlyphs60?arcNames60:fopen(SELECT54_FILE,"rb");
        arcadeFace56(cue->top,0,p->win==1,names);
        arcadeFace56(cue->bottom,1,p->win==2,names);
        if(names && names!=arcNames60)fclose(names);
    }
}
#include "drama78.inc"
static void reveal49(Line49 *s,unsigned end){
    if(end>s->len)end=s->len;
    if(end<=s->pos)return;
    if(!s->arc){text78(s,end,0xffffff);return;}
    while(s->pos<end){
        unsigned symbol=s->buf[s->pos++];
        if(symbol==65535){s->x=s->left;s->y+=s->pitch;continue;}
        symbol&=0x7fff;
        if(s->advance<18)narrow54(s->x,s->y,symbol,s->advance);
        else glyph48(s->x,s->y,symbol);
        s->x+=s->advance;
    }
    if(s->arc && s->pos==s->len)pageMark55(s->x,s->y-2);
}
/* The two STORY panes use alpha masks. Resample clean scenery before
 * applying those masks, so dimmed windows and uncovered buildings line up.
 * Lettered PC plates (chapter cards, route diagrams, CGs and maps) retain
 * every authored column. The wide readback adds only their margins. */
#if (defined(__vita__) && defined(__arm__)) || defined(TEST_READER_WIDE117)
extern int mb_present_wide117(void);
static int bookPlate117(unsigned key){
    return (key>=10 && key<=12) || key==23 || key==25 ||
           (key>=33 && key<=39) || (key>=47 && key<=51) ||
           (key>=53 && key<=80) || (key>=101 && key<=124);
}
static void bookBase123(unsigned key){
    paper48(key);
    if(!mb_present_wide117() || bookPlate117(ui48->bg))return;
    const uint16_t *col=readerColumns117();
    for(int y=0;y<480;y++){
        const uint16_t *src=ui48->scene+y*640;
        uint32_t *dst=ui48->out+y*640;
        for(int x=0;x<640;x++)dst[x]=expand117(src[col[x+104]]);
    }
}
static void bookPaper117(const MbPage48 *p){bookBase123(scene49(p));}
typedef struct {
    ReaderLayer117 layer;
    const MbPage48 *page;
    int plate,paused;
} BookLayer117;
static void paintBook117(const ReaderLayer117 *layer,unsigned char *out,unsigned stride){
    const BookLayer117 *book=(const BookLayer117 *)layer;
    const MbPage48 *p=book->page;
    int arc=p && (p->flags&1);
    int react=arc && session48.kind==1;
    int pair=react && cues49[p-mbPages48].layout==1;
    const uint16_t *col=readerColumns117();
    for(int y=0;y<480;y++){
        const uint32_t *src=ui48->out+y*640;
        const uint16_t *base=ui48->scene+y*640;
        uint32_t *dst=(uint32_t *)(out+y*stride);
        /* An effect-only frame already contains the dissolved clean scene. */
        if(!p && !book->plate){
            for(int x=0;x<848;x++)dst[x]=src[col[x]];
            continue;
        }
        memcpy(dst+104,src,640*4);
        unsigned ink=0,alpha=0;
        if(react){
            int row=y-(pair?(y>=248?248:32):144);
            if((unsigned)row<192){ink=11;alpha=stripeAlpha84[row]*229/255;}
        }else if(arc){
            int row=y-winY55;
            if((unsigned)row<winHeight55)alpha=138;
            if((unsigned)(row-8)<2 || (unsigned)(row-134)<2){ink=0xffffff;alpha=256;}
        }else if(p && !p->win)alpha=128;
        for(int edge=0;edge<2;edge++){
            int start=edge?744:0;
            for(int i=0;i<104;i++){
                int x=start+i;
                unsigned c;
                if(book->plate){
                    /* Sample only the unlettered outer rim. Fade away
                       from the page rather than repeating a column. */
                    int d=edge?i:103-i;
                    int k=edge?639-d/4:d/4;
                    c=blend48(p?expand117(base[k]):src[k],0,d*2);
                }else c=expand117(base[col[x]]);
                if(alpha)c=blend48(c,ink,alpha);
                dst[x]=book->paused?blend48(c,0x00020a,89):c;
            }
        }
    }
}
static void presentBook117(const MbPage48 *p,unsigned previous){
    if(!mb_present_wide117()){show48();return;}
    const BookLayer117 frame={{paintBook117},p,bookPlate117(ui48->bg)||bookPlate117(previous),0};
    readerLayer117=&frame.layer;
    show48();
    readerLayer117=NULL;
}
#else
#define bookPaper117(p) paper48(scene49(p))
#define bookBase123(key) paper48(key)
#define presentBook117(p,previous) ((void)(previous),show48())
#endif
/* Use the same page, portrait scale and wide scenery during both
 * confirmation steps. Resume always recomposes the underlying line. */
static int pausePage120(const MbPage48 *p,unsigned id){
#if (defined(__vita__) && defined(__arm__)) || defined(TEST_READER_WIDE117)
    const ReaderLayer117 *saved=readerLayer117;
    const BookLayer117 frame={{paintBook117},p,bookPlate117(ui48->bg),1};
    if(mb_present_wide117())readerLayer117=&frame.layer;
#endif
    box48(0,0,640,480,0x00020a,89);
    int action=session48.kind==2 && id<59?pause53(id):resumeMB120();
#if (defined(__vita__) && defined(__arm__)) || defined(TEST_READER_WIDE117)
    readerLayer117=saved;
#endif
    return action;
}
static int compose49(const MbPage48 *p,Line49 *active){
    const Cue49 *cue=cues49+(p-mbPages48);
    unsigned arc=p->flags&1,layout=cue->layout;
    bookPaper117(p);
    if(!prepare49(active,p,layout))return 0;
    if(arc){
        unsigned rows=1,columns=0,run=0;
        for(unsigned i=0;i<active->len;i++){
            if(active->buf[i]==65535){++rows;run=0;}
            else if(++run>columns)columns=run;
        }
        arcadeLayers60(p,cue);
        active->arc=1;
        active->left=active->x=speakX55;
        active->advance=speakCell55(columns);
        if(ui48->bookGlyphs60 && active->advance>18)active->advance=18;
        active->pitch=speakPitch55(rows);
        active->y=speakTop55(rows)+2;
        if(session48.kind==1){
            int pair=cue->layout==1,bottom=pair && p->win==2;
            int left=bottom?28:156;
            active->left=active->x=left;
            if(columns && active->advance*columns>436u)active->advance=436/columns;
            active->pitch=rows<=4?26:rows==5?25:144/rows;
            active->y=(bottom?296:pair?80:184)-(rows>4?20:0);
        }
        return 1;
    }
    layout78(active,p);
    if(cue->windows&8)character78(256);
    if(!p->win){
        box48(0,0,640,480,0,128);
        return 1;
    }
    if(cue->windows&2)storyPane78(1);
    if(cue->windows&4)storyPane78(2);
    if(cue->top<2048 || cue->bottom<2048)frameFaces82=1;
    portrait49(0,cue->top,24,0);
    portrait49(0,cue->bottom,24,296);
    if(cue->prev!=65535){
        Line49 old;
        const MbPage48 *prev=mbPages48+cue->prev;
        if(!prepare49(&old,prev,layout))return 0;
        layout78(&old,prev);
        text78(&old,old.len,0x808080);
    }
    return 1;
}
#ifdef MB_READER_TEST
static int page48(const MbPage48 *p,int n,int pages,int automatic){
    Line49 line;
    if(!compose49(p,&line))return 0;
    reveal49(&line,line.len);presentBook117(p,127);return 1;
}
#endif
static void music49(unsigned song){
    if(song!=ui48->track){
        mb_bgm48(song);ui48->track=song;
    }
}
static void apply49(unsigned weight,unsigned ink,const uint16_t *old){
    if(!weight)return;
    if(!old){box48(0,0,640,480,ink,weight);return;}
    for(int j=0;j<640*480;j++){
        unsigned c=old[j];
        unsigned rgb=((c&0xf800)<<8)|((c&0x7e0)<<5)|((c&31)<<3);
        ui48->out[j]=blend48(ui48->out[j],rgb,weight);
    }
}
/* Keep STORY's 640-pixel foreground at its authored size throughout
 * GC, WS, FS and effects. Never infer a layer from comparing a composed
 * pixel with the clean scene: translucent masks change that comparison.
 * The middle of the field must already be projected before alpha blending.
 * Outside the foreground the same event parameters paint both margins.
 * No scene copy survives the synchronous upload. */
#if (defined(__vita__) && defined(__arm__)) || defined(TEST_READER_WIDE117)
typedef struct {
    ReaderLayer117 layer;
    const uint16_t *old;
    const uint8_t *mask;
    int plate,prior,dx,dy;
    unsigned alpha,weight,shutter,dim,fade,shade;
} StoryFx123;
static inline unsigned fieldPixel123(const uint16_t *row,const uint16_t *cols,int plate,int x){
    if(!plate)return expand117(row[cols[x]]);
    if((unsigned)(x-104)<640)return expand117(row[x-104]);
    int d=x<104?103-x:x-744;
    return blend48(expand117(row[x<104?d/4:639-d/4]),0,d*2);
}
/* Apply the old sheet to the new one in output coordinates. In a
 * plate-to-scenery fade each sheet keeps its own sampling grid. */
static inline unsigned oldPixel123(const StoryFx123 *f,const uint16_t *cols,int x,int y,unsigned c){
    unsigned a=f->alpha;
    if(f->shutter){
        int horizontal=f->shutter==2;
        int pos=horizontal?y:cols[x],i=pos>>4;
        int d=horizontal?(int)a*40-(32-i)*255:((int)a+48)*48-(48-i)*255;
        int w=d/(horizontal?120:144);
        if(w<=0)return c;
        if(w>=16)return fieldPixel123(f->old+y*640,cols,f->prior,x);
        int j=(pos&15)-(16-w)/2;
        if((unsigned)j>=(unsigned)w)return c;
        int from=i*16+j*16/w;
        if(horizontal)y=from;
        else x=(from*848+424)/640;
        return fieldPixel123(f->old+y*640,cols,f->prior,x);
    }
    if(f->mask){
        int w=(int)f->weight-256+f->mask[(479-y)*640+cols[x]];
        if(w<=0)return c;
        a=w>=255?256:w;
    }
    return blend48(c,fieldPixel123(f->old+y*640,cols,f->prior,x),a);
}
static void paintFx123(const ReaderLayer117 *layer,unsigned char *out,unsigned stride){
    const StoryFx123 *f=(const StoryFx123 *)layer;
    const uint16_t *cols=readerColumns117();
    for(int y=0;y<480;y++){
        unsigned *dst=(unsigned *)(out+y*stride);
        memcpy(dst+104,ui48->out+640*y,640*4);
        /* Shake can uncover a few columns inside the central canvas.
           Paint those columns from the adjacent margin, not a black bar. */
        int sy=y-f->dy;
        for(int side=0;side<2;side++){
            int lo=side?744+(f->dx<0?f->dx:0):0;
            int hi=side?848:104+(f->dx>0?f->dx:0);
            for(int j=lo;j<hi;j++){
                int x=j-f->dx;
                if((unsigned)x>=848 || (unsigned)sy>=480){dst[j]=0xff000000u;continue;}
                unsigned c=fieldPixel123(ui48->scene+sy*640,cols,f->plate,x);
                if(f->old)c=oldPixel123(f,cols,x,sy,c);
                if(f->dim)c=blend48(c,0,128);
                if(f->fade)c=blend48(c,f->shade,f->fade);
                dst[j]=c;
            }
        }
    }
}
static int wideFx123(const Event49 *e,const Layer78 *l,const uint16_t *old,unsigned previous,
                     const uint8_t *mask,unsigned rem,unsigned a,unsigned veil,unsigned shade,
                     int dx,int dy,const uint32_t *frame){
    if(!mb_present_wide117())return 0;
    StoryFx123 f={.layer={paintFx123},.plate=bookPlate117(ui48->bg),
                  .prior=bookPlate117(previous),.dim=l && (l->mask&1)};
    if(e->op==0){
        if(!l->mask && (!old || f.plate==f.prior))return 0;
        bookBase123(ui48->bg);
        if(old && rem && !veil){
            f.old=old;f.alpha=a;f.shutter=e->fx==1 || e->fx==2?e->fx:0;
            f.mask=mask;f.weight=512*rem/e->frames;
            const uint16_t *cols=readerColumns117();
            if(!mask && !f.shutter){
                for(int y=0;y<480;y++){
                    unsigned *dst=ui48->out+640*y;
                    const uint16_t *prev=old+640*y;
                    for(int x=0;x<640;x++)
                        dst[x]=blend48(dst[x],expand117(prev[f.prior?x:cols[x+104]]),a);
                }
            }else for(int y=0;y<480;y++){
                unsigned *dst=ui48->out+640*y;
                for(int x=0;x<640;x++)dst[x]=oldPixel123(&f,cols,x+104,y,dst[x]);
            }
        }
        if(veil){f.fade=veil;f.shade=shade;apply49(veil,shade,NULL);}
        else if(l->mask)layer78(l);
    }else if(e->op==1 || e->op==2){
        if(!frame)return 0;
        if(e->op==2){f.dx=dx;f.dy=dy;shake78(dx,dy,frame);}
        else{
            memcpy(ui48->out,frame,sizeof ui48->out);
            f.fade=veil?256-a:a;f.shade=shade;
            apply49(f.fade,shade,NULL);
        }
    }else if(e->op==5 || e->op==6){
        bookBase123(ui48->bg);
        if(e->op==5)character78(e->id?256-a:a);
        else{
            if(e->id&2)character78(256);
            if(e->id&1){f.dim=1;box48(0,0,640,480,0,128);}
        }
    }else if(e->op==7){
        disappear78(e,rem,f.plate?NULL:readerColumns117()+104);
    }else return 0;
    const ReaderLayer117 *saved=readerLayer117;
    readerLayer117=&f.layer;
    show48();
    readerLayer117=saved;
    return 1;
}
#else
#define wideFx123(...) 0
#endif
/* 00437350 runs the original Re.ACT scene timers at 60 ticks/s. Keep
 * their wall clock independent of the rate at which frames can upload. */
static unsigned playStory78(unsigned start,unsigned count){
    unsigned veil=0,shade=0,key=0;
    static uint32_t seed=1;
    for(unsigned i=0;i<count;i++){
        const Event49 *e=events49+start+i;
        if(e->op==3){
            if(e->frames && !key && ui48->track!=65535){
                unsigned startFade=now48(),t=0;
                while(t<e->frames && !key){
                    mb_fade78(t);
                    key=edgeDue65(startFade,(t+1)*1000000u/60u)&(SCE_CTRL_START|back48|accept48|SCE_CTRL_RIGHT);
                    t=(uint64_t)(now48()-startFade)*60/1000000;
                }
                music49(65535);
                mb_fade78(0);
                if(key&(back48|SCE_CTRL_START))break;
            }else music49(e->id?e->id:65535);
            continue;
        }
        if(key)continue;
        if(e->op==4){mb_story_se78(e->id);continue;}
        if(e->op==6){
            if(wideFx123(e,NULL,NULL,127,NULL,0,0,0,0,0,0,NULL))continue;
            paper48(ui48->bg);
            if(e->id&2)character78(256);
            if(e->id&1)box48(0,0,640,480,0,128);
            if(e->id&2)show48();else presentBook117(NULL,127);
            continue;
        }
        if(e->op==7){
            unsigned off=ui48->offsets[128+(e->id&2047)];
            if(!off || !load48(ui48->art,off,ui48->portrait50,sizeof ui48->portrait50))continue;
        }
        unsigned previous=ui48->bg;
        uint16_t *old=NULL;
        uint8_t *mask=NULL;
        const Layer78 *layer=layers78+start+i;
        uint32_t *frame=NULL;
        unsigned loan=0;
        if(e->op==0){
            if(e->id>=4224 || !ui48->offsets[e->id])continue;
            if(e->frames>1 && ui48->bg!=127 && ui48->bg!=e->id){
                old=allocate51(sizeof ui48->scene,&loan);
                if(old)memcpy(old,ui48->scene,sizeof ui48->scene);
                if(old && e->fx==3)mask=fadeMap78();
            }
            paper48(e->id);
        }else if(e->op==1){
            shade=e->id<2?0xffffff:0;
            veil=(e->id&1)?256:0;
        }else if(e->op==5)openStand78();
        if(layer->mask && (e->op==1 || e->op==2)){
            frame=allocate51(sizeof ui48->out,&loan);
            if(frame){
                bookBase123(ui48->bg);layer78(layer);
                memcpy(frame,ui48->out,sizeof ui48->out);
            }
        }
        unsigned begin=now48(),frames=e->frames,tick=0;
        int dx=0,dy=0;
        for(;;){
            unsigned rem=tick>=frames?0:frames-tick-1;
            unsigned a=frames?rem*255/frames:0;
            if(e->op==2){
                if(!rem)dx=dy=0;
                else if(e->id==0)dy=(rem&1)?-8:8;
                else if(e->id==1)dx=(rem&1)?-8:8;
                else{
                    seed=214013u*seed+2531011u;
                    switch((seed>>16)&3){
                        case 0:dx=8;break;case 1:dx=-8;break;
                        case 2:dy=8;break;default:dy=-8;break;
                    }
                }
            }
            int draw=!tick || old || e->op;
            if(draw && wideFx123(e,layer,old,previous,mask,rem,a,veil,shade,dx,dy,frame))draw=0;
            if(draw){
              if(e->op==7)disappear78(e,rem,NULL);
              else if(e->op==2)shake78(dx,dy,frame);
              else{
                if(frame)memcpy(ui48->out,frame,sizeof ui48->out);
                else paper48(ui48->bg);
                if(e->op==1)apply49(veil?256-a:a,shade,NULL);
                if(e->op==5)character78(e->id?256-a:a);
                if(old && rem){
                    if(e->fx==1 || e->fx==2)shutters78(old,a,e->fx==2);
                    else if(mask)masked78(old,mask,512*rem/frames);
                    else apply49(a,0,old);
                }
                if(!e->op){
                    if(veil)apply49(veil,shade,NULL);
                    else if(layer->mask)layer78(layer);
                }
              }
                if(e->op==5 || e->op==7 || layer->mask)show48();
                else presentBook117(NULL,(old && rem)?previous:127);
            }
            if(!rem)break;
            unsigned next;
            do{
                key=edgeDue65(begin,(tick+1)*1000000u/60u)&(SCE_CTRL_START|back48|accept48|SCE_CTRL_RIGHT);
                next=(uint64_t)(now48()-begin)*60/1000000;
            }while(!key && next<=tick);
            if(key)break;
            tick=next;
        }
        if(frame)release51(frame,&loan);
        if(mask)free(mask);
        if(old)release51(old,&loan);
        if(e->op==5 && !e->id)dropStand78();
        if(key&(back48|SCE_CTRL_START))break;
    }
    return key;
}
/* Source durations are ticks, including pictures between two dialogue
 * commands and after the final line. No delay is charged for decoding.
 * START skips read chapters. The original 450F57 checks the read bit first. */
static unsigned play49(unsigned start,unsigned count){
    if(count && start<storyEvents78)return playStory78(start,count);
    unsigned key=0,solid=0,shade=0;
    for(unsigned i=0;i<count;i++){
        const Event49 *e=events49+start+i;
        if(e->op==3){music49(e->id?e->id:65535);continue;}
        if(key)continue;
        unsigned previous=ui48->bg;
        uint16_t *old=NULL;
        if(!e->op){
            if(e->fx && e->frames && ui48->bg!=127 && ui48->bg!=e->id){
                old=malloc(sizeof ui48->scene);
                if(old)memcpy(old,ui48->scene,sizeof ui48->scene);
            }
            if(e->id>=4224 || !ui48->offsets[e->id]){free(old);continue;}
            paper48(arcBackdrop84(e->id));
        }
        if(e->op==1){
            shade=e->id<2?0xffffff:0;
            solid=(e->id&1)?256:0;
        }
        if(e->frames<=1){
            free(old);continue;
        }
        unsigned begin=now48(),duration=e->frames*1000000u/60u;
        unsigned elapsed=0;
        for(;;){
            unsigned t=(uint64_t)elapsed*256/duration;
            if(t>256)t=256;
            if(e->op || old || !elapsed){
                paper48(ui48->bg);
                if(e->op==2)apply49((t<128?t:256-t)*2,e->id==2?0:0xffffff,NULL);
                else if(e->op==1)apply49(solid?t:256-t,shade,NULL);
                else if(old)apply49(256-t,0,old);
                else if(solid)apply49(solid,shade,NULL);
                presentBook117(NULL,(old && t<256)?previous:127);
            }
            if(t==256)break;
            key=edge48()&(SCE_CTRL_START|back48|accept48|SCE_CTRL_RIGHT);
            if(key)break;
            elapsed=now48()-begin;
        }
        free(old);
        if(key&(back48|SCE_CTRL_START))break;
    }
    return key;
}
/* One voice per page, including pages with several English sentences.
   The reveal clock is independent of the actor's redraw clock. Even a
   stalled frame can reveal only the rest of the current sentence. */
typedef struct {unsigned from,stop,begin,shown;} Speech82;
static void phrase82(Speech82 *s,const Line49 *line,unsigned elapsed){
    s->from=line->pos;s->stop=line->len;s->begin=elapsed;
    for(unsigned j=s->from;j<line->len;j++){
        unsigned word=line->buf[j];
        if(word!=65535 && (word&0x8000)){s->stop=j+1;break;}
    }
}
static int advance82(Speech82 *s,const Line49 *line,unsigned elapsed,
                     int skip,int automatic,unsigned *end){
    if(line->pos==line->len){
        /* Count translated pairs rather than the Chinese script length.
           Leave the whole page visible after the very last glyph. */
        return skip || (automatic && elapsed-s->shown>=1000000u &&
               elapsed>=1000000u+90000u*line->len && !mb_line_live48());
    }
    if(line->pos==s->stop){
        if(!skip && elapsed-s->shown<360000u)return 0;
        phrase82(s,line,elapsed);
    }
    unsigned n=s->from+1+(elapsed-s->begin)/45000u;
    if(skip || n>=s->stop){n=s->stop;s->shown=elapsed;}
    if(n>line->pos)*end=n;
    return 0;
}
static int readChapter60(unsigned id,int start){
    const MbChapter48 *c=mbChapters48+id;
    int automatic=0,forward=1;
    int skipAllowed=session48.kind!=2 || id>=59 || read53(id);
    for(int i=start;i<c->count;){
        const MbPage48 *p=mbPages48+c->first+i;
        /* MS is the interactive page itself. Never require a second
           confirmation on a duplicate static copy of the same choices. */
        if((p->flags&3)==2 && c->nchoice>1 && i+1==c->count){
            if(forward){
                const Cue49 *q=cues49+c->first+i;
                unsigned move=play49(q->begin,q->count);
                if(recap88 && (move&SCE_CTRL_START)){jump88=1;mb_line48(65535);return 1;}
                if(move&back48)return 0;
            }
            music49(p->bgm?p->bgm:65535);
            return 1;
        }
        const Cue49 *cue=cues49+c->first+i;
        unsigned b=forward?play49(cue->begin,cue->count):0;
        if(b&SCE_CTRL_START){
            if(skipAllowed){if(recap88)jump88=1;mb_line48(65535);return 1;}
            b=SCE_CTRL_CROSS;
        }
        Line49 line;
        if(!compose49(p,&line))return 0;
        music49(p->bgm?p->bgm:65535);
        mb_line48(p->voice);
        unsigned begin=now48(),last=0,pose=line.arc && session48.kind!=1?talkPose60(3,begin):0;
        int top=line.y;
        unsigned stop=forward?nextStop78(p,&line):line.len;
        int english=line.arc && ui48->bookLanguage60==2;
        int sentence=!line.arc && !(p->flags&2) && ui48->bookLanguage60==2;
        unsigned complete84=~0u,phraseStart84=0;
        Speech82 speech={0};
        if(english)phrase82(&speech,&line,0);
        unsigned lastIcon=~0u;
        reveal49(&line,forward?(line.arc?1:0):line.len);
        if(!line.arc && line.pos==stop){mark78(p,&line,stop,0);lastIcon=0;}
        presentBook117(p,127);
        touchPage123();
        b&=back48;
        for(;;){
            if(!b)b=line.arc?edgeFrame56(begin+last*33333):storyEdge123();
            if((b&SCE_CTRL_START) && !skipAllowed)b=SCE_CTRL_CROSS;
            if(b&back48){
                if(ui48->missing==2)return 0;
                mb_line48(65535);
                int action=pausePage120(p,id);
                if(action<0)return 0;
                if(action>0)return 1;
                forward=0;break;
            }
            if(b&SCE_CTRL_START){if(recap88)jump88=1;mb_line48(65535);return 1;}
            if(b&SCE_CTRL_TRIANGLE)automatic=!automatic;
            if(b&(SCE_CTRL_LEFT|SCE_CTRL_SQUARE)){if(i)i--;forward=0;break;}
            unsigned elapsed=now48()-begin,skip=b&(accept48|SCE_CTRL_RIGHT);
            unsigned n=line.pos;
            if(english){
                if(advance82(&speech,&line,elapsed,skip,automatic,&n)){
                    ++i;forward=1;break;
                }
            }else if(line.pos<stop){
                if(skip)n=stop;
                else if(line.arc){
                    unsigned end=1+elapsed/28500;
                    if(end>n)n=end;
                }else{
                    unsigned glyphs=elapsed/50000;
                    while(n<stop && (line.buf[n]==65535 || last<glyphs)){
                        if(line.buf[n++]!=65535)last++;
                    }
                }
            }else if(skip || (automatic && (sentence?
                     (complete84!=~0u && elapsed-complete84>=700000u+30000u*(stop-phraseStart84) &&
                      (stop<line.len || !mb_line_live48())):
                     (elapsed>1000000u+62000u*(line.arc?p->len:last) && !mb_line_live48())))){
                if(stop<line.len){
                    unmark78();
                    /* A translated cue may contain several sentences. Resume the
                     * same buffer and voice, without repeating the stage events. */
                    phraseStart84=stop;complete84=~0u;
                    stop=nextStop78(p,&line);
                    lastIcon=~0u;begin=now48();last=0;b=0;
                    presentBook117(p,127);continue;
                }
                if(!line.arc && lastIcon!=~0u)unmark78();
                ++i;forward=1;break;
            }
            if(line.arc && elapsed/33333!=last){
                last=elapsed/33333;
                unsigned next=session48.kind==1?0:talkPose60(3,begin+elapsed);
                if(next!=pose){
                    pose=next;
                    bookPaper117(p);arcadeLayers60(p,cue);
                    line.x=line.left;line.y=top;line.pos=0;
                }
            }
            int dirty=n>line.pos;
            if(dirty)reveal49(&line,n);
            if(!line.arc && line.pos==stop){
                if(complete84==~0u)complete84=elapsed;
                unsigned frame=(uint64_t)elapsed*60/1000000;
                if(lastIcon!=(frame>>3)){
                    if(lastIcon!=~0u)unmark78();
                    lastIcon=frame>>3;mark78(p,&line,stop,frame);dirty=1;
                }
            }
            if(dirty)presentBook117(p,127);
            b=0;
        }
        mb_line48(65535);
    }
    unsigned b=play49(tails49[id].begin,tails49[id].count);
    return !(b&back48);
}


static int chapter48(unsigned id,int start){
    if(session48.kind!=1){
        int ok=readChapter60(id,start);
        if(id<59){mb_story_se78(0);dropStand78();}
        return ok;
    }
    /* A single native portrait per cue needs no HA6 standby cache. */
    return readChapter60(id,start);
}
