/* Selector portrait + palette, one bounded pair per cached character.
 * The PC retires both handles at 0048A3D2..0048A449 on a cursor change.
 * Repeatedly putting these temporary wrappers in the screen-wide UI table
 * can retain a MiB for every portrait until the end of a long visit.
 * Expose private handles ONLY around the two PC draws, never to the PC
 * release sites, and evict only pairs not in use by either player. */
typedef struct {
    unsigned id,last,tex[2],handle[2],alt;
} PickPair49;
static PickPair49 pairs49[4];
static PickPair49 *seat49[2];
static unsigned pick_age49;
typedef struct {unsigned texture,handle,tried;} PickMask68;
static PickMask68 masks68[2];
/* The current scene can already be Main Menu during the last 4286E0 draw.
 * The PC mask slots are deliberately empty in this build. Reuse only the
 * current visit's layers, until mb_gpu_present completes that draw. */
int mb_pick_active70(X86Guest *g){
    unsigned scene=RD32(g,0x55d1d0);
    return scene==20 || (scene==25 && masks68[0].tried);
}

/* Stage thumbnails are decoded by 48863E directly, bypassing the named
 * texture factory. Their wrapper addresses can still be indexed as an old
 * cursor in mb_sheets. Remember the original texture by row instead. */
static PickLayer views70[100];
static unsigned view_count70;
static d9_tex *view_texture70(X86Guest *g,unsigned handle){
    unsigned p=handle?RD32(g,handle):0;
    if(!p || !mb_span(g,p,48))return NULL;
    unsigned va=RD32(g,p+8);
    d9_tex *t=tex_find(va);
    if(!t || t->va!=va || t->w!=256 || (t->h!=96 && t->h!=128) ||
       RD32(g,p+40)!=t->w || RD32(g,p+44)!=t->h)return NULL;
    return t;
}
void mb_view_capture70(X86Guest *g){
    /* 48865B, before releasing the DDS file. EDI holds its decoded
       wrapper, the saved loop index is at [esp+18h] plus the return PC. */
    unsigned id=RD32(g,g->r[4]+0x1c);
    if(!id || id>=100)return; /* random still has its own DDS path */
    d9_tex *t=view_texture70(g,g->r[7]);
    tex_bind(&views70[id].tex,t?t->va:0);
    if(id>=view_count70)view_count70=id+1;
}
unsigned mb_pick_view70(X86Guest *g,unsigned site,unsigned handle){
    unsigned id=RD32(g,site==0x488ece?0x74fd98:0x76e988);
    if(id>=100)return 0;
    PickLayer *slot=views70+id;
    d9_tex *t=view_texture70(g,handle);
    if(t && (!slot->tex || slot->tex==t->va))return handle;
    t=tex_find(slot->tex);
    if(!t || !slot->tex)return 0;
    if(!slot->proxy)slot->proxy=hle_heap_alloc_noreuse(80);
    unsigned h=slot->proxy;
    unsigned char *buf=h?mb_span(g,h,80):NULL;
    if(!buf)return 0;
    memset(buf,0,80);
    WR32(g,h,h+8);WR32(g,h+8,t->w);WR32(g,h+12,t->h);
    WR32(g,h+16,t->va);WR32(g,h+20,t->va+64);
    WR32(g,h+48,t->w);WR32(g,h+52,t->h);
    float uv[2]={1.f/t->w,1.f/t->h};
    memcpy(buf+64,uv,8);
    return h;
}
static void pick_drop49(PickPair49 *p){
    for(unsigned k=0;k<2;k++)if(p->tex[k]){
        tex_release(tex_find(p->tex[k]));
        p->tex[k]=0;
    }
    p->last=0;
}
#if defined(__vita__) && defined(__arm__)
/* Use a stable backing per slot. A pinned GPU source or a shared D9
 * texture must never be changed underneath a queued draw. Native BGRA
 * backing uses the existing D9 last-release / native texture path. */
unsigned char *mb_picker_pixels107(X86Guest *g,unsigned va,unsigned h){
    d9_tex *t=tex_find(va);
    if(!t || t->va!=va || t->refs!=1 || t->used!=1 || t->w!=256 || t->h!=h)return NULL;
    unsigned slot=t-g_tex;
    if(pinned[slot])return NULL;
    mb_gpu_modify(t);
    if(!map_native46[slot]){
        unsigned addr=tex_pixels(g,t);
        if(addr)return mb_span(g,addr,1024*h);
        map_native46[slot]=malloc(1024*h);
    }
    return map_native46[slot];
}
#endif
static void pick_end49(void){
#if defined(__vita__) && defined(__arm__)
    extern void mb_picker_drop107(void);
    mb_picker_drop107();
#endif
    for(unsigned i=1;i<view_count70;i++)if(views70[i].tex)tex_bind(&views70[i].tex,0);
    view_count70=0;
    for(unsigned i=0;i<2;i++){
        PickMask68 *m=masks68+i;
        if(m->texture)tex_release(tex_find(m->texture));
        m->texture=m->tried=0;
    }
    if(!pick_age49)return;
    seat49[0]=seat49[1]=NULL;
    for(unsigned i=0;i<4;i++)pick_drop49(pairs49+i);
    pick_age49=0;
}
static int pick_load49(X86Guest *g,const char *file,unsigned w,unsigned h,
                       unsigned *texture,unsigned *wrapper){
    extern unsigned char *hle_extract_slurp(const char *,unsigned *);
    extern int png_decode(const unsigned char *,size_t,unsigned char **,int *,int *);
    unsigned size=0;
    unsigned char *src=hle_extract_slurp(file,&size),*rgba=NULL;
    int width=0,height=0,block52=0;
    if(!src)return 0;
    int ok=size>=33 && !memcmp(src,"\211PNG\r\n\032\n",8) &&
           !src[16] && !src[17] && (src[18]*256u+src[19])==w &&
           !src[20] && !src[21] && (src[22]*256u+src[23])==h &&
           portrait_png52(src,size,&rgba,&width,&height,&block52);
    free(src);
    if(!ok || !rgba || width!=(int)w || height!=(int)h){portrait_free52(rgba,block52);return 0;}
    unsigned va=d9_tex_create(g,w,h);
    d9_tex *t=va?tex_find(va):NULL;
    if(!t){portrait_free52(rgba,block52);return 0;}
    if(!*wrapper)*wrapper=hle_heap_alloc_noreuse(80);
    unsigned handle=*wrapper;
    unsigned char *obj=handle?mb_span(g,handle,80):NULL;
    if(!obj){tex_release(t);portrait_free52(rgba,block52);return 0;}
    *texture=va;
    memset(obj,0,80);
    WR32(g,handle,handle+8);
    WR32(g,handle+8,w);WR32(g,handle+12,h);
    WR32(g,handle+16,va);WR32(g,handle+20,va+64);
    WR32(g,handle+48,w);WR32(g,handle+52,h);
    float u=1.f/w,v=1.f/h;
    memcpy(obj+64,&u,4);memcpy(obj+68,&v,4);
    for(unsigned i=0;i<w*h*4;i+=4){
        unsigned char c=rgba[i];rgba[i]=rgba[i+2];rgba[i+2]=c;
    }
    /* The two COLOR_MASK ramps and COLOR_C palettes are also loaded
       here. Sample them linearly, but don't run the portrait upscaler. */
    if(w>=128 && h>=128)detail_mark64(t->va,w==512 && h==512?2:4);
    map_native46[t-g_tex]=rgba;portrait_blocks52[t-g_tex]=block52;
    mb_gpu_dirty((unsigned)(t-g_tex));
    return 1;
}
static int pick_decode49(X86Guest *g,PickPair49 *p,unsigned kind){
    char file[32];
    if(p->id==16){
        /* Giant Akiha has a dedicated VS closeup, but no CSEL_C16
         * or palette (her sprites are rendered directly from PAT). */
        if(kind)return 1;
        memcpy(file,"VS_FL16A.PNG",13);
    }else snprintf(file,sizeof file,kind?"COLOR_C%02u.PNG":"CSEL_C%02u.PNG",p->id);
    return pick_load49(g,file,kind?256:512,kind?128:512,&p->tex[kind],&p->handle[kind]);
}
/* 00486A6A loads both masks directly. A recycled 77183C can point
 * to CSEL_CURSOR00 on the very first draw, before pinning helps.
 * 00486E91 stretches the vertical fade to (0,224,640,320). 004875D9
 * mirrors the horizontal fade. Keep both out of the guest UI cache. */
static uint32_t pick_mask68(X86Guest *g,unsigned index){
    PickMask68 *m=masks68+index;
    if(!m->tried){
        m->tried=1;
        pick_load49(g,index?"COLOR_MASK01.PNG":"COLOR_MASK00.PNG",256,256,&m->texture,&m->handle);
    }
    return m->texture && tex_find(m->texture)?m->handle:0;
}
uint32_t mb_pick_floor68(X86Guest *g){return pick_mask68(g,0);}
uint32_t mb_pick_mask62(X86Guest *g){return pick_mask68(g,1);}
int mb_pick_pair49(X86Guest *g,unsigned side,unsigned id){
    if(!mb_gpu_ready || side>1 || RD32(g,0x55d1d0)!=20)return 0;
    seat49[side]=NULL;
    if(id>99)return 0;
    unsigned alt=id==21;
    PickPair49 *best=NULL;
    for(unsigned i=0;i<4;i++){
        PickPair49 *p=pairs49+i;
        if(p->last && p->id==id && p->alt==alt){
            p->last=++pick_age49;seat49[side]=p;return 1;
        }
        if(p!=seat49[side^1] && (!best || p->last<best->last))best=p;
    }
    if(!best)return 0;
    pick_drop49(best);
    best->id=id;best->alt=alt;
    if(!pick_decode49(g,best,0) || !pick_decode49(g,best,1)){
        pick_drop49(best);return 0;
    }
    best->last=++pick_age49;seat49[side]=best;
    return 1;
}
int mb_pick_draw49(X86Guest *g,unsigned palette){
    extern void f_0048ADD0(X86Guest *),f_0048A720(X86Guest *);
    unsigned pool=RD32(g,0x74d808),sp=g->r[4],before[2]={0,0};
    if(!pick_age49 || !mb_span(g,pool,2*476) || !mb_span(g,sp,16))return 0;
    unsigned mask=0,offset=palette?0x1d0:0x1c4;
    for(unsigned i=0;i<2;i++){
        if(palette && i!=RD32(g,sp+4))continue;
        unsigned slot=pool+i*476;
        PickPair49 *p=seat49[i];
        if(!p || !p->last || p->id!=RD32(g,slot+4) ||
           !tex_find(p->tex[palette]) || !mb_span(g,p->handle[palette],80))continue;
        before[i]=RD32(g,slot+offset);
        WR32(g,slot+offset,p->handle[palette]);
        mask|=1u<<i;
    }
    if(!mask)return 0;
    if(palette)f_0048ADD0(g);else f_0048A720(g);
    for(unsigned i=0;i<2;i++)if(mask&(1u<<i))
        WR32(g,pool+i*476+offset,before[i]);
    return 1;
}
