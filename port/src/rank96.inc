/* Scene 11 builds two 512-square layers at 004BA620. 004BB24F..004BB5B6
 * first fills the noise target and the portrait target, then erases
 * alpha outside the character silhouette with RANK_NOISE_Mxx.
 * Its white background is outside the silhouette. Drawing the mask as
 * ordinary black pixels hides the portrait and the background below it.
 */
static d9_tex *rankTexture96(X86Guest *g,unsigned address,int target){
    uint32_t h=RD32(g,address);
    if(!h || !mb_span(g,h,4))return NULL;
    uint32_t obj=RD32(g,h);
    if(!obj || !mb_span(g,obj,16))return NULL;
    uint32_t va=RD32(g,obj+8);
    d9_tex *t=tex_find(va);
    if(!t || t->va!=va || t->w!=512 || t->h!=512 ||
       (target && tex_find(RD32(g,obj+12))!=t))return NULL;
    return t;
}
static int rankLayer96(X86Guest *g,unsigned rt,unsigned tex){
    d9_tex *dst=tex_find(rt);
    if(!dst || dst->w!=512 || dst->h!=512 ||
       (rankTexture96(g,0x767234,1)!=dst && rankTexture96(g,0x767238,1)!=dst))return 0;
    d9_tex *src=tex_find(tex);
    if(!src || src->w!=512 || src->h!=512 || src==dst)return 1;
    if(src==rankTexture96(g,0x76722c,0)){
        /* Linear final re-sampling, retaining the native 1:1 source. */
        detail_mark64(src->va,4);
    }else if(src==rankTexture96(g,0x767230,0)){
        /* 004C8A55 requests A8. These PNGs are opaque grey, but the
         * generic decoder returns BGRA. Restore the mask once in the
         * decoded texture, never in its PNG or a shared texture cache.
         * tex_release clears the marker when this slot is recycled. */
        unsigned slot=(unsigned)(src-g_tex);
        if(mb_detail64[slot]!=4 && src->pix_va && src->pitch==512*4){
            unsigned char *p=mb_span(g,src->pix_va,512*512*4);
            if(p){
                unsigned i;
                for(i=0;i<512*512*4;i+=4)
                    if(p[i+3]!=255 || p[i]!=p[i+1] || p[i]!=p[i+2])break;
                if(i==512*512*4){
                    for(i=0;i<512*512*4;i+=4)p[i+3]=p[i];
                    mb_gpu_dirty(slot);
                }
                mb_detail64[slot]=4;
            }
        }
    }
    return 1;
}
