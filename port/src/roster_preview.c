/* Native backend for the game's selection-only sprite worker and draw
 * callback. Uses the provided data files. No atlas or palette is embedded. */
#include "x86rt.h"
#include "pal.h"
#include "mb_psvmem.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PREVIEW_W 192u
#define PREVIEW_H 192u
#define CLIPS 6
#define FRAMES 64
extern const char *g_ext_root;
extern uint32_t hle_heap_alloc_noreuse(uint32_t);
extern uint32_t d9_tex_create(X86Guest *,uint32_t,uint32_t);
extern uint32_t mb_texture_pixels(X86Guest *,uint32_t,uint32_t,uint32_t);
extern void x86_call(X86Guest *,uint32_t);
int mb_preview_enabled;
typedef struct {unsigned sprite, end;int x,y;} Pose;
typedef struct {
    char stem[32];
    unsigned char *cg,*pal;
    unsigned cg_size,pal_size,count,duration,used;
    unsigned lengths[3],times[3];
    /* Duration of the first pass and timestamp of the PC jump target.
       A zero loop end means return to idle, not loop the active pose. */
    unsigned loop_start[3],loop_end[3];
    Pose pose[3*FRAMES];
} Clip;
typedef struct {
    Clip *clip;
    unsigned texture,handle,origin,frame,color,w,h,tint,phase,motion,since;
    unsigned idle_skip,native69;
    int x,y;
} Actor;
typedef struct {unsigned id,slot,tag_type;Actor actor[2];} Side;
static Side sides[2];
static Clip clips[CLIPS];
static unsigned stamp;
static uint32_t word(const unsigned char *p){uint32_t x;memcpy(&x,p,4);return x;}
static int inside(unsigned n,unsigned a,unsigned length){return a<=n && length<=n-a;}
static int tag(const unsigned char *p,const char *s){return memcmp(p,s,4)==0;}
static int parse_motion(Clip *c,const unsigned char *b,unsigned n,unsigned seq,unsigned pos){
    c->count=c->duration=0;
    unsigned i=pos;
    while(inside(n,i,4)){
        if(tag(b+i,"PEND"))return c->count!=0;
        /* P_ARC's padded title contains literal PEND/PSTR bytes. */
        if(tag(b+i,"PTT2") || tag(b+i,"PTCN") || tag(b+i,"PDS2")){
            if(!inside(n,i,8))return 0;
            unsigned bytes=word(b+i+4);
            if(!inside(n,i+8,bytes))return 0;
            i+=8+bytes;continue;
        }
        /* The optional text before the first frame can be byte-aligned. */
        if(!tag(b+i,"FSTR")){i++;continue;}
        if(c->count>=FRAMES || !inside(n,i,20) || !tag(b+i+4,"AFST") ||
           !tag(b+i+8,"AFGP") || word(b+i+12))return 0;
        Pose a={word(b+i+16),0,0,0};
        if(a.sprite>=3000)return 0;
        i+=20;
        unsigned delay=0,advance=0,jump=0;
        while(inside(n,i,4) && !tag(b+i,"FEND")){
            const unsigned char *t=b+i;i+=4;
            if(tag(t,"AFOF")){
                if(!inside(n,i,8))return 0;
                a.x=(int)word(b+i);a.y=(int)word(b+i+4);i+=8;
            }else if(!memcmp(t,"AFY",3)){
                /* Compact HA6 Y offsets wrap at 10. PC AFY2 is +12,
                   while the long AFOF form above is already absolute. */
                if(t[3]=='X')a.y=10;
                else if(t[3]>='1' && t[3]<='3')a.y=10+t[3]-'0';
                else if(t[3]>='7' && t[3]<='9')a.y=t[3]-'0';
                else if(t[3]>='0' && t[3]<='6')a.y=0;
                else return 0;
            }else if(tag(t,"AFFL") || tag(t,"AFJP")){
                if(!inside(n,i,4))return 0;
                if(tag(t,"AFFL"))advance=word(b+i);else jump=word(b+i);
                i+=4;
            }else if(tag(t,"AFF1"))advance=1;
            else if(tag(t,"AFF2"))advance=2;
            else if(tag(t,"AFDL")){
                if(!inside(n,i,4))return 0;
                delay=word(b+i);i+=4;
            }else if(!memcmp(t,"AFD",3) && t[3]>='1' && t[3]<='9')delay=t[3]-'0';
        }
        if(!inside(n,i,4) || !delay || delay>600 || a.x< -512 || a.x>512 || a.y< -512 || a.y>512)return 0;
        i+=4;c->duration+=delay;a.end=c->duration;
        c->pose[seq*FRAMES+c->count++]=a;
        /* 00485B24..00485B55: flag 2 jumps within the current action.
           Some idle clips jump before the final authored frame. */
        if(advance==2 && !c->loop_end[seq]){
            if(jump>=c->count)return 0;
            c->loop_start[seq]=jump?c->pose[seq*FRAMES+jump-1].end:0;
            c->loop_end[seq]=a.end;
        }
    }
    return 0;
}
static int parse_idle(Clip *c,const unsigned char *b,unsigned n){
    if(n<52 || memcmp(b,"Hantei6DataFile",15) || !tag(b+40,"PSTR") || word(b+44))return 0;
    for(unsigned j=40;inside(n,j,8);j++){
        if(!tag(b+j,"PSTR"))continue;
        unsigned seq=word(b+j+4);
        /* NERO, WARC and WLEN use row 4 in place of empty row 2. */
        if(seq==4 && !c->lengths[2])seq=2;
        if(seq>=3 || c->lengths[seq])continue;
        c->loop_start[seq]=c->loop_end[seq]=0;
        if(parse_motion(c,b,n,seq,j+8)){
            c->lengths[seq]=c->count;c->times[seq]=c->duration;
        }
    }
    c->count=c->lengths[0];c->duration=c->times[0];
    return c->count!=0;
}
static unsigned char *load_file(const char *name,const char *kind,unsigned *len){
    char path[256];
    int n=snprintf(path,sizeof path,"%s/0002/%s%s.%s",g_ext_root,kind[0]=='P'?"":"CSEL_",name,kind);
#ifdef MB_VITA
    if(!strcmp(name,"G_CHAOS"))
        n=snprintf(path,sizeof path,"app0:/saber63/CSEL_G_CHAOS.%s",kind);
    if(!strcmp(name,"HERMES") && kind[0]!='P')
        n=snprintf(path,sizeof path,"app0:/saber63/CSEL_HERMES.%s",kind);
    if(!strcmp(name,"SABER"))n=snprintf(path,sizeof path,"app0:/saber63/%sSABER.%s",kind[0]=='P'?"":"CSEL_",kind);
#endif
    if(n<=0 || n>=(int)sizeof path)return NULL;
#if defined(__vita__) || defined(MB_SELECT_TEST52)
    extern unsigned char *mb_select_file52(const char *,unsigned *,unsigned);
    unsigned char *cached=mb_select_file52(path,len,kind[0]=='C'?1024*1024:128*1024);
    if(cached)return cached;
#endif
    pal_file *f=pal_open(path,"rb");
    if(!f)return NULL;
    int64_t size=pal_size(f);
    unsigned char *p=NULL;
    if(size>0 && size<=(kind[0]=='C'?1024*1024:128*1024)){
        p=malloc((size_t)size);
        if(p && pal_read(p,(size_t)size,f)!=(size_t)size){free(p);p=NULL;}
        if(p)*len=(unsigned)size;
    }
    pal_close(f);return p;
}
static int pinned_clip(Clip *c){
    for(int i=0;i<2;++i)for(int j=0;j<2;++j)if(sides[i].actor[j].clip==c)return 1;
    return 0;
}
static Clip *acquire(const char *name){
    Clip *best=NULL;
    for(unsigned i=0;i<CLIPS;i++){
        Clip *c=clips+i;
        if(c->used && !strcmp(c->stem,name)){c->used=++stamp;return c;}
        if(!pinned_clip(c) && (!best || c->used<best->used))best=c;
    }
    if(!best)return NULL;
    free(best->cg);free(best->pal);memset(best,0,sizeof *best);
    unsigned n=0;
    unsigned char *anim=load_file(name,"HA6",&n);
    if(!anim)return NULL;
    int ok=parse_idle(best,anim,n);free(anim);
    if(!ok)return NULL;
    best->cg=load_file(name,"CG",&best->cg_size);
    best->pal=load_file(name,"PAL",&best->pal_size);
    if(!best->cg || best->cg_size<0x4f30 || memcmp(best->cg,"BMP Cutter3",11) ||
       !best->pal || best->pal_size<1028 || !word(best->pal) ||
       word(best->pal)>(best->pal_size-4)/1024){
        free(best->cg);free(best->pal);memset(best,0,sizeof *best);return NULL;
    }
    /* Reject a partial clip as a unit. NERO's row 4 names sprites
       28..35 but its CSEL CG deliberately omits every one of them. */
    for(unsigned m=1;m<3;m++)for(unsigned i=0;i<best->lengths[m];i++){
        unsigned id=best->pose[m*FRAMES+i].sprite;
        unsigned at=word(best->cg+0x2044+4*id);
        if(at<0x4f30 || !inside(best->cg_size,at,72)){
            best->times[m]=best->lengths[m]=0;break;
        }
    }
    memcpy(best->stem,name,strlen(name)+1);best->used=++stamp;
    return best;
}
/* Each strip has an independent source rectangle in the logical canvas.
 * The strip data itself is sequential 8-bit indices, zero is transparent. */
static int decode98(Actor *a,unsigned frame,unsigned color,int flip,uint32_t *dst,unsigned capacity){
    Clip *c=a->clip;
    if(!c || frame>=3*FRAMES || frame%FRAMES>=c->lengths[frame/FRAMES] || !dst)return 0;
    const Pose *f=c->pose+frame;
    const unsigned char *cg=c->cg;
    unsigned n=c->cg_size,start=word(cg+0x2044+4*f->sprite),table=word(cg+0x4f24);
    if(start<0x4f30 || table>n || !inside(table,start,72))return 0;
    const unsigned char *q=cg+start;
    unsigned x=word(q+48),y=word(q+52),x1=word(q+56),y1=word(q+60);
    unsigned first=word(q+64),num=word(q+68);
    if(word(q+32)!=0 || word(q+44)!=8 || x>1024 || y>1024 || x1<x || y1<y ||
       x1-x>=PREVIEW_W || y1-y>=PREVIEW_H || !num || num>64 ||
       first>(n-table)/24 || num>(n-table)/24-first)return 0;
    unsigned w=x1-x+1,h=y1-y+1,off=start+72;
    if(capacity && w*h>capacity)return 0;
    unsigned stride=capacity?w:PREVIEW_W;
    if(color>=word(c->pal))color=0;
    const unsigned char *palette=c->pal+4+1024*color;
    uint32_t lut[256];lut[0]=0;
    for(unsigned i=1;i<256;i++){
        const unsigned char *s=palette+i*4;
        lut[i]=0xff000000u|((unsigned)s[0]<<16)|((unsigned)s[1]<<8)|s[2];
    }
    memset(dst,0,(capacity?w*h:PREVIEW_W*PREVIEW_H)*sizeof *dst);
    for(unsigned j=0;j<num;j++){
        const unsigned char *d=cg+table+24*(first+j);
        unsigned dx=word(d)-x,dy=word(d+4)-y,sw=word(d+8),sh=word(d+12);
        if(!sw || !sh || !inside(w,dx,sw) || !inside(h,dy,sh) || !inside(table,off,sw*sh))return 0;
        for(unsigned row=0;row<sh;row++){
            uint32_t *to=dst+(dy+row)*stride;
            for(unsigned col=0;col<sw;col++){
                unsigned px=dx+col;
                to[flip?w-1-px:px]=lut[cg[off++]];
            }
        }
    }
    /* The selector anchors (128,224) to (64 or 576,448), at 2x. */
    a->native69=tag(q,"S69_") && !strcmp(c->stem,"SABER");
    a->w=w;a->h=h;a->x=(int)x-128+f->x;a->y=(int)y-224+f->y;
    if(flip)a->x=-a->x-(int)w;
    return 1;
}
static int decode(Actor *a,unsigned frame,unsigned color,int flip,uint32_t *dst){
    return decode98(a,frame,color,flip,dst,0);
}
static int name_at(X86Guest *g,uint32_t info,int j,char out[32]){
    if(!info || !mb_span(g,info,0x74))return 0;
    const unsigned char *p=mb_span(g,info+0x34+j*32,32);
    for(int i=0;i<32;i++){
        unsigned v=p[i];
        if(!v){out[i]=0;return i>0 && !(i==1 && (out[0]=='0'||out[0]=='1'));}
        if(v>='a' && v<='z')v-=32;
        if(!((v>='A' && v<='Z') || (v>='0' && v<='9') || v=='_'))return 0;
        out[i]=(char)v;
    }
    return 0;
}
int mb_preview_commit(X86Guest *g,unsigned idx){
    if(!mb_preview_enabled || idx>1)return 0;
    const Side *s=sides+idx;
    uint32_t pool=RD32(g,0x74d808);
    if(!pool || !s->actor[0].clip || s->slot!=pool+476*idx || s->id!=RD32(g,s->slot+4))return 0;
    WR32(g,s->slot+0x170,0xff);
    return 1;
}
int mb_preview_load(X86Guest *g,unsigned idx,unsigned id,uint32_t info){
    if(!mb_preview_enabled || idx>1 || id>100 || !info)return 0;
    uint32_t pool=RD32(g,0x74d808);
    if(!mb_span(g,pool,2*476))return 0;
    Side *s=sides+idx;
    s->id=id;s->slot=pool+idx*476;
    s->tag_type=mb_span(g,info,0x84)?RD32(g,info+0x80):0;
    s->actor[0].clip=s->actor[1].clip=NULL;
    static unsigned seen;
    for(int j=0;j<2;j++){
        char name[32];
        if(!name_at(g,info,j,name))continue;
        Actor *a=s->actor+j;
        /* Boss Rush supplies full battle assets but shares the CSEL
         * clips with the ordinary cast. Keep the real boss ID on the
         * seat, including the Kohaku/Mech second actor. */
        const char *clip=name;
        if((id==53 || id==58 || id==59 || id==72 || id==73 || id==85) &&
           name[0]=='B' && name[1]=='_')clip=name+2;
        if(id==16)clip="AKIHA";
        a->clip=acquire(clip);
        a->frame=~0u;a->phase=a->motion=a->idle_skip=0;
        if(seen++<40)fprintf(stderr,"[r65-mini] side=%u id=%u file=%s frames=%u\n",
                idx,id,name,a->clip?a->clip->count:0);
    }
    /* Both sprites become visible together. Do not age the first pose
       while waiting for a partner's CG, HA6 and palette reads. */
    s->actor[0].origin=s->actor[1].origin=pal_time_ms();
    s->actor[0].since=s->actor[1].since=s->actor[0].origin;
    return mb_preview_commit(g,idx);
}

/* OPTION uses the same CSEL_ graphics and idle poses as the selector.
 * 0042FE40 runs once per participant. Keep the random PC id and color,
 * but assemble all of the BMP Cutter rectangles before either draw.
 * Side 1 is idle outside character select. A zero slot prevents its
 * contents from being committed to the selector on return. */
static unsigned opt_color45,opt_owner45,opt_time45;
int mb_option_load45(X86Guest *g){
    unsigned id=g->r[2],owner=g->r[3],table=RD32(g,0x55df18);
    /* At 0042FE40 EBX is live. 0076E990 is not assigned until 0043257D. */
    if(!mb_preview_enabled || !owner || !mb_span(g,owner,0x64))return 0;
    if(g->r[1])return opt_owner45==owner;
    opt_owner45=0;
    if(!table || !mb_span(g,table,16) || id>100 || id>=RD32(g,table+12))return 0;
    unsigned base=RD32(g,table+4),size=RD32(g,table)?4:RD32(g,table+8);
    if(!base || !size || size>65536 || !mb_span(g,base,(id+1)*size))return 0;
    unsigned info=base+id*size;
    if(RD32(g,table))info=RD32(g,info);
    if(!info || !mb_span(g,info,0x84))return 0;
    Side *s=sides+1;
    s->id=id;s->slot=0;s->tag_type=RD32(g,info+0x80);
    s->actor[0].clip=s->actor[1].clip=NULL;
    for(unsigned j=0;j<2;j++){
        Actor *a=s->actor+j;
        char name[32];
        if(!name_at(g,info,j,name))continue;
        a->clip=acquire(name);a->frame=~0u;
        a->phase=a->motion=a->idle_skip=0;
    }
    if(!s->actor[0].clip)return 0;
    opt_color45=RD32(g,g->r[4]+0x1c);
    opt_owner45=owner;
    opt_time45=pal_time_ms();
    s->actor[0].origin=s->actor[1].origin=opt_time45;
    s->actor[0].since=s->actor[1].since=opt_time45;
    fprintf(stderr,"[r65-opt-mini] id=%u file=%s color=%u\n",id,s->actor[0].clip->stem,opt_color45);
    return 1;
}
int mb_option_active45(X86Guest *g){
    return opt_owner45 && opt_owner45==RD32(g,0x76e990) && !sides[1].slot;
}
static int prepare(X86Guest *g,Actor *a,unsigned color,unsigned side,unsigned now){
    Clip *c=a->clip;
    if(!c)return 0;
    unsigned elapsed=now-a->origin;
    unsigned phase=RD32(g,0x55d1d0)==12?0:RD32(g,0x74d8ec+36*side);
    if(phase!=a->phase){
        unsigned seq=(phase==1 || phase==2) && a->phase==0 ? 1 : phase==4 && a->phase==2 ? 2 : 0;
        if(!phase && a->motion){
            a->motion=a->idle_skip=0;a->since=now;
        }
        if(seq){
            if(!c->lengths[seq])seq=3-seq;
            if(c->lengths[seq]){
                a->motion=seq;a->since=now;a->idle_skip=0;
                static unsigned events;
                if(events++<48)fprintf(stderr,"[r65-pose] side=%u file=%s phase=%u clip=%u frames=%u\n",
                    side,c->stem,phase,seq,c->lengths[seq]);
            }
        }
        a->phase=phase;
    }
    unsigned age=(unsigned)((uint64_t)elapsed*60/1000);
    unsigned ticks=(unsigned)((uint64_t)(now-a->since)*60/1000);
    /* A completed confirmation goes to action 0, frame 0 on the PC.
       Preserve any overrun from the caller's 30 Hz drawing cadence. */
    if(a->motion && !c->loop_end[a->motion] && ticks>=c->times[a->motion]){
        a->idle_skip=c->times[a->motion];a->motion=0;
    }
    ticks-=a->idle_skip;
    unsigned end=c->loop_end[a->motion],start=c->loop_start[a->motion];
    if(end && ticks>=end)ticks=start+(ticks-end)%(end-start);
    else if(!end && !a->motion)ticks%=c->duration;
    /* 00485C6A: the first visible pose is tick 1 of an eight-tick fade.
       Tint only the vertex. The cached texture stays intact. */
    unsigned alpha=age>=7 ? 255 : (age+1)*255/8;
    a->tint=(alpha<<24)|0xffffffu;
    unsigned frame=a->motion*FRAMES,limit=frame+c->lengths[a->motion];
    while(frame+1<limit && ticks>=c->pose[frame].end)frame++;
    if(color>=word(c->pal))color=0;
    if(a->frame==frame && a->color==color && a->handle && a->texture)return 1;
    if(!a->handle)a->handle=hle_heap_alloc_noreuse(64);
    if(!a->handle)return 0;
    if(!a->texture)a->texture=d9_tex_create(g,PREVIEW_W,PREVIEW_H);
    if(!a->texture)return 0;
    uint32_t px=mb_texture_pixels(g,a->texture,PREVIEW_W,PREVIEW_H);
    uint32_t *dst=(uint32_t *)mb_span(g,px,PREVIEW_W*PREVIEW_H*4);
    a->frame=~0u;
    if(!decode(a,frame,color,side,dst))return 0;
    WR32(g,a->handle,a->handle+8);
    WR32(g,a->handle+16,a->texture);
    WR32(g,a->handle+48,PREVIEW_W);
    WR32(g,a->handle+52,PREVIEW_H);
    a->frame=frame;a->color=color;
    return 1;
}
/* AACC uses 2x for standard selector cells. Saber R69 stores the
 * actual battle pixels with a 0.575 local zoom. Scale destination edges,
 * never the source texture. Rounding both edges about zero keeps the same
 * foot anchor and exact horizontal reflection on the two sides. */
static int preview_edge69(int v){
    return (23*v+(v>=0?10:-10))/20;
}
static int portrait_only114(unsigned id){
    return id==16 || id==27;
}
int mb_preview_draw(X86Guest *g){
    uint32_t sp=g->r[4],side=RD32(g,sp+4);
    if(side>1 || sp<0x300)return 0;
    Side *s=sides+side;
    unsigned ret=RD32(g,sp);
    /* Only 0048A720's miniature pass. The cursor can move one frame
       before the slot changes. Consume both cases here so the guest
       cannot draw its old sprite while either player switches picks. */
    if(ret==0x48aadb && RD32(g,0x55d1d0)==20){
        uint32_t pool=RD32(g,0x74d808),slot=pool+476*side;
        if(pool && slot+0x160==g->r[7] && mb_span(g,slot,476) &&
           (portrait_only114(RD32(g,slot+4)) || portrait_only114(RD32(g,0x74d8fc+36*side)))){
            g->r[0]=0;g->r[4]=sp+4;
            return 1;
        }
    }
    if(!mb_preview_enabled)return 0;
    int option=side==1 && RD32(g,0x55d1d0)==12 && (ret==0x42feea || ret==0x42ff0e);
    if(option){
        if(!mb_option_active45(g) || opt_owner45+4!=g->r[7])return 0;
    }else if(ret!=0x48aadb || !s->actor[0].clip ||
             s->slot+0x160!=g->r[7] || RD32(g,s->slot+4)!=s->id)return 0;
    int x=(int)g->r[0],y=(int)RD32(g,sp+8);
    unsigned layer=RD32(g,sp+12),color=RD32(g,0x74d904+side*36);
    if(x< -1024 || x>1024 || y< -1024 || y>1024 || layer>254)return 0;
    X86Guest save=*g;
    uint32_t site=g_x86_insn,cur=g_x86_cur;
    unsigned submitted=0;
    /* 004860EC moves local sprite layers into the scene's +0x100
       range. 00485BC1 and 00485D1B place teams according to TagType. */
    layer+=256;
    unsigned now=pal_time_ms();
    if(option){
        color=opt_color45;
        if(ret==0x42feea)opt_time45=now;
        else now=opt_time45; /* shadow must reference exactly this pose */
    }
    for(int j=0;j<2;j++){
        Actor *a=s->actor+j;
        if(!prepare(g,a,color,side,now))continue;
        int offset=0;
        unsigned z=layer;
        if(s->tag_type>=1 && s->tag_type<=3){
            offset=(j!=0)^(side!=0)?-24:24;
            if(s->tag_type==3){offset=-offset;z+=j;}
        }
        unsigned tint=option?RD32(g,opt_owner45+0x28):a->tint;
        int dx=2*a->x,dy=2*a->y;
        unsigned dw=2*a->w,dh=2*a->h;
        if(s->id==32 && !option){
            /* Osiris uses the original 160px battle clip. Preserve the
             * foot and visor anchors across both mirrored sides. */
            offset+=side?-34:34;
            dx=(a->x+(side?-32:32))*3/2;dy=a->y*3/2;
            dw=a->w*3/2;dh=a->h*3/2;
        }else if(a->native69){
            /* Widest left reach is 95 source pixels = 109 display
             * pixels. Keep one pixel clear of the 640-wide viewport. */
            offset+=side?-46:46;
            dx=preview_edge69(a->x);dy=preview_edge69(a->y);
            dw=preview_edge69(a->x+(int)a->w)-dx;
            dh=preview_edge69(a->y+(int)a->h)-dy;
        }
        uint32_t args[]={0x48aadb,0,a->handle,(unsigned)(x+offset+dx),
                         (unsigned)(y+dy),dh,0,0,a->w,a->h,tint,0,z};
        uint32_t local=(sp-64)&~7u;
        void *stack=mb_span(g,local,sizeof args);
        if(!stack)break;
        memcpy(stack,args,sizeof args);
        g->r[4]=local;g->r[2]=dw;
        g_x86_insn=0x48aad6;
        x86_call(g,0x415580);
        ++submitted;
        *g=save;g_x86_insn=site;g_x86_cur=cur;
    }
    static unsigned reports;
    if(reports++<6 || reports%180==0)
        fprintf(stderr,"[r65-mini-draw] side=%u id=%u color=%u pos=%d,%d n=%u\n",side,s->id,color,x,y,submitted);
    g->r[0]=submitted!=0;g->r[4]=sp+4;
    return 1;
}


/* The reader owns 192x192 words until endCast60. Store the last two
 * BOSS poses, packed to their actual widths, in opposite halves. No live
 * sprite handles or source pointers survive a cache replacement. */
enum { half98=PREVIEW_W*PREVIEW_H/2 };
typedef struct { unsigned id,frame,color,w,h; int left,top; } Idle98;
static int bossPose98(Actor *a,unsigned id,unsigned frame,unsigned color,int side,
                      uint32_t *pixels,uint32_t *out){
    uint32_t *slot=pixels+side*half98;
    uint32_t *image=slot+sizeof(Idle98)/sizeof(*slot);
    Idle98 m;
    if(slot[0])memcpy(&m,slot,sizeof m);
    if(!slot[0] || m.id!=id+1 || m.frame!=frame || m.color!=color){
        slot[0]=0;
        if(!decode98(a,frame,color,side,image,half98-sizeof m/sizeof(*slot)))return 0;
        /* RASH05 leaves only mechanical Hisui behind Kohaku's portrait. */
        int anchor=side?450:(id==14?94:192);
        m=(Idle98){id+1,frame,color,a->w,a->h,anchor+2*a->x,434+2*a->y};
        memcpy(slot,&m,sizeof m);
    }
    /* Both output pixels cover one source texel in each direction.
       Clamp complete pairs once; the anchors and offsets are all even. */
    int x0=m.left<0?-m.left/2:0,y0=m.top<176?(176-m.top)/2:0;
    int x1=(640-m.left)/2,y1=(480-m.top)/2;
    if(x1>(int)m.w)x1=m.w;
    if(y1>(int)m.h)y1=m.h;
    if(x0>=x1 || y0>=y1)return 1;
    /* Project the current silhouette onto the floor before drawing the
       actor. The BOSS stage has 46 visible floor rows. Sample one row in
       five, spreading away from the stage centre. No extra image buffer. */
    for(int d=0;d<480-434;d++){
        int sy=444-5*d-m.top;
        if(sy<0)break;
        if((unsigned)(sy/2)>=m.h)continue;
        int origin=m.left+(side?d:-d)/2;
        int lo=origin<0?(1-origin)/2:0,hi=(640-origin)/2;
        if(hi>(int)m.w)hi=m.w;
        if(lo>=hi)continue;
        const uint32_t *mask=image+(sy/2)*m.w;
        uint32_t *p=out+(434+d)*640+(origin+2*lo);
        for(int x=lo;x<hi;x++,p+=2)if(mask[x]){
            p[0]=0xff000000u|((p[0]>>1)&0x7f7f7fu);
            p[1]=0xff000000u|((p[1]>>1)&0x7f7f7fu);
        }
    }
    for(int y=y0;y<y1;y++){
        const uint32_t *src=image+m.w*y;
        uint32_t *row=out+(m.top+2*y)*640+(m.left+2*x0);
        for(int x=x0;x<x1;x++,row+=2){
            uint32_t c=src[x];
            if(c)row[0]=row[1]=row[640]=row[641]=c;
        }
    }
    return 1;
}

/* Private actors for the three modal selectors. Borrow only the clip cache.
 * Never bind or reset a native player slot from this path. */
static int cast55(unsigned id,unsigned color,unsigned usec,uint32_t *pixels,uint32_t *out,int talk,int side){
    static const char *const stem[52]={
        "SION","ARC","CIEL","AKIHA","HISUI","HISUI","KOHAKU","SHIKI",
        "MIYAKO","WARAKIA","NERO","V_SION","WARC","AKAAKIHA","M_HISUI","NANAYA",
        [17]="SATSUKI",[18]="LEN",[19]="P_CIEL",[20]="NECO",[22]="AOKO",[23]="WLEN",
        [25]="NECHAOS",[28]="KISHIMA",[29]="S_AKIHA",[30]="RIES",[31]="ROA",[32]="B_ARC",
        [33]="RYOUGI",[34]="M_HISUI_M",[35]="KOHAKU_M",[51]="P_ARC"
    };
    int probe=talk && !pixels && !out;
    if(id>=52 || !stem[id] || (!probe && (!pixels || !out)))return 0;
    const char *second=id==4?"KOHAKU":id==34?"NECO_P":id==35?"M_HISUI_P":NULL;
    int made=0;
    for(unsigned j=0;j<(second?2u:1u);j++){
        const char *name=j?second:stem[id];
        Clip *c=NULL;
        if(probe){
            /* A frame query must not touch the card or evict the other actor. */
            for(unsigned k=0;k<CLIPS;k++)
                if(clips[k].used && !strcmp(clips[k].stem,name)){c=clips+k;break;}
        }else c=acquire(name);
        if(!c || !c->duration)continue;
        unsigned tick=(unsigned)((uint64_t)usec*60/1000000);
        unsigned start=c->loop_start[0],end=c->loop_end[0];
        if(end>start && tick>=end)tick=start+(tick-end)%(end-start);
        else tick%=c->duration;
        unsigned frame=0;
        while(frame+1<c->count && tick>=c->pose[frame].end)frame++;
        if(probe){made|=(int)((frame+1)<<(7*j));continue;}
        Actor a={.clip=c};
        if(talk==2 && !second && bossPose98(&a,id,frame,color,side,pixels,out))return 1;
        if(!decode(&a,frame,color,side,pixels))continue;
        int anchor=talk?(side?448:192)+(second?((j^side)?30:-30):0):(64+(second?(j?-24:24):0));
        int zoom=40;
        int left=anchor+a.x*zoom/20,top=(talk?434:448)+a.y*zoom/20;
        int h=(int)a.h*zoom/20,w=(int)a.w*zoom/20;
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int u=left+x,v=top+y;
            if((unsigned)u>=640u || (unsigned)v>=480u)continue;
            unsigned col=pixels[PREVIEW_W*(20*y/zoom)+20*x/zoom];
            if(col>>24)out[v*640+u]=col;
        }
        made++;
    }
    /* A replacement sheet larger than a half-slot uses the normal
       full scratch decode, so neither previous cached pose survives. */
    if(talk==2)pixels[0]=pixels[half98]=0;
    return made;
}

int mb_boss_pixels98(unsigned id,unsigned side,unsigned color,unsigned usec,uint32_t *pixels,uint32_t *out){
    if(!out || side>1)return 0;
    uint32_t *loan=NULL;
    if(!pixels){
        loan=malloc(PREVIEW_W*PREVIEW_H*sizeof *loan);
        if(!loan)return 0;
        loan[0]=loan[half98]=0;pixels=loan;
    }
    int made=cast55(id,color,usec,pixels,out,2,(int)side);
    if(loan)free(loan);
    return made;
}

int mb_cast54(unsigned id,unsigned color,unsigned usec,uint32_t *pixels,uint32_t *out){
    return cast55(id,color,usec,pixels,out,0,0);
}
/* Both the idle clock and the decoder use the HA6 duration and loop point.
 * Pack two 1-based pose indices per player. Zero means no such clip. */
unsigned mb_talk_pose60(unsigned id,unsigned usec){
    return (unsigned)cast55(id==24?19:id,0,usec,NULL,NULL,1,0);
}
int mb_talk_pixels60(unsigned id,unsigned side,unsigned color,unsigned usec,uint32_t *pixels,uint32_t *out){
    if(!out || side>1)return 0;
    return cast55(id==24?19:id,color,usec,pixels,out,1,(int)side);
}
int mb_talk_stand55(unsigned id,unsigned side,unsigned color,unsigned usec,uint32_t *out){
    if(!out || side>1)return 0;
    uint32_t *pixels=malloc(PREVIEW_W*PREVIEW_H*sizeof *pixels);
    if(!pixels)return 0;
    int made=mb_talk_pixels60(id,side,color,usec,pixels,out);
    free(pixels);
    return made;
}
