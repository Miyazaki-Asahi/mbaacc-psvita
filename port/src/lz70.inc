/* Source and output are distinct; 'back' is a validated distance into
   the current output. Short copies stay inside both spans. Repeated
   patterns use forward 8-byte steps so an overlapping LZ4 match is never
   passed to memcpy. No extra padding or speculative read past the block. */
#ifndef MB_LZ_COPY70
#define MB_LZ_COPY70
static inline void lz_literal70(unsigned char *dst,const unsigned char *src,unsigned n,
                                unsigned avail,unsigned room){
    if(n<=16 && avail>=16 && room>=16){memcpy(dst,src,16);return;}
    if(n<=32 && n>=16){
        memcpy(dst,src,16);
        memcpy(dst+n-16,src+n-16,16);
        return;
    }
    memcpy(dst,src,n);
}
static inline void lz_match70(unsigned char *dst,unsigned back,unsigned n,unsigned room){
    const unsigned char *src=dst-back;
    if(back>=8 && n<=16 && room>=16){
        memcpy(dst,src,8);
        if(n>8)memcpy(dst+8,src+8,8);
        return;
    }
    if(back==1){
        unsigned char c=*src;
        if(n<=16 && room>=16)memset(dst,c,16);
        else if(n>=16 && n<=32){memset(dst,c,16);memset(dst+n-16,c,16);}
        else memset(dst,c,n);
        return;
    }
    if(back>=n && n>32){memcpy(dst,src,n);return;}
    if(back<8){
        /* Repeat whole periods until the distance permits word copies. */
        unsigned seed=back;
        while(seed<8)seed+=back;
        if(n<=seed){while(n--)*dst++=*src++;return;}
        for(unsigned i=0;i<seed;i++)dst[i]=src[i];
        dst+=seed;n-=seed;
        src=dst-seed;
    }
    while(n>=8){memcpy(dst,src,8);dst+=8;src+=8;n-=8;}
    if(n>=4){memcpy(dst,src,4);dst+=4;src+=4;n-=4;}
    if(n>=2){memcpy(dst,src,2);dst+=2;src+=2;n-=2;}
    if(n)*dst=*src;
}
#endif
