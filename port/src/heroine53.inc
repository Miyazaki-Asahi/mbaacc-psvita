/* EXTRA / heroine12. Link dialogue pages to the existing text atlas by local
 * index. Cinematic events use a separate index and cannot shift battle IDs. */
typedef struct {unsigned pos;unsigned short w,h;} ArtHero53;
typedef struct {unsigned short intro,illust,title,at;} PreviewHero53;
typedef struct {unsigned short stage,time,art;} CueHero53;
typedef struct {unsigned short type,page,bg,up,down,side,track,delay,sub,cut,se;} EventHero53;
typedef struct {unsigned short first,count,pages;} ChapterHero53;
typedef struct {unsigned short art;short x,y;unsigned short w,h,alpha;} HeroLayer55;
typedef struct {unsigned short first,count,r0,r1,r2,mark,unit,enemy;} HeroFrame55;
typedef struct {unsigned short frame,ms,se;} HeroHold55;
typedef struct {unsigned short first,count;} HeroClip55;


#include "heroine_data53.inc"
#include "heroine_ui60.inc"
#ifdef MB_READER_TEST
#define HERO53_FILE "build/heroine53.bin"
#ifndef HERO53_SAVE
#define HERO53_SAVE "build/test-heroine53.sav"
#endif
#else
#define HERO53_FILE "app0:/heroine53.bin"
#define HERO53_SAVE "ux0:data/mbaacc/heroine53.sav"
#endif
static FILE *heroFile53;
static unsigned progressHero53(int save,unsigned bits){
    uint32_t b[3]={0x33354853,bits,~bits};
    FILE *fp=fopen(HERO53_SAVE,save?"wb":"rb");
    if(!fp)return 0;
    if(save){if(fwrite(b,1,sizeof b,fp)!=sizeof b)b[1]=0;}
    else if(fread(b,1,sizeof b,fp)!=sizeof b || b[0]!=0x33354853 || b[1]!=~b[2] || b[1]>8191)b[1]=0;
    fclose(fp);return b[1];
}
static int loadHero53(void){
    char magic[8];
    heroFile53=fopen(HERO53_FILE,"rb");
    if(!heroFile53)return 0;
    int ok=load48(heroFile53,0,magic,8) && !memcmp(magic,"HERO53L4",8)
        && !fseek(heroFile53,0,SEEK_END) && ftell(heroFile53)==heroBytes53;
    for(unsigned i=0;i<COUNT50(heroIndex53);i++)
        if(heroIndex53[i].pages!=chapters50[palaces50[i]].count)ok=0;
    if(!ok){fclose(heroFile53);heroFile53=NULL;}
    return ok;
}
/* Each page is a stream of complete rows. The first 16 KiB of tile
 * receives decoded overlay pixels. The other half holds compressed input.
 * Background strips decode directly to scene. No allocation per image. */
enum { HERO_STRIP53=16384 };
_Static_assert(sizeof(ui48->tile)>=2*HERO_STRIP53,"hero strip scratch");
/* Compact bounded LZ4 block decoder. Reject incomplete literals, matches
 * outside the current block and zero offsets before writing beyond a strip. */
static int extendHero53(const unsigned char **p,const unsigned char *end,unsigned *n){
    unsigned b;
    do{
        if(*p==end || *n>HERO_STRIP53)return 0;
        b=*(*p)++;*n+=b;
    }while(b==255);
    return *n<=HERO_STRIP53;
}
static int decodeHero53(const unsigned char *p,unsigned size,unsigned char *dst,unsigned bytes){
    const unsigned char *end=p+size;
    unsigned used=0;
    while(p<end){
        unsigned tag=*p++,n=tag>>4;
        if(n==15 && !extendHero53(&p,end,&n))return 0;
        if(n>(unsigned)(end-p) || n>bytes-used)return 0;
        memcpy(dst+used,p,n);used+=n;p+=n;
        if(p==end)return used==bytes;
        if(end-p<2)return 0;
        unsigned back=p[0]+256u*p[1];p+=2;
        if(!back || back>used)return 0;
        n=(tag&15)+4;
        if(n==19 && !extendHero53(&p,end,&n))return 0;
        if(n>bytes-used)return 0;
        unsigned char *w=dst+used,*from=w-back;
        used+=n;
        if(back==1)memset(w,*from,n);
        else if(back>=n)memcpy(w,from,n);
        else{
            if(back>=8)while(n>=8){
                memcpy(w,from,8);w+=8;from+=8;n-=8;
            }
            while(n--)*w++=*from++;
        }
    }
    return 0;
}
static int stripHero53(FILE *f,unsigned *left,void *dst,unsigned bytes){
    unsigned char header[2],*packed=(unsigned char *)ui48->tile+HERO_STRIP53;
    if(!bytes || bytes>HERO_STRIP53 || *left<2 || fread(header,1,2,f)!=2)return 0;
    unsigned n=header[0]+256u*header[1];
    if(!n || n>bytes || n>*left-2)return 0;
    *left-=2+n;
    if(n==bytes)return fread(dst,1,n,f)==n;
    return fread(packed,1,n,f)==n && decodeHero53(packed,n,dst,bytes);
}
static unsigned endHero53(unsigned id){
    return id+1<COUNT50(heroArt53)?heroArt53[id+1].pos:heroBytes53;
}
/* During a turn the same panel, actors, digits and text are drawn at
 * different positions. Cache source pixels only, before clipping and alpha.
 * Reserve one panel slot so a long effect never evicts the 640x480 HUD.
 * The remaining storage is a ring, and a failed loan uses the old strips. */
enum {panelPixels117=640*480,cachePixels117=1024*1024};
typedef struct {unsigned id,first,last;} HeroSlice117;
static struct {
    unsigned loan,head,next;
    HeroSlice117 entries[48];
    uint16_t *pixels;
} heroCache117;
static void beginHeroCache117(void){
    memset(&heroCache117,0,sizeof heroCache117);
    heroCache117.head=panelPixels117;
    heroCache117.pixels=allocate51(2*cachePixels117,&heroCache117.loan);
}
static void endHeroCache117(void){
    if(heroCache117.pixels)release51(heroCache117.pixels,&heroCache117.loan);
    heroCache117.pixels=NULL;
}
static const uint16_t *overlay117(unsigned id){
    if(!heroCache117.pixels)return NULL;
    HeroSlice117 *list=heroCache117.entries;
    unsigned limit=COUNT50(heroCache117.entries);
    for(unsigned n=0;n<limit;n++)
        if(list[n].id==id)return heroCache117.pixels+list[n].first;
    const ArtHero53 *a=heroArt53+id;
    unsigned end=endHero53(id),pixels=a->w*a->h;
    if(!heroFile53 || end<=a->pos || end>heroBytes53 || fseek(heroFile53,a->pos,SEEK_SET))return NULL;
    unsigned slot=0,first=0;
    if(id!=panel55[0] && id!=panel55[1] && id!=panel55[2]){
        first=heroCache117.head;
        if(first+pixels>cachePixels117)first=panelPixels117;
        heroCache117.head=first+pixels;
        slot=1+heroCache117.next++%(limit-1);
        for(unsigned n=1;n<limit;n++)
            if(list[n].first<first+pixels && list[n].last>first)list[n].id=0;
    }
    list[slot].id=0;
    uint16_t *dst=heroCache117.pixels+first;
    unsigned left=end-a->pos,step=HERO_STRIP53/(2*a->w);
    for(unsigned row=0;row<a->h;row+=step){
        unsigned n=step<a->h-row?step:a->h-row;
        if(!stripHero53(heroFile53,&left,dst+row*a->w,2*n*a->w))return NULL;
    }
    if(left)return NULL;
    list[slot]=(HeroSlice117){id,first,first+pixels};
    return dst;
}
#if defined(__ARM_NEON) && !defined(MB_READER_TEST)
#include <arm_neon.h>
#endif
#include "palace118.inc"
static void baseHero55(void){
    if(plane118){arenaBase118();return;}
#if defined(__ARM_NEON) && !defined(MB_READER_TEST)
    /* RGB565 to opaque BGRA, matching unpackScene54 bit for bit. */
    uint8x8x4_t channels;
    channels.val[3]=vdup_n_u8(255);
    for(int i=0;i<640*480;i+=8){
        uint16x8_t c=vld1q_u16(ui48->scene+i);
        channels.val[0]=vshl_n_u8(vmovn_u16(c),3);
        channels.val[1]=vand_u8(vmovn_u16(vshrq_n_u16(c,3)),vdup_n_u8(252));
        channels.val[2]=vand_u8(vshrn_n_u16(c,8),vdup_n_u8(248));
        vst4_u8((uint8_t*)(ui48->out+i),channels);
    }
#else
    unpackScene54();
#endif
}
static void drawHero53(unsigned id,int x,int y,int solid){
    if(!id || id>=COUNT50(heroArt53))return;
    const ArtHero53 *a=heroArt53+id;
    if(!a->w || !a->h || x<0 || y<0 || x+a->w>width118() || y+a->h>480)return;
    if(solid && (a->w!=640 || a->h!=480))return;
    if(!solid || ui48->bg!=90000+id){
        if(solid)ui48->bg=~0u;
        unsigned end=endHero53(id);
        const uint16_t *cached=solid?NULL:overlay117(id);
        if(!cached && (!heroFile53 || end<=a->pos || end>heroBytes53 || fseek(heroFile53,a->pos,SEEK_SET)))goto fail;
        unsigned left=cached?0:end-a->pos;
        for(unsigned row=0;row<a->h;){
            unsigned n=HERO_STRIP53/(2*a->w);
            if(n>a->h-row)n=a->h-row;
            uint16_t *pixels=solid?ui48->scene+row*a->w:ui48->tile;
            if(!cached && !stripHero53(heroFile53,&left,pixels,2*n*a->w))goto fail;
            if(solid){row+=n;continue;}
            for(unsigned i=0;i<n;i++){
                uint32_t *dst=row118(y+row+i)+x;
                const uint16_t *src=cached?cached+(row+i)*a->w:pixels+i*a->w;
                for(unsigned j=0;j<a->w;j++){
                    unsigned c=src[j],alpha=c>>12;
                    if(!alpha)continue;
                    unsigned rgb=(((c&3840)<<8)|((c&240)<<4)|(c&15))*17;
                    dst[j]=alpha==15?0xff000000|rgb:blend48(dst[j],rgb,alpha*17);
                }
            }
            row+=n;
        }
        if(left)goto fail;
        if(solid)ui48->bg=90000+id;
    }
    if(solid && plane118)stillHero118(id);
    else if(solid)baseHero55();
    return;
fail:
    ui48->missing=2;
}
static int arenaArtDraw54(unsigned art,int x,int y){
    if(!heroFile53 || art>=COUNT50(arenaArt54))return 0;
    if(heroLabels60){
        if(art<10)heroButton60(art/2+1,x,y,262,48,art&1);
        else{
            box48(x,y,616,66,HERO_BOARD60,220);
            if(localLines60)text50(x+8,y+4,arena50);
            stampHero60(12+(art==11),x+4,y+30,HERO_INK60);
        }
        return 1;
    }
    drawHero53(arenaArt54[art],x,y,0);
    return 1;
}
/* MOD battle pages use an 800 x 600 coordinate system. The packed positions
 * already include the 4:3 conversion. Clip each row in output space, including
 * summons that enter the field from above and shots wider than the viewport. */
static void layerHero55(const HeroLayer55 *d){
    if(!heroFile53 || !d->art || d->art>=COUNT50(heroArt53) || !d->alpha || !d->w || !d->h)return;
    int width=width118(),x=layerX118(d),y=d->y,w=d->w,h=d->h;
    int field=plane118 && w==640 && !d->x && (h==480 || h==14);
    if(field){
        w=width;x=0;
        /* The finale is four full illustrations, not the stretchable
           message/HP frame on top. Keep its scale identical on both axes. */
        if(d->art==1272 || d->art==1284 || d->art==1302 || d->art==1331 || d->art==1073){
            h=636;y=d->art==1073?-78:0;field=0;
        }
    }
    if(x>=width || y>=480 || x+w<=0 || y+h<=0)return;
    const ArtHero53 *a=heroArt53+d->art;
    if(w==a->w && h==a->h && x>=0 && y>=0 && x+w<=width && y+h<=480 && d->alpha==255){
        drawHero53(d->art,x,y,0);return;
    }
    int x0=x<0?0:x,x1=x+w>width?width:x+w;
    if(!a->w || a->w>640 || !a->h || a->h>480)goto fail;
    const uint16_t *cached=overlay117(d->art);
    if(!cached && fseek(heroFile53,a->pos,SEEK_SET))goto fail;
    unsigned left=endHero53(d->art)-a->pos;
    unsigned short own[848];
    const unsigned short *sx=own;
    if(field && a->w==640)sx=arenaColumns118();
    else for(int i=x0;i<x1;i++)own[i]=(i-x)*a->w/w;
    for(int row=0;row<a->h;){
        int n=HERO_STRIP53/(2*a->w);
        if(n>a->h-row)n=a->h-row;
        if(!cached && !stripHero53(heroFile53,&left,ui48->tile,n*2*a->w))goto fail;
        for(int j=0;j<n;j++){
            int y0=y+(row+j)*h/a->h,y1=y+(row+j+1)*h/a->h;
            if(y0>=480)return;
            if(y0<0)y0=0;
            if(y1>480)y1=480;
            const uint16_t *src=cached?cached+(row+j)*a->w:ui48->tile+j*a->w;
            for(int ty=y0;ty<y1;ty++){
                uint32_t *dst=row118(ty);
                for(int i=x0;i<x1;i++){
                    unsigned c=src[sx[i]],alpha=(c>>12)*d->alpha/15;
                    if(!alpha)continue;
                    unsigned rgb=(((c&3840)<<8)|((c&240)<<4)|(c&15))*17;
                    dst[i]=alpha==255?0xff000000|rgb:blend48(dst[i],rgb,alpha);
                }
            }
        }
        row+=n;
    }
    return;
fail:
    ui48->missing=2;
}
static void statHero55(int x,int y,int who,int hp){
    if(!who || who>13)return;
    if(heroLabels60){
        box48(x-2,y-1,184,25,0x163458,150);
        stampHero60(13+who,x,y-1,0xffffff);
    }else drawHero53(labelArt55[who],x,y,0);
    drawHero53(labelArt55[14],x,y+22,0);x+=heroArt53[labelArt55[14]].w-4;
    char buf[16];snprintf(buf,sizeof buf,"%d",hp<0?0:hp);
    for(const char *p=buf;*p;p++){
        unsigned digit=labelArt55[15+*p-'0'];
        drawHero53(digit,x,y+22,0);
        x+=heroArt53[digit].w-4;
    }
}
static void renderHero55(ArenaState50 *a,unsigned frame,int mode){
    if(!heroFile53 || frame>=COUNT50(frame55))return;
    const HeroFrame55 *f=frame55+frame;
    baseHero55();
    for(unsigned i=0;i<f->count;i++)layerHero55(draw55+f->first+i);
    int full=a->r->chapter==13;
    statHero55(full?35:81,full?32:29,f->enemy,a->foe);
    if(f->unit && f->unit<=6)statHero55((full?414:417)+2*mid118(),full?276:278,f->unit,a->hp[f->unit]);
    if(mode)return;
    /* Each source action can wrap differently in each language. Use the
     * current action's entire string, never its baked Chinese row sprites. */
    if(localLines60 && !mb_chinese50()){
        if((f->r0 || f->r1 || f->r2) && heroMessage60>=arena50 && heroMessage60<COUNT50(lines50)){
            unsigned rows=extraLine60(heroMessage60)->rows;
            int y=rows>4?468-25*(int)rows:357;
            if(y<340)box48(0,y-4,width118(),344-y,0x133576,202);
            renderLine60(22,y,heroMessage60,578,~0u,0,f->mark);
        }
        return;
    }
    unsigned line[3]={f->r0,f->r1,f->r2};
    int end=24,y=357;
    for(int i=0;i<3;i++)if(line[i]){
        drawHero53(line[i],22,y,0);
        end=22+heroArt53[line[i]].w;
        y+=33;
    }
    if(f->mark && end>24){
        int x=end+7;
        if(x>625)x=625;
        for(int i=0;i<6;i++)box48(x+i,y-13+i,12-i*2,1,0xffffff,256);
    }
}
static void introHero55(ArenaState50 *a){
#ifndef MB_READER_TEST
    /* The script opens on the distant island at 250%, then eases back
     * to the full battlefield, with the HUD appearing after the zoom. */
    unsigned at=now48();
    for(;;){
        unsigned elapsed=now48()-at;
        if(elapsed>=1000000)break;
        int p=(1000000-elapsed)/1000;p=p*p/1000;
        int z=1000+1500*p/1000;
        int x=(a->r->chapter==10 || a->r->chapter==13)?0:-422*p/1000;
        int y=(a->r->chapter==10?200:a->r->chapter==13?-80:-32)*p/1000;
        unsigned short cols[848];
        const uint16_t *map=plane118?arenaColumns118():NULL;
        for(int i=0;i<width118();i++){
            int col=320+((map?map[i]:i)-x-320)*1000/z;
            cols[i]=col<0?0:col>=640?639:col;
        }
        for(int j=0;j<480;j++){
            int row=240+(j-y-240)*1000/z;
            uint16_t *src=ui48->scene+640*(row<0?0:row>=480?479:row);
            uint32_t *dst=row118(j);
            for(int i=0;i<width118();i++){
                unsigned c=src[cols[i]];
                dst[i]=0xff000000|((c&0xf800)<<8)|((c&0x7e0)<<5)|((c&31)<<3);
            }
        }
        show48();
        ui48->last=poll48();if(ui48->last&SCE_CTRL_RIGHT)break;
    }
    baseHero55();show48();
    unsigned panel=panel55[a->r->chapter==10?1:a->r->chapter==13?2:0];
    for(unsigned i=1;i<=5;i++){
        HeroLayer55 w={panel,0,0,640,480,51*i};
        unsigned frameStart=now48();
        baseHero55();layerHero55(&w);show48();
        unsigned dt=now48()-frameStart;
        if(dt<16667)sceKernelDelayThread(16667-dt);
    }
#else
    (void)a;
#endif
}
static int openHero55(ArenaState50 *a){
    a->frame=~0u;heroMessage60=0;
    if(!heroFile53 || !a->fp)return 0;
    introHero55(a);
    return 1;
}
static void playHero55(ArenaState50 *a,unsigned ip){
    if(!a->film || ip>=COUNT50(clip55))return;
    const HeroClip55 *c=clip55+ip;
    /* Spoken actions end in a zero-duration hold. Their new caption is
     * consumed by arenaLine50 after the preceding animation has played. */
#ifndef MB_READER_TEST
    unsigned t=now48(),target=0;
#endif
    for(unsigned i=0;i<c->count;i++){
        const HeroHold55 *h=hold55+c->first+i;
        a->frame=h->frame;
        if(h->se && h->se<COUNT50(sound50))mb_speech52(h->se);
        if(!h->ms)continue;
#ifdef MB_READER_TEST
#ifdef ARENA_CAPTURE55
        renderHero55(a,h->frame,0);
        ARENA_CAPTURE55(ip,i,h->frame);
#endif
#else
        target+=h->ms*1000u;
        if(i+1<c->count && now48()-t>=target)continue;
        renderHero55(a,h->frame,0);show48();
        while(now48()-t<target){
            unsigned b=arenaFightKey109(edgeDue65(t,target));
            if(b&(SCE_CTRL_START|back48))a->queued=b&(SCE_CTRL_START|back48);
            if((ui48->last&SCE_CTRL_RIGHT) || a->queued)break;
        }
        if(a->queued || (ui48->last&SCE_CTRL_RIGHT)){
            a->frame=hold55[c->first+c->count-1].frame;break;
        }
#endif
    }
    if(ip<COUNT50(arenaOps50) && arenaOps50[ip].op==1)
        heroMessage60=arena50+arenaOps50[ip].n;
}
static void choicesHero55(ArenaState50 *a,const int *ids,int count,int pos){
    renderHero55(a,a->frame,1);
    int base=226-(count-1)*31;
    char turn[18];snprintf(turn,sizeof turn,"TURN  %02u",a->turn);
    glass117(231+mid118(),base-49,178,39,213);
    captionHero118(base-44,turn,0xebf4ff);
    for(int i=0;i<count;i++){
        int y=base+i*62;
        box48(151+mid118(),y,338,50,0x06091a,220);
        if(i==pos)ribbon117(151+mid118(),y,338,50);
        mid50(y+14,arena50+ids[i]);
    }
    bottom117(435,40,(pos>=0?palTurn117:palSelect117)+extraLanguage60());
}


static const EventExtra50 *pageHero53(unsigned at,const EventHero53 *event){
    return pages50+chapters50[palaces50[at]].first+event->page;
}
static void frameHero53(unsigned at,const EventHero53 *e,unsigned cue,int hide){
    unsigned background=e->bg;
    if(e->type==3){
        const PreviewHero53 *p=heroPreview53+at;
        background=(cue>>16)==2?p->title:(cue>>16)==1?p->illust:p->intro;
        cue&=65535;
    }
    drawHero53(background,0,0,1);
    /* The centre inset and the horizontal splash are centred. The other
       MOD cut-ins begin at a screen corner, three of them on the left. */
    int cut=e->cut==81 || e->cut==212 ? mid118() :
            e->cut==157 || e->cut==213 || e->cut==264 ? 2*mid118() : 0;
    drawHero53(e->cut,cut,0,0);
    if(hide)return;
    if(cue && heroLabels60)heroPreviewText60(cue);
    else if(cue){
        int h=heroArt53[cue].h;
        if(plane118)box48(0,480-h,width118(),h,HERO_BOARD60,256);
        drawHero53(cue,mid118(),480-h,0);
    }
    if(e->type)return;
    unsigned line=pageHero53(at,e)->line;
    if(!e->up && !e->down){
        int h=25*extraLine60(line)->rows+30;
        glass117(0,455-h,width118(),h,179);
        mid50(470-h,line);return;
    }
    int top=e->side==1;
    if(e->up || top)glass117(0,12,width118(),143,156);
    if(e->down || !top)glass117(0,323,width118(),143,156);
    drawHero53(e->up,10,12,0);drawHero53(e->down,484+2*mid118(),323,0);
    text50(top?167:22,(top?12:323)+(143-25*extraLine60(line)->rows)/2,line);
}
static int pauseHero53(unsigned at,const EventHero53 *e,int automatic){
    int cur=0;
    for(;;){
        frameHero53(at,e,0,0);
        int lang=extraLanguage60(),y=modal117(7,cur,40);
        ink117(320,y,palPause117+lang,0,0xffffff);
        for(int i=0;i<7;i++)
            ink117(i==1?283:320,y+40*(i+1),palResume117+3*i+lang,0,0xffffff);
        label48(376+mid118(),y+65,automatic?"ON":"OFF",0xe0eeff);
        show48();unsigned b=arenaKeys50();
        if(b&(back48|SCE_CTRL_START))return 0;
        if(b&accept48)return cur;
        if(b&(prev48|next48))cur=(cur+((b&next48)?1:6))%7;
    }
}
static void historyHero53(unsigned at,unsigned i){
    const EventHero53 *start=heroSeq53+heroIndex53[at].first;
    int pos=(int)i;
    while(pos>=0 && start[pos].type)pos--;
    while(pos>=0){
        frameHero53(at,start+pos,0,0);captionHero118(213,"LOG",0xffecb9);
        show48();unsigned b=arenaKeys50();
        if(b&(back48|accept48|SCE_CTRL_START))return;
        int d=(b&next48)?1:-1,p=pos+d;
        while(p>=0 && p<=(int)i && start[p].type)p+=d;
        if(p>=0 && p<=(int)i)pos=p;
    }
}
static unsigned subtitleHero53(unsigned chapter,unsigned ms){
    unsigned cue=0;
    for(unsigned i=0;i<COUNT50(heroCue53);i++)
        if(heroCue53[i].stage==chapter && ms>=heroCue53[i].time)cue=heroCue53[i].art;
    const PreviewHero53 *p=heroPreview53+chapter-1;
    return cue|((ms>=p->at?2u:ms>=2500?1u:0u)<<16);
}
/* 1 completed, 0 cancelled to clock, -1 returned to story menu. */
static int heroReview85;
static int episodeBody118(unsigned at,unsigned first){
    const ChapterHero53 *c=heroIndex53+at;
    unsigned music=0;
    int automatic=0;
    for(unsigned i=first;i<c->count;i++){
        const EventHero53 *e=heroSeq53+c->first+i;
        if(e->type==2){
            if(heroReview85)continue;
            stopExtra50();music=0;
            int rc=sanctuary50(at+1,pageHero53(at,e)->start);
            stopExtra50();
            if(!rc)return 0;
            continue;
        }
        frameHero53(at,e,0,0);show48();
        if(music!=e->track){
            stopExtra50();music=e->track;
            if(music && music<COUNT50(sound50))
                mb_track52(sound50[music].offset,sound50[music].samples,
                           (e->type==3 || music==heroTitleMusic53 || music==heroEndMusic53)?~0u:0,2);
        }
        if(e->se && e->se<COUNT50(sound50))mb_speech52(e->se);
        unsigned start=now48(),cue=0;
        for(;;){
            unsigned b=edge48(),ms=(now48()-start)/1000;
            if(ui48->missing==2)return -1;
            /* An ED replay only traverses the authored cinematic tail.
             * It has no access to the episode log or interactive battles. */
            if(heroReview85 && !first && (b&SCE_CTRL_START)){
                if(music==heroEndMusic53)return 0;
                stopExtra50();return 2;
            }
            if(first && (b&(back48|SCE_CTRL_START)))return 0;
            if(!first && (b&(SCE_CTRL_START|back48|SCE_CTRL_UP|SCE_CTRL_SQUARE))){
                unsigned stop=now48();mb_extra_pause50(1);
                int action=(b&SCE_CTRL_UP)?2:(b&SCE_CTRL_SQUARE)?3:pauseHero53(at,e,automatic);
                if(action==1)automatic=!automatic;
                if(action==2)historyHero53(at,i);
                if(action==3){frameHero53(at,e,0,1);show48();arenaKeys50();}
                mb_extra_pause50(0);start+=now48()-stop;
                if(action==5 || action==6)return 5-action;
                if(action==4)break;
                frameHero53(at,e,cue,0);show48();continue;
            }
            if(b&SCE_CTRL_LEFT)automatic=!automatic;
            if((b&accept48) || ((ui48->last&SCE_CTRL_RIGHT) && ms>=100))break;
            if(e->type==3){
                unsigned t=(music && mb_extra_live50())?mb_extra_clock50():ms;
                unsigned next=subtitleHero53(at+1,t);
                if(next!=cue){cue=next;frameHero53(at,e,cue,0);show48();}
            }
            if(e->type && ms>=e->delay)break;
            if(!e->type && automatic && ms>=1400+55u*lines50[pageHero53(at,e)->line].count)break;
        }
    }
    return 1;
}
static int episodeFrom66(unsigned at,unsigned first){
    beginPalace118();
    int rc=episodeBody118(at,first);
    endClassic118();
    return rc;
}
static int episodeHero53(unsigned at){return episodeFrom66(at,0);}
/* Only a completed chapter with a player-controlled turn can be revisited
 * from the clock. The review never enters the episode completion path. */
static unsigned reviewPart117(unsigned flags,unsigned at){
    if(!cleared117(flags,at))return 0;
    for(unsigned j=0;j<COUNT50(arenaRounds50);j++){
        const ArenaRound50 *r=arenaRounds50+j;
        if(r->chapter==at+1 && r->mask)return r->part;
    }
    return 0;
}
/* Keep the authored 1102x832 dial at its packed 484x365 resolution.
 * Do not rescale the glyph rows or cover the dial when a chapter is
 * locked. Only paint on cursor changes, never in the input polling loop. */
static void flank117(int side){
    for(int y=0;y<365;y++){
        unsigned v=(y>182?y-182:182-y);
        unsigned glow=(182-v)*(182-v)/204;
        for(int i=0;i<78;i++){
            int d=i-39;
            unsigned c=blend48(0x03061a,0x233b6a,(glow+30)*(1600-d*d)/1600);
            ui48->out[y*640+(side?639-i:i)]=c;
        }
    }
    int cx=side?601:38;
    for(int j=0;j<2;j++){
        int y=j?342:22;
        for(int i=-4;i<=4;i++){
            int w=2-(i<0?-i:i)/2;
            box48(cx-w,y+i,w*2+1,1,0xc9daf0,182);
        }
        for(int i=0;i<152+j;i++){
            unsigned a=35+110*i/152;
            box48(cx,j?334-i:30+i,1,1,0xa4c5fc,a);
        }
    }
}
static void clockHero117(unsigned flags,unsigned at){
    int lang=extraLanguage60(),open=unlocked117(flags,at);
    if(at>=COUNT50(heroWheel53))return;
    drawHero53(heroWheel53[at],0,0,1);
    if(heroLabels60)heroWheelLabels60(at);
    flank117(0);flank117(1);
    /* Remove the tiny slivers of the source page outside the four
       gold corner arcs. Their interior, relief and tips are retained. */
    for(int i=0;i<16;i++)for(int j=0;j<16;j++){
        if(i*i+j*j>=16*16)continue;
        int x=78+i;
        ui48->out[j*640+x]=ui48->out[j*640+639-x]=0xff03061a;
        ui48->out[(364-j)*640+x]=ui48->out[(364-j)*640+639-x]=0xff03061a;
    }
    if(open){
        if(cleared117(flags,at)){
            box48(565,9,72,29,0x03061a,256);
            ink117(601,23,palCleared117+lang,0,0xffe4a0);
        }
        bottom117(448,32,(reviewPart117(flags,at)?palReview117:palBegin117)+lang);
    }else{
        unsigned hint=palLocked117+lang,keys=palBrowse117+lang;
        int w=(extraGlyph60[hint][1]*640+362)/724;
        int k=(extraGlyph60[keys][1]*640+362)/724;
        glass117(0,448,640,32,256);
        ink117(320-(k+28)/2,464,hint,0,0xffdf95);
        box48(320+(w-k)/2,455,1,18,0xb1c2e0,175);
        ink117(320+(w+28)/2,464,keys,0,0xf8faff);
    }
}
#include "hero_wide117.inc"
static void heroine53(void){
    if(!loadHero53()){storiesExtra50(1);return;}
    openLabels60();
    unsigned flags=progressHero53(0,0);
    int menu=0,at=0;
    for(;;){
        root117(1,menu);
        show48();
        unsigned b=arenaKeys50();
        if(b&back48)break;
        if(b&(prev48|next48)){
            menu=(menu+(b&next48?1:2))%3;continue;
        }
        if(!(b&accept48))continue;
        if(menu){
            beginPalace118();
            int split=COUNT50(heroInfo53)-6,count=menu==1?split:6,p=0;
            for(;;){
                int page=(menu==1?0:split)+p;
                if(!heroLabels60 || menu==2)drawHero53(heroInfo53[page],0,0,1);
                if(heroLabels60)heroInfoLabels60(page);
                int lang=extraLanguage60();
                if(menu==1){
                    glass117(0,0,width118(),49,256);
                    ink117(320,25,9+7*lang,0,0xffffff);
                }
                bottom117(menu==1?442:421,menu==1?38:59,palPages117+lang);
                show48();
                b=arenaKeys50();
                if(b&back48)break;
                p=(p+((b&prev48)?count-1:1))%count;
            }
            endClassic118();
            continue;
        }
        for(;;){
            if(!showWheel117(flags,at)){
                closeWheel117();clockHero117(flags,at);show48();
            }
            do{b=edge48();}while(!(b&(prev48|next48|accept48|back48|SCE_CTRL_TRIANGLE)));
            if(b&back48)break;
            if(b&(prev48|next48)){at=(at+(b&next48?1:12))%13;continue;}
            if(!unlocked117(flags,at))continue;
            if(b&SCE_CTRL_TRIANGLE){
                unsigned part=reviewPart117(flags,at);
                if(part){
                    closeWheel117();beginPalace118();
                    sanctuary50(at+1,part);
                    endClassic118();stopExtra50();
                }
                continue;
            }
            if(!(b&accept48))continue;
            closeWheel117();
            int rc=episodeHero53(at);stopExtra50();
            if(rc<0 || ui48->missing==2)break;
            if(rc==1){
                flags|=1u<<at;
                progressHero53(1,flags);
                at=(at+1)%13;
            }
        }
        closeWheel117();
    }
    closeLabels60();stopExtra50();fclose(heroFile53);heroFile53=NULL;ui48->bg=~0u;
}
