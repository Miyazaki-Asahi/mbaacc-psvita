#ifdef __vita__
#include "sabervoice63_win.inc"
#endif
/* WinnerDemo reads the image dimensions via **774C04/08 at 00484C15
 * and 0048569C, BEFORE 00415580. A late handle repair leaves width,
 * height and centering wrong. Substitute only across 00484450. Never
 * pass our private wrapper to the PC destructor. */
static uint32_t winner_proxy47(X86Guest *g,UiSheet *s,d9_tex *t){
    static uint32_t private47[3];
    uint32_t *slot=private47+(s==winner46?0:s==winner46+1?1:2);
    if(!*slot)*slot=hle_heap_alloc_noreuse(80);
    unsigned h=*slot;
    unsigned char *dst=h?mb_span(g,h,80):NULL;
    if(!dst)return 0;
    memset(dst,0,80);
    WR32(g,h,h+8);
    WR32(g,h+8,t->w);WR32(g,h+12,t->h);
    WR32(g,h+16,t->va);WR32(g,h+20,t->va+64);
    WR32(g,h+48,t->w);WR32(g,h+52,t->h);
    float u=1.f/t->w,v=1.f/t->h;
    memcpy(dst+64,&u,4);memcpy(dst+68,&v,4);
    return h;
}
static int winner_visible47(const unsigned char *p,unsigned w,unsigned h){
    if(!p || !w || !h || w>1024 || h>1024)return 0;
    /* The normal and shadow PNGs both carry a nonempty alpha plane.
       The PC upload stub can leave a valid COM object full of zeroes. */
    for(unsigned y=0;y<h;y+=4)
        for(unsigned x=0;x<w;x+=4)
            if(p[(y*w+x)*4+3])return 1;
    return 0;
}
static unsigned winner_decode47(X86Guest *g,UiSheet *s,unsigned red){
    extern unsigned char *hle_extract_slurp(const char *,unsigned *);
    extern int png_decode(const unsigned char *,size_t,unsigned char **,int *,int *);
    if(winner_id46>99)return 0;
    for(unsigned j=0;j<2;j++){
        unsigned pose=j?0:winner_pose46;
        if(pose>99 || (j && !winner_pose46))continue;
        char key[48];unsigned size=0;
        snprintf(key,sizeof key,red?"WIN_CHARAR_%02u%02u.PNG":"WIN_CHARA_%02u%02u.PNG",winner_id46,pose);
        unsigned char *src=hle_extract_slurp(key,&size),*rgba=NULL;
        if(!src)continue;
        int w=0,h=0,block52=0;
        int ok=size>=33 && !memcmp(src,"\211PNG\r\n\032\n",8) &&
               !src[16] && !src[17] && src[18]<4 && !src[20] && !src[21] && src[22]<4 &&
               portrait_png52(src,size,&rgba,&w,&h,&block52);
        free(src);
        if(!ok || !winner_visible47(rgba,w,h)){portrait_free52(rgba,block52);continue;}
        unsigned id=d9_tex_create(g,w,h);
        d9_tex *t=id?tex_find(id):NULL;
        if(!t){portrait_free52(rgba,block52);break;}
        unsigned proxy=winner_proxy47(g,s,t);
        if(!proxy){tex_release(t);portrait_free52(rgba,block52);break;}
        for(unsigned i=0;i<(unsigned)w*h*4u;i+=4u){
            unsigned char tmp=rgba[i+2];rgba[i+2]=rgba[i];rgba[i]=tmp;
        }
        detail_mark64(t->va,3);
        map_native46[t-g_tex]=rgba;portrait_blocks52[t-g_tex]=block52;
        mb_gpu_dirty(t-g_tex);
        tex_bind(&s->tex,0);
        s->tex=id;s->h=proxy; /* keep the initial reference until scene end */
        winner_recovered47|=1u<<red;
        return proxy;
    }
    return 0;
}
#if defined(MB_VITA) && defined(__vita__)
#include "windemo74.inc"
#endif
void mb_winner_draw47(X86Guest *g){
    extern void f_00484450(X86Guest *);
    unsigned old[2],active[2];
    unsigned id=RD32(g,0x774acc),pose=RD32(g,0x774ad0);
    if(id!=winner_id46 || pose!=winner_pose46){
        mb_win_end46();
        winner_id46=id;winner_pose46=pose;
    }
    unsigned first=!winner_checked47;
    /* Texture creation may still fail on the teardown frame. A failed
       first attempt must not permanently clear this winner's two layers. */
    static unsigned sample54[2];
    /* A delayed upload or a transient allocation failure can outlast all
       three initial probes. Space out disk retries, and accept a newly
       visible PC sheet without any reads. Never re-read healthy assets. */
    unsigned retry52=winner_checked47==4 || winner_checked47==16 || winner_checked47==48 ||
                     (winner_checked47>=96 && winner_checked47%96==0);
    int repaired52=0;
    for(unsigned i=0;i<2;i++){
        unsigned a=0x774c04+4*i;
        old[i]=active[i]=RD32(g,a);
        UiSheet *s=winner46+i;
        unsigned obj=old[i] && mb_span(g,old[i],4)?RD32(g,old[i]):0;
        d9_tex *t=tex_find(s->tex);
        unsigned lost=s->tex && !portrait_live54(g,t,sample54+i);
        if(lost){
            tex_bind(&s->tex,0);s->h=0;t=NULL;
            winner_recovered47&=~(1u<<i);
        }
        if(!t && obj && mb_span(g,obj,48)){
            unsigned va=RD32(g,obj+8);
            d9_tex *native=va?tex_find(va):NULL;
            if(native && native->va==va && portrait_live54(g,native,sample54+i)){
                tex_bind(&s->tex,va);s->h=old[i];t=native;
                winner_recovered47&=~(1u<<i);
                if(!first)repaired52=1;
            }
        }
        if(!t && (first || retry52 || lost)){
            if(winner_decode47(g,s,i) && !first)repaired52=1;
            t=tex_find(s->tex);
        }
        if(!t)active[i]=0;
        else if(!obj || !mb_span(g,obj,48) || RD32(g,obj)!=t->w || RD32(g,obj+4)!=t->h ||
                RD32(g,obj+8)!=t->va || RD32(g,obj+40)!=t->w || RD32(g,obj+44)!=t->h){
            active[i]=(winner_recovered47&(1u<<i))?s->h:winner_proxy47(g,s,t);
        }
        if(active[i]!=old[i])WR32(g,a,active[i]);
    }
    if(winner_checked47<481)winner_checked47++;
    if(first || repaired52 || (retry52 && (!active[0] || !active[1]))){
        extern void mb_measure40(const char *,int);
        char line[156];
        int n=snprintf(line,sizeof line,"[r65-portrait] frame=%u mode=%x id=%u pose=%u ready=%u,%u proxy=%u,%u decode=%u\n",
            (unsigned)d9_frame_count,RD32(g,0x562a74),winner_id46,winner_pose46,!!active[0],!!active[1],
            active[0]!=old[0],active[1]!=old[1],winner_recovered47);
        if(n>0 && n<(int)sizeof line)mb_measure40(line,n);
    }
#if defined(MB_VITA) && defined(__vita__)
    if(!drawClassic74(g,active))
#endif
    f_00484450(g);
    for(unsigned i=0;i<2;i++)if(old[i]!=active[i])WR32(g,0x774c04+4*i,old[i]);
}
