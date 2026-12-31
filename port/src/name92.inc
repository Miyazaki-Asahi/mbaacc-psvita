/* The PC planes contain a literal '=' between ARCUEID and BRUNESTUD.
 * Correct only the supplied artwork, at decode time, before GPU caching.
 * Names are unavailable here and D3DX lengths can include heap padding.
 * Identify a sheet by its dimensions and 256 encoded bytes (PNG tail
 * including the IDAT CRC, or blocks in the relevant DDS/BMP text row).
 * There is no processing on the draw path. */
enum plate92 {
    SELECT_L92, SELECT_R92, FACE_L92, FACE_R92, VS_BIG92, VS_SMALL92,
    RESULT92, RANK_SMALL92, RANK_BIG92, KO92, MAP_PLAYER92, VS_ZH92, MAP_EN92
};
static const struct {
    unsigned short w,h;
    unsigned size,start,key;
} plates92[]={
    {512,512,114856,114600,0x413bc248u}, /* CSEL_NAME01_0.PNG */
    {512,512,115358,115102,0xcb146d7au}, /* CSEL_NAME01_1.PNG */
    {256,128, 18425, 18169,0x4df04819u}, /* FACE01_00.PNG */
    {256,128, 18856, 18600,0x058765b3u}, /* FACE01_01.PNG */
    {512, 48,  4792,  4536,0xdfb2a445u}, /* VS_NAME00_01.PNG */
    {256, 32,  3933,  3677,0xc0900288u}, /* VS_NAME01_01.PNG */
    {256, 32,  8320,  3456,0x70afe020u}, /* WIN_NAME01.DDS */
    {512,512,262272, 17280,0x5e43f546u}, /* RANK_NAME01.DDS */
    {512,512,262272, 17280,0xc29b541au}, /* RANK_NAME00.DDS */
    {256, 24, 24632, 10560,0x4e694e39u}, /* KO_NAME01.BMP */
    {256, 32,  8320,  3456,0x0bc97ca7u}, /* MAP_PN0101.DDS */
    {512, 48,  5765,  5509,0xbc74f841u}, /* ZH_VS_NAME00_01.PNG */
    {256, 32,  8320,  3456,0xfc70fc89u}, /* EN_MAP_CN01.DDS */
    {512,512,115512,115256,0x411c6e83u}, /* R113 CSEL_NAME01_0.PNG */
    {512,512,116023,115767,0xc5842be3u}, /* R113 CSEL_NAME01_1.PNG */
};
static void blank92(unsigned char *dst,unsigned w,unsigned x,unsigned y,unsigned columns,unsigned rows){
    for(unsigned j=0;j<rows;j++)memset(dst+4*((y+j)*w+x),0,4*columns);
}
static __attribute__((noinline,noclone)) void nameplate92(unsigned char *dst,unsigned w,unsigned h,
                                                          const unsigned char *src,unsigned len){
    if((w!=512 && w!=256) || (h!=512 && h!=128 && h!=48 && h!=32 && h!=24))return;
    for(unsigned i=0;i<sizeof plates92/sizeof plates92[0];i++){
        if(w!=plates92[i].w || h!=plates92[i].h || len<plates92[i].size)continue;
        unsigned key=2166136261u;
        const unsigned char *p=src+plates92[i].start;
        for(unsigned j=0;j<256;j++)key=(key^p[j])*16777619u;
        if(key!=plates92[i].key)continue;
        if(i>MAP_EN92)i-=MAP_EN92+1; /* R113 uses the same two selection rows */
        switch((enum plate92)i){
        case SELECT_L92:case SELECT_R92:{
            /* Row 0 has a natural seven-column space between SION and
             * ELTNAM. Reuse its complete purple halo in row 1. */
            unsigned a=i==SELECT_L92?63:76,b=i==SELECT_L92?35:43;
            for(unsigned y=5;y<21;y++)
                memcpy(dst+4*((y+24)*w+a),dst+4*(y*w+b),7*4);
            break;
        }
        case FACE_L92:case FACE_R92:{
            unsigned x=i==FACE_L92?72:163;
            blank92(dst,w,x,56,5,6);
            blank92(dst,w,x,62,4,1);
            break;
        }
        case VS_BIG92:    blank92(dst,w,220,18,23,14);break;
        case VS_ZH92:     blank92(dst,w,213,22,22,12);break;
        case VS_SMALL92:  /* Keep the slanted B and the left edge of its shadow. */
            blank92(dst,w,110,12,9,3);
            blank92(dst,w,110,15,8,7);break;
        case RESULT92:
            blank92(dst,w,108,14,10,5);
            blank92(dst,w,107,19,10,5);break;
        case RANK_SMALL92:
            blank92(dst,w,75,33,8,6);
            blank92(dst,w,74,39,9,5);break;
        case RANK_BIG92:
            blank92(dst,w,101,32,12,7);
            blank92(dst,w,100,39,12,6);break;
        case KO92: /* Color-keyed, opaque black. */
            for(unsigned y=10;y<15;y++)for(unsigned x=99;x<108;x++)
                memcpy(dst+4*(y*w+x),dst+4*(y*w+98),4);
            break;
        case MAP_PLAYER92:
            blank92(dst,w,124,13,7,6);
            blank92(dst,w,124,19,6,1);break;
        case MAP_EN92:    blank92(dst,w,110,13,15,11);break;
        }
        return;
    }
}
