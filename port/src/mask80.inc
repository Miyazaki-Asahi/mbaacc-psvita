/* SH_CHARA.CFX (ps_2_0 at +0x2a8, edge at +0xc6c) emits fEdgeColor
 * only if center alpha is zero and exactly one of +/-X, +/-Y is occupied.
 * Do not paint blue/yellow into seams or concave corners of the source.
 * All other texels remain with the base fighter pass.
 * Read each texel once in scanline order, never sample the next row
 * across a boundary. GXM takes a single U8 coverage texture per pose. */
#if defined(__vita__) && defined(__arm__)
#if defined(__ARM_NEON)
#include <arm_neon.h>
#endif
/* One mask pixel has precisely two possible values. Cache one bit per
 * texel; generate the first GXM upload directly from the same registers
 * so a cold pose never needs to be read back from mapped GPU memory. */
static const unsigned char bits86[8]={1,2,4,8,16,32,64,128};
static void unpack86(unsigned char *out,const unsigned char *packed,unsigned n){
#if defined(__ARM_NEON)
    const uint8x8_t bits=vld1_u8(bits86);
    /* A cache hit needs one eight-byte load per 64 coverage pixels.
       Duplicate lanes locally instead of eight dependent memory reads. */
    for(;n>=8;n-=8,packed+=8,out+=64){
        uint8x8_t b=vld1_u8(packed);
        #pragma GCC unroll 4
        for(int i=0;i<8;i+=2){
            uint8x8_t lo=vtst_u8(vdup_lane_u8(b,i),bits);
            uint8x8_t hi=vtst_u8(vdup_lane_u8(b,i+1),bits);
            vst1q_u8(out+8*i,vcombine_u8(lo,hi));
        }
    }
    for(;n>=4;n-=4,packed+=4,out+=32){
        uint8x8_t a=vtst_u8(vld1_dup_u8(packed),bits);
        uint8x8_t b=vtst_u8(vld1_dup_u8(packed+1),bits);
        uint8x8_t c=vtst_u8(vld1_dup_u8(packed+2),bits);
        uint8x8_t d=vtst_u8(vld1_dup_u8(packed+3),bits);
        vst1q_u8(out,vcombine_u8(a,b));
        vst1q_u8(out+16,vcombine_u8(c,d));
    }
#endif
    for(;n;--n,packed++,out+=8){
        for(unsigned i=0;i<8;i++)out[i]=(*packed&bits86[i])?255:0;
    }
}
#if defined(__ARM_NEON)
static inline uint8x8_t cover121(uint8x8_t l,uint8x8_t r,uint8x8_t a,uint8x8_t b,uint8x8_t m){
    uint8x8_t n=vadd_u8(vadd_u8(l,r),vadd_u8(a,b));
    return vbic_u8(vceq_u8(n,vdup_n_u8(255)),m);
}
static inline void alpha121(unsigned char *row,const unsigned char *src){
    uint8x8_t x=vld4_u8(src).val[3],y=vld4_u8(src+32).val[3];
    vst1q_u8(row,vcombine_u8(vtst_u8(x,x),vtst_u8(y,y)));
}
#endif
static void mask80(unsigned char *out,const unsigned char *src,unsigned w,unsigned h,unsigned char *packed){
    const unsigned step=(w+7u)&~7u;
    unsigned char rows[3][1040] __attribute__((aligned(16)));
    unsigned char *up=rows[0]+8,*mid=rows[1]+8,*dn=rows[2]+8;
    memset(up-1,0,step+2);
    for(unsigned y=0;y<=h;y++){
        unsigned x=0;
        if(y<h){
#if defined(__ARM_NEON)
            for(;x+16<=w;x+=16)
                alpha121(dn+x,src+4*x);
            for(;x+8<=w;x+=8){
                uint8x8_t alpha=vld4_u8(src+4*x).val[3];
                vst1_u8(dn+x,vcgt_u8(alpha,vdup_n_u8(0)));
            }
#endif
            for(;x<w;x++)dn[x]=src[4*x+3]?255:0;
            src+=4*step;
        }
        dn[-1]=0;memset(dn+x,0,step+1-x);
        if(y){
            x=0;
#if defined(__ARM_NEON)
            for(;x+16<=w;x+=16){
                uint8x16_t l=vld1q_u8(mid+x-1),r=vld1q_u8(mid+x+1);
                uint8x16_t m=vld1q_u8(mid+x),a=vld1q_u8(up+x),b=vld1q_u8(dn+x);
                uint8x8_t lo=cover121(vget_low_u8(l),vget_low_u8(r),vget_low_u8(a),vget_low_u8(b),vget_low_u8(m));
                uint8x8_t hi=cover121(vget_high_u8(l),vget_high_u8(r),vget_high_u8(a),vget_high_u8(b),vget_high_u8(m));
                vst1q_u8(out+x,vcombine_u8(lo,hi));
                uint8x8_t mask=vld1_u8(bits86);
                uint8x8_t flags=vpadd_u8(vand_u8(lo,mask),vand_u8(hi,mask));
                flags=vpadd_u8(flags,flags);
                flags=vpadd_u8(flags,flags);
                vst1_lane_u8(packed++,flags,0);
                vst1_lane_u8(packed++,flags,1);
            }
            for(;x+8<=w;x+=8){
                /* Wrapping byte add of 0xff flags gives 0xff iff one hit. */
                uint8x8_t vx=vadd_u8(vld1_u8(mid+x-1),vld1_u8(mid+x+1));
                uint8x8_t vy=vadd_u8(vld1_u8(up+x),vld1_u8(dn+x));
                uint8x8_t edge=vceq_u8(vadd_u8(vx,vy),vdup_n_u8(255));
                uint8x8_t coverage=vbic_u8(edge,vld1_u8(mid+x));
                vst1_u8(out+x,coverage);
                uint8x8_t flags=vand_u8(coverage,vld1_u8(bits86));
                flags=vpadd_u8(flags,flags);
                flags=vpadd_u8(flags,flags);
                flags=vpadd_u8(flags,flags);
                vst1_lane_u8(packed++,flags,0);
            }
#endif
            for(;x<w;){
                unsigned flags=0;
                for(unsigned k=0;k<8 && x<w;k++,x++){
                    int n=mid[(int)x-1]+mid[x+1]+up[x]+dn[x];
                    unsigned char coverage=!mid[x] && n==255 ? 255 : 0;
                    flags|=coverage&bits86[k];
                    out[x]=coverage;
                }
                *packed++=(unsigned char)flags;
            }
            if(w!=step)memset(out+w,0,step-w);
            out+=step;
        }
        /* The first rotation needs a zero predecessor, not row data. */
        unsigned char *tmp=up;
        if(!y){tmp=mid;mid=dn;dn=tmp;}
        else {up=mid;mid=dn;dn=tmp;}
    }
}

/* PC 00406E26/00406E40 divides fTexelN by the actor transform before
   passing fTexelX to SH_CHARA.CFX. A 64x128 idle cel is regularly drawn
   at 128x256. At 2x the four samples therefore move half a source
   texel. Each transparent quadrant sees just two adjacent neighbours.
   XOR implements the shader's exactly-one test on that finer grid.
   Never enlarge RGBA or sample adjacent poses. */
#if defined(__ARM_NEON)
/* Four source pixels produce one cached byte. Interleave their two
   flags only at the destination. Packed rows may be byte-aligned. */
static inline uint8x16_t xor121(uint8x16_t l,uint8x16_t a,uint8x16_t m){
    uint8x8_t lo=vbic_u8(veor_u8(vget_low_u8(l),vget_low_u8(a)),vget_low_u8(m));
    uint8x8_t hi=vbic_u8(veor_u8(vget_high_u8(l),vget_high_u8(a)),vget_high_u8(m));
    return vcombine_u8(lo,hi);
}
static inline void pairs121(unsigned char *out,unsigned char *bits,
                            uint8x16_t l,uint8x16_t r){
    const uint8x8_t even=vreinterpret_u8_u32(vdup_n_u32(0x40100401));
    const uint8x8_t odd=vreinterpret_u8_u32(vdup_n_u32(0x80200802));
    uint8x8_t z0=vorr_u8(vand_u8(vget_low_u8(l),even),vand_u8(vget_low_u8(r),odd));
    uint8x8_t z1=vorr_u8(vand_u8(vget_high_u8(l),even),vand_u8(vget_high_u8(r),odd));
    uint8x8_t p=vpadd_u8(z0,z1);
    p=vpadd_u8(p,p);
    uint8x8x2_t pair={{vget_low_u8(l),vget_low_u8(r)}};
    vst2_u8(out,pair);
    pair.val[0]=vget_high_u8(l);pair.val[1]=vget_high_u8(r);
    vst2_u8(out+16,pair);
    vst1_lane_u8(bits,p,0);
    vst1_lane_u8(bits+1,p,1);
    vst1_lane_u8(bits+2,p,2);
    vst1_lane_u8(bits+3,p,3);
}
static inline void pairs88(unsigned char *out,unsigned char *bits,
                           uint8x8_t l,uint8x8_t r){
    uint8x8x2_t z=vzip_u8(l,r);
    vst1q_u8(out,vcombine_u8(z.val[0],z.val[1]));
    uint8x8_t mask=vld1_u8(bits86);
    uint8x8_t packed=vpadd_u8(vand_u8(z.val[0],mask),vand_u8(z.val[1],mask));
    packed=vpadd_u8(packed,packed);
    packed=vpadd_u8(packed,packed);
    vst1_lane_u8(bits,packed,0);
    vst1_lane_u8(bits+1,packed,1);
}
#endif
static __attribute__((noinline,noclone)) void half_mask88(unsigned char *out,
    const unsigned char *src,unsigned w,unsigned h,unsigned char *packed){
    /* This path is restricted to aligned CG sheet widths <= 512. */
    unsigned char rows[3][528] __attribute__((aligned(16)));
    unsigned char *up=rows[0]+8,*mid=rows[1]+8,*dn=rows[2]+8;
    memset(up,0,w);
    for(unsigned y=0;y<=h;y++){
        dn[-1]=dn[w]=0;
        if(y<h){
#if defined(__ARM_NEON)
            unsigned x=0;
            for(;x+16<=w;x+=16)
                alpha121(dn+x,src+4*x);
            for(;x<w;x+=8)
                vst1_u8(dn+x,vcgt_u8(vld4_u8(src+4*x).val[3],vdup_n_u8(0)));
#else
            for(unsigned x=0;x<w;x++)dn[x]=src[x*4+3]?255:0;
#endif
            src+=4*w;
        }else memset(dn,0,w);
        if(y){
            unsigned x=0;
#if defined(__ARM_NEON)
            for(;x+16<=w;x+=16){
                uint8x16_t l=vld1q_u8(mid+x-1),r=vld1q_u8(mid+x+1);
                uint8x16_t m=vld1q_u8(mid+x),a=vld1q_u8(up+x),b=vld1q_u8(dn+x);
                pairs121(out+x*2,packed+x/4,
                         xor121(l,a,m),xor121(r,a,m));
                pairs121(out+2*w+x*2,packed+w/4+x/4,
                         xor121(l,b,m),xor121(r,b,m));
            }
#endif
            for(;x<w;x+=8){
#if defined(__ARM_NEON)
                uint8x8_t l=vld1_u8(mid+x-1),r=vld1_u8(mid+x+1);
                uint8x8_t m=vld1_u8(mid+x),a=vld1_u8(up+x),b=vld1_u8(dn+x);
                pairs88(out+x*2,packed+x/4,
                        vbic_u8(veor_u8(l,a),m),vbic_u8(veor_u8(r,a),m));
                pairs88(out+2*w+x*2,packed+w/4+x/4,
                        vbic_u8(veor_u8(l,b),m),vbic_u8(veor_u8(r,b),m));
#else
                for(unsigned i=0;i<2;i++){
                    unsigned n=0;
                    for(unsigned j=0;j<16;j++){
                        unsigned k=x+j/2;
                        unsigned char hit=!mid[k] && (mid[(int)k+((j&1)?1:-1)]^(i?dn:up)[k])?255:0;
                        out[i*2*w+x*2+j]=hit;
                        n|=(hit&1)<<j;
                    }
                    packed[i*w/4+x/4]=(unsigned char)n;
                    packed[i*w/4+x/4+1]=(unsigned char)(n>>8);
                }
#endif
            }
            out+=4*w;packed+=w/2;
            unsigned char *tmp=up;up=mid;mid=dn;dn=tmp;
        }else{unsigned char *tmp=mid;mid=dn;dn=tmp;}
    }
}

/* Two simultaneous dashes can keep 24 poses alive. The same 192 KiB CPU
 * ring covers 24 padded 256x256 silhouettes or one full 1024x1024 sheet.
 * GPU pointers are valid only for their own pool epoch. */
enum { CACHE_POSES85=48 };
typedef struct {
    int id;
    unsigned epoch,target,used,start,bytes,wide;
    unsigned char *live;
} Coverage80;
static Coverage80 masks80[CACHE_POSES85];
static unsigned char ink85[3u*65536u] __attribute__((aligned(16)));
static unsigned cursor85,stamp80;

/* All uploads finish before drawing starts. For large poses that would
 * exhaust the 1 MiB vertex pool, use only untouched CDRAM above the arena
 * high water mark. This space excludes the CG loan. Never recycle it on
 * a target switch: preceding scenes may still be consuming their lists.
 * mb_gpu_prepare fences every previous draw before advancing pass. */
static unsigned char *reserve_mask85(unsigned bytes){
    unsigned free85=vita2d_pool_free_space();
    if(free85<512u*1024u)return NULL;
    if(bytes<=free85-512u*1024u){
        unsigned char *p=vita2d_pool_memalign(bytes,16);
        if(p)return p;
    }
    static unsigned inside85,allocated85;
    if(inside85!=pass){inside85=pass;allocated85=0;}
    unsigned need=(bytes+255u)&~255u;
    if(capacity<allocated85 || capacity-allocated85<need ||
       capacity-allocated85-need<extent58)return NULL;
    allocated85+=need;
    return arena+capacity-allocated85;
}

/* Do not read a freshly uploaded sprite back from CDRAM. Reuse
   the current, checked source for straight uploads only. Background,
   transformed and stride-converted textures retain the arena path. */
static inline const unsigned char *pixels88(int id,Cached *item){
#ifdef CPU_STAGED88
    if(linearSource88[id] && item->stamp==pass && item->pixels)
        return item->pixels;
#endif
    return arena+item->offset;
}
static unsigned char *mask_cache88(int id,Cached *item,unsigned wide){
    unsigned bytes=(((item->width+7u)&~7u)*item->height)<<(wide*2);
    Coverage80 *hit=NULL,*slot=masks80;
    for(unsigned i=0;i<CACHE_POSES85;i++){
        Coverage80 *r=masks80+i;
        if(r->used && r->id==id && r->wide==wide && r->epoch==spriteEpoch80[id]){
            if(r->target==poolEpoch80)return r->live;
            hit=r;break;
        }
        if(r->used<slot->used)slot=r;
    }
    unsigned char *p=reserve_mask85(bytes);
    if(!p)return NULL;
    if(!hit){
        hit=slot;hit->id=id;hit->wide=wide;hit->epoch=spriteEpoch80[id];hit->bytes=0;
    }
    unsigned len=bytes/8;
    if(hit->bytes!=len){
        if(cursor85+len>sizeof ink85)cursor85=0;
        for(unsigned i=0;i<CACHE_POSES85;i++){
            Coverage80 *r=masks80+i;
            if(r->bytes && cursor85<r->start+r->bytes && r->start<cursor85+len)
                r->bytes=0;
        }
        hit->start=cursor85;hit->bytes=len;cursor85+=len;
        const unsigned char *pixels=pixels88(id,item);
        if(wide)half_mask88(p,pixels,item->width,item->height,ink85+hit->start);
        else mask80(p,pixels,item->width,item->height,ink85+hit->start);
    }else unpack86(p,ink85+hit->start,len);
    hit->target=poolEpoch80;hit->used=++stamp80;hit->live=p;
    return p;
}
static unsigned char *coverage80(int id,Cached *item){
    return mask_cache88(id,item,0);
}
#include "radial82.inc"
/* D3D's second vertex colour is added *after* texture modulation. A
   tint alone cannot turn a black hit sprite white. Emit one transient
   texture, never a second full quad: SRC_ALPHA and the original add /
   subtract operation must be applied exactly once. */
static void flash_pixels87(unsigned char *dst,const unsigned char *src,
                           unsigned pixels,unsigned tint,unsigned spec,int solid){
    /* GXM's linear stride is a multiple of eight pixels. Each output
       texel uses its original alpha, including transparent holes. */
#if defined(__ARM_NEON)
    if(solid){
        for(;pixels>=16;pixels-=16,dst+=16,src+=64)vst1q_u8(dst,vld4q_u8(src).val[3]);
        if(pixels)vst1_u8(dst,vld4_u8(src).val[3]);
        return;
    }
    /* The entire pose has the same diffuse color. Select once, then
       process each complete eight-pixel row block without a per-pair
       conditional. Saturating addition leaves alpha intact (spec A=0). */
    uint8x8_t plus=vreinterpret_u8_u32(vdup_n_u32(spec));
    if((tint&0xffffff)==0xffffff){
        for(;pixels;pixels-=8,dst+=32,src+=32){
            #pragma GCC unroll 2
            for(unsigned j=0;j<32;j+=16){
                uint8x16_t rgba=vld1q_u8(src+j);
                uint8x8_t lo=vqadd_u8(vget_low_u8(rgba),plus),hi=vqadd_u8(vget_high_u8(rgba),plus);
                vst1q_u8(dst+j,vcombine_u8(lo,hi));
            }
        }
        return;
    }
    uint8x8_t mul=vreinterpret_u8_u32(vdup_n_u32(tint|0xff000000u));
    for(;pixels;pixels-=8,dst+=32,src+=32){
        #pragma GCC unroll 2
        for(unsigned j=0;j<32;j+=16){
            uint8x16_t rgba=vld1q_u8(src+j);
            uint16x8_t lo=vmull_u8(vget_low_u8(rgba),mul);
            uint16x8_t hi=vmull_u8(vget_high_u8(rgba),mul);
            uint8x8_t a=vraddhn_u16(lo,vrshrq_n_u16(lo,8));
            uint8x8_t b=vraddhn_u16(hi,vrshrq_n_u16(hi,8));
            vst1q_u8(dst+j,vcombine_u8(vqadd_u8(a,plus),vqadd_u8(b,plus)));
        }
    }
#else
    for(;pixels;--pixels,src+=4){
        if(!solid)for(unsigned c=0;c<3;c++){
            unsigned v=(src[c]*((tint>>(8*c))&255u)+127)/255+((spec>>(8*c))&255u);
            *dst++=v>255?255:v;
        }
        *dst++=src[3];
    }
#endif
}
typedef struct {
    unsigned id,epoch,target,tint,spec;
    vita2d_texture tex;
} Flash87;
static vita2d_texture *flash87(int id,unsigned spec,unsigned *color){
    Cached *t=cache+id;
    unsigned w=t->width,h=t->height;
    if(!w || !h || w>1024 || h>1024 || t->stamp!=pass || from_bg47[id] ||
       (spec>>24) || (alpha_mode34!=0 && alpha_mode34!=1 &&
        alpha_mode34!=3 && alpha_mode34!=5))return &t->tex;
    unsigned pixels=((w+7)&~7u)*h;
    unsigned tint=*color&0xffffff;
    int solid=!tint || spec==0xffffff;
    unsigned bytes=solid?pixels:pixels*4;
    /* Preserve the vertex reserve and leave the underlying cache
       untouched under memory pressure or on unsupported formats. */
    if(bytes>256u*1024u || t->bytes<pixels*4)return &t->tex;
    static Flash87 recent[4];
    static unsigned next;
    Flash87 *f=NULL;
    for(unsigned i=0;i<4;i++){
        Flash87 *r=recent+i;
        if(r->id==(unsigned)id && r->epoch==spriteEpoch80[id] &&
           r->target==poolEpoch80 && r->spec==spec && r->tint==tint){f=r;break;}
    }
    if(!f){
        unsigned char *p=reserve_mask85(bytes);
        if(!p)return &t->tex;
        f=recent+(next++&3);
        f->spec=0;
        if(sceGxmTextureInitLinear(&f->tex.gxm_tex,p,solid?SCE_GXM_TEXTURE_FORMAT_U8_R111:
            SCE_GXM_TEXTURE_FORMAT_A8R8G8B8,w,h,1)<0)return &t->tex;
        sceGxmTextureSetUAddrMode(&f->tex.gxm_tex,SCE_GXM_TEXTURE_ADDR_CLAMP);
        sceGxmTextureSetVAddrMode(&f->tex.gxm_tex,SCE_GXM_TEXTURE_ADDR_CLAMP);
        vita2d_texture_set_filters(&f->tex,SCE_GXM_TEXTURE_FILTER_POINT,SCE_GXM_TEXTURE_FILTER_POINT);
        flash_pixels87(p,pixels88(id,t),pixels,tint,spec,solid);
        f->id=id;f->epoch=spriteEpoch80[id];f->target=poolEpoch80;
        f->tint=tint;f->spec=spec;
    }
    *color=(*color&0xff000000u)|(solid?spec:0xffffffu);
    return &f->tex;
}

static void masked_pose81(int id,const D9Vertex *q,unsigned ink,int heat){
    if((unsigned)id>=NSLOTS-2 || alpha_mode34==4)return;
    Cached *t=cache+id;
    if(t->stamp!=pass || !t->width || !t->height || t->width>1024 || t->height>1024 ||
       !t->bytes || t->bytes<4u*((t->width+7)&~7u)*t->height || from_bg47[id])return;
    int off=current_surface>=0 && !heatCapture82;
    const View116 *port=&views116[current_surface<0?full116:0];
    float sx=off?960.f/surfaces[current_surface].w:port->sx;
    float sy=off?544.f/surfaces[current_surface].h:port->sy;
    float ox=off?0.f:port->x;
    float oy=0.f;
    if(full116){
        if(stageLayer117(id))fit117(id,q,1,&sx,&sy,&ox,&oy);
        else if(off && final117())terminalFit117(&sx,&sy,&ox);
    }
    (void)heat;
    /* Multiple trail ages sample the same actor sheet. A texture
       descriptor contains the sampler and a pointer, never the tint.
       Reuse only within this pool generation and this source upload. */
    static struct {
        vita2d_texture tex;
        int id;
        unsigned generation,source,wide;
        const unsigned char *coverage;
    } binding87;
    /* A transform may be mirrored and the first UV includes the
       PC quarter-texel bias. Compare magnitudes on both axes. */
    unsigned wide=t->width<=512 && t->height<=512 && !(t->width&7) &&
        __builtin_fabsf(q[1].x-q[0].x)>=1.6f*t->width*__builtin_fabsf(q[1].u-q[0].u) &&
        __builtin_fabsf(q[2].y-q[0].y)>=1.6f*t->height*__builtin_fabsf(q[2].v-q[0].v);
    vita2d_texture *bound=&binding87.tex;
    if(binding87.generation!=poolEpoch80 || binding87.source!=spriteEpoch80[id] ||
       binding87.id!=id || binding87.wide!=wide || !binding87.coverage){
        unsigned char *mask=wide?mask_cache88(id,t,1):NULL;
        if(!mask){wide=0;mask=coverage80(id,t);}
        if(!mask)return;
        binding87.wide=wide;
        binding87.coverage=NULL;
        memset(bound,0,sizeof *bound);
        if(sceGxmTextureInitLinear(&bound->gxm_tex,mask,SCE_GXM_TEXTURE_FORMAT_U8_R111,t->width<<wide,t->height<<wide,1)<0 &&
           sceGxmTextureInitLinear(&bound->gxm_tex,mask,SCE_GXM_TEXTURE_FORMAT_U8_RRRR,t->width<<wide,t->height<<wide,1)<0)return;
        sceGxmTextureSetUAddrMode(&bound->gxm_tex,SCE_GXM_TEXTURE_ADDR_CLAMP);
        sceGxmTextureSetVAddrMode(&bound->gxm_tex,SCE_GXM_TEXTURE_ADDR_CLAMP);
        vita2d_texture_set_filters(bound,SCE_GXM_TEXTURE_FILTER_POINT,SCE_GXM_TEXTURE_FILTER_POINT);
        binding87.id=id;binding87.generation=poolEpoch80;
        binding87.source=spriteEpoch80[id];binding87.coverage=mask;
    }
    vita2d_texture_vertex *p=vita2d_pool_memalign(6*sizeof(*p),8);
    if(!p)return;
    /* Match the actor's two triangles, including flipped and skewed UVs.
       Transform the shared corners only once, as mb_gpu_draw does. */
    #define EDGE85(k) (vita2d_texture_vertex){ox+sx*q[k].x,oy+sy*q[k].y,.5f,q[k].u,q[k].v}
    p[0]=EDGE85(0);p[1]=p[4]=EDGE85(1);p[2]=p[3]=EDGE85(2);p[5]=EDGE85(3);
    #undef EDGE85
    vita2d_draw_array_textured(bound,SCE_GXM_PRIMITIVE_TRIANGLES,p,6,abgr(ink));
}
/* A character can be submitted inside an additive pass (ghosts).
   vita2d's built-in ONE,ONE preset ignores the opacity of both the
   mask and the ray vertices. The normal mb_gpu_draw override does not
   extend to these calls. Cover every return path, including pool/texture
   failures, without changing the guest blend cache or the next strip. */
void mb_draw_mask80(int id,const D9Vertex *q,unsigned ink,int heat){
    if(alpha_mode34!=1){
        masked_pose81(id,q,ink,heat);
        return;
    }
    SceGxmFragmentProgram *color=_vita2d_colorFragmentProgram;
    SceGxmFragmentProgram *texture=_vita2d_textureFragmentProgram;
    SceGxmFragmentProgram *tint=_vita2d_textureTintFragmentProgram;
    if(add_ready38==3){
        _vita2d_colorFragmentProgram=add38[0];
        _vita2d_textureFragmentProgram=add38[1];
        _vita2d_textureTintFragmentProgram=add38[2];
    }else{
        vita2d_set_blend_mode_add(0);
    }
    masked_pose81(id,q,ink,heat);
    _vita2d_colorFragmentProgram=color;
    _vita2d_textureFragmentProgram=texture;
    _vita2d_textureTintFragmentProgram=tint;
}
#endif
