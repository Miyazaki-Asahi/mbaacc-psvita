/* Modal Re.ACT / Ver.B scenes. Bind only while building and uploading
 * one of these screens. The reader can still draw a fallback or a book
 * page using its unaltered 640x480 surface. One loan per visit, never per
 * frame. The upload borrows out as an identity token, not as its source. */
static unsigned classicLoan118;
static void beginClassic118(void){
#if (defined(__vita__) && defined(__arm__)) || defined(TEST_CLASSIC118)
    extern int mb_present_wide117(void);
    if(!classic118 && mb_present_wide117())
        classic118=allocate51(848*480*sizeof *classic118,&classicLoan118);
#endif
}
static void endClassic118(void){
    plane118=NULL;
    if(classic118)release51(classic118,&classicLoan118);
    classic118=NULL;
}
static void store118(void){
    unsigned n=width118()*480;
    const uint32_t *in=image118();
    uint16_t *d=plane118?ui48->saved118:ui48->scene;
    for(unsigned i=0;i<n;i++){
        unsigned c=in[i];d[i]=((c>>8)&0xf800)|((c>>5)&0x7e0)|((c>>3)&31);
    }
}
static inline unsigned rgb565_118(unsigned c){
    return 0xff000000u|((c&0xf800)<<8)|((c&0x7e0)<<5)|((c&31)<<3);
}
/* Width is 640 or 848. Both canvases contain whole eight-pixel groups.
   Preserve the exact legacy 565 shift (do not replicate lower bits). */
#if defined(__ARM_NEON)
#include <arm_neon.h>
#endif
static __attribute__((noinline)) void expand119(uint32_t *restrict dst,const uint16_t *restrict src,int n){
#if defined(__ARM_NEON)
    for(int i=0;i<n;i+=8){
        uint16x8_t v=vld1q_u16(src+i);
        uint8x8x4_t out;
        out.val[0]=vshl_n_u8(vmovn_u16(v),3);
        out.val[1]=vand_u8(vshrn_n_u16(v,3),vdup_n_u8(252));
        out.val[2]=vand_u8(vshrn_n_u16(v,8),vdup_n_u8(248));
        out.val[3]=vdup_n_u8(255);
        vst4_u8((uint8_t *)(dst+i),out);
    }
#else
    for(int i=0;i<n;i++)dst[i]=rgb565_118(src[i]);
#endif
}
static void restore118(void){
    const uint16_t *src=plane118?ui48->saved118:ui48->scene;
    uint32_t *dst=image118();
    expand119(dst,src,width118()*480);
}
/* Only unlettered scenery is zoomed. Portraits, captions, city and
 * locator are subsequently painted at 1:1, each at its own origin. */
static void back118(const uint16_t *base){
    if(!plane118){
        expand119(ui48->out,base,640*480);
        return;
    }
    static uint16_t col[848];
    if(!col[847])for(int x=0;x<848;x++)col[x]=(2*x+1)*20/53;
    for(int y=0;y<480;y++){
        const uint16_t *p=base+((3140+40*y)/53)*640;
        uint32_t *dst=plane118+848*y;
        for(int x=0;x<848;x++)dst[x]=rgb565_118(p[col[x]]);
    }
}
