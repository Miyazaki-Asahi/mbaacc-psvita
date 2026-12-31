/* Retain the PC's round effects controllers: the two off-screen draws
 * also advance the match RNG and 004ACB60 spawns the FIGHT effect.
 * Drop only the sprite submissions originating in those three routines.
 * The stage, HUD, sound flags, pause clock and fight unlock still run. */
#if defined(__vita__) && defined(__arm__)
extern void mb_gpu_round77(const D9Vertex *,unsigned);
extern int mb_system73(void),mb_round_bank74(unsigned),mb_round_upload74(unsigned);
static struct {
    int frame;
    unsigned mode,number,points,ready,blocked;
    float phase,fight;
} ann74;
static float clock74(X86Guest *g,unsigned addr){
    unsigned raw=RD32(g,addr);float f;
    memcpy(&f,&raw,4);
    return f>=0 && f<20?f:0;
}
int mb_announce74(X86Guest *g,unsigned site,unsigned target){
    if(site==0x45c184u || site==0x45c1c4u){
        if(!mb_gpu_ready || bypass || pause48.holding || RD32(g,0x55d1d0)!=1)return 0;
        unsigned mode=mb_system73();
        if(!mode)return 0;
        float t=clock74(g,0x74e79c);
        if(ann74.blocked && t>.02f)return 0;
        ann74.blocked=0;
        if(!mb_round_bank74(mode)){ann74.blocked=1;return 0;}
        if(ann74.frame!=d9_frame_count || !ann74.mode)ann74.fight=-1;
        ann74.mode=mode;ann74.frame=d9_frame_count;ann74.ready=0;
        ann74.phase=t;
        unsigned n=RD32(g,0x54cfe4),points=RD32(g,0x559554);
        ann74.number=(RD32(g,0x54cfe8) || !n)?0:n<=99?n:1;
        ann74.points=points>=1 && points<=5?points:2;
        if(site==0x45c1c4u)ann74.fight=clock74(g,0x74e83c);
        return 0;
    }
    if(!ann74.mode || ann74.frame!=d9_frame_count || bypass)return 0;
    if(target!=0x415580u && target!=0x415770u && target!=0x415a00u)return 0;
    if(!((site>=0x4adb10 && site<0x4aef80) ||
         (site>=0x4acb60 && site<0x4ace90) ||
         (site>=0x4ac3f0 && site<0x4ac840)))return 0;
    if(!mb_span(g,g->r[4],4) || RD32(g,g->r[4])!=site+5)return 0;
    g->r[4]+=4;g->r[0]=1;return 1;
}
static int announcing74(void){
    return ann74.mode && ann74.frame==d9_frame_count;
}
/* All three announcement targets are discarded only on a matching
 * skin frame. The primary scene and other controllers keep their clears. */
static int clear_ann74(X86Guest *g){
    if(!announcing74() || !g_rt || g_rt==backbuf)return 0;
    static const unsigned slots[3]={0x74e7f4,0x74e788,0x74e84c};
    for(unsigned k=0;k<3;k++){
        unsigned h=RD32(g,slots[k]);
        if(!h || !mb_span(g,h,4))continue;
        unsigned obj=RD32(g,h);
        if(obj && mb_span(g,obj,16) && RD32(g,obj+12)==g_rt)return 1;
    }
    return 0;
}
static void prepare_ann74(X86Guest *g){
    if(!announcing74())return;
    /* The PC draws the pause menu, confirmation and command viewer into
     * the queued scene. This skin runs later at Present, so a paused
     * announcement would cover all three. Consume this frame only and
     * keep the original controller, clocks and RNG intact for resume. */
    if(pause_menu48(g)){ann74.ready=0;return;}
    ann74.ready=mb_round_upload74(ann74.mode);
    if(!ann74.ready)ann74.blocked=1;
}
static float clamp_ann74(float f){return f<0?0:f>1?1:f;}
static unsigned tint_ann74(float a,unsigned rgb){
    return ((unsigned)(clamp_ann74(a)*255.f+.5f)<<24)|rgb;
}
static void tile_ann74(D9Vertex *v,float x,float y,float w,float h,
                       int u,int s,int tw,int th,unsigned c){
    float q=ann74.mode==1?1.f/512.f:1.f/1024.f;
    for(unsigned i=0;i<4;i++)
        v[i]=(D9Vertex){x+(i&1?w:0),y+(i&2?h:0),0,1,c,0,
                         (u+(i&1?tw:0))*q,(s+(i&2?th:0))*q};
}
static void quad_ann74(float x,float y,float w,float h,
                       int u,int s,int tw,int th,unsigned c){
    if(!(c>>24) || w<=0 || h<=0)return;
    D9Vertex v[4];
    tile_ann74(v,x,y,w,h,u,s,tw,th,c);
    if(tw)mb_gpu_round77(v,1);else mb_gpu_draw(-1,v,1);
}
static __attribute__((optimize("no-tree-vectorize"))) void title_ann74(void){
    float t=ann74.phase;
    float enter=clamp_ann74((t-.08f)*2.7f),exit=clamp_ann74((t-2.25f)*2.8f);
    float opacity=enter*(1-exit);
    if(opacity<=0)return;
    unsigned white=tint_ann74(opacity,0xffffff);
    unsigned ac=ann74.mode==2;
    int drift=(int)((1-enter)*(1-enter)*100+exit*exit*92);
    if(ac){
        quad_ann74(58+drift,277,520,2,0,0,0,0,white);
        quad_ann74(388+drift,281,24,40,24*ann74.points,960,24,42,white);
        quad_ann74(412+drift,281,164,40,144,960,164,42,white);
    }else{
        int start=(int)(t*90)%30;
        quad_ann74(0,190,640,96,176,384+start,256,96,tint_ann74(opacity*.7f,0xe03036));
        unsigned points=ann74.points>3?3:ann74.points;
        quad_ann74(388+drift,278,160,32,0,384+32*(points-1),160,32,white);
    }
    /* Glyph order from ROUND_ANNOUNCE (8 columns) and ROUND_00.
     * Digit zero is a valid glyph. Final is the PC's own flag. */
    unsigned cells[12],count=0;
    if(!ann74.number){
        const unsigned final[]={5,6,3,7,8};
        for(unsigned i=0;i<5;i++)cells[count++]=ac?final[i]:i;
    }
    for(unsigned i=0;i<5;i++)cells[count++]=ac?i:5+i;
    if(ann74.number){
        unsigned zero=ac?9:10;
        if(ann74.number>=10)cells[count++]=zero+ann74.number/10;
        cells[count++]=zero+ann74.number%10;
    }
    D9Vertex q[48];
    int advance=ann74.number?58:47;
    float x=ann74.number?54:320-5*advance-18;
    for(unsigned i=0;i<count;i++){
        unsigned k=cells[i];
        int u=ac?768+(k%4)*64:(k%8)*64;
        int v=96*(k/(ac?4:8));
        /* Keep a full gap before the round number/second word. Animate
         * the individual letters inside the existing clock and batch. */
        float lag=clamp_ann74((.28f+.043f*i-t)*4.f);
        float dx=x+i*advance-drift+(i>=5?24:0)+lag*lag*50;
        float y=ac?182:167;
        tile_ann74(q+4*i,dx,y-lag*13,64,96+lag*13,u,v,64,96,white);
    }
    mb_gpu_round77(q,count);
}
static void fight_ann74(void){
    float t=ann74.fight;
    if(t<0 || t>2.5f)return;
    float enter=clamp_ann74(t*5.f),exit=clamp_ann74((t-1.15f)*3.4f);
    float a=enter*(1-exit);
    if(a<=0)return;
    float w=384.f*(1+.5f*(1-enter)+.5f*exit);
    float h=192.f*(1-exit);
    unsigned tint=tint_ann74(a,0xffffff);
    if(ann74.mode==1){
        quad_ann74(0,186,640,108,176,384+(int)(t*90)%18,256,108,tint_ann74(a*.72f,0xde2937));
        quad_ann74(320-w*.5f,240-h*.5f,w,h,256,192,256,96,tint);
    }else{
        /* AC compresses FIGHT across the centre line at release. Keep
         * the two original glow passes, and batch the departing traces. */
        float size=300+clamp_ann74(t*1.6f)*310;
        float glow=clamp_ann74((1.05f-t)*1.8f)*enter;
        quad_ann74(320-size*.5f,240-size*.5f,size,size,768,512,256,256,tint_ann74(glow,0xffefdf));
        quad_ann74(320-size*.5f,240-size*.5f,size,size,768,768,256,256,tint_ann74(glow*.75f,0xffffff));
        unsigned k=(unsigned)(t*16);if(k>9)k=9;
        if(exit>0){
            D9Vertex trail[12];
            float reach=exit*112;
            unsigned ghost=tint_ann74(a*exit*.85f,0xcacbff);
            for(int i=0;i<3;i++){
                float dx=i==2?0:i?reach:-reach;
                tile_ann74(trail+4*i,320-w*.5f+dx,240-h*.5f,w,h,
                           (k%2)*384,(k/2)*192,384,192,i==2?tint:ghost);
            }
            mb_gpu_round77(trail,3);
            quad_ann74(52,239,536,2,0,0,0,0,tint_ann74(4*exit*a,0xffffff));
        }else quad_ann74(320-w*.5f,240-h*.5f,w,h,(k%2)*384,(k/2)*192,384,192,tint);
    }
}
static void draw_ann74(void){
    if(!announcing74())return;
    if(ann74.ready){
        title_ann74();
        fight_ann74();
    }
    ann74.mode=0;
}
#else
#define clear_ann74(g) 0
#define prepare_ann74(g) ((void)0)
#define draw_ann74() ((void)0)
#endif
