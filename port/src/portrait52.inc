/* Only for PNG portrait fallback. Host malloc can be fragmented after
 * a long arcade route. A USER block is owned by its texture slot and is
 * released by the last reference, including cancellation during a swap. */
#if defined(__vita__)
#include <psp2/kernel/sysmem.h>
#endif
static int portrait_blocks52[D9_TEX_MAX];
static void portrait_free52(void *p,int block){
#if defined(__vita__) || defined(MB_PORTRAIT_TEST)
    if(block>0){sceKernelFreeMemBlock(block);return;}
#endif
    free(p);
}
static int portrait_png52(const unsigned char *data,unsigned n,unsigned char **pixels,
                          int *width,int *height,int *block){
    extern int png_decode(const unsigned char *,size_t,unsigned char **,int *,int *);
    if(png_decode(data,n,pixels,width,height))return 1;
#if defined(__vita__) || defined(MB_PORTRAIT_TEST)
    /* All stock CSEL_C and WIN_CHARA PNGs are 8-bit RGBA. No second
       image, IDAT realloc, or heap-backed pixel buffer on this path. */
    if(n<33 || n>(2u<<20) || data[24]!=8 || data[25]!=6 || data[16] || data[17] ||
       data[20] || data[21])return 0;
    unsigned w=data[18]*256u+data[19],h=data[22]*256u+data[23];
    if(!w || w>1024 || !h || h>1024)return 0;
    unsigned bytes=(n+(4*w+1)*h+4095u)&~4095u;
    int uid=sceKernelAllocMemBlock("MBA_portrait",SCE_KERNEL_MEMBLOCK_TYPE_USER_RW,bytes,NULL);
    if(uid<=0)return 0;
    extern int mb_png_area52(const unsigned char *,size_t,unsigned char *,size_t,int *,int *);
    void *buf=NULL;
    if(sceKernelGetMemBlockBase(uid,&buf)<0 || !buf ||
       !mb_png_area52(data,n,buf,bytes,width,height) ||
       (unsigned)*width!=w || (unsigned)*height!=h){
        sceKernelFreeMemBlock(uid);return 0;
    }
    *pixels=buf;*block=uid;return 1;
#else
    return 0;
#endif
}
