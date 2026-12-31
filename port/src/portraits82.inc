/* Only the cached GPU copy is 2x. The PC holder, hit boxes, animation
   coordinates and UVs stay in source pixels. Blend the four subpixel
   centres separately, following diagonal ink instead of widening it. */
static inline uint32_t avg82(uint32_t a,uint32_t b){
    return (a&b)+(((a^b)&0xfefefefeu)>>1);
}
static inline uint32_t sub82(uint32_t c,uint32_t v,uint32_t u,int corner){
    /* The Vita samples the doubled texture linearly. Avoid a second
       broad low-pass along ink strokes. Store edge RGB even at zero
       alpha so the sampler never mixes an opaque edge with black. */
    if(!(c>>24))return ((u>>24) ? u : v)&0xffffffu;
    if(u==v && corner){
        if(!(u>>24))return (c&0xffffffu)|((c>>1)&0x7f000000u);
        return avg82(c,u);
    }
    if(!(u>>24))u=c;
    if(!(v>>24))v=c;
    if(u==c && v==c)return c;
    return avg82(c,avg82(c,avg82(c,avg82(u,v))));
}
static void enlarge82(unsigned char *out,unsigned pitch,const unsigned char *in,
                      unsigned stride,unsigned w,unsigned h){
    for(unsigned y=0;y<h;y++){
        const uint32_t *c=(const uint32_t *)(in+y*stride);
        const uint32_t *a=y?c-stride/4:c,*b=y+1<h?c+stride/4:c;
        uint32_t *up=(uint32_t *)(out+2*y*pitch),*dn=up+pitch/4;
        for(unsigned x=0;x<w;x++){
            unsigned m=c[x],u=a[x],d=b[x];
            unsigned l=x?c[x-1]:m,r=x+1<w?c[x+1]:m;
            if((l==m && r==m && u==m && d==m) || !(m>>24 || l>>24 || r>>24 || u>>24 || d>>24)){
                up[2*x]=up[2*x+1]=dn[2*x]=dn[2*x+1]=m;
                continue;
            }
            if(!(m>>24)){
                unsigned edge=(l>>24)?l:(r>>24)?r:(u>>24)?u:d;
                up[2*x]=up[2*x+1]=dn[2*x]=dn[2*x+1]=edge&0xffffffu;
                continue;
            }
            int diag=l!=r && u!=d;
            up[2*x]=sub82(m,l,u,diag);up[2*x+1]=sub82(m,r,u,diag);
            dn[2*x]=sub82(m,l,d,diag);dn[2*x+1]=sub82(m,r,d,diag);
        }
    }
}

/* Winner art already includes a graded alpha channel. Reconstruct the
   edge through the four output pixel centres, keeping zero coverage
   outside and the original ink colour underneath it. Adjust the three
   straight colour channels only on opaque ink, never the alpha. */
static inline uint32_t winner_ink88(uint32_t c,uint32_t l,uint32_t r,uint32_t u,uint32_t d){
    uint32_t out=0xff000000u;
    for(unsigned k=0;k<24;k+=8){
        int v=(int)((c>>k)&255);
        int n=(int)(((l>>k)&255)+((r>>k)&255)+((u>>k)&255)+((d>>k)&255));
        int delta=4*v-n;
        /* 1/8 of a four-neighbour high pass. The six-level limiter
           prevents bright rims around hair, lashes and narrow outlines. */
        int gain=delta>0?(delta+16)>>5:-((16-delta)>>5);
        int a=v+(gain>6?6:gain< -6?-6:gain);
        out|=(unsigned)(a>255?255:a<0?0:a)<<k;
    }
    return out;
}
static inline unsigned coverage88(unsigned rgb,int alpha){
    unsigned a=alpha<0?0:alpha>255?255:(unsigned)alpha;
    return (rgb&0xffffffu)|(a<<24);
}
static void winner88(unsigned char *out,unsigned pitch,const unsigned char *in,
                     unsigned stride,unsigned w,unsigned h){
    for(unsigned y=0;y<h;y++){
        const uint32_t *c=(const uint32_t *)(in+y*stride);
        const uint32_t *a=y?c-stride/4:c,*b=y+1<h?c+stride/4:c;
        uint32_t *up=(uint32_t *)(out+2*y*pitch),*dn=up+pitch/4;
        for(unsigned x=0;x<w;x++,up+=2,dn+=2){
            unsigned m=c[x],u=a[x],d=b[x],l=x?c[x-1]:m,r=x+1<w?c[x+1]:m;
            int alpha=m>>24;
            if(m==l && m==r && m==u && m==d){
                up[0]=up[1]=dn[0]=dn[1]=m;
            }else if(!alpha){
                /* On transparent texels choose the least contaminated
                   neighbour instead of copying a stray one-alpha speck. */
                unsigned best=l>r?l:r;
                if(u>best)best=u;
                if(d>best)best=d;
                up[0]=up[1]=dn[0]=dn[1]=best&0xffffffu;
            }else if(((m&l&r&u&d)>>24)==255){
                unsigned ink=winner_ink88(m,l,r,u,d);
                if(l!=r && u!=d){
                    up[0]=l==u?avg82(ink,avg82(ink,l)):ink;
                    up[1]=r==u?avg82(ink,avg82(ink,r)):ink;
                    dn[0]=l==d?avg82(ink,avg82(ink,l)):ink;
                    dn[1]=r==d?avg82(ink,avg82(ink,r)):ink;
                }else up[0]=up[1]=dn[0]=dn[1]=ink;
            }else{
                int gx=((int)(r>>24)-(int)(l>>24))/8;
                int gy=((int)(d>>24)-(int)(u>>24))/8;
                /* Respect the antialiasing of the original matte. The
                   symmetric gradient preserves mean coverage away from
                   saturation, including translucent ribbons. */
                up[0]=coverage88(m,alpha-gx-gy);
                up[1]=coverage88(m,alpha+gx-gy);
                dn[0]=coverage88(m,alpha-gx+gy);
                dn[1]=coverage88(m,alpha+gx+gy);
            }
        }
    }
}

/* Filter partial coverage in premultiplied space, then restore straight
   colour for the existing GXM blend mode. Only mixed edges take this
   path. The largest channel numerator is 64*255*255 + 64*255/2. */
static inline uint32_t edgeRGB99(uint32_t c,uint32_t a,uint32_t b,
                                 unsigned wc,unsigned wa,unsigned wb,unsigned shift){
    wc*=c>>24;wa*=a>>24;wb*=b>>24;
    unsigned sum=wc+wa+wb;
    if(!sum)return c&0xffffffu;
    uint32_t out=((sum+(1u<<(shift-1)))>>shift)<<24;
    for(unsigned k=0;k<24;k+=8){
        unsigned color=wc*((c>>k)&255)+wa*((a>>k)&255)+wb*((b>>k)&255);
        out|=((color+sum/2)/sum)<<k;
    }
    return out;
}

/* Resample only the portrait copy. The two phases in each direction
   lie on opposite sides of the source centre. Keep the RGB under a
   transparent edge from darkening the outline during a subpixel pan.
   The uploader is serial and already limits source width to 1024. */
static inline uint32_t phase90(uint32_t c,uint32_t n){
    if(c==n)return c;
    if(((c^n)>>24) && (c>>24) && (n>>24))
        return edgeRGB99(c,n,0,3,1,0,2);
    if(!(n>>24))n=c&0xffffffu;
    if(!(c>>24))c=n&0xffffffu;
    /* Rounded (3*c+n)/4 in independent byte lanes. */
    const uint32_t mask=0x00ff00ffu;
    uint32_t rb=3*(c&mask)+(n&mask)+0x20002u;
    uint32_t ga=3*((c>>8)&mask)+((n>>8)&mask)+0x20002u;
    return ((rb>>2)&mask)|((ga<<6)&0xff00ff00u);
}
static void portrait90(unsigned char *out,unsigned pitch,const unsigned char *in,
                       unsigned stride,unsigned w,unsigned h){
    /* Reuse horizontally resampled rows. Read no pixels back from CDRAM. */
    static uint32_t line[3][2048];
    uint32_t *prev=line[0],*now=line[1],*next=line[2];
    for(unsigned y=0;y<=h;y++){
        if(y<h){
            const uint32_t *c=(const uint32_t *)(in+y*stride);
            for(unsigned x=0;x<w;x++){
                uint32_t m=c[x];
                next[2*x]=x?phase90(m,c[x-1]):m;
                next[2*x+1]=x+1<w?phase90(m,c[x+1]):m;
            }
        }
        if(y){
            uint32_t *a=y==1?now:prev,*b=y==h?now:next;
            uint32_t *up=(uint32_t *)(out+2*(y-1)*pitch),*dn=up+pitch/4;
            for(unsigned x=0;x<2*w;x++){
                up[x]=phase90(now[x],a[x]);
                dn[x]=phase90(now[x],b[x]);
            }
        }
        uint32_t *old=prev;prev=now;now=next;next=old;
    }
}

/* Three equally spaced phases. The centre keeps a narrow low pass to
 * limit aliasing when moving through the 724 x 543 content viewport.
 * Interpolate straight alpha without pulling black into translucent hair. */
static inline void phases91(uint32_t a,uint32_t c,uint32_t b,
                            uint32_t *l,uint32_t *m,uint32_t *r,int vertical,int portrait){
    if(a==c && b==c){*l=*m=*r=c;return;}
    if(!((a|b|c)>>24)){*l=*m=*r=0;return;}
    uint32_t cl=c,cr=c;
    if(!(c>>24)){
        cl=((a>>24)?a:b)&0xffffffu;
        cr=((b>>24)?b:a)&0xffffffu;
        c=(a>>24)>(b>>24)?cl:cr;
    }
    if(!(a>>24))a=c&0xffffffu;
    if(!(b>>24))b=c&0xffffffu;
    /* A slightly wider vertical filter suppresses row beating. Each
       phase sums to 64; the two 16-bit lanes cannot carry into each other. */
    const unsigned near=vertical?24:21, far=vertical?2:0, mid=vertical?10:4;
    const unsigned side=64-near-far, centre=64-2*mid;
    if(portrait && (((a^c)|(b^c))>>24) &&
       ((c>>24)?((a|b)>>24):((a>>24) && (b>>24)))){
        *l=edgeRGB99(cl,a,b,side,near,far,6);
        *m=edgeRGB99(c,a,b,centre,mid,mid,6);
        *r=edgeRGB99(cr,b,a,side,near,far,6);
        return;
    }
    const uint32_t mask=0xff00ffu;
    uint32_t x=side*(cl&mask)+near*(a&mask)+far*(b&mask)+0x200020u;
    uint32_t y=side*((cl>>8)&mask)+near*((a>>8)&mask)+far*((b>>8)&mask)+0x200020u;
    *l=((x>>6)&mask)|((y<<2)&0xff00ff00u);
    x=centre*(c&mask)+mid*((a&mask)+(b&mask))+0x200020u;
    y=centre*((c>>8)&mask)+mid*(((a>>8)&mask)+((b>>8)&mask))+0x200020u;
    *m=((x>>6)&mask)|((y<<2)&0xff00ff00u);
    x=side*(cr&mask)+near*(b&mask)+far*(a&mask)+0x200020u;
    y=side*((cr>>8)&mask)+near*((b>>8)&mask)+far*((a>>8)&mask)+0x200020u;
    *r=((x>>6)&mask)|((y<<2)&0xff00ff00u);
}
static void resample91(unsigned char *out,unsigned pitch,const unsigned char *in,
                       unsigned stride,unsigned w,unsigned h,int portrait){
    /* At most 512 source columns. Keep intermediate samples in CPU RAM. */
    static uint32_t line[3][3*512];
    uint32_t *prev=line[0],*now=line[1],*next=line[2];
    for(unsigned y=0;y<=h;y++){
        if(y<h){
            const uint32_t *c=(const uint32_t *)(in+y*stride);
            for(unsigned x=0;x<w;x++){
                uint32_t *t=next+3*x;
                uint32_t l=x?c[x-1]:c[x],v=c[x],r=x+1<w?c[x+1]:c[x];
                if(y && y+1<h && (v>>24)==255){
                    uint32_t a=(c-stride/4)[x],b=(c+stride/4)[x];
                    if((v!=l || v!=r || v!=a || v!=b) && (a&b&l&r)>=0xff000000u)
                        v=winner_ink88(v,l,r,a,b);
                }
                phases91(l,v,r,t,t+1,t+2,0,portrait);
            }
        }
        if(y){
            const uint32_t *a=y==1?now:prev,*b=y==h?now:next;
            uint32_t *up=(uint32_t *)(out+3*(y-1)*pitch),*mid=up+pitch/4,*dn=mid+pitch/4;
            for(unsigned x=0;x<3*w;x++)phases91(a[x],now[x],b[x],up+x,mid+x,dn+x,1,portrait);
        }
        uint32_t *old=prev;prev=now;now=next;next=old;
    }
}

static void portrait91(unsigned char *out,unsigned pitch,const unsigned char *in,
                       unsigned stride,unsigned w,unsigned h){
    resample91(out,pitch,in,stride,w,h,1);
}

/* White coverage only. Keep fully transparent regions white under alpha.
 * Each source row contributes to both output rows, never alternating lines. */
/* Use scalar stores for the fully transparent pair. Some ARM interpreters
   expand NEON VMOV.I32 #0x00ffffff to opaque white. */
#if defined(__arm__) && defined(__GNUC__) && !defined(__clang__)
__attribute__((optimize("no-tree-slp-vectorize")))
#endif
static void ink91(void *out,unsigned pitch,const unsigned char *src,unsigned stride,
                  unsigned w,unsigned h){
    for(unsigned y=0;y<h;y++){
        const uint32_t *p=(const uint32_t *)(src+y*stride);
        const uint32_t *u=y?p-stride/4:p,*d=y+1<h?p+stride/4:p;
        uint32_t *t=(uint32_t *)((unsigned char *)out+2*y*pitch),*b=t+pitch/4;
        for(unsigned x=0;x<w;x++,t+=2,b+=2){
            int a=p[x]>>24;
            if(!a){t[0]=t[1]=b[0]=b[1]=0xffffff;continue;}
            int gx=((int)(p[x+1<w?x+1:x]>>24)-(int)(p[x?x-1:x]>>24))/8;
            int gy=((int)(d[x]>>24)-(int)(u[x]>>24))/8;
            a+=(a*(255-a)+512)>>10;
            t[0]=coverage88(0xffffff,a-gx-gy);
            t[1]=coverage88(0xffffff,a+gx-gy);
            b[0]=coverage88(0xffffff,a-gx+gy);
            b[1]=coverage88(0xffffff,a+gx+gy);
        }
    }
}
