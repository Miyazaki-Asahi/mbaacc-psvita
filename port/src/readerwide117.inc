/* Preserve portrait and type pixels on the modal reader's original canvas.
 * A second copy of the clean background is already available in RGB565.
 * Sample that, never the composed text, to fill the extended field.
 * No extra allocation, no CPU transfer from the display. */
#if (defined(__vita__) && defined(__arm__)) || defined(TEST_READER_WIDE117)
int mb_reader117(const unsigned char *p){
    return ui48 && p==(const unsigned char *)ui48->out;
}
static inline uint32_t expand117(uint16_t c){
    return 0xff000000u|((c&0xf800u)<<8)|((c&0x7e0u)<<5)|((c&31u)<<3);
}
/* A folded dialog has two unscaled foreground spans. Its gap exists
   only for this synchronous show48(), never for the next menu upload. */
typedef struct ReaderLayer117 {
    void (*paint)(const struct ReaderLayer117 *,unsigned char *,unsigned);
} ReaderLayer117;
static const ReaderLayer117 *readerLayer117;
/* Palace and radio lists have left aligned ink ending before 584 and
   a rail at 608. Span their empty gap. Keep the footer centred. */
static unsigned listEdges117;
static int listFocusY117,listFocusH117;
static unsigned blend48(unsigned a,unsigned b,unsigned w);
/* The 640-wide sheet already contains translucent bands. A copied band
   also copies the old background through it. Recreate the same blend for
   each destination column, preserving just the text and scrollbar pixels. */
static inline unsigned listPaper117(unsigned c,int x,int y,int width){
    if(y==107)return blend48(c,0xe6f8ff,212);
    if(y>=402 && y<469){
        c=blend48(c,0x030719,223);
        if(y==402)return blend48(c,0xe6f8ff,222);
        if(y==468)return blend48(c,0xe6f8ff,211);
        return c;
    }
    int row=y-listFocusY117;
    if((unsigned)row<(unsigned)listFocusH117){
        unsigned a=239-209*(x&~3)/width;
        c=blend48(c,0xf20c13,a);
        if(!row)return blend48(c,0xff9398,a);
        if(row==listFocusH117-1)return blend48(c,0xff8390,a/2);
    }
    return c;
}
static const uint16_t *readerColumns117(void){
    static uint16_t column[848];
    if(!column[847])for(unsigned i=0;i<848;i++)column[i]=(2*i+1)*640/1696;
    return column;
}
void mb_paint_reader117(unsigned char *out,unsigned stride){
    if(plane118){
        if(stride==848*4)memcpy(out,plane118,848*480*4);
        else for(unsigned y=0;y<480;y++)memcpy(out+y*stride,plane118+y*848,848*4);
        return;
    }
    if(readerLayer117){readerLayer117->paint(readerLayer117,out,stride);return;}
    const uint16_t *column=readerColumns117();
    unsigned key=ui48->bg;
    /* Only bases with separate scenery. A book page can have baked text,
       preserve it and extend the paper, never zoom a page of writing. */
    int page=(key>90000 && key<=90031);
    for(int y=0;y<480;y++){
        const uint32_t *src=ui48->out+640*y;
        const uint16_t *base=ui48->scene+640*y;
        uint32_t *dst=(uint32_t *)(out+y*stride);
        if(listEdges117 && key==0x786351){
            for(int x=0;x<848;x++)
                dst[x]=listPaper117(expand117(base[column[x]]),x,y,848);
            for(int x=0;x<640;x++){
                if(src[x]==listPaper117(expand117(base[x]),x,y,640))continue;
                int pos=y>=402?x+104:x>=602?x+208:x;
                dst[pos]=src[x];
            }
            continue;
        }
        if(page){
            memcpy(dst+104,src,640*4);
            for(int x=0;x<104;x++){dst[x]=src[0];dst[847-x]=src[639];}
            continue;
        }
        /* Opaque full-row dialogue rules continue to both margins.
           Use original imagery whenever a layer has no ink at the edge. */
        int a=src[0]!=expand117(base[0]),b=src[639]!=expand117(base[639]);
        for(int x=0;x<104;x++){
            dst[x]=a?src[0]:expand117(base[column[x]]);
            dst[847-x]=b?src[639]:expand117(base[column[847-x]]);
        }
        if(a && b){memcpy(dst+104,src,640*4);continue;}
        for(int x=0;x<640;x++){
            unsigned ink=src[x];
            dst[x+104]=ink==expand117(base[x])?expand117(base[column[x+104]]):ink;
        }
    }
}
#endif
