/* Project exactly the original combat viewport. 0044C300 clips at
 * +/-320 / zoom with an additional 16 world-pixel fighter inset.
 * Changing the simulation width would desynchronise replays and peers. */
#if (defined(__vita__) && defined(__arm__)) || defined(MB_STAGEWIDE117_TEST)
extern unsigned mb_world_sprite117(unsigned owner,unsigned tex);
extern unsigned char mb_field117[1024];
extern float mb_scale117,mb_x117,mb_y117;

/* The PC camera has already eased its vertical target, zoom and shake
 * and may have received the exceptional actor guard in mb_follow36.
 * Read that actual projection. No zoom, wall or fighter state is written. */
static float cropField117(X86Guest *g){
    const float visible=544.f/1.5f,rest=432.f-(432.f*34.f/45.f);
    float z=rd_f32(g,0x77c098+20),floor=rd_f32(g,0x77c098+52);
    if(!(z>=.5f && z<=2.f && floor>=100.f && floor<=960.f))return rest;
    float upper=10000.f,lower=-10000.f;
    for(unsigned i=0;i<4;i++){
        unsigned p=0x555130u+i*0xafcu;
        if(!RD8(g,p) || RD8(g,p+0x178) || RD8(g,p+0x179)==1 || RD8(g,p+0x176)==1)continue;
        int y=(int32_t)RD32(g,p+0x10c);
        if(y< -131072 || y>32768)continue;
        float foot=floor+(float)y*(1.f/128.f)*z;
        if(foot<upper)upper=foot;
        if(foot>lower)lower=foot;
    }
    if(lower<upper)return rest;
    /* Keep the normal ground line. Follow a jump only when the head
       needs room. For vertical distances larger than the panel use
       the midpoint of the competing ranges, never stretch either axis. */
    float top=upper-210.f*z-8.f,base=lower+8.f-visible;
    float crop=rest;
    if(top<base)crop=(top+base)*.5f;
    else if(top<crop)crop=top;
    else if(base>crop)crop=base;
    if(crop<0.f)return 0.f;
    return crop>480.f-visible?480.f-visible:crop;
}
static void fitStage117(X86Guest *g,const signed char *dest,int main){
    if(!queued)return;
    unsigned owner=RD32(g,0x74fea0);
    unsigned checked[(D9_TEX_MAX+31u)/32u]={0};
    int world=0;
    for(unsigned i=0;i<queued;i++){
        const DrawPass *p=passes+i;
        unsigned id=(unsigned)p->id;
        if(id>=D9_TEX_MAX || !p->tex || (dest && dest[i]!=main) ||
           p->n<4 || (p->n&3) || p->start>=nv_saved || p->n>nv_saved-p->start)continue;
        unsigned bit=1u<<(id&31);
        if(checked[id>>5]&bit)continue;
        unsigned tex=g_tex[id].va;
        if(!tex || (p->tex!=tex && p->tex!=tex+64))continue;
        checked[id>>5]|=bit;
        unsigned kind=mb_world_sprite117(owner,tex);
#if defined(__vita__) && defined(__arm__)
        if(!kind && (fxPage117[id] || mb_field117[id]==2))kind=2;
#endif
        /* The shader command can own a direct upload with no CG
           mapping. Include only this frame's live actor edge slots. */
        if(!kind && edgeFrame80==d9_frame_count && edgeCount80 &&
           (edgeSlots96[id>>5]&bit))kind=2;
        mb_field117[id]=(unsigned char)kind;
        world|=kind;
    }
    if(!world)return;
    /* fit117 initially maps 480 lines to 544. The additional 45/34
       factor makes one PC pixel exactly 1.5 panel pixels on BOTH axes.
       Undo the prior 4:3 origin. This also covers the terminal RT route. */
    mb_scale117=45.f/34.f;
    mb_x117= -(1760.f/17.f);
    mb_y117= -cropField117(g)*mb_scale117;
}
#else
#define fitStage117(g,dest,main) ((void)0)
#endif
