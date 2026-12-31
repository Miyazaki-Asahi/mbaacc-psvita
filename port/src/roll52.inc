/* Re.ACT PC 004495xx. ENDROLL.TXT sets duration, speed, row spacing
 * and the timing for the two original END markers. */
#ifndef MB_ROLL_FILE52
#ifdef MB_READER_TEST
#define MB_ROLL_FILE52 "build/mbend52.bin"
#else
#define MB_ROLL_FILE52 "app0:/mbend52.bin"
#endif
#endif
#if !defined(MB_READER_TEST) || defined(MB_TEST_ROLL52)
extern int mb_roll_live52(void);
#else
static int mb_roll_live52(void){return 0;}
#endif
typedef struct {char magic[8];uint32_t audio,samples,staff,size,ticks,speed,pitch,end;} Roll52;
static int rollOpen52(FILE *f,Roll52 *r){
    return load48(f,0,r,sizeof *r) && !memcmp(r->magic,"MBROLL52",8) &&
       r->audio==64 && r->samples<=3000000 && r->samples>2400000 &&
       r->staff==64+12008*((r->samples+23999)/24000) &&
       r->size==r->staff+100*512*32+2*128*64 &&
       r->ticks==7200 && r->speed==96 && r->pitch==60 && r->end==6500 &&
       !fseek(f,0,SEEK_END) && ftell(f)==r->size;
}
static void rollCopy52(int x,int y,const unsigned char *buf,unsigned w,unsigned h,unsigned alpha){
    for(int j=0;j<(int)h;j++)if((unsigned)(y+j)<480){
        uint32_t *p=ui48->out+(y+j)*640+x;
        for(unsigned i=0;i<w;i++){
            unsigned v=(buf[j*w+i]*alpha)>>8;
            /* Only the arcade CG has a coloured background. */
            if(!v)continue;
            p[i]=p[i]==0xff000000u?0xff000000u|v*0x10101:blend48(p[i],0xffffff,v+1);
        }
    }
}
/* Reuse the reader's 614400-byte scene cache. A sliding row cache
 * reads exactly one 16 KiB row per scroll step and never touches music. */
static int rollLayer52(FILE *f,const Roll52 *r,unsigned tick,unsigned row[12],int again){
    unsigned char *pixels=(unsigned char *)ui48->scene;
    int y=480-(int)((tick*r->speed+50)/100);
    for(unsigned i=0;i<100;i++,y+=r->pitch){
        if(y<=-32 || y>=480)continue;
        unsigned slot=i%12;
        unsigned char *p=pixels+slot*16384;
        if(row[slot]!=i+1){
            if(!load48(f,r->staff+i*16384,p,16384))return 0;
            row[slot]=i+1;
        }
        rollCopy52(64,y,p,512,32,256);
    }
    if(tick>=r->end){
        unsigned char *end=pixels+12*16384;
        if(!row[11] || row[11]!=101){
            if(!load48(f,r->staff+100*16384+again*8192,end,8192))return 0;
            row[11]=101;
        }
        unsigned delta=tick-r->end;
        rollCopy52(512,416,end,128,64,delta>=60?256:delta*256/60);
    }
    if(tick<30)box48(0,0,640,480,0xffffff,(30-tick)*256/30);
    else if(tick>r->ticks-60)box48(0,0,640,480,0xffffff,(tick+60-r->ticks)*256/60);
    return 1;
}
static int rollFrame52(FILE *f,const Roll52 *r,unsigned tick,unsigned row[12],int again){
    for(unsigned i=0;i<640*480;i++)ui48->out[i]=0xff000000;
    return rollLayer52(f,r,tick,row,again);
}
/* Both classic endings have a finished 640x480 frame. Re.ACT reuses
 * scene[] for its 8-bit staff cache and arcade CG. Ver.B crossfades
 * against a second CG there. Neither is a background for readerwide.
 * Keep the composed frame and type intact, including through fades. */
#if (defined(__vita__) && defined(__arm__)) || defined(TEST_READER_WIDE117)
static const ReaderLayer117 rollLayer119;
static void paintEnding119(const ReaderLayer117 *layer,unsigned char *out,unsigned stride){
    for(unsigned y=0;y<480;y++){
        const uint32_t *src=ui48->out+640*y;
        uint32_t *dst=(uint32_t *)(out+y*stride);
        memcpy(dst+104,src,640*4);
        /* The END stamp can occupy the very last column on Re.ACT.
           Use the unused left edge on both sides for that roll. */
        if(layer==&rollLayer119 || (((y-332u)<2 || (y-458u)<2) && src[0]==0xffffffffu && src[639]==src[0])){
            for(unsigned x=0;x<104;x++)dst[x]=dst[744+x]=src[0];
        }else{
            /* Ver.B artwork reaches both edges. Carry its colour out into
               shadow using only the margins clear of staff and glyphs. */
            for(unsigned x=0;x<104;x++){
                unsigned shade=2*x+48;
                dst[103-x]=blend48(src[x/4],0,shade);
                dst[744+x]=blend48(src[639-x/4],0,shade);
            }
        }
    }
}
static const ReaderLayer117 rollLayer119={paintEnding119},cardLayer119={paintEnding119};
static void showEnding119(int card){
    const ReaderLayer117 *saved=readerLayer117;
    readerLayer117=card?&cardLayer119:&rollLayer119;
    show48();
    readerLayer117=saved;
}
#else
#define showEnding119(card) show48()
#endif
/* MB 0043D740. All eight ED commands share TRUE_ED00..04, not the
 * Re.ACT arcade staff sheets. The END row is in the artwork itself. */
#include "staff122.inc"
_Static_assert(8*BANK_PAGE81<=sizeof ui48->scene,"MB story credits cache");
static int storyFrame122(unsigned tick,unsigned cache[8]){
    uint32_t *out=ui48->out;
    for(unsigned i=0;i<640*480;i++)out[i]=0xff000000u;
    int y=480-(int)(tick*4/5);
    for(unsigned i=0;i<80;i++,y+=60){
        if(y<=16 || y>=432)continue;
        unsigned slot=i%8;
        unsigned char *masks=(unsigned char*)ui48->scene+slot*BANK_PAGE81;
        if(cache[slot]!=i+1){
            unsigned first=staffOffsets122[i],size=staffOffsets122[i+1]-first;
            if(!bankLZ81(storyStaff122+first,size,masks,BANK_PAGE81))return 0;
            cache[slot]=i+1;
        }
        unsigned q=y<224?y-16:432-y;
        unsigned alpha=q<8?q*255/8:q<16?255-(q-8)*255/8:0;
        for(unsigned j=0;j<32;j++){
            const unsigned char *row=masks+j*512;
            uint32_t *dst=out+(y+j)*640+126;
            if(!alpha){
                for(unsigned x=0;x<512;x++)dst[x]=0xff000000u|row[x]*0x10101u;
            }else{
                for(unsigned x=0;x<512;x++){
                    unsigned c=(q<8?0:row[x])+(row[16384+x]*alpha+127)/255;
                    dst[x]=0xff000000u|(c>=255?0xffffffu:c*0x10101u);
                }
            }
        }
    }
    return 1;
}
/* Keep the actual script id through both STORY and EXTRA. ED 2 is shared
 * by 15_2 and 15_4 and cannot identify the chapter or its unlock bit. */
static void storyCredits122(unsigned chapter){
    if(chapter>=59 || !mbChapters48[chapter].ending || ui48->missing==2)return;
    trace51("MB story ED",chapter,mbChapters48[chapter].ending,0);
    mb_line48(65535);
    music49(96);
    unsigned origin=now48(),cache[8]={0},last=~0u;
    for(;;){
        unsigned elapsed=now48()-origin;
        if(elapsed>=115000000u || ui48->missing==2)break;
        unsigned tick=(unsigned)((uint64_t)elapsed*60/1000000);
        /* Only submit when the integer position changes. The clock
           continues independently of presentation and I/O latency. */
        unsigned offset=tick*4/5;
        if(offset!=last){
            if(!storyFrame122(tick,cache))break;
            showEnding119(0);
            last=offset;
        }
        unsigned next=(unsigned)(((uint64_t)(tick+1)*1000000+59)/60);
        if(edgeDue65(origin,next)&(back48|SCE_CTRL_START|accept48))break;
    }
    music49(65535);
    ui48->bg=~0u;
}
