/* Library assets stay in the existing archives. Route identity is never
 * inferred from a portrait, a filename hit in the cache or a stage number. */
typedef struct { unsigned char tab,bank,id,lock; const char *series,*name; } GalleryEntry59;
#include "librarydata59.inc"
#ifndef LIB_PATH59
#define LIB_PATH59 "ux0:data/mbaacc/"
#define LIB_ART59 LIB_PATH59 "ext/0003/"
#endif
typedef struct {uint32_t magic,seq,bits[4],check;} Record59;
static Record59 catalog59;
static unsigned disk59,dirty59;
static int opened59,request59=-1;
static unsigned heroClears66;
static uint32_t checksum59(const Record59 *r){
    uint32_t v=(r->seq^r->magic)*16777619u;
    for(int j=0;j<4;j++)v=(v^r->bits[j])*16777619u;
    return v;
}
static const char *const slots59[]={LIB_PATH59 "library59a.sav",LIB_PATH59 "library59b.sav"};
static void catalogOpen59(void){
    if(opened59)return;
    opened59=1;
    catalog59=(Record59){.magic=0x3935424c};disk59=1;
    for(int i=0;i<2;i++){
        Record59 r;
        FILE *f=fopen(slots59[i],"rb");
        if(!f)continue;
        int ok=fread(&r,1,sizeof r,f)==sizeof r && fgetc(f)==EOF;
        fclose(f);
        if(!ok || r.magic!=catalog59.magic || r.check!=checksum59(&r))continue;
        if(r.seq>=catalog59.seq){disk59=i;catalog59.seq=r.seq;}
        for(int j=0;j<4;j++)catalog59.bits[j]|=r.bits[j];
    }
}
static int available59(unsigned id){
    if(id>=heroineBase66 && id<heroineBase66+COUNT50(heroIndex53))
        return (heroClears66>>(id-heroineBase66))&1;
    return id==255 || (id<128 && (catalog59.bits[id/32]>>(id%32)&1));
}
static void record59(unsigned id){
    if(id>=128)return;
    catalogOpen59();
    if(!dirty59 && available59(id))return;
    catalog59.bits[id/32]|=1u<<(id%32);
    ++catalog59.seq;catalog59.check=checksum59(&catalog59);
    FILE *f=fopen(slots59[disk59^1],"wb");
    int ok=f && fwrite(&catalog59,1,sizeof catalog59,f)==sizeof catalog59;
    if(f && fclose(f))ok=0;
    if(ok)disk59^=1;
    dirty59=!ok;
    trace51("library clear/saved/serial",id,ok,catalog59.seq);
}
/* Only tour48 calls this after the tenth win. Never record progress
 * in the renderer, which is shared by the library and live endings. */
static void recordArcade66(const Session48 *s){
    if(s->kind==1 && s->round==10 && s->route<COUNT50(mbRoutes48) &&
       s->player==mbRoutes48[s->route].player)record59(arcadeBase66+s->player);
}
static void importStory59(void){
    heroClears66=progressHero53(0,0);
    unsigned saved=endings48,retries=retries53;
    uint64_t visited=visited52;
    catalogOpen59();loadsave48();
    for(unsigned j=0;j<59;j++){
        unsigned end=mbChapters48[j].ending;
        if(end && (endings48&(1u<<end)) && ((visited52>>j)&1)){
            unsigned id=70+j;
            catalog59.bits[id/32]|=1u<<(id%32);
        }
    }
    visited52=visited;endings48=saved;retries53=retries;
}
static int route59(const char *path){
    const char *base=path;
    for(const char *p=path;*p;p++)if(*p=='/' || *p=='\\')base=p+1;
    for(unsigned j=0;j<COUNT50(scripts59);j++){
        const char *a=base,*b=scripts59[j];
        for(;*a && *b;a++,b++)if((*a>='a' && *a<='z'?*a-32:*a)!=*b)break;
        if(!*a && !*b)return (int)j;
    }
    return -1;
}
static void mask59(int cx,int cy,unsigned key,unsigned ink){
    unsigned index=key+13*(2-extraLanguage60());
    const unsigned *m=maskIndex59[index];
    int w=m[1],h=m[2],l=cx-w/2,t=cy-h/2;
    if(l<0 || t<0 || l+w>640 || t+h>480)return;
    const unsigned char *src=textAtlas59+m[0];
    /* Baked hints in librarydata59.inc. Exchange only the two button
       windows in each row, leaving the translated words and atlas intact.
       The Japanese cross is centered in the wider circle's window. */
    static const struct {unsigned short width,circle,cross,span;} hints[]={
        [5]={513,346,445,12}, [8]={372,1,100,12}, [11]={549,224,494,10},
        [18]={347,207,293,8}, [21]={239,1,87,8}, [24]={474,164,427,7},
        [31]={388,237,328,15},[34]={260,1,92,15},[37]={531,181,479,13}
    };
    unsigned circle=0,cross=0,span=0;
    if(index<COUNT50(hints) && hints[index].width==w && crossReader109()){
        circle=hints[index].circle;cross=hints[index].cross;span=hints[index].span;
    }
    for(int y=0;y<h;y++)for(unsigned x=0;x<(unsigned)w;x++){
        unsigned col=x;
        if(span){
            if(x-circle<span)col=cross+(x-circle);
            else if(x-cross<span)col=circle+(x-cross);
        }
        unsigned k=y*w+col;
        unsigned a=((k&1)?src[k/2]&15:src[k/2]>>4)*17;
        unsigned *p=ui48->out+(t+y)*640+l+x;
        if(a)*p=blend48(*p,ink,a);
    }
}
#include "gallery82.inc"
#include "librarymusic65.inc"
static int nativeArt59(const char *name,int portrait){
    char file[112];snprintf(file,sizeof file,LIB_ART59 "%s",name);
    FILE *f=fopen(file,"rb");
    if(!f)return 0;
    int ok=0;ui48->bg=~0u;
    if(strstr(name,".DDS")){
        unsigned header[32];
        if(fread(header,1,128,f)==128 && header[0]==0x20534444 &&
            header[3]==480 && header[4]==640 && header[22]==32 &&
            header[23]==0xff0000 && fread(ui48->out,1,sizeof ui48->out,f)==sizeof ui48->out){
            for(unsigned j=0;j<640*480;j++)ui48->out[j]|=0xff000000u;
            ok=1;
        }
    }else if(!fseek(f,0,SEEK_END)){
        long n=ftell(f);
        unsigned char *pix=NULL;
        extern int png_decode(const unsigned char *,size_t,unsigned char **,int *,int *);
        int w=0,h=0;
        if(n>0 && (unsigned long)n<=sizeof ui48->scene &&
           load48(f,0,ui48->scene,n) && png_decode((const unsigned char*)ui48->scene,n,&pix,&w,&h) &&
           pix && w>0 && w<=1024 && h>0 && h<=1024 && (portrait || (w==640 && h==480))){
            int l=0,r=w,t=0,b=h;
            if(portrait){
                l=w;r=0;t=h;b=0;
                for(int y=0;y<h;y++)for(int x=0;x<w;x++)if(pix[(y*w+x)*4+3]>4){
                    if(l>x)l=x;if(r<=x)r=x+1;if(t>y)t=y;if(b<=y)b=y+1;
                }
            }
            if(r>l && b>t){
                if(portrait){
                    PortraitView82 src={1,w,l,t,r-l,b-t,pix,0};
                    paintView99((ExtraCanvas60){ui48->out,640,480,640},&src,0);
                    if(viewSource82.want){viewSource82=src;pix=NULL;}
                }else{
                    for(int i=0;i<640*480;i++){
                        const unsigned char *s=pix+4*i;
                        ui48->out[i]=0xff000000u|(s[0]<<16)|(s[1]<<8)|s[2];
                    }
                }
                ok=1;
            }
        }
        free(pix);
    }
    fclose(f);return ok;
}
static int picture59(const GalleryEntry59 *e,unsigned color){
    if(!available59(e->lock))return 0;
    unsigned id=e->id;
    if(e->tab==0){
        if(e->bank==0)return nativeArt59(artFiles59[id],0);
        if(e->bank==3){
            ArcEnd64 art;
            if(!arcLoad64(id,&art))return 0;
            ui48->bg=~0u;
            box48(0,0,640,480,0,256);
            arcImage64(256);
            return 1;
        }
        if(e->bank==1){
            if(id>=COUNT50(art50) || art50[id].w!=640 || art50[id].h!=480 || !load48(extraFile50,art50[id].pos,ui48->scene,sizeof ui48->scene))return 0;
            ui48->bg=10000+id;paint50(0,0,id);return 1;
        }
        if(!ui48->offsets[id] || !load48(ui48->art,ui48->offsets[id],ui48->scene,sizeof ui48->scene))return 0;
        ui48->bg=id;paper48(id);return 1;
    }
    if(e->tab!=3)return 0;
    for(int y=0;y<480;y++){
        int d=y-215;
        box48(0,y,640,1,blend48(0x110b22,0x463566,234-d*d/304),256);
    }
    if(!e->bank){
        char n[32];snprintf(n,sizeof n,"CSEL_C%02u.PNG",id);
        return nativeArt59(n,1);
    }
    int verb=e->bank==1;
    const unsigned *p=verb?verbFigures56[id]:mbFigures56[id*4+(color&3)];
    FILE *f=openSelect56();
    int ok=p[1]<=sizeof ui48->scene && load48(f,p[0],ui48->scene,p[1]);
    if(f)closeBank81(f);
    if(!ok)return 0;
    /* Re.ACT stores the selector's enlarged eye strip before the actual
       portrait. The gallery decodes only the second independent RLE. */
    unsigned art[8]={0,p[1],verb?p[2]:p[4],verb?p[3]:p[5],0,0,0,0};
    if(!verb){
        unsigned span=0,k=0;
        while(k<p[1]/2 && span<640*112){span+=ui48->scene[k+1];k+=2;}
        if(span!=640*112 || k>=p[1]/2)return 0;
        art[1]-=2*k;memmove(ui48->scene,ui48->scene+k,art[1]);
    }
    if(!art[2] || art[2]>640 || art[3]>480)return 0;
    art[6]=(640-art[2])/2;art[7]=480-art[3];
    return cutout57(art,1,0,256);
}
static int view59(int tab,int *row){
    int count=start59[tab+1]-start59[tab],color=0,info=0;
    while(ui48->missing!=2){
        const GalleryEntry59 *e=entries59+start59[tab]+*row;
        viewSource82.want=tab==3;
        int ok=picture59(e,color);
        if(ok){
            if(info){info82(e,*row,color);viewSource82.info=1;}
            if(tab==3 || wideGallery117()){
                viewEntry117=e;viewColor117=color;
                galleryPaint82=paintAlbum82;
                pendingRoot60=(const unsigned char*)ui48->out;
            }
            show48();
            pendingRoot60=NULL;galleryPaint82=NULL;
        }
        free(viewSource82.png);viewSource82=(PortraitView82){0};
        if(!ok)return 0;
        unsigned k;
        do{k=edge48();}while(!(k&(accept48|back48|prev48|next48|SCE_CTRL_LTRIGGER|SCE_CTRL_RTRIGGER|SCE_CTRL_TRIANGLE|SCE_CTRL_SQUARE)));
        if(k&(accept48|back48))return 1;
        if(k&SCE_CTRL_SQUARE){info=!info;continue;}
        if(k&SCE_CTRL_TRIANGLE){if(tab==3 && e->bank==2)color=(color+1)&3;continue;}
        int step=(k&(prev48|SCE_CTRL_LTRIGGER))?count-1:1;
        do{*row=(*row+step)%count;}while(!available59(entries59[start59[tab]+*row].lock));
        color=0;
    }
    return 1;
}
static int heroEnding66(unsigned at){
    if(at>=COUNT50(heroIndex53) || heroFile53 || heroLabels60)return 0;
    const ChapterHero53 *c=heroIndex53+at;
    if(c->first+c->count>COUNT50(heroSeq53))return 0;
    const EventHero53 *events=heroSeq53+c->first;
    unsigned first=0;
    while(first<c->count && events[first].track!=heroEndMusic53)first++;
    if(!first || first>=c->count)return 0;
    for(unsigned j=first;j<c->count;j++)
        if(events[j].type!=1 && events[j].type!=3)return 0;
    if(!loadHero53())return 0;
    openLabels60();
    if(episodeFrom66(at,heroReview85?0:first)==2 && heroReview85)
        episodeFrom66(at,first);
    closeLabels60();stopExtra50();
    fclose(heroFile53);heroFile53=NULL;ui48->bg=~0u;
    return ui48->missing!=2;
}
static int play59(const GalleryEntry59 *e){
    if(!available59(e->lock))return 0;
    extern void mb_opening37(void);
    extern int mb_ver_b_op50(void);
    stopExtra50();mb_music_stop34();
    if(e->tab==2){
        if(e->bank==0){mb_opening37();return 1;}
        return (e->bank==1?mb_ver_b_op50():mb_opening48())>=0;
    }
    if(e->tab!=1)return 0;
    if(e->bank==0){request59=e->id;return 1;}
    if(e->bank==1){readScene50(e->id,0);return 1;}
    if(e->bank==3)return arcCredits64(e->id);
    if(e->bank==4)return heroEnding66(e->id);
    if(e->bank!=2 || e->id>=59 || !mbChapters48[e->id].ending || e->lock!=70+e->id)return 0;
    /* The Re.ACT reader is already open for EXTRA. Borrow only the book
       and font for this chapter. Do not enter tale48 or checkpoint code. */
    Screen48 *u=ui48;
    if(!u->art || u->book || u->font)return 0;
    Session48 keep=session48;
    session48=(Session48){.chapter=e->id,.stage=mbChapters48[e->id].stage};
    int ok=loadBook60(u);
    if(ok){
        unsigned size=2*(4+64*256);
        if(u->offsets[126] && (u->windows49=malloc(size)) && !load48(u->art,u->offsets[126],u->windows49,size)){
            free(u->windows49);u->windows49=NULL;
        }
        if(chapter48(e->id,0) && u->missing!=2)storyCredits122(e->id);
    }
    mb_line48(65535);music49(65535);
    closeBook60(u);
    free(u->windows49);u->windows49=NULL;
    session48=keep;return ok;
}
#include "review85.inc"
static void library59(void){
    ui48->bg=~0u;importStory59();
    int tab=0,rows[4]={0},err=0,song=1;
    for(int t=0;t<2;t++)for(int i=start59[t];i<start59[t+1];i++)
        if(available59(entries59[i].lock)){rows[t]=i-start59[t];break;}
    while(ui48->missing!=2){
        if(tab==4){
            unsigned action=listen65(&song);
            if(action&back48)break;
            tab=(action&SCE_CTRL_RTRIGGER)?0:3;
            continue;
        }
        int *r=rows+tab,n=start59[tab+1]-start59[tab];
        const GalleryEntry59 *e=entries59+start59[tab]+*r;
        shelf59(tab,*r,err);
        presentShelf117(tab,*r);err=0;
        unsigned k;do{k=edge48();}while(!k);
        /* On entries with a branch, a tap still pages. Defer it until
           release so a held Triangle followed by Circle keeps the row. */
        if(tab==1 && e->bank==0 && (e->id==1 || e->id==25) &&
           (k&SCE_CTRL_TRIANGLE) && !(k&accept48)){
            unsigned next=0;
            while((ui48->last&SCE_CTRL_TRIANGLE) && !next)next=edge48();
            if(next)k=next;
        }
        if(k&back48)break;
        if(k&(SCE_CTRL_LTRIGGER|SCE_CTRL_RTRIGGER))tab=(tab+(k&SCE_CTRL_RTRIGGER?1:4))%5;
        else if((k&accept48) || (tab==1 && (k&SCE_CTRL_START))){
            if(!available59(e->lock))continue;
            storyRequest85=0;
            err=!(tab==0 || tab==3?view59(tab,r):
                  tab==1 && !(k&SCE_CTRL_START)?review85(e):play59(e));
            if(request59>=0){
                if(storyRequest85 && (ui48->last&SCE_CTRL_TRIANGLE))storyRequest85=2;
                break;
            }
            stopExtra50();mb_music_stop34();ui48->bg=~0u;ui48->last=poll48();
        }else *r=move82(*r,n,tab,k);
    }
}
