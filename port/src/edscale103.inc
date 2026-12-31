/* Only reached for a named ED background on a cache miss. Reconstruct two
 * centred phases on each axis. A narrower kernel compensates for the final
 * GXM linear pass. Never read the destination (mapped graphics memory). */
#ifdef __ARM_NEON
#include <arm_neon.h>
static inline uint8x16_t phase103(uint8x16_t c,uint8x16_t n){
    /* Exact rounded (13*c+3*n)/16. No cross-channel carries. */
    return vrhaddq_u8(c,vhaddq_u8(c,vhaddq_u8(n,vhaddq_u8(c,n))));
}
#endif
static void edScale103(unsigned char *out,unsigned pitch,const unsigned char *in,
                       unsigned stride,unsigned w,unsigned h){
#ifdef __ARM_NEON
    static uint32_t lines[3][1280] __attribute__((aligned(16)));
    uint32_t *before=lines[0],*row=lines[1],*after=lines[2];
    for(unsigned y=0;y<=h;y++){
        if(y<h){
            const unsigned char *p=in+y*stride;
            for(unsigned x=0;x<w;x+=4,p+=16){
                uint8x16_t c=vld1q_u8(p);
                uint32x4_t c32=vreinterpretq_u32_u8(c);
                uint8x16_t l=x?vld1q_u8(p-4):
                    vextq_u8(vreinterpretq_u8_u32(vdupq_n_u32(vgetq_lane_u32(c32,0))),c,12);
                uint8x16_t r=x+4<w?vld1q_u8(p+4):
                    vextq_u8(c,vreinterpretq_u8_u32(vdupq_n_u32(vgetq_lane_u32(c32,3))),4);
                uint32x4x2_t pair;
                pair.val[0]=vreinterpretq_u32_u8(phase103(c,l));
                pair.val[1]=vreinterpretq_u32_u8(phase103(c,r));
                vst2q_u32(after+x*2,pair);
            }
        }
        if(y){
            const uint32_t *a=y==1?row:before,*b=y==h?row:after;
            unsigned char *d=out+2*(y-1)*pitch;
            for(unsigned x=0;x<2*w;x+=4){
                uint8x16_t c=vreinterpretq_u8_u32(vld1q_u32(row+x));
                vst1q_u8(d+4*x,phase103(c,vreinterpretq_u8_u32(vld1q_u32(a+x))));
                vst1q_u8(d+pitch+4*x,phase103(c,vreinterpretq_u8_u32(vld1q_u32(b+x))));
            }
        }
        uint32_t *old=before;before=row;row=after;after=old;
    }
#else
    portrait90(out,pitch,in,stride,w,h);
#endif
}
