/* VS portraits have flat opaque or clear interiors and thin graded
 * edges. Use the same centred 3:1 filter as portrait90. Four equal-alpha
 * samples can use byte averages; mixed edges still use straight-alpha
 * reconstruction via phase90. Width is 256 or 512, pitch is 4*w. */
#ifdef __ARM_NEON
static inline int stable106(uint8x16_t c,uint8x16_t l,uint8x16_t r){
    uint32x4_t d=vreinterpretq_u32_u8(vorrq_u8(veorq_u8(l,c),veorq_u8(r,c)));
    uint32x2_t lo=vorr_u32(vget_high_u32(d),vget_low_u32(d));
    return !((vget_lane_u32(lo,0)|vget_lane_u32(lo,1))>>24);
}
static inline uint8x16_t phase106(uint8x16_t c,uint8x16_t n){
    return vrhaddq_u8(c,vhaddq_u8(c,n));
}
static void vsScale106(unsigned char *out,unsigned pitch,const unsigned char *in,
                       unsigned stride,unsigned w,unsigned h){
    static uint32_t rows[3][1024] __attribute__((aligned(16)));
    uint32_t *a=rows[0],*b=rows[1],*d=rows[2];
    for(unsigned y=0;y<=h;y++){
        if(y<h){
            const uint32_t *p=(const uint32_t *)(in+y*stride);
            for(unsigned x=0;x<w;x+=4){
                if(x && x+4<w){
                    uint8x16_t c=vreinterpretq_u8_u32(vld1q_u32(p+x));
                    uint8x16_t l=vreinterpretq_u8_u32(vld1q_u32(p+x-1));
                    uint8x16_t r=vreinterpretq_u8_u32(vld1q_u32(p+x+1));
                    if(stable106(c,l,r)){
                        uint32x4x2_t q;
                        q.val[0]=vreinterpretq_u32_u8(phase106(c,l));
                        q.val[1]=vreinterpretq_u32_u8(phase106(c,r));
                        vst2q_u32(d+2*x,q);
                        continue;
                    }
                }
                for(unsigned i=x;i<x+4;i++){
                    d[2*i]=i?phase90(p[i],p[i-1]):p[i];
                    d[2*i+1]=i+1<w?phase90(p[i],p[i+1]):p[i];
                }
            }
        }
        if(y){
            const uint32_t *prev=y==1?b:a,*next=y==h?b:d;
            uint32_t *up=(uint32_t *)(out+2*(y-1)*pitch),*dn=up+pitch/4;
            for(unsigned x=0;x<2*w;x+=4){
                uint8x16_t c=vreinterpretq_u8_u32(vld1q_u32(b+x));
                uint8x16_t l=vreinterpretq_u8_u32(vld1q_u32(prev+x));
                uint8x16_t r=vreinterpretq_u8_u32(vld1q_u32(next+x));
                if(stable106(c,l,r)){
                    vst1q_u32(up+x,vreinterpretq_u32_u8(phase106(c,l)));
                    vst1q_u32(dn+x,vreinterpretq_u32_u8(phase106(c,r)));
                }else for(unsigned i=x;i<x+4;i++){
                    up[i]=phase90(b[i],prev[i]);
                    dn[i]=phase90(b[i],next[i]);
                }
            }
        }
        uint32_t *tmp=a;a=b;b=d;d=tmp;
    }
}
#else
#define vsScale106 portrait90
#endif
