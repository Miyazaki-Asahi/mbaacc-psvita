/* D3DX9 row vectors. Use guest integers at the ABI boundary, never call
 * an ARM function through a guest float prototype. All strides are bytes. */
#include "x86rt.h"
#include "mb_psvmem.h"

#include <math.h>

typedef struct { float a[4][4]; } Mat;
typedef struct { float x,y,z; } Vec;
static inline float asfloat(uint32_t w) { float f; memcpy(&f,&w,4); return f; }
static Vec sub(Vec a, Vec b) { return (Vec){a.x-b.x,a.y-b.y,a.z-b.z}; }
static float dot(Vec a, Vec b){ return a.x*b.x+a.y*b.y+a.z*b.z; }
static Vec unit(Vec a){
    float n=sqrtf(dot(a,a));
    if(n==0)return (Vec){0};
    return (Vec){a.x/n,a.y/n,a.z/n};
}
static Vec cross(Vec a, Vec b) {
    return (Vec){a.y*b.z-a.z*b.y, a.z*b.x-a.x*b.z, a.x*b.y-a.y*b.x};
}
static inline Mat identity(void) {
    return (Mat){{{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1}}};
}
static __attribute__((noinline)) Mat rotation(unsigned axis,float angle) {
    Mat r=identity();
    if(angle!=0){
        float s=sinf(angle), c=cosf(angle);
        unsigned i=(axis+1)%3,j=(axis+2)%3;
        r.a[i][i]=r.a[j][j]=c;
        r.a[i][j]=s; r.a[j][i]=-s;
    }
    return r;
}
static __attribute__((noinline)) Mat product(const Mat *a,const Mat *b) {
    Mat r;
    for(unsigned i=0;i<4;i++){
        for(unsigned j=0;j<4;j++){
            const float *v=a->a[i];
            r.a[i][j]=v[0]*b->a[0][j]+v[1]*b->a[1][j]+v[2]*b->a[2][j]+v[3]*b->a[3][j];
        }
    }
    return r;
}
static int transform(X86Guest *g,unsigned id,const uint32_t *p){
    int array=id==226 || id==237, coord=id==225 || id==226;
    unsigned n=array?p[5]:1, width=coord?12:16;
    uint32_t ds=array?p[1]:width,ss=array?p[3]:12;
    if(!n)return 1;
    const unsigned char *m=mb_span(g,p[array?4:2],64);
    unsigned char *d=mb_span(g,p[0],(uint64_t)(n-1)*ds+width);
    const unsigned char *s=mb_span(g,p[array?2:1],(uint64_t)(n-1)*ss+12);
    if(!s||!d||!m||n>0x400000u)return 0;
    Mat a;memcpy(&a,m,64);
    for(unsigned i=0;i<n;i++){
        Vec v;memcpy(&v,s+i*ss,12);
        float q[4];
        for(unsigned j=0;j<4;j++)
            q[j]=v.x*a.a[0][j]+v.y*a.a[1][j]+v.z*a.a[2][j]+a.a[3][j];
        if(coord)for(int j=0;j<3;j++)q[j]/=q[3];
        memcpy(d+i*ds,q,width);
    }
    return 1;
}
static int apply(X86Guest *g,unsigned id,const uint32_t *p){
    if(id==224||id==225||id==226||id==237)return transform(g,id,p);
    unsigned char *out=mb_span(g,p[0],id==229?12:64);
    if(!out)return 0;
    Mat r;
    switch(id){
    case 218:case 220:case 238:
        r=rotation(id==218?0:id==220?1:2,asfloat(p[1])); break;
    case 219:
        r=identity();
        for(int j=0;j<3;j++)r.a[j][j]=asfloat(p[1+j]);
        break;
    case 227:case 229:{
        const void *ap=mb_span(g,p[1],12);
        if(!ap)return 0;
        Vec eye;memcpy(&eye,ap,12);
        if(id==229){Vec v=unit(eye);memcpy(out,&v,12);return 1;}
        const void *bp=mb_span(g,p[2],12),*cp=mb_span(g,p[3],12);
        if(!bp||!cp)return 0;
        Vec at,up;memcpy(&at,bp,12);memcpy(&up,cp,12);
        Vec z=unit(sub(at,eye)),x=unit(cross(up,z)),y=cross(z,x);
        r=(Mat){{{x.x,y.x,z.x,0},{x.y,y.y,z.y,0},{x.z,y.z,z.z,0},
                 {-dot(x,eye),-dot(y,eye),-dot(z,eye),1}}};break;
    }
    case 228:{
        float y=1.f/tanf(asfloat(p[1])*0.5f),x=y/asfloat(p[2]);
        float n=asfloat(p[3]),f=asfloat(p[4]),a=f/(f-n);
        r=(Mat){{{x,0,0,0},{0,y,0,0},{0,0,a,1},{0,0,-a*n,0}}};break;
    }
    case 233:{
        Mat y=rotation(1,asfloat(p[1])),x=rotation(0,asfloat(p[2]));
        Mat z=rotation(2,asfloat(p[3])),zx=product(&z,&x);
        r=product(&zx,&y);break;
    }
    default:return 0;
    }
    memcpy(out,&r,64);return 1;
}
/* Raw D3DX matrices can be unaligned, and either input can overlap
 * the result. Read individual words, then publish the result after the
 * whole calculation. A separate path keeps the generic ABI unchanged. */
static inline uint32_t word48(const unsigned char *p,unsigned j){
    uint32_t x; memcpy(&x,p+4*j,4); return x;
}
static __attribute__((noinline)) void multiply_scalar74(unsigned char *out,const unsigned char *a,const unsigned char *b){
    Mat r;
    for(unsigned i=0;i<4;i++){
        float x=asfloat(word48(a,i*4)),y=asfloat(word48(a,i*4+1));
        float z=asfloat(word48(a,i*4+2)),w=asfloat(word48(a,i*4+3));
        /* Four fixed columns. Keep row staging and operation order so
           partial aliases, unaligned inputs and negative zero survive. */
#pragma GCC unroll 4
        for(unsigned j=0;j<4;j++)
            r.a[i][j]=x*asfloat(word48(b,j)) + y*asfloat(word48(b,j+4)) +
                      z*asfloat(word48(b,j+8)) + w*asfloat(word48(b,j+12));
    }
    memcpy(out,&r,64);
}
#if defined(MB_VITA) && defined(__arm__)
/* The usual D3DX stack matrices are word-aligned. Keep B in s0..s15,
 * read half of A at a time, and interleave eight independent products.
 * This also handles the common out==A and out==B without a scratch copy.
 * Fall back if publishing the first two rows could corrupt unread A.
 * Use VFPv3 VMUL/VMLA in the same column order as the scalar path. */
static __attribute__((noinline)) void multiply48(unsigned char *out,const unsigned char *a,const unsigned char *b){
    if((((uintptr_t)out|(uintptr_t)a|(uintptr_t)b)&3u) ||
       (uintptr_t)out-(uintptr_t)a-1u < 63u){
        multiply_scalar74(out,a,b);
        return;
    }
#define PAIR74(op,x,y,c0,c1,c2,c3) \
    op " s24," x "," c0 "\n\t" op " s25," x "," c1 "\n\t" \
    op " s26," x "," c2 "\n\t" op " s27," x "," c3 "\n\t" \
    op " s28," y "," c0 "\n\t" op " s29," y "," c1 "\n\t" \
    op " s30," y "," c2 "\n\t" op " s31," y "," c3 "\n\t"
#define HALF74 \
    "vldmia %[a]!, {s16-s23}\n\t" \
    PAIR74("vmul.f32","s16","s20","s0","s1","s2","s3") \
    PAIR74("vmla.f32","s17","s21","s4","s5","s6","s7") \
    PAIR74("vmla.f32","s18","s22","s8","s9","s10","s11") \
    PAIR74("vmla.f32","s19","s23","s12","s13","s14","s15") \
    "vstmia %[out]!, {s24-s31}\n\t"
    __asm__ volatile("vldmia %[b], {s0-s15}\n\t" HALF74 HALF74
        : [a]"+&r"(a), [out]"+&r"(out) : [b]"r"(b)
        : "memory","d0","d1","d2","d3","d4","d5","d6","d7",
                   "d8","d9","d10","d11","d12","d13","d14","d15");
#undef HALF74
#undef PAIR74
}
#else
#define multiply48 multiply_scalar74
#endif
static inline void make48(unsigned char *out,uint32_t x,uint32_t y,uint32_t z){
    static const uint32_t axes[12]={0x3f800000u,0,0,0,0,0x3f800000u,0,0,0,0,0x3f800000u,0};
    uint32_t one=0x3f800000u;
    memcpy(out,axes,48);
    memcpy(out+48,&x,4);memcpy(out+52,&y,4);memcpy(out+56,&z,4);memcpy(out+60,&one,4);
}
int mb_d3dx_math(X86Guest *g,uint32_t target){
    static const unsigned char argc[21]={2,4,2,3,4,0,3,3,6,4,5,2,0,0,0,4,0,0,0,6,2};
    uint32_t k=target-0x10000da0u;
    if(k>320u || (k&15u))return 0;
    /* Imports 221 (matrix multiply) and 222 (translation). */
    if(k==48 || k==64){
        unsigned bytes=k==48?16:20;
        const unsigned char *args=mb_span(g,g->r[4],bytes);
        g->r[4]+=bytes;g->r[0]=0;
        if(!args)return 1;
        uint32_t dst=word48(args,1);
        unsigned char *out=mb_span(g,dst,64);
        if(!out)return 1;
        if(k==64)make48(out,word48(args,2),word48(args,3),word48(args,4));
        else {
            const unsigned char *a=mb_span(g,word48(args,2),64);
            const unsigned char *b=mb_span(g,word48(args,3),64);
            if(!a||!b)return 1;
            multiply48(out,a,b);
        }
        g->r[0]=dst;
        return 1;
    }
    unsigned n=argc[k>>4];
    if(!n)return 0;
    uint32_t p[6];
    unsigned char *args=mb_span(g,g->r[4],4+4*n);
    g->r[4]+=4+4*n;
    g->r[0]=0;
    if(args){
        memcpy(p,args+4,4*n);
        if(apply(g,218+(k>>4),p))g->r[0]=p[0];
    }
    return 1;
}

/* 004157B7..004159AD: four local points, rotations Z/X/Y, translation,
 * identity view & projection, then scale (1,1,0). All w's stay 1. Keep
 * the actual guest allocator, UV computation, colors and render queue. */
int mb_d3dx_quad(X86Guest *g) {
    uint32_t bp=g->r[5],v=g->r[6];
    const void *src=mb_span(g,bp,72);
    unsigned char *dst=mb_span(g,v,136);
    void *view=mb_span(g,0x7b0938,64),*proj=mb_span(g,0x7b08e8,64);
    if(!src||!dst||!view||!proj)return 0;
    /* If an import has been redirected use the ordinary translated code. */
    if(RD32(g,0x51b3f0)!=0x10000ee0||RD32(g,0x51b3a0)!=0x10000da0||
       RD32(g,0x51b3a8)!=0x10000dc0||RD32(g,0x51b3ac)!=0x10000dd0||
       RD32(g,0x51b3b0)!=0x10000de0||RD32(g,0x51b3a4)!=0x10000db0||
       RD32(g,0x51b3ec)!=0x10000ed0)return 0;
    uint32_t p[18];memcpy(p,src,sizeof p);
    Mat id=identity();
    memcpy(view,&id,64);memcpy(proj,&id,64);
    float left=-asfloat(p[9]),top=-asfloat(p[10]);
    float right=(float)((double)(int32_t)p[7]+left),bottom=(float)((double)(int32_t)p[8]+top);
    float tx=(float)(int32_t)p[4],ty=(float)(int32_t)p[5];
    float ax=asfloat(p[15]),ay=asfloat(p[16]),az=asfloat(p[17]);
    float xx=1,xy=0,yx=0,yy=1;
    if(ax!=0 || ay!=0 || az!=0){
        const double rad=0.01745329238474369;
        Mat z=rotation(2,(float)(az*rad)),a=rotation(0,(float)(ax*rad));
        Mat b=rotation(1,(float)(ay*rad)),za=product(&z,&a),r=product(&za,&b);
        xx=r.a[0][0]; xy=r.a[0][1]; yx=r.a[1][0]; yy=r.a[1][1];
    }
    for(unsigned i=0;i<4;i++){
        float x=i&1?right:left,y=i&2?bottom:top;
        float out[4]={x*xx+y*yx+tx,x*xy+y*yy+ty,0,1};
        memcpy(dst+8+32*i,out,16);
    }
    return 1;
}

