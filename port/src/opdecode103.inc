/* Small video-only MPEG-1 hooks. The PLM bit reader still owns refills,
 * short input, long VLC words and every non-AACC stream. No second buffer. */
static inline int active103(plm_video_t *v){
    return (v->width==448 || v->width==592) && v->height==336;
}
static inline int16_t vlc103(plm_video_t *v,const plm_vlc_t *t){
    plm_buffer_t *b=v->buffer;
    size_t pos=b->bit_index, at=pos>>3;
    if(active103(v) && at+3<=b->length){
        const uint8_t *p=b->bytes+at;
        unsigned window=((unsigned)p[0]<<24 | (unsigned)p[1]<<16 | (unsigned)p[2]<<8)<<(pos&7);
        int next=0;
        for(unsigned n=1;n<=16;n++){
            plm_vlc_t val=t[next+(window>>31)];
            if(val.index<=0){
                b->bit_index=pos+n;
                return val.value;
            }
            next=val.index; window<<=1;
        }
    }
    return plm_buffer_read_vlc(b,t);
}
/* Build the prefix from the same decoder tree when this movie opens.
 * Only the single decoder thread owns this table. Zero is a slow path. */
static uint32_t op_prefix103[256];
static void prefix103(void){
    for(unsigned i=0;i<256;i++){
        int next=0;
        for(int n=1;n<=8;n++){
            plm_vlc_uint_t code=PLM_VIDEO_DCT_COEFF[next+((i>>(8-n))&1)];
            if(code.index<=0){
                op_prefix103[i]=((uint32_t)code.value<<8)|n;
                break;
            }
            next=code.index;
        }
    }
}
static inline uint16_t coeff103(plm_video_t *v){
    plm_buffer_t *b=v->buffer;
    size_t bit=b->bit_index, at=bit>>3;
    if(active103(v) && at+2<=b->length){
        const uint8_t *p=b->bytes+at;
        unsigned win=(p[0]<<8)|p[1];
        unsigned code=op_prefix103[(win>>(8-(bit&7)))&255];
        if(code){b->bit_index=bit+(code&255);return code>>8;}
    }
    return plm_buffer_read_vlc_uint(b,PLM_VIDEO_DCT_COEFF);
}

#ifdef __ARM_NEON
/* Rounded half-pels. The two-axis case needs a single rounding step. */
static inline uint8x8_t avg4_103(uint8x8_t a,uint8x8_t b,uint8x8_t c,uint8x8_t d){
    return vrshrn_n_u16(vaddq_u16(vaddl_u8(a,b),vaddl_u8(c,d)),2);
}
static inline void motion103(const uint8_t *src,uint8_t *dst,unsigned pitch,unsigned n,int x,int y){
    const unsigned step=y?pitch:1;
    for(unsigned j=0;j<n;j++){
        if(x && y){
            for(unsigned k=0;k<n;k+=8){
                const uint8_t *p=src+k;
                vst1_u8(dst+k,avg4_103(vld1_u8(p),vld1_u8(p+1),vld1_u8(p+pitch),vld1_u8(p+pitch+1)));
            }
        }else if(n==16){
            uint8x16_t a=vld1q_u8(src);
            vst1q_u8(dst,x||y?vrhaddq_u8(a,vld1q_u8(src+step)):a);
        }else{
            uint8x8_t a=vld1_u8(src);
            vst1_u8(dst,x||y?vrhadd_u8(a,vld1_u8(src+step)):a);
        }
        if(j+1<n){src+=pitch;dst+=pitch;}
    }
}
static inline void block103(uint8_t *d,int pitch,int *s,int dc,int intra){
    int16x8_t value=vdupq_n_s16(0);
    if(dc){
        value=vdupq_n_s16((s[0]+128)>>8);
        s[0]=0;
    }else plm_video_idct(s);
    for(unsigned y=0;y<8;y++){
        if(!dc){
            value=vcombine_s16(vqmovn_s32(vld1q_s32(s)),vqmovn_s32(vld1q_s32(s+4)));
            vst1q_s32(s,vdupq_n_s32(0));vst1q_s32(s+4,vdupq_n_s32(0));s+=8;
        }
        int16x8_t pixels=intra?value:vqaddq_s16(value,vreinterpretq_s16_u16(vmovl_u8(vld1_u8(d))));
        vst1_u8(d,vqmovun_s16(pixels));if(y!=7)d+=pitch;
    }
}
#endif
