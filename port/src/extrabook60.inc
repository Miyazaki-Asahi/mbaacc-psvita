/* The localized books use the same line IDs as extra50.bin, but separate
 * glyphs, wraps and advances. All dialogue timers use original cue lengths. */
static FILE *extraBook60;
static const LineExtra50 *localLines60;
static unsigned platePos60;
static const LineExtra50 *extraLine60(unsigned id){
    return (localLines60?localLines60:lines50)+id;
}
static int loadExtraBook60(void){
#if defined(MB_VITA) || defined(TEST_EXBOOK60)
    extern int mb_language60(void);
    int lang=mb_language60();
    /* The Chinese book uses the existing name plates and its own glyph IDs.
       If unavailable, load the original data book below the caller. */
    FILE *f=fopen(lang==1?"app0:/extra_zh85.bin":lang?"app0:/extra_en60.bin":"app0:/extra_ja60.bin","rb");
    unsigned h[6],n=COUNT50(lines50),min=extraGlyphs50*242+sizeof spacing52+sizeof lines50;
    if(!f)return 0;
    if(!load48(f,0,h,sizeof h) || memcmp(h,"XTB6",4) || h[1]!=(unsigned)lang ||
       h[2]!=n || h[3]>=400000 || h[4]!=min+2*h[3] || h[5]!=sizeof h+h[4] ||
       fseek(f,0,SEEK_END) || ftell(f)!=(long)(h[5]+(lang==1?0:100*8192)))goto failed;
    unsigned char *p=allocate51(h[4]-sizeof spacing52,&glyphLoan51);
    if(!p)goto failed;
    if(!load48(f,sizeof h,spacing52,sizeof spacing52) ||
       !load48(f,sizeof h+sizeof spacing52,p,h[4]-sizeof spacing52))goto release;
    const LineExtra50 *lines=(const LineExtra50*)p;
    uint16_t *text=(uint16_t*)(p+sizeof lines50+extraGlyphs50*242);
    for(unsigned i=0;i<n;i++){
        if(lines[i].begin>h[3] || lines[i].count>h[3]-lines[i].begin ||
           !lines[i].rows || lines[i].rows>6)goto release;
    }
    for(unsigned i=0;i<h[3];i++)if(text[i]!=65535 && text[i]>=extraGlyphs50)goto release;
    fontExtra50=p+sizeof lines50;codes50=text;
    extraBook60=f;localLines60=lines;platePos60=lang==1?0:h[5];return 1;
release:
    release51(p,&glyphLoan51);
failed:
    memset(spacing52,0,sizeof spacing52);fclose(f);
#endif
    return 0;
}
static int plate60(unsigned id,uint16_t *dst){
    if(extraBook60 && platePos60 && id<100 && load48(extraBook60,platePos60+8192*id,dst,8192)){
        for(unsigned i=0;i<4096;i++)if(dst[i]>>12)return 1;
    }
    return load48(mod52,namePos52+8192*id,dst,8192);
}
static void extraName60(unsigned id,int side,int active){
    if(plate60(id,ui48->tile))stampName60(ui48->tile,side,active);
}
