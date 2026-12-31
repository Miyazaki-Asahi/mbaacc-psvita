/* Record the D3D triangle strips until Present. The normal PC path uses
   one primary offscreen target, followed by an identity copy to the visible
   640x480 rectangle. Fuse just that copy. Unrecognized passes use the
   software renderer with the original vertices, in order. */
extern void mb_gpu_prepare(void),mb_gpu_begin(unsigned),mb_gpu_end(int,unsigned);
extern void mb_gpu_readback(unsigned char*);
extern int mb_gpu_upload(unsigned,const unsigned char*,unsigned,unsigned,unsigned);
typedef struct {float x,y,z,rhw;uint32_t c,s;float u,v;} D9Vertex;
extern void mb_gpu_draw(int,const D9Vertex*,unsigned);
#include "edge80.inc"
#include "storymap46.inc"
#include "storydialog46.inc"
/* The active PC holder's one 1024x512 line sheet is already represented
 * by story_draw46. Filter only that sheet after a replacement upload.
 * If there is no complete replacement, keep every original draw packet. */
static uint32_t story_source50(X86Guest *g,int shown){
    if(!shown)return 0;
    unsigned i=RD32(g,0x768b54);
    if(i>=5)return 0;
    uint32_t h=RD32(g,0x7675f0+4*i);
    if(!h || !mb_span(g,h,4))return 0;
    uint32_t p=RD32(g,h);
    if(!p || !mb_span(g,p,48) || RD32(g,p+40)!=1024 || RD32(g,p+44)!=512)return 0;
    uint32_t id=RD32(g,p+8);
    d9_tex *t=id?tex_find(id):NULL;
    return t && t->w==1024 && t->h==512 ? id:0;
}
/* A 1024x512 MG/XM text sheet is drawn only if the smaller story
 * mask is unavailable. Defer that redundant 2 MiB upload until we
 * have decided which renderer will own the text. Never defer a surface
 * copy, a non-current holder, or the other scene layers. */
typedef struct { uint32_t id; d9_tex *texture; const unsigned char *data; } StorySheet73;
/* The staged vertex stream is immutable between prepare and submission.
 * A new prepare (including a retry) always starts a fresh epoch. */
static unsigned uploadEpoch73, sentEpoch73[D9_TEX_MAX];
static StorySheet73 story_sheet73(X86Guest *g,unsigned scene){
    if(++uploadEpoch73==0){memset(sentEpoch73,0,sizeof sentEpoch73);uploadEpoch73=1;}
    unsigned ready=(scene==1 || scene==9 || scene==10) &&
                   RD32(g,0x562a74)==0x10 && RD32(g,0x76e7f0);
    return (StorySheet73){.id=story_source50(g,ready)};
}
static int story_send73(StorySheet73 *s,d9_tex *t,const unsigned char *data){
    if(t->va==s->id && s->id){
        s->texture=t;
        s->data=data;
        return 1;
    }
    unsigned i=t-g_tex;
    if(sentEpoch73[i]==uploadEpoch73)return 1;
    if(!data || !mb_gpu_upload(i,data,t->w,t->h,t->pitch))return 0;
    sentEpoch73[i]=uploadEpoch73;
    return 1;
}
static int story_restore73(const StorySheet73 *s,int shown){
    if(shown || !s->texture)return 1;
    d9_tex *t=s->texture;
    return s->data && mb_gpu_upload(t-g_tex,s->data,t->w,t->h,t->pitch);
}
typedef struct {uint32_t rt,tex,start,n,color;int id;} DrawPass;
#define MAX_QUADS 4096
static D9Vertex saved_v[MAX_QUADS*4];
static DrawPass passes[2048];
extern void vita2d_set_blend_mode_add(int);
static unsigned char add_pass[2048];
static unsigned blend_enabled,blend_src,blend_dst,blend_op=1;
static unsigned separate34,alpha_src34=2,alpha_dst34=1,alpha_op34=1;
static unsigned mask_calls34,independent34;
extern void mb_alpha34(unsigned);
static int blend_add;
static void battle_blend(int add){
    if(add!=blend_add){
        if((add==1)!=(blend_add==1))vita2d_set_blend_mode_add(add==1);
        mb_alpha34(add);blend_add=add;
    }
}
static unsigned queued,nv_saved;
#include "storyroute51.inc"
static int bypass,on_gpu;
static unsigned heldResult95,resultError95;
static unsigned short pinned[D9_TEX_MAX];
/* Keep the text actually submitted by 004C3A9C associated with the
   corresponding page. A later holder advance must not draw the new
   caption and leave the old 1024-wide raster underneath it. */
static struct { unsigned line,holder,ptr; } speech121;
static unsigned town121;
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
const unsigned short *mb_pending113(void){return pinned;}
#endif
#include "pause48.inc"
#include "round71.inc"
#include "round74.inc"
static void mb_sw_clear(X86Guest *g,unsigned color){
    mb_target dst=mb_color_target(g);
    if(!dst.ptr)return;
    if(dst.step==3)r2d_clear(dst.ptr,(color>>16)&255,(color>>8)&255,color&255);
    else if(color==0 || color==0xffffffffu)memset(dst.ptr,color&255,(size_t)dst.w*dst.h*4);
    else {uint32_t *d=(uint32_t*)dst.ptr;for(int k=0;k<dst.w*dst.h;k++)d[k]=color;}
}
static __attribute__((noinline,noclone)) void mb_flush_sw(X86Guest *g,int why){
    if(pause_hold48(g,(unsigned)why))return;
    if(RD32(g,0x55d1d0)==5)resultError95=(unsigned)why;
    uint32_t old_rt=g_rt,old_tex=g_cur_tex;
    d9_tex *old=g_cur_texp;
    static unsigned logs;
    if(logs++<16 || !(d9_frame_count%60))
        fprintf(stderr,"[r65-gpu] fallback frame=%d reason=%d batches=%u verts=%u\n",d9_frame_count,why,queued,nv_saved);
    for(unsigned i=0;i<queued;i++){
        DrawPass *p=passes+i;
        g_rt=p->rt;g_cur_tex=p->tex;g_cur_texp=tex_find(g_cur_tex);
        if(!p->n){mb_sw_clear(g,p->color);continue;}
        if(p->color==LINE_TAG101 && !p->tex){
            sw_lines101(g,(const unsigned char*)(saved_v+p->start),p->n/4,32,1);
            continue;
        }
        replay_v=(const unsigned char*)(saved_v+p->start);
        sw_add72=add_pass[i]==1;
        sw_erase42=add_pass[i]==2 || add_pass[i]==4;
        d9_draw_up_core(g,0x1000u,p->n,32);
        sw_add72=sw_erase42=0;
    }
    replay_v=NULL;
    g_rt=old_rt;g_cur_tex=old_tex;g_cur_texp=old;
    bypass=1;nv_saved=queued=0;
    memset(pinned,0,sizeof pinned);
}
static X86Guest *owner;
static unsigned resultVA95,resultReset95,afterCapture95;
static int resultId95;
/* Final Release is not a pixel write. Keep only D3D-owned backing for
 * already queued draws. Never borrow atlas memory or mapped CG surfaces:
 * their owners can unmap them independently. Actual writes still go
 * through mb_gpu_modify. No extra GPU fence is needed for copied inputs. */
static unsigned short deferred96[128];
static unsigned nDeferred96;
#ifdef __vita__
/* 00481110 draws the mask before testing skip, 00481080 releases the
 * finished image, and 0042F52D increments the counter before Present.
 * At LOGO00's last frame the counter has therefore wrapped back to 1.
 * Only the two white-backed images share this fade. The first entrance,
 * skip, last exit, movie and title retain the original black curtain. */
static unsigned logoFade103(X86Guest *g){
    unsigned phase=RD32(g,0x77c240),image=RD32(g,0x74d804);
    unsigned tick=RD32(g,0x77c23c),length=RD32(g,0x74d800);
    if((phase!=1 && phase!=2) || RD32(g,0x77c248))return 0;
    if(image==1 && length==420){
        if(tick==1 && !RD32(g,0x77c24c))return 255;
        if(tick>=362 && tick<=420)return (tick-361)*255/60;
    }
    if(image==2 && length==240 && tick>=2 && tick<=60)
        return 255-(tick-1)*255/60;
    return 0;
}
/* 00481212 switches to phase 5 on LOGO01's opaque black exit.
 * This is the last scanout before the native opening takes over.
 * Present the guest's own frame even on the normally held half tick. */
static int logoEnd104(X86Guest *g){
    return RD32(g,0x77c240)==5 && RD32(g,0x74d804)==2 &&
           RD32(g,0x74d800)==240 && RD32(g,0x77c23c)==241 &&
           !RD32(g,0x77c248) && !RD32(g,0x77c24c);
}
static void logoMask103(X86Guest *g,D9Vertex *v){
    unsigned a=logoFade103(g);
    if(!a)return;
    for(unsigned k=0;k<4;k++){
        if(v[k].c!=(a<<24) || v[k].x!=((k&1)?640.f:0.f) ||
           v[k].y!=((k&2)?480.f:0.f))return;
    }
    for(unsigned k=0;k<4;k++)v[k].c|=0xffffffu;
}
#endif
static int retire96(d9_tex *t){
    unsigned slot=t-g_tex;
    if(!owner || !pinned[slot] || !mb_gpu_ready || nDeferred96>=128)return 0;
    unsigned scene=RD32(owner,0x55d1d0);
    /* 00437878 tears down the menu's rank layers before switching to 25.
       Keep pinned sources and the two GPU-only rank targets through the
       outgoing Present. A final Release would otherwise replay on CPU. */
    int rank=scene==11 && RD32(owner,0x7673ec)==25;
    if(!t->pix_va && !map_native46[slot] && !(rank && t->w==512 && t->h==512))return 0;
#ifdef __vita__
    /* The final Release of the outgoing logo can precede its queued
       mask. Keep the image alive until that same Present finishes. */
    int logo=scene==3 && t->w==640 && t->h==480 &&
             (logoFade103(owner)==255 || logoEnd104(owner));
#else
    int logo=0;
#endif
    /* A GB teardown can drop the last gallery/arcade reference after
       the outgoing quad has been staged. Keep only already-pinned,
       pixel-backed sources alive to Present, never mutable writes. */
    int story=(scene==9 || scene==10) && RD32(owner,0x562a74)==0x10;
    if(!rank && !logo && !story && ((scene!=1 && scene!=5) || pause_menu48(owner)))return 0;
    /* used=2 reserves the descriptor without exposing a guest reference.
       Repeated releases cannot recycle this slot or enqueue it twice. */
    t->used=2;
    deferred96[nDeferred96++]=(unsigned short)slot;
    return 1;
}
static void clearQueue96(void){
    owner=NULL;queued=nv_saved=bypass=0;
    speech121.line=town121=0;
    memset(pinned,0,sizeof pinned);
    while(nDeferred96){
        d9_tex *t=g_tex+deferred96[--nDeferred96];
        t->used=1;
        if(!t->refs){t->refs=1;tex_release(t);}
    }
}
static void finishQueue96(X86Guest *g){
    clearQueue96();
    pause_finish48(g);
}
/* Source identity survives the gallery's load before the scene switch.
 * A texture rewrite or final release cancels it before the slot is reused. */
static unsigned char edSource103[D9_TEX_MAX];
static void mb_gpu_modify(d9_tex *t){
    if(!t)return;
    edSource103[t-g_tex]=0;
    if(!mb_gpu_ready)return;
    if(t->va==resultVA95)resultVA95=0;
    unsigned slot=t-g_tex;
    if(pinned[slot] && owner && !pause_copy48(owner,t))mb_flush_sw(owner,1);
    mb_gpu_dirty(slot);
}
/* Keep PC-authored white text, rings and flashes in gameplay. A DirectShow
   clear/cover on the VS movie plane must never replace the actual video. */
static int mb_cover36(const D9Vertex *v){
    unsigned mask=0;
    for(int i=0;i<4;i++){
        float x=v[i].x,y=v[i].y;
        if(v[i].c!=0xffffffffu || (x>1 && x<639) || (y>1 && y<479))return 0;
        mask|=1u<<((x>=639)+2*(y>=479));
    }
    return mask==15;
}
#include "rank96.inc"
static int mb_record(X86Guest *g,unsigned va,unsigned n,unsigned stride,unsigned color){
    if(pause48.holding)return 1;
    if(!mb_gpu_ready || bypass)return 0;
    if(!n && clear_ann74(g))return 1;
    const unsigned char *v=NULL;
    if(n){
        unsigned lines101=color==LINE_TAG101;
        if(stride!=32 || n%(lines101?2:4) || !va || n>((MAX_QUADS*4-nv_saved)>>lines101) ||
           !(v=mb_span(g,va,n*32u))){
            mb_flush_sw(g,2);return pause48.holding;
        }
        n<<=lines101;
    }
    if(n==4 && g_cur_tex && blend_enabled && blend_src==5 && blend_dst==6 &&
       blend_op==1 && !separate34 && g_rt!=g_cur_tex &&
       ((g_rt-tex_base)>>7)!=((g_cur_tex-tex_base)>>7)){
        const D9Vertex *q=(const D9Vertex*)v;
        unsigned scene=RD32(g,0x55d1d0);
        if((scene==20 || scene==25 || scene==26 || scene==100 || scene==1) &&
           !((q[0].c|q[1].c|q[2].c|q[3].c)>>24))return 1;
    }
    if(queued>=2048){mb_flush_sw(g,3);return pause48.holding;}
    owner=g;
    unsigned scene36=RD32(g,0x55d1d0);
    /* Arcade scripts draw the stage and its overlays into the same type of targets. */
    int layered36=scene36==1 || scene36==5 || scene36==8 || scene36==9 || scene36==10;
    if(scene36==11 && n && rankLayer96(g,g_rt,g_cur_tex))layered36=1;
    int ui40=scene36==11 || scene36==12 || scene36==2 || scene36==20 || scene36==25 || scene36==26 || scene36==100;
    if(scene36==8 && (!g_rt || g_rt==backbuf || g_rt==tex_base+64u || g_rt==tex_base+320u)){
        if(!n && (color&0xffffff)==0xffffff)color=0xff000000;
        if(n==4 && !g_cur_tex && color!=LINE_TAG101 && mb_cover36((const D9Vertex *)v))return 1;
    }
    add_pass[queued]=n && (layered36 || ui40) && blend_enabled && blend_src==5 && blend_dst==2 && blend_op==1;
    if(n && layered36 && blend_enabled && separate34 && blend_op==1 && alpha_op34==1){
        if(blend_src==1 && blend_dst==2 && alpha_src34==1 && alpha_dst34==6){
            add_pass[queued]=g_cur_tex?4:2;++mask_calls34;
        }else if(blend_src==5 && blend_dst==6 && alpha_src34==5 && alpha_dst34==2){
            add_pass[queued]=3;++independent34;
        }
    }
    if(n && blend_enabled && separate34 && alpha_op34==1){
        /* Preserve each RGB operation independently from destination alpha.
           A multiply layer with white RGB must preserve the map below it. */
        if(blend_op==3 && blend_src==5 && blend_dst==2 && alpha_src34==5 && alpha_dst34==2)add_pass[queued]=5;
        else if(blend_op==1 && blend_src==10 && blend_dst==1 && alpha_src34==5 && alpha_dst34==2)add_pass[queued]=6;
        else if(blend_op==1 && blend_src==2 && blend_dst==1 && alpha_src34==2 && alpha_dst34==1)add_pass[queued]=7;
        else if(blend_op==1 && blend_src==1 && blend_dst==1 && alpha_src34==1 && alpha_dst34==1)add_pass[queued]=8;
    }
    passes[queued++]=(DrawPass){g_rt,n?g_cur_tex:0,nv_saved,n,color,-1};
    if(n){
        if(color==LINE_TAG101)expand_lines101((unsigned char*)(saved_v+nv_saved),v,n/4);
        else memcpy(saved_v+nv_saved,v,n*32u);
#ifdef __vita__
        if(scene36==3 && !g_cur_tex && n==4 && !add_pass[queued-1] && color!=LINE_TAG101)
            logoMask103(g,saved_v+nv_saved);
#endif
        nv_saved+=n;
        if(g_cur_texp)pinned[g_cur_texp-g_tex]=1;
#if defined(__vita__) && defined(__arm__)
        if((scene36==9 || scene36==10 || scene36==1) && g_cur_texp &&
           g_cur_texp->w==1024 && g_cur_texp->h==512 && RD32(g,0x76e7f0) &&
           RD32(g,0x562a74)==16 && g_cur_tex && g_cur_tex==story_source50(g,1)){
            unsigned i=RD32(g,0x768b54);
            speech121.line=g_cur_tex;
            speech121.holder=i;
            speech121.ptr=RD32(g,0x767738+88*i+84);
        }
#endif
    }
    return 1;
}
static int identity_copy(const D9Vertex *v,const d9_tex *rt){
    unsigned seen=0;
    for(int j=0;j<4;j++){
        float x=v[j].x,y=v[j].y,du=v[j].u*rt->w-x,dv=v[j].v*rt->h-y;
        unsigned right=x>320,bot=y>240;
        x-=right*640;y-=bot*480;
        if(!(x>=-1 && x<=1 && y>=-1 && y<=1 && du>=-2 && du<=2 && dv>=-2 && dv<=2)
             || v[j].c!=0xffffffffu)return 0;
        seen|=1u<<(right+2*bot);
    }
    return seen==15;
}
/* Keep one submission boundary per frame for the linked-ARM replay. */
static unsigned char *movie;
static double titlePts71=-1.;
static int picture41=-1;
#if defined(__vita__) && defined(__arm__)
#include "vs74.inc"
extern unsigned mb_vs_skip84;
/* Three dots keep the card wait visible without opening any texture,
   font, or movie. A single draw owns the screen until real stage data. */
static void vs_waiting84(void){
    /* 2 means the load completed. A swap here used to show a blank
       screen for one tick even if the next fight was already ready. */
    if(mb_vs_skip84!=1)return;
    mb_gpu_prepare();
    mb_gpu_begin(0xff000000u);
    {
        D9Vertex dots[12];
        unsigned tick=(unsigned)d9_frame_count/6u;
        for(unsigned i=0;i<3;i++){
            extern int mb_present_wide117(void);
            float left=584.f+i*11.f+(mb_present_wide117()?1760.f/17.f:0.f);
            unsigned ink=i==tick%3u ? 0xffbdeaffu : 0xff395680u;
            for(unsigned j=0;j<4;j++)
                dots[4*i+j]=(D9Vertex){left+5.f*(j&1),448.f+5.f*(j>>1),0,1,ink,0,0,0};
        }
        battle_blend(0);
        mb_gpu_draw(-1,dots,3);
    }
    mb_gpu_end(d9_frame_count+1,3);
}
#endif
static int mb_vs_upload35(int scene){
    extern int mb_vs_active35(void),mb_title_bgra(int,unsigned char *,int);
    if(scene!=8 || !mb_vs_active35())return 0;
    int key=-1;
#ifdef __vita__
    extern int mb_vs_picture41(void);
    key=mb_vs_picture41();
#endif
#if defined(MB_GXM) && defined(__arm__)
    if(key>=0){
        extern int mb_gpu_vs58(int);
        if(!mb_gpu_vs58(key))return 0;
        picture41=key;
        return 1;
    }
#endif
    if(!movie)movie=malloc(640*480*4);
    if(key<0 || key!=picture41){
        /* Preroll may advance without a guest Present. Use a distinct
           decoder token for every indexed VS picture. */
        if(!movie || !mb_title_bgra(key<0?d9_frame_count:1000000+key,movie,2560))return 0;
        mb_gpu_dirty(D9_TEX_MAX);
        picture41=key;
    }
    return mb_gpu_upload(D9_TEX_MAX,movie,640,480,2560);
}
static void mb_vs_draw35(void){
    const D9Vertex box[4]={{0,0,0,1,~0u,0,0,0},{640,0,0,1,~0u,0,1,0},
                           {0,480,0,1,~0u,0,0,1},{640,480,0,1,~0u,0,1,1}};
    battle_blend(0);
#if defined(__vita__) && defined(__arm__)
    if(skinMode73 && picture41>=0 && picture41<18){
        D9Vertex zoom[4];memcpy(zoom,box,sizeof zoom);
        float inset=(18-picture41)*(18-picture41)*(0.12f/324.f);
        for(int n=0;n<4;n++){
            zoom[n].u=inset+zoom[n].u*(1-2*inset);
            zoom[n].v=inset+zoom[n].v*(1-2*inset);
        }
        mb_gpu_draw(D9_TEX_MAX,zoom,1);return;
    }
#endif
    mb_gpu_draw(D9_TEX_MAX,box,1);
}
static int mb_mask49(const unsigned char *pixels){
    extern int mb_mask_upload49(const unsigned char *);
    return mb_mask_upload49(pixels) || mb_gpu_upload(D9_TEX_MAX+1,pixels,576,64,2304);
}
/* Late text masks have to pass through the PC's closing curtain as
 * well. Examine only the final flat screen quads. Texture packets, thin
 * dividers, and additive flashes do not stand in for a scene fade. */
static unsigned cover51(void){
    unsigned visible=255;
    for(unsigned j=queued;j;){
        unsigned i=--j;
        DrawPass *p=passes+i;
        if(!p->n)continue;
        if(p->tex){
            d9_tex *copy=tex_find(p->tex);
            if(copy && p->n==4 && copy->w>=640 && copy->h>=480 &&
               (!p->rt || p->rt==backbuf) && identity_copy(saved_v+p->start,copy))continue;
            break;
        }
        if(p->n<4 || add_pass[i])break;
        const D9Vertex *v=saved_v+p->start+p->n-4;
        if(v[0].c!=v[1].c || v[0].c!=v[2].c || v[0].c!=v[3].c)break;
        float x=v[0].x,y=v[0].y,r=x,b=y;
        for(int k=1;k<4;k++){
            if(v[k].x<x)x=v[k].x;
            if(v[k].x>r)r=v[k].x;
            if(v[k].y<y)y=v[k].y;
            if(v[k].y>b)b=v[k].y;
        }
        if(x>1 || y>1 || r<639 || b<479)break;
        visible=(visible*(255-(v[0].c>>24))+127)/255;
        if(!visible || p->n!=4)break;
    }
    return visible;
}
static void replayPanel71(unsigned opacity,float y){
    /* Single untextured submission, after the result layer and before both
       translated rows. Width leaves room for the full six-digit replay ID. */
    D9Vertex q[4*6];
    static const struct {short x,t,w,h;unsigned color;} bars[]={
        {32,-9,576,76,0xeb060c20},{32,-9,576,2,0xffeffaff},
        {32,65,576,2,0xffeffaff},{202,32,236,23,0xe487192f},
        {202,32,236,1,0xffffc19c},{202,54,236,1,0xffefa979}};
    for(unsigned j=0;j<6;j++){
        unsigned c=bars[j].color;
        c=(c&0xffffff)|((((c>>24)*opacity+127)/255)<<24);
        for(unsigned k=0;k<4;k++)q[4*j+k]=(D9Vertex){
            bars[j].x+((k&1)?bars[j].w:0),y+bars[j].t+((k&2)?bars[j].h:0),0,1,c,0,0,0};
    }
    mb_gpu_draw(-1,q,6);
}
static void mb_info_draw42(const unsigned char *info){
    if(!panel_cover51)return;
    if(info && replayBox71)replayPanel71((menu_opacity[1]*panel_cover51+127)/255,menu_y[1]);
    if(info)for(unsigned i=0;i<2;i++)if(menu_opacity[i]){
        int first,end;
        if(!infoSpan89(i,&first,&end))continue;
        float y=menu_y[i]+first,b=menu_y[i]+end;
        float v=(i*32+first)/64.f,vb=(i*32+end)/64.f;
        unsigned c=(((menu_opacity[i]*panel_cover51+127)/255)<<24)|0xffffffu;
        float x=32;
#if defined(__vita__) && defined(__arm__)
        /* Help follows the left edge. Save and Yes/No prompts still
           share the centre of their own modal, even on the same frame. */
        extern int mb_present_wide117(void);
        if((infoLeft117&(1u<<i)) && mb_present_wide117())x-=1760.f/17.f;
#endif
        const D9Vertex box[4]={
          {x,y,0,1,c,0,0,v},{x+576,y,0,1,c,0,1,v},
          {x,b,0,1,c,0,0,vb},{x+576,b,0,1,c,0,1,vb}};
        mb_gpu_draw(D9_TEX_MAX+1,box,1);
    }
}
/* Scene 1 only. Keep clear, transfer and self-sampling commands in the
 * normal validator. Only a whole regular texture packet, not one corner
 * or one quad in a strip, can be rejected. The physical 960x544 screen
 * spans x=-104.31..744.31, y=0..480.89 after the 118px origin and 181/160
 * scale in mb_gpu_draw. Include both rails, a raster guard and, before
 * direct41 decides, the entire offscreen destination (including padding). */
static int hidden59(unsigned i,const d9_tex *dst){
    const DrawPass *p=passes+i;
    const D9Vertex *v=saved_v+p->start;
    unsigned n=p->n,k;
    if(((p->rt-tex_base)>>7)==((p->tex-tex_base)>>7))return 0;
    /* mb_gpu_draw suppresses transparent textured strips, except modes
       6/7/8 whose multiply, copy and clear may still modify the target. */
    if(!(v->c>>24) && add_pass[i]<6){
        for(k=1;k<n && !(v[k].c>>24);k++){}
        if(k==n)return 1;
    }
    if(v->y< -1.f){
        for(k=1;k<n && v[k].y< -1.f;k++){}
        if(k==n)return 1;
    }
    if(v->x< -106.f){
        for(k=1;k<n && v[k].x< -106.f;k++){}
        if(k==n)return 1;
    }
    if(v->x>746.f){
        float r=dst && dst->w>745?dst->w+1.f:746.f;
        for(k=0;k<n && v[k].x>r;k++){}
        if(k==n)return 1;
    }
    if(v->y>482.f){
        float b=dst && dst->h>481?dst->h+1.f:482.f;
        for(k=0;k<n && v[k].y>b;k++){}
        if(k==n)return 1;
    }
    return 0;
}
/* The battle dialogue renderer can reuse staged face, name and frame
 * uploads even when their original PC quads are entirely out of view.
 * In that case, defer culling until story_route51 has claimed them. */
static int dialog59(X86Guest *g){
    return RD32(g,0x562a74)==0x10 && RD32(g,0x76e7f0);
}
static void afterDialog59(d9_tex **list,const signed char *dest){
    for(unsigned i=0;i<queued;i++){
        DrawPass *p=passes+i;
        if(p->n && (unsigned)p->id<D9_TEX_MAX &&
           hidden59(i,dest && dest[i]>=0?list[(unsigned)dest[i]]:NULL))p->id=-2;
    }
}
/* PC 0048500A / 00485039 submit two 640x8 WIN_LINEs at 328 and
 * 456 before the quote glyphs.  Some WinnerDemo variants never produce
 * a standalone fullscreen copy before them.  Retain just the prefix of
 * that render target, so the frozen background includes the actual pose
 * but not the rules, letters, name or later fade. */
extern int mb_surface_get(unsigned,unsigned,unsigned);
extern void mb_surface_begin(unsigned,unsigned,int),mb_surface_end(void);
extern int mb_winner_blur43(int,const D9Vertex*,unsigned,unsigned,unsigned);
static unsigned classicSheet120(unsigned tex);
static int line61(const D9Vertex *q,unsigned sheet){
    float l=q[0].x,r=l,t=q[0].y,b=t;
    for(unsigned j=1;j<4;j++){
        if(q[j].x<l)l=q[j].x;
        if(q[j].x>r)r=q[j].x;
        if(q[j].y<t)t=q[j].y;
        if(q[j].y>b)b=q[j].y;
    }
    /* legacyWinner74 replaces both rules with a single plaque, and
       removes the Re.ACT plaque during the continue countdown. Require
       the live atlas as well as the full, centred plate geometry. */
    if(sheet==1 && l>=-60 && l<=-58 && r>=698 && r<=700 &&
       t>=289 && t<=291 && b>=459 && b<=461)return 4;
    if(sheet==2 && l>=-65 && l<=-63 && r>=703 && r<=705 &&
       t>=302 && t<=304 && b>=454 && b<=456)return 4;
    if(!(l>=-1 && l<=1 && r>=639 && r<=641 && b-t>=7 && b-t<=9))return 0;
    return t>=327 && t<=329?1:t>=455 && t<=457?2:0;
}
static unsigned winner_cut61(unsigned *classic){
    unsigned first=queued,bits=0;
    for(unsigned i=0;i<queued;i++){
        DrawPass *p=passes+i;
        if(!p->n || !p->tex || p->id<0 || p->id>=D9_TEX_MAX)continue;
        unsigned sheet=classicSheet120(p->tex);
        for(unsigned j=0;j<p->n;j+=4){
            int bit=line61(saved_v+p->start+j,sheet);
            if(bit==4){*classic=sheet;return i;}
            if(!bit)continue;
            if(!bits || passes[first].rt!=p->rt || passes[first].tex!=p->tex){
                first=i;bits=0;
            }
            bits|=bit;
            if(bits==3)return first;
        }
    }
    return queued;
}
static void winner_copy61(unsigned k,unsigned classic){
    int id=D9_TEX_MAX+2+k;
    const D9Vertex copy[]={{0,0,0,1,~0u,0,0,0},{640,0,0,1,~0u,0,.625f,0},
                        {0,480,0,1,~0u,0,0,.9375f},{640,480,0,1,~0u,0,.625f,.9375f}};
    mb_gpu_draw(id,copy,1);
    if(classic==1){mb_winner_blur43(id,copy,290,170,45);return;}
    if(classic==2){mb_winner_blur43(id,copy,303,152,40);return;}
    if(mb_winner_blur43(id,copy,324,144,0)){
        static unsigned logged;
        if(!logged){
            extern void mb_measure40(const char*,int);
            const char line[]="[r65-winner] y=332 h=128 taps=9 line_pair=1\n";
            mb_measure40(line,sizeof line-1);logged=1;
        }
    }
}
#include "heat82.inc"
/* The last match frame is copied to 5542DC at 0040DD73 and read with
 * decreasing opacity at 0043A3E7. A read in a later Present is not an
 * ordinary unbacked texture. Never alias an unrelated or recycled slot. */
extern int mb_keep_result95(unsigned k);
static d9_tex *resultTarget95(X86Guest *g,unsigned handle){
    unsigned h=RD32(g,handle);
    if(!h || !mb_span(g,h,4))return NULL;
    unsigned obj=RD32(g,h);
    if(!obj || !mb_span(g,obj,16))return NULL;
    d9_tex *t=tex_find(RD32(g,obj+8));
    if(!t || t->w<640 || t->h<480 || t->va!=RD32(g,obj+8) ||
       tex_find(RD32(g,obj+12))!=t)return NULL;
    return t;
}
static int resultRead95(X86Guest *g,d9_tex *t,DrawPass *p){
    if(t!=resultTarget95(g,0x5542dc))return 0;
    if(resultVA95 && resultVA95==t->va && resultReset95==d9_resets){
        p->id=resultId95;
        return 1;
    }
    /* No valid capture (e.g. a skipped transition): the live result
       remains underneath. Keep all real CPU pixels and other quads. */
    if(p->n!=4 || t->pix_va || d9_external46(g,t))return 0;
    D9Vertex copy[4];memcpy(copy,saved_v+p->start,sizeof copy);
    for(int k=0;k<4;k++)copy[k].c|=0xff000000u;
    if(!identity_copy(copy,t))return 0;
    p->id=-2;
    return 1;
}
/* A valid G AKIHA name holder can outlive the pixel backing on Vita.
 * Restore only the matching 256 x 32 DDS, never a general missing texture.
 * A live GPU target, atlas mapping or ordinary guest upload takes priority. */
extern const unsigned char *mb_giant_name100(void);
static unsigned resultSlot100(X86Guest *g,const d9_tex *t,unsigned slot){
    unsigned h=RD32(g,slot);
    if(!h || !mb_span(g,h,4))return 0;
    unsigned obj=RD32(g,h);
    if(!obj || !mb_span(g,obj,16) || RD32(g,obj+8)!=t->va)return 0;
    return tex_find(RD32(g,obj+12))==t;
}
static const unsigned char *nameRescue100(X86Guest *g,const d9_tex *t){
    if(t->pix_va || t->w!=256 || t->h!=32 || t->pitch!=1024 ||
       RD32(g,0x774acc)!=16 || !resultSlot100(g,t,0x774c00))return NULL;
    return mb_giant_name100();
}
/* Record the first fault in memory only. Flush beside result95 after the
 * scene has ended, so diagnostics never block rendering. */
static struct {unsigned id,slot,w,h,guest;} resultFault100;
static void noteResult100(X86Guest *g,const d9_tex *t){
    if(resultFault100.w)return;
    resultFault100.id=RD32(g,0x774acc);
    resultFault100.w=t->w;resultFault100.h=t->h;
    resultFault100.guest=t->pix_va!=0;
    if(resultSlot100(g,t,0x774c44))resultFault100.slot=0x774c44;
    for(unsigned slot=0x774bd0;slot<=0x774c08;slot+=4){
        if(resultSlot100(g,t,slot)){resultFault100.slot=slot;break;}
    }
}
static void surfaceBudget116(unsigned);
#if defined(__vita__) && defined(__arm__)
extern int mb_present_wide117(void);
extern void mb_terminal117(int);
static inline void bindGauge117(X86Guest *g){
    /* 0041BA04 loads GAUGE00..09 via 004BD2D0 directly. These do not
       pass through mb_ui_capture. 004259E5, 00425AED read the separate
       player records (portrait and palette swatch). Validate handles,
       not physical slot numbers or an arbitrary 512x512 sheet. */
    for(unsigned k=0;k<14;k++){
        unsigned p=k<10?0x5550f8u+4*k:0x5642c8u+32*((k-10)>>1)+4*(k&1);
        unsigned handle=RD32(g,p);
        if(!handle || (handle&3) || !mb_span(g,handle,4))continue;
        unsigned o=RD32(g,handle);
        if(!o || (o&3) || !mb_span(g,o,12))continue;
        unsigned va=RD32(g,o+8);
        d9_tex *t=tex_find(va);
        if(!t || t->va!=va)continue;
        /* 192x48 may be promoted to 256x64 by the D3D loader. */
        if(k==6){
            if(!((t->w==192 && t->h==48) || (t->w==256 && t->h==64)))continue;
        }else{
            static const unsigned short dims[][2]={
                {512,512},{512,64},{128,128},{256,128},{128,128},
                {128,128},{192,48},{128,32},{256,256},{512,512}
            };
            if(k<10?(t->w!=dims[k][0] || t->h!=dims[k][1]):(t->w!=256 || t->h!=128))continue;
        }
        /* Same lifetime as this texture, cleared by d9_tex_create. This
           role is not a skin request; windowed art and filters are intact. */
        if(mb_role117[t-g_tex]==AUTO117)mb_role117[t-g_tex]=GAUGE117;
    }
}

/* Same validation as bindGauge117. Use the active PC records rather
   than guesses from texture indices, which change for each pairing. */
static inline void bindFx117(X86Guest *g,unsigned ptr,unsigned tag){
    unsigned h=RD32(g,ptr);
    if(!h || (h&3) || !mb_span(g,h,4))return;
    unsigned o=RD32(g,h);
    if(!o || (o&3) || !mb_span(g,o,12))return;
    unsigned va=RD32(g,o+8);
    d9_tex *t=va?tex_find(va):NULL;
    if(!t || t->va!=va)return;
    if((tag==FLASH117 || tag==CUT117) && (t->w!=512 || t->h!=512))return;
    if(!tag){
        /* 0045C3A9 and 0045A986 already used the camera matrix. */
        extern unsigned char mb_field117[1024];
        if(t->w==256 && t->h==(ptr==0x67bdb0?128:256))mb_field117[t-g_tex]=2;
        return;
    }
    mb_fx117[t-g_tex]=(unsigned char)tag;
}
/* WinnerDemo reads the complete, expanded two-byte paragraph at
   774C40. Measure this once per submitted scene, never the growing
   visible prefix. The ruby strip has 32 transparent leading pixels.
   Ignore a final break (RIESEX), but retain intentional empty rows. */
static void bindCaption121(X86Guest *g,unsigned classic){
    extern int mb_caption121[4];
    mb_caption121[0]=mb_caption121[1]=-1;
    unsigned ptr=RD32(g,0x774c40),step=RD32(g,0x54c94c);
    if(!ptr || step<8 || step>32)return;
    unsigned h=RD32(g,0x774c44);
    if(!h || !mb_span(g,h,4))return;
    unsigned b=RD32(g,h);
    if(!b || !mb_span(g,b,12))return;
    d9_tex *t=tex_find(RD32(g,b+8));
    if(!t || t->w!=1024 || t->h!=512 || !pinned[t-g_tex] || t->va!=RD32(g,b+8))return;
    const unsigned char *text=mb_span(g,ptr,256);
    if(!text)return;
    unsigned longest=0,col=0,row=0,rows=0,j=0,symbol=0;
    for(;j<256 && text[j];j+=2){
        unsigned key=(text[j]<<8)|text[j+1];
        if(key==0x81a1){row++;col=0;continue;}
        if(key==0x81dd || (key>=0x8740 && key<=0x8744))symbol=1;
        if(++col>longest)longest=col;
        rows=row+1;
    }
    if(j==256 || !rows || rows>4 || longest*step>640)return;
    mb_caption121[0]=(int)(t-g_tex);
    if(symbol){
        unsigned sh=RD32(g,0x55d20c);
        unsigned so=sh && mb_span(g,sh,4)?RD32(g,sh):0;
        if(so && mb_span(g,so,12)){
            unsigned va=RD32(g,so+8);
            d9_tex *icons=tex_find(va);
            if(icons && icons->va==va)mb_caption121[1]=(int)(icons-g_tex);
        }
    }
    /* 4831E0 sets the first glyph at (80,342). Ink, ruby and
       shadow together span y=335..365 plus 30 per further line. */
    int mid=classic==1?375:classic==2?379:396;
    mb_caption121[2]=240-(int)(longest*step/2);
    mb_caption121[3]=mid-350-15*((int)rows-1);
}
static void bindScene117(X86Guest *g,unsigned scene){
    if(scene==5){
        /* 00485980 winner carousel. Do not move the quote or either
           portrait independently of the shadow copy on 774BD0. */
        static const unsigned char tag[]={WIN_L117,WIN_R117,SUN117,0,INK117,
            WAVE117,WAVE117,WAVE117,0,PLATE117,PLATE117,NAME117};
        for(unsigned i=0;i<sizeof tag;i++)if(tag[i])bindFx117(g,0x774bd4+4*i,tag[i]);
        bindFx117(g,0x5542dc,SNAP117);
        return;
    }
    if(scene!=1)return;
    bindGauge117(g);
    /* FLARE00 and cut_%02d%02d (0041BCC9 and 004263AB). */
    bindFx117(g,0x5550dc,FLASH117);
    bindFx117(g,0x67bdac,0);
    bindFx117(g,0x67bdb0,0);
    for(unsigned s=0;s<4;s++)for(unsigned i=0;i<5;i++)
        bindFx117(g,0x5642d0+32*s+4*i,CUT117);
    /* 472F60 / 473068 use a moving black rectangle and a texture
       alongside it. Mark only these sixteen-tick combat transitions. */
    unsigned wipe=RD32(g,0x74d598);
    if((wipe==100 || wipe==101) && RD32(g,0x74605c)<=16){
        /* Share the end-of-round layout pass. Bit 2 marks the tall wave. */
        mb_score117|=2;
        bindFx117(g,0x5595c0,ROLL117);
    }
    unsigned phase=RD32(g,0x74e874);
    /* 4750xx: a regular 1P victory has result code zero, also the
       default outside results. 4B0D90 ticks the counter before 4B0E10
       draws the first ribbon. Require a live result on that path. */
    if(phase==1 || phase==0x10 || phase==0x110 ||
       (!phase && RD8(g,0x562a6f) && RD32(g,0x74ea2c))){
        mb_score117|=1;
        bindFx117(g,0x74ea20,SCORE117);
        bindFx117(g,0x74ea24,SCORE_L117);
        bindFx117(g,0x74ea28,SCORE_R117);
        bindFx117(g,0x74ea38,ROLL117);
        unsigned seat=RD32(g,0x74e878);
        if(seat<4)bindFx117(g,0x74e890+4*seat,SCORE_L117);
    }
}
#include "stagewide117.inc"
/* 004C3A9C draws GB before the first MD, including script fades.
   Require both a live script and its CG owner. Ending XH, staff
   credits and the regular destination map keep their own projection. */
static int storyWorld120(X86Guest *g,unsigned scene,const StoryPanel46 *page){
    if(!dialog59(g) || !RD32(g,0x74fea0))return 0;
    if(page)return !page->ending;
    if(scene==9 && RD32(g,0x5585fc)!=0xffu){
        extern int mb_story_review86(void);
        if(!mb_story_review86())return 0;
    }
    return RD32(g,0x768794) && (int32_t)RD32(g,0x7676a4)<=1;
}
#endif
/* Keep full-size story plates on a common projection between the
   first GB/EF and the first caption, including a batched crossfade. */
static void storyBackdrop121(X86Guest *g,unsigned scene){
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
    extern unsigned mb_dialog120;
    extern int mb_story_review86(void);
    if((scene==9 || scene==10 || (scene==1 && RD32(g,0x768794))) && !town121 && dialog59(g) &&
       RD32(g,0x768b54)!=4 && (scene!=9 || RD32(g,0x5585fc)==0xffu || mb_story_review86()))
        mb_dialog120=1;
#else
    (void)g;(void)scene;
#endif
}
static inline int mapPacket120(int scene,int id){
    if(scene!=10)return scene==9 && id>=0;
#if defined(__vita__) && defined(__arm__)
    /* A registered stage tile may also be 512 square. Never apply
       the town map's curtain transform on top of the GB projection. */
    if((unsigned)id<D9_TEX_MAX && mb_field117[id]==1 && mb_present_wide117())return 0;
#endif
    return 1;
}
static int mb_primary_submit(X86Guest *g){
    d9_tex *rt=NULL;
    int copied=0,saw_draw=0;
    unsigned clear=0,screen_color=0;
    int scene=RD32(g,0x55d1d0);
    int dialog=scene==1 && dialog59(g);
    StorySheet73 sheet73=story_sheet73(g,scene);
    mb_gpu_prepare();
    for(unsigned i=0;i<queued;i++){
        DrawPass *p=passes+i;
        d9_tex *dst=(p->rt && p->rt!=backbuf)?tex_find(p->rt):NULL;
        d9_tex *t=p->tex?tex_find(p->tex):NULL;
        D9Vertex *v=saved_v+p->start;
        if(!p->n){
            if(dst){if(saw_draw || (rt && rt!=dst))return 4;rt=dst;clear=p->color;}
            else {if(copied)return 5;screen_color=p->color;}
            continue;
        }
        if(dst){
            if(copied || (rt && rt!=dst) || dst==t || dst->w<640 || dst->h<480)return 6;
            rt=dst;
        }else if(rt && !copied){
            if(t!=rt || p->n!=4 || (add_pass[i]>=5 && add_pass[i]!=7) || !identity_copy(v,rt)){
                static unsigned bad;
                if(bad++<3)fprintf(stderr,"[r65-blit] src=%08X dst=%08X n=%u xy=%d,%d uv=%d,%d argb=%08X\n",
                    p->tex,rt->va,p->n,(int)v[3].x,(int)v[3].y,(int)(v[3].u*rt->w),(int)(v[3].v*rt->h),v[3].c);
                return 7;
            }
            copied=1;p->id=-2;continue;
        }else if(rt && t==rt)return 8;
        saw_draw=1;
        if(!p->tex)continue;
        if(!t){
            /* The CPU renderer also ignores this packet. Reject by resource
               lookup, never by the address of its missing COM method. */
            if(scene==20 || scene==100){
                static unsigned count;
                if(++count<=6 || !(count%240))
                    fprintf(stderr,"[r65-stale] frame=%d tex=%08X n=%u count=%u\n",
                            d9_frame_count,p->tex,p->n,count);
                p->id=-2;continue;
            }
            return 9;
        }
        if(scene==5 && t->va==resultVA95 && resultRead95(g,t,p))continue;
        if(!t->pix_va && scene==2 && t->w==16 && t->h==16 && p->n==4){
            extern int mb_title_bgra(int,unsigned char*,int);
            extern double mb_title_seconds(int);
            if(!movie)movie=malloc(640*480*4);
            /* Timestamp is the source picture. A second display of that
               picture must still issue the draw but need not convert or copy. */
            double pts=mb_title_seconds(d9_frame_count);
            if(!movie)return 10;
            if(pts!=titlePts71){
                if(!mb_title_bgra(d9_frame_count,movie,2560))return 10;
                mb_gpu_dirty(D9_TEX_MAX);
                titlePts71=pts;
            }
            if(!mb_gpu_upload(D9_TEX_MAX,movie,640,480,2560))return 11;
            p->id=D9_TEX_MAX;
            static unsigned noted;
            double sec=mb_title_seconds(d9_frame_count);
            unsigned flag=sec>=9.2?8:sec>=6.2?4:sec>=.6?2:1;
            if(!(noted&flag)){
                noted|=flag;
                if(flag==2 || flag==8)r9_movie_capture=d9_frame_count+1;
                fprintf(stderr,"[r65-movie] frame=%d drawn=1 gpu=1 pts_ms=%u\n",d9_frame_count,(unsigned)(sec*1000));
            }
            continue;
        }
        /* Already submitted in this immutable packet stream. Avoid
           another CG atlas lookup per spark, shadow or trail. */
        if(scene==1 && !dialog && hidden59(i,NULL)){p->id=-2;continue;}
        if(sentEpoch73[t-g_tex]==uploadEpoch73){
            p->id=t-g_tex;
            continue;
        }
        const unsigned char *src=t->pix_va?mb_span(g,t->pix_va,(uint64_t)t->pitch*t->h):d9_external46(g,t);
        if(scene==5 && !src)src=nameRescue100(g,t);
        if(!t->pix_va && !src){p->id=-2;continue;}
        if(!story_send73(&sheet73,t,src))return 12;
        p->id=t-g_tex;
    }
    if(!saw_draw && scene==8 && mb_vs_upload35(scene)){
        mb_gpu_begin(0xff000000u);
        mb_vs_draw35();
        mb_gpu_end(d9_frame_count+1,1);
        return 0;
    }
    if((rt && !copied) || !saw_draw)return 13;
    const unsigned char *info=mb_info_text(g);
    StoryPanel46 msg46;int show46=!info && !town121 && story_prepare46(g,&msg46);
    uint32_t line50=show46?sheet73.id:0;
    if(!story_restore73(&sheet73,show46))return 12;
    if(info && !mb_mask49(info))return 12;
    if(!show46)storyBackdrop121(g,scene);
    if(show46)story_route51(g,&msg46);
    else if(scene==1 && !dialog)prepare_ann74(g);
    if(dialog)afterDialog59(NULL,NULL);
    int vs35=mb_vs_upload35(scene);
    unsigned classic120=0,cut61=scene==5?winner_cut61(&classic120):queued;
    if(cut61<queued && !mb_surface_get(0,1024,512))cut61=queued;
#if defined(__vita__) && defined(__arm__)
    if((scene==1 || scene==5) && mb_present_wide117()){
        bindScene117(g,scene);
        if(scene==5)bindCaption121(g,classic120);
        fitStage117(g,NULL,-1);
        /* The private pre-text pass uses the same canvas as scanout. */
        if(cut61<queued)mb_winner117|=1u;
    }else if((scene==9 || scene==10) && mb_present_wide117() &&
             !town121 && storyWorld120(g,scene,show46?&msg46:NULL)){
        fitStage117(g,NULL,-1);
    }
#endif
    unsigned end82=0,first82=prepareHeat82(g,scene,dialog,0,NULL,-1,&end82);
    if(cut61<queued)surfaceBudget116(scene);
    if(cut61<queued)mb_surface_begin(0,rt?clear:screen_color,1);
    else mb_gpu_begin(rt?clear:screen_color);
    if(vs35)mb_vs_draw35();
    for(unsigned i=0;i<queued;i++){
        DrawPass *p=passes+i;
        if(!p->n || p->id==-2 || (line50 && p->tex==line50))continue;
        const D9Vertex *v=saved_v+p->start;
        if(i==first82 && drawHeat82()){i=end82-1;continue;}
        if(i==cut61){
            battle_blend(0);mb_surface_end();mb_gpu_begin(rt?clear:screen_color);
            winner_copy61(0,classic120);
        }
        battle_blend(add_pass[i]);
        if(p->id==D9_TEX_MAX){
            D9Vertex title[4];
            memcpy(title,v,sizeof title);
            for(int k=0;k<4;k++){
                title[k].u=title[k].x/640.f;title[k].v=title[k].y/480.f;
                /* Preserve the guest's tint and fade on the title film. */
            }
            mb_gpu_draw(p->id,title,1);
        }
        /* Once all packets have passed validation, consecutive commands
           from the same texture and render target can share a submission.
           Keep clears, movie, rejected packets and RT boundaries intact. */
        unsigned nv=p->n;
        if(p->id!=D9_TEX_MAX){
            while(i+1<queued && i+1!=cut61){
                const DrawPass *next=passes+i+1;
                if(add_pass[i]!=add_pass[i+1] || !next->n || next->id!=p->id || next->rt!=p->rt ||
                   next->tex!=p->tex || next->start!=p->start+nv)break;
                nv+=next->n;i++;
            }
            if(mapPacket120(scene,p->id))map_draw46(p->id,v,nv/4);
            else if(scene==1 && !dialog)render80(p->id,v,nv/4);
            else mb_gpu_draw(p->id,v,nv/4);
        }
        r4_total+=nv/4;
        if(p->id>=0)r4_textured+=nv/4;
        d9_draw_count+=nv/4;
    }
    battle_blend(0);
    draw_ann74();
    mb_round_draw71(g,0);
    mb_info_draw42(info);
    if(show46)story_draw46(&msg46);
    mb_gpu_end(d9_frame_count+1,nv_saved/4);
    return 0;
}

/* 004ADB10 uses two extra render targets. Validate and stage every input
 * before starting any GXM scene so an error can still replay the entire frame. */
extern int mb_surface_get(unsigned,unsigned,unsigned);
extern void mb_surface_begin(unsigned,unsigned,int),mb_surface_end(void),mb_surface_release(void);
static signed char battle_dest[2048];
static int battle_surface(const d9_tex *t,d9_tex **list,unsigned count){
    if(t)for(unsigned j=0;j<count;j++)if(list[j]==t)return (int)j;
    return -1;
}
static void battle_copy(int idx,const d9_tex *src){
    float l=.5f/src->w,top=.5f/src->h,r=640.f/src->w,b=480.f/src->h;
    D9Vertex v[4]={{0,0,0,1,~0u,0,l,top},{640,0,0,1,~0u,0,r,top},
                   {0,480,0,1,~0u,0,l,b},{640,480,0,1,~0u,0,r,b}};
    mb_gpu_draw(D9_TEX_MAX+2+idx,v,1);
}
/* PC WinnerDemo sets a 640 x 144 panel at Y=324, then submits the
   composite texture at priority 562. Rules and letters come later. */
static unsigned quote43,quote_frame43,quote_y43,quote_h43;
void mb_winner_region43(X86Guest *g){
    unsigned p=g->r[6];
    if(!p || !mb_span(g,p,60) || RD32(g,p)!=1u || RD32(g,p+4)!=0u ||
        RD32(g,p+12)!=640u || RD32(g,p+56)!=572u)return;
    unsigned y=RD32(g,p+8),h=RD32(g,p+16);
    if(y>=480u || h<16u || h>480u-y)return;
    quote43=1;quote_frame43=(unsigned)d9_frame_count;
    quote_y43=y;quote_h43=h;
}
extern int mb_winner_blur43(int,const D9Vertex*,unsigned,unsigned,unsigned);
/* Round/Standby uses separate-alpha mode 3 on the final scene as
 * well as on its auxiliary masks. Mode 3 has ordinary RGB blending.
 * We can draw only that final scene directly if nobody will need its
 * alpha: an exact copy, or an opaque destination that stays opaque.
 * Leave all prior targets, including mask/erase operations, intact. */
static int round_direct71(X86Guest *g,int dialog,int main,int last,
                          int implicit,const d9_tex *dst){
    if(dialog || RD32(g,0x55d1d0)!=1 || !RD8(g,0x55d20b) ||
       !RD8(g,0x61e170) || RD16(g,0x61e178)!=1001)return 0;
    int opaque=0,copy=0,started=0,drawn=0;
    if(!implicit){
        if(last<0 || last!=(int)queued-1 || passes[last].n!=4 ||
           battle_dest[last]>=0 || passes[last].id!=D9_TEX_MAX+2+main ||
           (add_pass[last]!=0 && add_pass[last]!=7) ||
           !identity_copy(saved_v+passes[last].start,dst))return 0;
        copy=add_pass[last]==7;
    }
    for(int k=0;k<last;k++){
        const DrawPass *q=passes+k;
        if(q->id==D9_TEX_MAX+2+main || (q->n && battle_dest[k]<0))return 0;
        if(battle_dest[k]!=main){
            if(started)return 0;
            continue;
        }
        if(!q->n){
            if(started)return 0;
            opaque=(q->color>>24)==255;
        }else{
            unsigned mode=add_pass[k];
            if(mode!=1 && mode!=3 && !(copy && mode==0))return 0;
            drawn=1;
        }
        started=1;
    }
    return drawn && (copy || opaque);
}
/* BG41 samples the auxiliary outputs bound by 0043317D, even on a
 * single-output renderer. SetRenderTarget(1/2) only retains a reference
 * here. With no earlier producer and no pixels, match mb_primary_submit.
 * Never discard an actual RT dependency or an upload that failed. */
static int emptyBlossomAux94(X86Guest *g,const d9_tex *t){
    if(t->pix_va || RD32(g,0x54ce90)!=41 || RD32(g,0x76e7a4)!=2 ||
       RD32(g,0x76e7a8) || t->w<640 || t->h<480)return 0;
    for(unsigned a=0x5542d4;a<=0x5542d8;a+=4){
        unsigned h=RD32(g,a);
        if(!h || !mb_span(g,h,4))continue;
        unsigned obj=RD32(g,h);
        if(obj && mb_span(g,obj,16) && RD32(g,obj+8)==t->va &&
           tex_find(RD32(g,obj+12))==t)return 1;
    }
    return 0;
}
/* Only compact non-combat sequences use the same GXM dependencies as
   battle. Keep at least half the 1 MiB vertex pool for text, overlays,
   copies and alignment. The VS aperture also allocates pixel storage,
   so keep its existing per-target fences. No grant until validation and
   uploads have finished. No render target spans a pool reset. */
static void surfaceBudget116(unsigned scene){
#if defined(__vita__) && defined(__arm__) && defined(MB_VITA)
    if(scene==1 || nv_saved>4096 || queued>512)return;
    unsigned cost=(nv_saved/4)*128u;
    for(unsigned i=0;i<queued;i++){
        const DrawPass *p=passes+i;
        if(!p->n || p->id<0)continue;
        for(unsigned j=0;j<p->n;j+=4){
            const D9Vertex *q=saved_v+p->start+j;
            if(q[0].c==q[3].c)continue;
            if(p->id==D9_TEX_MAX)return;
            cost+=1920u;
            if(cost>(512u<<10))return;
        }
    }
    extern void mb_surface_chain116(void);
    mb_surface_chain116();
#else
    (void)scene;
#endif
}
#if defined(__vita__) && defined(__arm__)
/* A final canvas is either scanned out implicitly or sampled only by
   a full identity transfer. 432E30 uses separate alpha mode 3, so a
   valid explicit transfer need not be eligible for direct41 fusion. */
static int finalCanvas120(int main,const d9_tex *rt,unsigned sampled,
                          int explicit_copy,int src,int last){
    if(explicit_copy && (src!=main || last<0 || passes[last].n!=4 ||
       !identity_copy(saved_v+passes[last].start,rt)))return 0;
    if(sampled&(1u<<main))for(unsigned j=0;j<queued;j++)
        if(passes[j].n && passes[j].id==D9_TEX_MAX+2+main && (int)j!=last)return 0;
    return 1;
}
#endif
static int mb_battle_submit(X86Guest *g,int reason){
    d9_tex *list[4]={NULL};
    int main=-1,screen=0,explicit_copy=0;
    unsigned scene=RD32(g,0x55d1d0);
    int screen_src41=-1,vs_scene41=scene==8;
    int dialog=scene==1 && dialog59(g);
    int main_copy41=-1;
    int capture95=-1,sourceInk95=0;
    d9_tex *snap95=scene==5?resultTarget95(g,0x5542dc):NULL;
    d9_tex *source95=snap95?resultTarget95(g,0x5542d0):NULL;
    unsigned sampled75=0;
    unsigned count=0,seen=0,screen_color=0,draws=0,total=0;
    StorySheet73 sheet73=story_sheet73(g,scene);
    mb_gpu_prepare();
    for(unsigned i=0;i<queued;i++){
        DrawPass *p=passes+i;
        d9_tex *dst=p->rt && p->rt!=backbuf ? tex_find(p->rt):NULL;
        if(p->rt && p->rt!=backbuf && !dst)return 21;
        int out=battle_surface(dst,list,count);
        if(dst){
            if(screen)return 22;
            if(out<0){
                if(count==4)return 23;
                out=(int)count;list[count++]=dst;
            }
            if(dst->w>=640 && dst->h>=480 && p->n)main=out;
        }else if(p->n)screen=1;
        else screen_color=p->color;
        battle_dest[i]=(signed char)out;p->id=-1;
        if(source95 && dst==source95){
            if(!p->n)sourceInk95=(p->color&0xffffffu)!=0;
            else if(p->tex)sourceInk95=1;
            else for(unsigned j=0;j<p->n;j++)
                if(saved_v[p->start+j].c&0xffffffu){sourceInk95=1;break;}
        }
        if(snap95 && dst==snap95){
            capture95=-1;
            resultVA95=0;
        }
        if(!p->n || !p->tex)continue;
        d9_tex *t=tex_find(p->tex);
        if(!t)return 9;
        int src=battle_surface(t,list,count);
        if(src>=0){
            if(out==src)return 24;
            if(sourceInk95 && snap95 && dst==snap95 && t==source95 && p->n==4 &&
               identity_copy(saved_v+p->start,t))capture95=out;
            sampled75|=1u<<src;
            if(out<0){
                explicit_copy=1;
                if(t->w>=640 && t->h>=480){
                    screen_src41=src;
                    main_copy41=(int)i;
                }
            }
            p->id=D9_TEX_MAX+2+src;
            continue;
        }
        if(t==snap95 && resultRead95(g,t,p))continue;
        if(scene==1 && !dialog && hidden59(i,dst)){p->id=-2;continue;}
        if(sentEpoch73[t-g_tex]==uploadEpoch73){
            p->id=t-g_tex;
            continue;
        }
        const unsigned char *data=t->pix_va?mb_span(g,t->pix_va,(uint64_t)t->pitch*t->h):d9_external46(g,t);
        if(scene==5 && !data)data=nameRescue100(g,t);
        if(!data){
            if((scene==1 || scene==5) && !dialog && emptyBlossomAux94(g,t)){p->id=-2;continue;}
            /* 483110 also creates a holder for a blank caption, with
               no LockRect. Ignore only that current, unbacked slot. Real
               targets, native pixels and guest uploads took priority. */
            if(scene==5 && !t->pix_va && t->w==1024 && t->h==512 && t->pitch==4096 &&
               resultSlot100(g,t,0x774c44)){p->id=-2;continue;}
            if(scene==5)noteResult100(g,t);
            return 10;
        }
        if(!story_send73(&sheet73,t,data))return 25;
        p->id=t-g_tex;
    }
    /* 004B4400 can draw two narrow portrait RTs straight to the
       backbuffer. Neither panel is the canvas for the VS movie. */
    if(vs_scene41 && explicit_copy)main=screen_src41;
    if(!count || (main<0 && !explicit_copy && !vs_scene41))return reason;
    /* The PC frequently finishes Round/VS with a plain 640x480 blit.
       Fuse the last target only when it is a write-only final pass,
       preserving auxiliary alpha targets and every textured overlay. */
    int direct41=0;
    if(count>1 && main>=0 && main==screen_src41 && main_copy41==(int)queued-1 &&
       passes[main_copy41].n==4 && !add_pass[main_copy41] &&
       identity_copy(saved_v+passes[main_copy41].start,list[main]) &&
       /* WinnerDemo also composites into a second write-only RT. The
          same copy and dependency checks exclude tinted burns/fades. */
       (vs_scene41 || RD32(g,0x55d1d0)==1 || RD32(g,0x55d1d0)==5)){
        int started=0,ok=1;
        for(int k=0;k<main_copy41;k++){
            DrawPass *q=passes+k;
            if(q->id==D9_TEX_MAX+2+main || (q->n && battle_dest[k]<0)){ok=0;break;}
            if(battle_dest[k]==main){
                if(add_pass[k]>1 || (started && !q->n)){ok=0;break;}
                started=1;
            }else if(started && battle_dest[k]>=0){ok=0;break;}
        }
        direct41=ok && started;
    }
    if(!direct41 && scene==1 && count>1 && main>=0){
        int implicit=!explicit_copy && !screen;
        int last=implicit?(int)queued:main_copy41;
        if(round_direct71(g,dialog,main,last,implicit,list[main])){
            direct41=1;
            main_copy41=last;
            screen_color=0;
        }
    }
    if(direct41){
        for(int k=0;k<main_copy41;k++)if(battle_dest[k]==main){
            if(!passes[k].n)screen_color=passes[k].color;
            battle_dest[k]=-1;
        }
        if(main_copy41<(int)queued)passes[main_copy41].id=-2;
    }
    /* R75. The PC keeps redrawing the 74E788 ROUND noise target after
       its last consumer disappears. Its first use each frame is cleared
       by mb_surface_begin, so this surface has no cross-frame lifetime.
       Skip only this exact, unused auxiliary target. Keep the original
       guest callbacks (including RNG), all validation and slot indices. */
    int unused75=-3;
    if(scene==1 && !dialog && count>1 && main>=0){
        unsigned h=RD32(g,0x74e788),obj=h && mb_span(g,h,4)?RD32(g,h):0;
        if(obj && mb_span(g,obj,16)){
            d9_tex *noise=tex_find(RD32(g,obj+12));
            int j=battle_surface(noise,list,count);
            if(j>=0 && j!=main && !(sampled75&(1u<<j)) &&
               noise->w==1024 && noise->h==256 && noise->va==RD32(g,obj+8))
                unused75=j;
        }
    }
    for(unsigned j=0;j<count;j++)
        if((int)j!=unused75 && !(direct41 && (int)j==main) && !mb_surface_get(j,list[j]->w,list[j]->h))return 26;
    unsigned classic120=0,cut61=scene==5?winner_cut61(&classic120):queued,slot61=count,start61=cut61;
    if(cut61<queued){
        int destination=battle_dest[cut61];
        if(destination<0 && direct41)slot61=(unsigned)main;
        while(start61 && battle_dest[start61-1]==destination)--start61;
        /* Only split a complete target, never a partial resume. */
        int resume120=destination>=0 && start61 && passes[start61].n;
#if defined(__vita__) && defined(__arm__)
        /* The PC can build 774BD0 first, then start a fresh main target
           with a textured stage draw (e.g. BG13). Our first bind clears
           it implicitly. Accept only that unopened final canvas, never a
           return from another layer to existing pixels or a snapshot. */
        if(resume120 && mb_present_wide117() && destination==main && main!=capture95 &&
           !direct41 && list[main]->w==1024 && list[main]->h==512 &&
           finalCanvas120(main,list[main],sampled75,explicit_copy,screen_src41,main_copy41)){
            resume120=0;
            for(unsigned j=0;j<start61;j++)if(battle_dest[j]==destination){
                resume120=1;break;
            }
        }
#endif
        if(slot61>=4 || start61==cut61 || resume120 ||
           !mb_surface_get(slot61,1024,512))cut61=queued;
        else for(unsigned j=start61;j<cut61;j++)battle_dest[j]=(signed char)slot61;
    }
    const unsigned char *info42=mb_info_text(g);
    StoryPanel46 msg46;int show46=!info42 && !town121 && story_prepare46(g,&msg46);
    uint32_t line50=show46?sheet73.id:0;
    if(!story_restore73(&sheet73,show46))return 25;
    if(info42 && !mb_mask49(info42))return 25;
    if(!show46)storyBackdrop121(g,scene);
    if(show46)story_route51(g,&msg46);
    else if(scene==1 && !dialog)prepare_ann74(g);
    if(dialog)afterDialog59(list,battle_dest);
    int vs35=mb_vs_upload35(scene);
#if defined(__vita__) && defined(__arm__)
    if(mb_present_wide117()){
        if(scene==1 || scene==5){
            bindScene117(g,scene);
            if(scene==5)bindCaption121(g,classic120);
            fitStage117(g,battle_dest,direct41?-1:main);
        }else if((scene==9 || scene==10) && !town121 && storyWorld120(g,scene,show46?&msg46:NULL)){
            fitStage117(g,battle_dest,direct41?-1:main);
        }
        if(scene==5){
            /* Before the held copy exists, the last battle image can
               be presented from either half of 5542d0 -> 5542dc.
               Only widen the intermediate copy for a verified pair
               of combat targets. Leave ordinary PC snapshots intact. */
            if(capture95>=0){
                extern unsigned mb_freeze117;
                int src=battle_surface(source95,list,count);
                mb_freeze117=1u<<capture95;
                if(src>=0)mb_freeze117|=1u<<src;
                if(local_scene==1 && !direct41 && src>=0 &&
                   (main==src || main==capture95) &&
                   source95->w==1024 && snap95->w==1024 &&
                   source95->h==512 && snap95->h==512){
                    bindScene117(g,1);
                    for(unsigned j=0;j<queued;j++){
                        unsigned id=(unsigned)passes[j].id;
                        if(battle_dest[j]!=src || id>=D9_TEX_MAX ||
                           mb_role117[id]!=GAUGE117 || !passes[j].n)continue;
                        extern void mb_finish_fight117(int,int);
                        if(main!=src)fitStage117(g,battle_dest,src);
                        mb_finish_fight117(src,capture95);
                        break;
                    }
                }
            }
            d9_tex *t=resultTarget95(g,0x774bd0);
            if(t && t->w==1024 && t->h==512){
                int j=battle_surface(t,list,count);
                if(j>=0 && j!=main && (sampled75&(1u<<j)))mb_winner117=1u<<j;
            }
        }
        if(scene==1){
            /* The original announcer renders ROUND / FIGHT into isolated
               alpha, noise and glow layers. Enlarge only live, verified
               auxiliary targets. Never reinterpret a paused scene copy. */
            extern unsigned mb_intro117;
            static const unsigned addr[3]={0x74e7f4u,0x74e788u,0x74e84cu};
            for(unsigned n=0;!dialog && n<3 && count>1;n++){
                unsigned h=RD32(g,addr[n]);
                unsigned o=h && mb_span(g,h,4)?RD32(g,h):0;
                if(!o || !mb_span(g,o,16))continue;
                d9_tex *t=tex_find(RD32(g,o+12));
                if(!t || t->va!=RD32(g,o+8) || t->w!=1024 || (t->h!=256 && t->h!=512))continue;
                int j=battle_surface(t,list,count);
                if(j>=0 && j!=main && (sampled75&(1u<<j)))mb_intro117|=1u<<j;
            }
        }
        /* Only the final, write-only scene target can use its spare
           columns. Leave intermediate masks, feedback and snapshots
           at guest coordinates. A partial copy is never a scene. */
        int wideCut120=cut61<queued && battle_dest[cut61]<0;
        if(!direct41 && main>=0 && main!=capture95 &&
           finalCanvas120(main,list[main],sampled75,explicit_copy,screen_src41,main_copy41)){
            mb_terminal117(main);
            if(cut61<queued && battle_dest[cut61]==main && list[main]->w>=848 &&
               list[main]->h>=480)wideCut120=1;
        }
        /* A complete prefix redirected off the display or final scene
           must retain the destination's projection, including both wings.
           Auxiliary and tinted guest intermediates keep native extents. */
        if(wideCut120){
            mb_winner117|=1u<<slot61;
            fitStage117(g,battle_dest,(int)slot61);
        }
    }
#endif
    unsigned end82=0,first82=prepareHeat82(g,scene,dialog,count,battle_dest,direct41?-1:main,&end82);
    if(count)surfaceBudget116(scene);
    int active=-2;
    int blur43=cut61==queued && quote43 && quote_frame43==(unsigned)d9_frame_count && RD32(g,0x55d1d0)==5;
    for(unsigned i=0;i<queued;i++){
        DrawPass *p=passes+i;
        int out=battle_dest[i];
        if(out==unused75)continue;
        if(!p->n && out<0 && active!=-1)continue;
        if(active!=out){
            battle_blend(0);
            if(active>=0)mb_surface_end();
            if(out<0){
                mb_gpu_begin(screen_color);
                if(vs35 && (main<0 || direct41))mb_vs_draw35();
                if(!explicit_copy && !direct41 && main>=0)battle_copy(main,list[main]);
            }else{
                int first=!(seen&(1u<<out));seen|=1u<<out;
                unsigned ink=!p->n?p->color:(i==start61 && cut61<queued?screen_color:0);
                mb_surface_begin(out,ink,first || !p->n);
                if(vs35 && out==main && (first || !p->n))mb_vs_draw35();
            }
            active=out;
            if(i==cut61)winner_copy61(slot61,classic120);
            if(!p->n)continue;
        }
        if(!p->n){
            if(out>=0){mb_surface_end();mb_surface_begin(out,p->color,1);if(vs35 && out==main)mb_vs_draw35();}
            continue;
        }
        if(p->id==-2 || (line50 && p->tex==line50))continue;
        if(i==first82 && drawHeat82()){i=end82-1;continue;}
        battle_blend(add_pass[i]);
        unsigned nv=p->n;
        int panel43=blur43 && p->id>=0 && (unsigned)p->id>=D9_TEX_MAX+2 && (unsigned)p->id<D9_TEX_MAX+2+count && p->n==4 && !add_pass[i] &&
                    list[p->id-D9_TEX_MAX-2]->w>=640 && list[p->id-D9_TEX_MAX-2]->h>=480 &&
                    (out==main || out<0);
        while(!panel43 && i+1<queued && add_pass[i]==add_pass[i+1] && battle_dest[i+1]==out && passes[i+1].n &&
              passes[i+1].id==p->id && passes[i+1].start==p->start+nv){
            nv+=passes[++i].n;
        }
        if(mapPacket120(scene,p->id))map_draw46(p->id,saved_v+p->start,nv/4);
        else if(scene==1 && !dialog)render80(p->id,saved_v+p->start,nv/4);
        else mb_gpu_draw(p->id,saved_v+p->start,nv/4);
        if(panel43 && mb_winner_blur43(p->id,saved_v+p->start,quote_y43,quote_h43,0)){
            blur43=0;quote43=0;
            static unsigned sampled;
            if(sampled<4){
                extern void mb_measure40(const char*,int);
                char s[108];int n=snprintf(s,sizeof s,"[r65-winner] frame=%d y=%u h=%u source=%d taps=9\n",
                    d9_frame_count,quote_y43,quote_h43,p->id);
                if(n>0 && n<(int)sizeof s)mb_measure40(s,n);
                ++sampled;
            }
        }
        total+=nv/4;if(p->id>=0)draws+=nv/4;
    }
    if(active>=0)mb_surface_end();
    battle_blend(0);
    if(active!=-1){
        mb_gpu_begin(screen_color);
        if(vs35 && main<0)mb_vs_draw35();
        if(main>=0 && !direct41)battle_copy(main,list[main]);
    }
    draw_ann74();
    mb_round_draw71(g,0);
    mb_info_draw42(info42);
    if(show46)story_draw46(&msg46);
    r4_total+=total;r4_textured+=draws;d9_draw_count+=total;
    mb_gpu_end(d9_frame_count+1,total);
    if(capture95>=0 && !(direct41 && main==capture95) && (seen&(1u<<capture95))){
        resultId95=mb_keep_result95((unsigned)capture95);
        resultVA95=resultId95?snap95->va:0;
        resultReset95=d9_resets;
        if(resultVA95 && local_scene==1)afterCapture95=1;
    }
    static unsigned logs;
    if(++logs<=5 || !(logs%120))
        fprintf(stderr,"[r65-surfaces] frame=%d passes=%u texture_quads=%u explicit=%d previous=%d\n",
                d9_frame_count,count,draws,explicit_copy,reason);
    return 0;
}


#include "skintag73.inc"
#if defined(__vita__) && defined(__arm__)
/* Budget the whole native picker, before scaling the first portrait.
   A slot may occur in dozens of quads, or via its surface alias (+64).
   Previously rendered targets are sampled in place, not re-uploaded. */
unsigned mb_pickerBase93;
static unsigned pickerPeak93,pickerFail93;
static unsigned pickerSources93(void){
    unsigned seen[(D9_TEX_MAX+31)/32]={0},bytes=0;
    for(unsigned i=0;i<queued;i++){
        const DrawPass *p=passes+i;
        if(p->rt && p->rt!=backbuf){
            unsigned slot=(p->rt-tex_base)>>7;
            if(slot<D9_TEX_MAX)seen[slot>>5]|=1u<<(slot&31);
        }
        if(!p->n || !p->tex)continue;
        d9_tex *t=tex_find(p->tex);
        if(!t)continue;
        unsigned slot=t-g_tex,bit=1u<<(slot&31);
        if(seen[slot>>5]&bit)continue;
        seen[slot>>5]|=bit;
        /* Match GXM linear row alignment and the 256-byte cache blocks. */
        bytes+=(((t->w+7u)&~7u)*4u*t->h+255u)&~255u;
        if(bytes>=(32u<<20))return 32u<<20;
    }
    return bytes?bytes:1u;
}
#endif
static int submitPackets103(X86Guest *g){
#if defined(__vita__) && defined(__arm__)
    skin_select73(RD32(g,0x55d1d0));
#endif
    /* A different offscreen destination guarantees primary submission
       cannot fuse the blit. Do not upload the first pass twice. */
    unsigned scene=RD32(g,0x55d1d0);
    extern void mb_layer36(unsigned);
    if(scene!=5)resultVA95=0;
    mb_layer36(scene);
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
    if(scene==10){
        townView122.slide=0.f;
        if(mb_present_wide117() && RD32(g,0x562a74)==16){
            StoryArt51 art;
            unsigned i=0;
            for(;i<5;i++){
                if(!story_tex51(g,0x74e49c+4*i,&art))break;
                townView122.id[i]=art.slot;
            }
            if(i==5){
                float t=rd_f32(g,0x74e38c)-2.f;
                if(t>0.f)townView122.slide=t>=1.f?1.f:t*t*(3.f-2.f*t);
            }
        }
    }
#endif
#if defined(__vita__) && defined(__arm__)
    extern unsigned mb_map117;
    mb_map117=scene==20 && RD32(g,0x773194)==1;
    mb_pickerBase93=scene==20?pickerSources93():0;
    if(scene==8 && mb_vs_skip84){vs_waiting84();return 0;}
    if(scene==8 && skinMode73){
        extern int mb_vs_picture41(void);
        if(vs_present74(g,mb_vs_picture41()))return 0;
    }
#endif
    /* NETWORK MODE uses the same auxiliary panel targets as MainMenu.
       Without this route a non-primary pass replays the whole frame on CPU. */
    int multi=scene==100 || scene==11 || scene==12 || scene==1 || scene==5 || scene==8 || scene==9 || scene==10 || scene==20 || scene==25 || scene==26;
    if(multi){
        unsigned first=0;
        for(unsigned i=0;i<queued;i++){
            unsigned rt=passes[i].rt;
            if(!rt || rt==backbuf)continue;
            if(first && first!=rt)return mb_battle_submit(g,passes[i].n?6:4);
            first=rt;
        }
    }
    int why=mb_primary_submit(g);
    if(why && multi && queued)return mb_battle_submit(g,why);
    return why;
}

/* Scene 9 also runs the arcade opening and the gallery's ordinary MD
 * dialogue. Identify decoded XH/FC assets by the PC names at 004C8AA0,
 * then require the corresponding live ending holder at submission. */
#if defined(__vita__) && defined(__arm__)
static unsigned edKind103(const char *path, const d9_tex *t){
    if(!path || !t || !t->pix_va || t->pitch!=4*t->w)return 0;
    int bg=t->w==640 && t->h==480;
    if(!bg && !((t->w==256 || t->w==512) && t->h==256))return 0;
    for(const char *p=path;*p;p++)if(*p=='/' || *p=='\\')path=p+1;
    char name[19];
    unsigned n=0;
    while(path[n] && n<sizeof name-1){
        unsigned c=(unsigned char)path[n];
        name[n++]=c>='a' && c<='z'?c-32:c;
    }
    if(path[n])return 0;
    name[n]=0;
    if(n>=4 && (!memcmp(name+n-4,".DDS",4) || !memcmp(name+n-4,".PNG",4)))n-=4;
    if(n<12 || memcmp(name,bg?"ED_CHABG":"ST_FACE",bg?8:7))return 0;
    const char *id=name+(bg?8:7);
    if((unsigned)(id[0]-'0')>9 || (unsigned)(id[1]-'0')>9)return 0;
    if(!bg)return n==12 && id[2]=='_' && (unsigned)(id[3]-'0')<10 &&
        (unsigned)(id[4]-'0')<10?6:0;
    if(n!=13 && !(n==14 && id[2]>='A' && id[2]<='C'))return 0;
    /* 99 is a solid flash. 51D and FC96/97 are 32-square placeholders. */
    return !(id[0]=='9' && id[1]=='9') && !memcmp(name+n-3,"_00",3)?5:0;
}
#endif
#if defined(__vita__) && defined(__arm__)
/* These are the six holders populated by the native AA 004B2450/4630,
 * not the name plates, stencil masks or the palette textures. Reserve
 * the base upload first, then upgrade both sides of each layer together.
 * Only the GPU copies change, and only while this frame is submitted. */
static int vsArt106(X86Guest *g){
    extern unsigned mb_vs_room106(void);
    static const unsigned holders[]={0x74fbf0,0x74fa44,0x74fbe4};
    unsigned slot[6],prev[6],used=0,room=mb_vs_room106();
    unsigned base=pickerSources93()+(2u<<20); /* movie and transient uploads */
    if(base<(6u<<20))base=6u<<20;
    room=room>base?room-base:0;
    for(unsigned j=0;j<3;j++){
        unsigned first=used,w=j==1?256:512;
        for(unsigned side=0;side<2;side++){
            StoryArt51 art;
            unsigned va=story_tex51(g,holders[j]+side*4,&art);
            if(!va || !pinned[art.slot])continue;
            const d9_tex *t=g_tex+art.slot;
            if(t->va!=va || !t->pix_va || t->pitch!=4*w || t->w!=w || t->h!=512 ||
               art.w!=w || art.h!=512)continue;
            unsigned k=0;
            while(k<used && slot[k]!=(unsigned)art.slot)k++;
            if(k<used)continue;
            slot[used]=art.slot;
            prev[used++]=mb_detail64[art.slot];
        }
        unsigned need=(used-first)*3*w*512*4;
        int scale=need<=room;
        if(scale)room-=need;
        for(unsigned i=first;i<used;i++)mb_detail64[slot[i]]=scale?7:4;
    }
    int why=submitPackets103(g);
    while(used){--used;mb_detail64[slot[used]]=prev[used];}
    return why;
}
#endif
static __attribute__((noinline,noclone)) int mb_submit(X86Guest *g){
#if defined(__vita__) && defined(__arm__)
    extern int mb_system73(void);
    if(RD32(g,0x55d1d0)==8 && !mb_vs_skip84 && !mb_system73())return vsArt106(g);
#endif
    if(RD32(g,0x55d1d0)!=9 || RD32(g,0x562a74)!=0x10 ||
       !RD32(g,0x76e7f0) || RD32(g,0x5585fc)==0xffu)return submitPackets103(g);
    /* Both XH holders may be visible during a dissolve. FC4 and its +5
       alternate can precede the first XM, or even the first XH. Leave
       names, staff, text, timing and the PC layer order untouched. */
    static const unsigned holder[]={0x767620,0x767624,0x7675b0,0x7675c4};
    unsigned slot[4],previous[4],count=0;
    for(unsigned k=0;k<4;k++){
        StoryArt51 art;
        unsigned id=story_tex51(g,holder[k],&art),kind=k<2?5:6;
        if(!id || !pinned[art.slot] || edSource103[art.slot]!=kind)continue;
        const d9_tex *t=g_tex+art.slot;
        if(t->va!=id || t->w!=art.w || t->h!=art.h)continue;
        slot[count]=art.slot;
        previous[count++]=mb_detail64[art.slot];
        mb_detail64[art.slot]=kind;
    }
    /* Include primary -> multi-target retries. Restore on every return,
       before a fallback or a second page can sample the same texture. */
    int why=submitPackets103(g);
    while(count){--count;mb_detail64[slot[count]]=previous[count];}
    return why;
}

/* These seven sheets are fixed for the whole select visit. Pin on
 * first valid use. The PC wrapper may be freed or repurposed on a swap,
 * so retain the texture itself and a private copy of the wrapper. */
typedef struct {uint32_t tex,proxy;} PickLayer;
static PickLayer pick_layer[7];
extern uint32_t hle_heap_alloc_noreuse(uint32_t);
uint32_t mb_pick_handle(X86Guest *g,unsigned key,uint32_t handle){
    if(key>=7)return handle;
    PickLayer *p=pick_layer+key;
    uint32_t obj=handle?RD32(g,handle):0;
    uint32_t va=mb_span(g,obj,64)?RD32(g,obj+8):0;
    d9_tex *t=tex_find(va);
    if(!p->tex && t && t->va==va && t->pix_va){
        tex_bind(&p->tex,va);
        if(!p->proxy)p->proxy=hle_heap_alloc_noreuse(80);
        if(p->proxy && mb_span(g,p->proxy,80)){
            WR32(g,p->proxy,p->proxy+8);
            /* 415CF0 samples the original UV scales at object +56/+60.
               These can describe padded textures, so preserve both floats. */
            memmove(mb_span(g,p->proxy+8,64),mb_span(g,obj,64),64);
        }
    }
    if(!p->tex || (va==p->tex && t && RD32(g,obj+40) && RD32(g,obj+44)))return handle;
    t=tex_find(p->tex);
    if(!t || !t->pix_va || !p->proxy || !mb_span(g,p->proxy,80))return handle;
    uint32_t h=p->proxy;
    WR32(g,h,h+8);WR32(g,h+16,t->va);
    WR32(g,h+48,t->w);WR32(g,h+52,t->h);
    static unsigned repairs;
    if(++repairs<=8 || !(repairs%240))
        fprintf(stderr,"[r65-layer] key=%u bad=%08X keep=%08X count=%u\n",key,va,t->va,repairs);
    return h;
}
#include "pick49.inc"
#include "still74.inc"
#include "mapcast51.inc"
static void mb_pick_end(void){
    pick_end49();
    for(unsigned i=0;i<7;i++)tex_bind(&pick_layer[i].tex,0);
}
/* Keep a snapshot of a loaded sheet for the lifetime of the screen.
 * The guest owns its wrapper. Never "fix" bytes in a freed wrapper, since
 * they can already contain a new filename or an unrelated object. */
typedef struct { uint32_t h,tex,proxy; unsigned char desc[48]; } UiSheet;
static UiSheet mb_pages[3],mb_sheets[512];
static UiSheet winner46[2];
static unsigned winner_id46,winner_pose46;
static unsigned winner_checked47,winner_recovered47;
#if defined(MB_VITA) && defined(__vita__)
static void releaseTitle74(void);
#endif
static void mb_win_end46(void){
#if defined(MB_VITA) && defined(__vita__)
    releaseTitle74();
#endif
    winner_checked47=winner_recovered47=0;
    for(int i=0;i<2;i++){
        UiSheet *s=winner46+i;
        tex_bind(&s->tex,0);
        s->h=0;
    }
}
static unsigned char mb_letters[3][0x420];
static uint32_t ui_visits,ui_held,ui_restored;
static int mb_ui_pin(X86Guest *g,UiSheet *p,uint32_t h){
    uint32_t obj=h?RD32(g,h):0;
    if(!obj || !mb_span(g,obj,48))return 0;
    uint32_t va=RD32(g,obj+8);
    d9_tex *t=tex_find(va);
    if(!t || t->va!=va || !t->pix_va || !t->w || !t->h)return 0;
    tex_bind(&p->tex,va);
    p->h=h;
    memcpy(p->desc,mb_span(g,obj,48),48);
    return 1;
}
static uint32_t mb_ui_get(X86Guest *g,UiSheet *p){
    uint32_t obj=RD32(g,p->h);
    d9_tex *t=tex_find(p->tex);
    if(!t || !t->pix_va)return p->h;
    if(obj && mb_span(g,obj,48) && RD32(g,obj+8)==p->tex &&
       RD32(g,obj+40)==t->w && RD32(g,obj+44)==t->h)return p->h;
    if(!p->proxy)p->proxy=hle_heap_alloc_noreuse(64);
    uint32_t h=p->proxy;
    if(!h || !mb_span(g,h,64))return p->h;
    if(RD32(g,h)!=h+8 || RD32(g,h+16)!=p->tex || RD32(g,h+48)!=t->w || RD32(g,h+52)!=t->h){
        WR32(g,h,h+8);
        memcpy(mb_span(g,h+8,48),p->desc,48);
        WR32(g,h+16,t->va);WR32(g,h+48,t->w);WR32(g,h+52,t->h);
        if(++ui_restored<=10)fprintf(stderr,"[r65-rebind] h=%08X tex=%08X alt=%08X\n",p->h,t->va,h);
    }
    return h;
}
void mb_font_capture(X86Guest *g){
    for(unsigned i=0;i<3;i++){
        uint32_t a=0x55d260u+0x420u*i;
        if(mb_ui_pin(g,mb_pages+i,RD32(g,a+0x41c))){
            detail_mark64(mb_pages[i].tex,1);
            memcpy(mb_letters[i],mb_span(g,a,0x420),0x420);
        }
    }
}
void mb_font_restore(X86Guest *g){
    static int last=-1;
    if(last==d9_frame_count)return;
    last=d9_frame_count;
    for(unsigned i=0;i<3;i++)if(mb_pages[i].tex){
        uint32_t a=0x55d260u+0x420u*i;
        if(!RD32(g,a+0x410)||!RD32(g,a+0x408)||!RD32(g,a+0x40c)||
           memcmp(mb_span(g,a,0x400),mb_letters[i],0x400))
            memcpy(mb_span(g,a,0x420),mb_letters[i],0x420);
        WR32(g,a+0x41c,mb_ui_get(g,mb_pages+i));
    }
}
static UiSheet *mb_sheet_slot(uint32_t h){
    unsigned i=((h>>4)*2654435761u)>>23;
    for(unsigned j=0;j<512;j++,i=(i+1)&511u){
        UiSheet *p=mb_sheets+i;
        if(!p->h || p->h==h)return p;
    }
    return NULL;
}
/* Retire selector sheets independently of the main/option UI. The
 * PC reuses the same wrappers for unrelated sheets across that boundary.
 * A capture before the first present belongs to the incoming scene. */
static unsigned ui_picker74;
static void mb_ui_end(void);
static void ui_scene74(unsigned scene){
    unsigned picker=scene==20;
    if(ui_held && picker!=ui_picker74)mb_ui_end();
    ui_picker74=picker;
}
#if defined(__vita__) && defined(__arm__)
static unsigned char uiRole117(const char *name){
    if(!name)return AUTO117;
    const char *s=name;
    for(const char *q=s;*q;q++)if(*q=='/' || *q=='\\')s=q+1;
    char t[24];unsigned n=0;
    for(;n<23 && s[n] && s[n]!='.';n++)t[n]=s[n]>='a' && s[n]<='z'?s[n]-32:s[n];
    t[n]=0;
    if(!strncmp(t,"CSEL_",5)){
        const char *a=t+5;
        if(!strncmp(a,"BG",2))return BACK117;
        if(!strncmp(a,"ICON",4) || !strncmp(a,"CHAIN",5))return GRID117;
        if(!strncmp(a,"DISK",4) || !strncmp(a,"STYLE",5))return STYLE117;
        if(!strncmp(a,"NAME",4) || (*a=='C' && a[1]>='0' && a[1]<='9'))return SLEEVE117;
        if(!strncmp(a,"CURSOR",6))return PHASE117;
        if(!strncmp(a,"PART",4))return PALETTE117;
    }
    if(!strcmp(t,"GAUGE07"))return GAUGE117;
    if(!strncmp(t,"OPT_NEK",7) || !strncmp(t,"OPTION_N",8))return CAT117;
    if(!strncmp(t,"MENU_SEL",8))return MENU117;
    if(!strncmp(t,"STSEL_",6))return LIST117;
    if(!strcmp(t,"OPT_BG") || !strcmp(t,"MENU_BG"))return BACK117;
    return AUTO117;
}
#endif
void mb_ui_capture(X86Guest *g,uint32_t handle,const char *name){
    if(!handle)return;
    unsigned scene=RD32(g,0x55d1d0);
#if defined(__vita__) && defined(__arm__)
    unsigned id73=skin_id73(name);
    if(mb_span(g,handle,4)){
        unsigned obj73=RD32(g,handle);
        d9_tex *t=obj73 && mb_span(g,obj73,12)?tex_find(RD32(g,obj73+8)):NULL;
        if(t && t->va==RD32(g,obj73+8)){
            edSource103[t-g_tex]=edKind103(name,t);
            mb_role117[t-g_tex]=uiRole117(name);
        }
        if(id73 && t && t->va==RD32(g,obj73+8)){
            skinSlot73[t-g_tex]=id73;
            /* FACE00_00..FACE51_01 are small HUD portraits, loaded even
               outside the selector. Only enable the linear sampler. */
            if(id73>=32 && id73<136 && t->w==256 && t->h==128)
                detail_mark64(t->va,4);
            mb_gpu_dirty(t-g_tex);
        }
    }
#endif
    int ui=scene==20 || scene==25 || scene==26 || scene==100 || strstr(name,"c_sel_AA") || strstr(name,"BgSelect") || strstr(name,"MainMenu");
    if(!ui && !ui_held)return;
    if(ui)ui_scene74(scene);
    UiSheet *p=mb_sheet_slot(handle);
    if(!p)return;
    if(p->h && p->tex){tex_bind(&p->tex,0);--ui_held;}
    if(ui && mb_ui_pin(g,p,handle)){
        ++ui_held;
        /* CSEL_CURSOR and CSEL_CHAIN share the portrait prefix. */
        const char *face=strstr(name,"CSEL_C");
        if((face && face[6]>='0' && face[6]<='9' && face[7]>='0' && face[7]<='9') ||
           strstr(name,"VS_CUT") || strstr(name,"MAP_C") ||
           strstr(name,"WIN_CHARA") || strstr(name,"FACE_"))detail_mark64(p->tex,strstr(name,"WIN_CHARA")?3:2);
    }
}
void mb_win_hold46(X86Guest *g,uint32_t h,unsigned red){
    unsigned id=RD32(g,0x774acc),pose=RD32(g,0x774ad0);
    if(!red || winner_id46!=id || winner_pose46!=pose)mb_win_end46();
    winner_id46=id;winner_pose46=pose;
    UiSheet *s=winner46+(red!=0);
    tex_bind(&s->tex,0);s->h=0;
    if(h && mb_ui_pin(g,s,h))detail_mark64(s->tex,3);
}
#include "winner47.inc"
static unsigned classicSheet120(unsigned tex){
#if defined(MB_VITA) && defined(__vita__) && defined(__arm__)
    if(title74.h && title74.tex==tex && mb_present_wide117())return titleMode74;
#else
    (void)tex;
#endif
    return 0;
}
uint32_t mb_ui_handle(X86Guest *g,uint32_t handle){
    if(handle && winner46[0].h && RD32(g,0x55d1d0)==5 &&
       RD32(g,0x774acc)==winner_id46 && RD32(g,0x774ad0)==winner_pose46){
        for(unsigned i=0;i<2;i++){
            UiSheet *s=winner46+i;
            if(s->h==handle && RD32(g,0x774c04+4*i)==handle)return mb_ui_get(g,s);
        }
    }
    if(!handle || !ui_held)return handle;
    UiSheet *p=mb_sheet_slot(handle);
    return p && p->h && p->tex ? mb_ui_get(g,p) : handle;
}
static void mb_ui_end(void){
    if(!ui_held)return;
    fprintf(stderr,"[r65-ui] visit=%u sheets=%u restored=%u\n",++ui_visits,ui_held,ui_restored);
    for(unsigned i=0;i<512;i++){
        UiSheet *p=mb_sheets+i;
        if(p->tex)tex_bind(&p->tex,0);
        p->h=0;
    }
    ui_held=ui_restored=0;
}


/* The original AA fade still has visible text on frames 276 and 277.
   Only arm the hold after a fully black movie frame (278+) reached
   scanout. The side panels and the guest clock remain independent. */
#ifdef __vita__
static int vs_scan42;
static unsigned vs_wait42;
static int mb_keep_vs42(unsigned scene,int picture,int content){
    if(scene==8){
        vs_wait42=0;
        if(picture<0 || picture<10)vs_scan42=0;
        return vs_scan42 && picture>=277;
    }
    if(scene==1 && vs_scan42 && !content && vs_wait42++<120u)return 1;
    vs_scan42=0;vs_wait42=0;
    return 0;
}
#endif
/* GPU frames do not populate hle_fb_ptr(). An empty Present between
 * two complete GPU submissions would otherwise scan out that stale
 * software buffer. Keep exactly one frame, without advancing the GPU
 * queue. Never hide an authored Clear, upload, wipe or scene change. */
static int keep_empty86(unsigned scene,int submitted){
    static unsigned owner86,frame86,reset86;
    static int draw86,clear86;
    int keep=owner86 && owner86==scene && frame86+1u==(unsigned)d9_frame_count &&
        reset86==d9_resets && mb_gpu_ready && !on_gpu && !bypass && !queued && !nv_saved &&
        d9_draw_count==draw86 && d9_clear_count==clear86 && !g_last_lock &&
        !pause48.holding && !round71.pending && (!g_rt || g_rt==backbuf);
    owner86=0;
    if(submitted && (scene==1 || scene==5 || scene==9 || scene==10 || scene==20 ||
                     scene==25 || scene==26 || scene==100)){
        owner86=scene;frame86=(unsigned)d9_frame_count;reset86=d9_resets;
        draw86=d9_draw_count;clear86=d9_clear_count;
    }
    return keep;
}
static unsigned retireFrame71;
#if defined(__vita__) && defined(__arm__)
/* Loading can span more than one guest Present. Hold the current scanout
   only for empty/black handoffs. An actual texture, including one under a
   scripted fade, or a new software/locked frame must remain authoritative. */
static int blankPacket94(X86Guest *g,unsigned scene){
    if(!mb_gpu_ready || bypass || g_last_lock || pause48.holding || round71.pending)return 0;
    d9_tex *cleared=NULL,*main95=NULL,*snapshot95=NULL;
    /* 0040DC50 clears the copy destination after the main target. A
       second clear must not make a black-to-black transfer look like art. */
    if(scene==5 && queued){
        main95=resultTarget95(g,0x5542d0);
        snapshot95=resultTarget95(g,0x5542dc);
    }
    int emptyMain95=0,emptySnapshot95=0;
    for(unsigned i=0;i<queued;i++){
        const DrawPass *p=passes+i;
        if(!p->n){
            if(p->color&0xffffffu)return 0;
            if(p->rt && p->rt!=backbuf){
                cleared=tex_find(p->rt);
                if(cleared && cleared==main95)emptyMain95=1;
                if(cleared && cleared==snapshot95)emptySnapshot95=1;
            }
            continue;
        }
        if(p->n!=4 || add_pass[i])return 0;
        const D9Vertex *v=saved_v+p->start;
        if(p->tex){
            /* An identity blit of a target just cleared to black is also
               empty. Never suppress a previously populated target. */
            d9_tex *t=tex_find(p->tex);
            if(!t || !identity_copy(v,t))return 0;
            if(p->rt && p->rt!=backbuf){
                if(!emptyMain95 || !emptySnapshot95 || t!=main95 ||
                   tex_find(p->rt)!=snapshot95)return 0;
            }else if(t!=cleared && !(emptyMain95 && t==main95) &&
                     !(emptySnapshot95 && t==snapshot95))return 0;
        }else{
            for(int j=0;j<4;j++)if(v[j].c&0xffffffu)return 0;
        }
    }
    return 1;
}
/* A mapped title, its glow and the slash are positive evidence of
   Next Stage. Do not use elapsed time or colour to guess a scene. */
static int townArt121(X86Guest *g){
    const unsigned h[]={0x74e394,0x74e3a0,0x74e39c,0x74e4bc};
    StoryArt51 art;
    for(unsigned k=0;k<4;k++){
        unsigned va=story_tex51(g,h[k],&art);
        if(!va || !pinned[art.slot])continue;
        for(unsigned j=0;j<queued;j++){
            const DrawPass *p=passes+j;
            if(p->tex==va && p->n>=4 && p->rt!=va)return 1;
        }
    }
    return 0;
}
static int mixedSpeech121(X86Guest *g,unsigned scene){
    extern unsigned mb_fullscreen116(void);
    if((scene!=9 && scene!=10 && scene!=1) || !mb_gpu_ready || bypass ||
       !queued || g_last_lock || pause48.holding || !mb_fullscreen116())return 0;
    if(!speech121.line){
        town121=scene==10 && dialog59(g) && townArt121(g);
        return 0;
    }
    unsigned i=speech121.holder;
    return !dialog59(g) || RD32(g,0x768b54)!=i || RD32(g,0x767738+88*i+84)!=speech121.ptr ||
           story_source50(g,1)!=speech121.line;
}
static int holdEntry94(X86Guest *g,unsigned scene,int pic){
    static unsigned left,speech120;
    extern unsigned mb_fullscreen116(void);
    /* The guest may retire the START flag before its last empty copy.
       An in-battle speech can also return directly to the town map. */
    int outgoing=speech120 && speech120==local_scene;
    int stillMap=outgoing && scene==10 && local_scene==10;
    speech120=(scene==1 || (scene==10 && !town121 && mb_fullscreen116()) || (scene==9 && RD32(g,0x5585fc)==0xffu)) &&
              RD32(g,0x562a74)==0x10 && RD32(g,0x76e7f0) ? scene : 0;
    if(stillMap && !speech120 && mb_fullscreen116() && RD32(g,0x562a74)==16)left=8;
    if(scene!=local_scene){
        int start=(scene==8 && (local_scene==20 || local_scene==9 || local_scene==10 ||
                                local_scene==5 || local_scene==1)) ||
                  (scene==1 && local_scene==8) || (scene==5 && local_scene==1);
        /* 004380A1 switches from an arcade START script to the map.
           The first Present can still contain the last dialogue batch.
           Arm here even in that case, then stop at the first map art. */
        int prologue=scene==10 && RD32(g,0x562a74)==0x10 &&
                     ((local_scene==9 && RD32(g,0x5585fc)==0xffu) ||
                      (outgoing && mb_fullscreen116()));
        left=(start || prologue)?8:0;
        /* 004380A1 sets scene 10 and 55DEC3 before the last START
           Present. Its PC text and faces may outlive the panel, even in
           a software flush. Keep the last composed frame for this one
           handoff, without discarding the actual NEXT STAGE art. */
        if(prologue && mb_gpu_ready && mb_fullscreen116() &&
           (speech121.line || RD8(g,0x55dec3) || RD32(g,0x74d99c)==1) &&
           !townArt121(g))return 1;
        if(prologue && !blankPacket94(g,scene))return 0;
    }
    /* The first scene-5 Present may still be the populated battle
       frame that produced the snapshot, before WinnerDemo is ready. */
    if(afterCapture95){
        if(scene==5 && local_scene==5)left=8;
        afterCapture95=0;
    }
    /* The original MBAACC stream has nine uniform Y16/Cb128/Cr128
       pictures. Their clock and any real guest overlays still run. */
    int leader=scene==8 && pic>=0 && pic<9;
    if(!left && !leader)return 0;
    if(!blankPacket94(g,scene)){left=0;return 0;}
    if(left)--left;
    if(scene==8 && !leader){
        mb_gpu_prepare();
        if(mb_vs_upload35(8)){
            mb_gpu_begin(0xff000000u);mb_vs_draw35();
            mb_gpu_end(d9_frame_count+1,1);
            left=0;
        }
    }
    return 1;
}
#endif
/* Keep the frame submission separate from the D3D dispatcher for ARM replay. */
__attribute__((noinline,noclone)) static void mb_gpu_present(X86Guest *g){
    unsigned entry42=RD32(g,0x55d1d0);
    int submitted86=0;
    heldResult95=0;
    panel_cover51=(entry42==25 || entry42==5 || entry42==12 || entry42==20 ||
                  (entry42==1 && (RD32(g,0x564b50) || RD32(g,0x74d7fc)))) ? cover51():255;
    if(entry42!=2)titlePts71=-1.;
    if(entry42!=8)picture41=-1;
    on_gpu=0;
#ifdef __vita__
    extern int mb_vs_picture41(void);
    int pic42=entry42==8?mb_vs_picture41():-1;
#if defined(__arm__)
    /* GXM may receive an already-flushed PC batch, or even the last
       VS packets with scene 1 assigned. Neither may show the original
       Current Code guide for one Present while a classic scene owns it. */
    static unsigned vsOwner76;
    if(mb_vs_skip84){
        vsOwner76=vsReady74=0;
        if(entry42==8 || (entry42==1 && !round71.pending)){
            if(entry42==8)vs_waiting84();
            on_gpu=1;
            vs_scan42=1;vs_wait42=0;picture41=-2;
        }
        if(entry42!=8)mb_vs_skip84=0;
        if(on_gpu)goto finishPresent76;
    }
    if(entry42==8 && !vsOwner76){
        skin_select73(8);
        vsOwner76=skinMode73;
    }
    if(vsOwner76 && entry42!=8){
        vsOwner76=vsReady74=0;
        if(entry42==1 && !round71.pending){
            /* The last classic packets still belong to the outgoing VS.
               Retain the completed montage without a black-only swap. */
            on_gpu=1;
            vs_scan42=1;
            vs_wait42=0;
        }
    }
    if(vsOwner76){
        extern void mb_layer36(unsigned);
        mb_layer36(8);
        /* A transient texture upload failure must keep the last complete
           composite rather than resurrecting a different game's layout. */
        if(pic42>=0)vs_present74(g,pic42);
        on_gpu=1;
    }
    if(on_gpu)goto finishPresent76;
    /* Both branches skip their entire draw when waiting for the peer.
       Retire only this packet. Keep polling and pacing on the next tick;
       never classify a fade or skill flash by its colour. */
    extern int mb_link_hold120(void),mb_link_hold121(unsigned);
    extern int mb_link_live63(void);
    extern unsigned mb_link_seat63(void);
    /* The lobby changes 100 -> 20 before the first paired poll. Other
       Presents can carry just a cleared target, in particular after an
       upload or a wait. Neither is a new picker image. Leave textured
       fades, dialogue, offline pages and the VS handoff untouched. */
    if((entry42==1 && mb_link_hold120()) ||
       (entry42==20 && mb_link_live63() &&
        (!mb_link_seat63() || mb_link_hold121(20) || blankPacket94(g,20)))){
        if(entry42==1)round71.pending=0;
        on_gpu=1;
        goto finishPresent76;
    }
    int crossed121=mixedSpeech121(g,entry42);
    if(holdEntry94(g,entry42,pic42) || crossed121){
        heldResult95=entry42==5;
        on_gpu=1;
        goto finishPresent76;
    }
#endif
    int content42=bypass;
    if(entry42==1 && vs_scan42 && !content42){
        for(unsigned i=0;i<queued;i++){
            if(passes[i].n && passes[i].tex && tex_find(passes[i].tex)){content42=1;break;}
        }
    }
    if(mb_keep_vs42(entry42,pic42,content42)){
        on_gpu=1;
        finishQueue96(g);
        return;
    }
#endif
    /* The two logo images are immutable. Retain the previous scanout for
       one tick, but never drop the first image or a software fallback. */
#ifdef __vita__
    if(retireFrame71){
        /* 0042740F switches to scene 25 BEFORE 00428610/004286E0.
         * Those packets belong to the retired picker. Keep its last
         * complete scanout and use the normal end-of-scene cleanup. */
        retireFrame71=0;on_gpu=1;
    }else if(queued && !bypass && (d9_frame_count&1) && entry42==3 && !logoEnd104(g)){
        on_gpu=1;
    }else
#endif
    if(queued){
        int why=mb_submit(g);
#if defined(__vita__) && defined(__arm__)
        if(mb_pickerBase93){
            if(mb_pickerBase93>pickerPeak93)pickerPeak93=mb_pickerBase93;
            if(why)pickerFail93=(unsigned)why;
            mb_pickerBase93=0;
        }
#endif
        if(why)mb_flush_sw(g,why);
        else {on_gpu=1;submitted86=nv_saved!=0;}

    }
    if(!on_gpu && bypass)mb_round_draw71(g,1);
    if(!on_gpu && !bypass && !queued && !pause48.holding)pause_hold48(g,48);
    if(!on_gpu && !bypass && !queued && RD32(g,0x55d1d0)==8){
#if defined(__vita__) && defined(__arm__)
        skin_select73(8);
        if(skinMode73 && vs_present74(g,pic42))on_gpu=1;
        else
#endif
        {
        mb_gpu_prepare();
        if(mb_vs_upload35(8)){
            mb_gpu_begin(0xff000000u);
            mb_vs_draw35();
            mb_gpu_end(d9_frame_count+1,1);
            on_gpu=1;
        }
        }
    }
#ifdef __vita__
#if defined(__arm__)
finishPresent76:
#endif
    if(entry42==8 && on_gpu && picture41==pic42)vs_scan42=pic42>=278;
#endif
    if(keep_empty86(entry42,submitted86)){
        heldResult95=entry42==5;
        on_gpu=1;
    }
    finishQueue96(g);
    uint32_t scene=RD32(g,0x55d1d0);
    if(scene!=5)resultVA95=0;
    if(scene!=1 && scene!=5 && scene!=8 && scene!=9 && scene!=10 && scene!=11 && scene!=12 && scene!=20 && scene!=25 && scene!=26 && scene!=100)mb_surface_release();
    if(scene!=5 && (winner_checked47 || winner46[0].h || winner46[1].h))mb_win_end46();
#if defined(MB_VITA) && defined(__vita__)
    if(titleMode74 && scene!=1 && scene!=5)releaseTitle74();
#endif
    if(scene!=20)mb_pick_end();
    still_end74(scene);
    ui_scene74(scene);
    if(scene!=10)mb_map_end51();
    if(scene!=20 && scene!=25 && scene!=26 && scene!=100)mb_ui_end();
}

