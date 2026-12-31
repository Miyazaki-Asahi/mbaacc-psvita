/* The MOD clock uses a dedicated 960x544 frame only while its cursor is
 * visible. The reader's unneeded 640x480 output holds the neutral RGB565
 * plate, so moving the cursor never rereads the sky or the wheel. */
#if ((defined(MB_VITA) && !defined(MB_READER_TEST)) || defined(TEST_HERO_WIDE117))
extern int mb_op_frame39(unsigned char *,unsigned,unsigned,unsigned);
extern unsigned mb_fullscreen116(void);
#ifdef TEST_HERO_WIDE117
#define HERO_WIDE_FILE117 "build/r117/regen/heroine_wide117.bin"
#else
#define HERO_WIDE_FILE117 "app0:/heroine_wide117.bin"
#endif
typedef struct {uint32_t pos;uint16_t x,y,w,h;} WideRect117;
enum {wideW117=960,wideH117=544,wideCount117=77};
_Static_assert(sizeof(WideRect117)==12,"wide clock descriptor");
_Static_assert(sizeof ui48->out>=wideW117*wideH117*2,"neutral clock plate");
static struct {
    FILE *fp;
    uint32_t *frame;
    unsigned loan;
    int active;
    WideRect117 rect[wideCount117];
} wheel117;

static void closeWheel117(void){
    if(wheel117.fp)fclose(wheel117.fp);
    if(wheel117.frame)release51(wheel117.frame,&wheel117.loan);
    wheel117.fp=NULL;wheel117.frame=NULL;wheel117.active=-1;
}
static int openWheel117(void){
    if(wheel117.frame)return 1;
    wheel117.active=-1;
    FILE *f=wheel117.fp=fopen(HERO_WIDE_FILE117,"rb");
    uint32_t header[4];
    if(!f || fread(header,1,sizeof header,f)!=sizeof header || memcmp(header,"HWIDE117",8) ||
       header[2]!=wideCount117 || header[3]>6*1024*1024 ||
       fread(wheel117.rect,1,sizeof wheel117.rect,f)!=sizeof wheel117.rect ||
       fseek(f,0,SEEK_END) || ftell(f)!=(long)header[3])goto fail;
    unsigned pos=sizeof header+sizeof wheel117.rect;
    for(unsigned i=0;i<wideCount117;i++){
        const WideRect117 *r=&wheel117.rect[i];
        if(!r->w || !r->h || (r->w|r->x)&1 || r->x+r->w>wideW117 || r->y+r->h>wideH117 ||
           pos!=r->pos || (!i && (r->w!=wideW117 || r->h!=wideH117)))goto fail;
        pos+=i<=13?r->w*r->h*2:r->w*r->h/2;
    }
    if(pos!=header[3])goto fail;
    wheel117.frame=allocate51(wideW117*wideH117*4,&wheel117.loan);
    if(!wheel117.frame || !load48(f,wheel117.rect[0].pos,ui48->out,wideW117*wideH117*2))goto fail;
    pendingRoot60=NULL;frameFaces82=0;
    return 1;
fail:
    closeWheel117();return 0;
}
static inline uint32_t rgbWheel117(unsigned c){
    return 0xff000000u|((c&0xf800u)<<8)|((c&0x7e0u)<<5)|((c&31u)<<3);
}
static void restoreWheel117(unsigned x,unsigned y,unsigned w,unsigned h){
    for(unsigned row=0;row<h;row++){
        unsigned at=wideW117*(y+row)+x;
        const uint32_t *src=ui48->out+at/2;
        uint32_t *dst=wheel117.frame+at;
        for(unsigned i=0;i<w;i+=2){
            unsigned pair=*src++;
            dst[i]=rgbWheel117(pair);
            dst[i+1]=rgbWheel117(pair>>16);
        }
    }
}
static int stampWheel117(unsigned id){
    if(id>=wideCount117)return 0;
    const WideRect117 *r=&wheel117.rect[id];
    int mask=id>13;
    unsigned stride=mask?r->w/2:r->w*2;
    if(fseek(wheel117.fp,r->pos,SEEK_SET))return 0;
    for(unsigned row=0;row<r->h;){
        unsigned count=sizeof ui48->tile/stride;
        if(count>r->h-row)count=r->h-row;
        if(fread(ui48->tile,1,stride*count,wheel117.fp)!=stride*count)return 0;
        for(unsigned j=0;j<count;j++){
            unsigned y=r->y+row+j;
            uint32_t *dst=wheel117.frame+wideW117*y+r->x;
            if(!mask){
                const uint16_t *src=ui48->tile+j*r->w;
                for(unsigned i=0;i<r->w;i++)dst[i]=rgbWheel117(src[i]);
            }else{
                unsigned ink=(y>=182 && y<=231) || (y>=248 && y<=282) ||
                             (y>=415 && y<=482)?0xffe09c:0xf8faff;
                const uint8_t *src=(uint8_t*)ui48->tile+j*stride;
                for(unsigned i=0;i<r->w;i+=2){
                    unsigned a=*src++;
                    if(a>>4)dst[i]=blend48(dst[i],ink,17*(a>>4));
                    if(a&15)dst[i+1]=blend48(dst[i+1],ink,17*(a&15));
                }
            }
        }
        row+=count;
    }
    return 1;
}
static int showWheel117(unsigned flags,unsigned at){
    if(at>=13 || !mb_fullscreen116() || !openWheel117())return 0;
    if(wheel117.active<0)restoreWheel117(0,0,wideW117,wideH117);
    else{
        const WideRect117 *old=&wheel117.rect[1+wheel117.active];
        restoreWheel117(old->x,old->y,old->w,old->h);
        restoreWheel117(640,0,320,495);
        restoreWheel117(0,495,960,49);
    }
    unsigned lang=extraLanguage60(),open=unlocked117(flags,at),done=cleared117(flags,at);
    unsigned mode=!open?2:reviewPart117(flags,at)?1:0;
    if(!stampWheel117(1+at) || !stampWheel117(14+lang*13+at) ||
       ((!open || done) && !stampWheel117(53+lang*2+!!done)) ||
       !stampWheel117(59+6*lang+3*!!extraCross109()+mode))goto fail;
    wheel117.active=at;
    if(mb_op_frame39((unsigned char*)wheel117.frame,++ui48->seq,wideW117,wideH117))return 1;
fail:
    closeWheel117();return 0;
}
#else
static void closeWheel117(void){}
static int showWheel117(unsigned flags,unsigned at){(void)flags;(void)at;return 0;}
#endif
