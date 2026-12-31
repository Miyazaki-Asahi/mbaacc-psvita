/* Re.ACT 0044961F uses the player ID, not the character-select cursor.
 * Reuse the STORY staff sheets and cache. The last 128 rows of the 512px
 * texture are not needed: 0044986F crops the upper 512x384 at (64,48). */
#ifndef MB_ARC_FILE64
#ifdef MB_READER_TEST
#define MB_ARC_FILE64 "build/mbarc64.bin"
#else
#define MB_ARC_FILE64 "app0:/mbarc64.bin"
#endif
#endif
typedef struct {uint32_t player,track,start,image,music,samples;} ArcEnd64;
typedef struct {uint32_t pos,hash;} ArcLine64;
enum {arcIndex64=32,arcLines64=arcIndex64+19*sizeof(ArcEnd64),
      arcPixels64=13*16384, arcPicture64=512*384*2};
_Static_assert(arcPixels64+arcPicture64<=sizeof ui48->scene,"Re.ACT credits cache");
#if defined(MB_READER_TEST) && defined(EXTRA_TEST50) && !defined(TEST_AUDIO52)
static void mb_track52(unsigned,unsigned,unsigned,unsigned);
#else
extern void mb_track52(unsigned,unsigned,unsigned,unsigned);
#endif
static FILE *arcFile64(unsigned *size){
    FILE *f=fopen(MB_ARC_FILE64,"rb");
    if(!f)return NULL;
    uint32_t h[8];
    if(!load48(f,0,h,sizeof h) || memcmp(h,"MBARC064",8) ||
       h[2]<4096 || h[2]>50000000 || h[3]!=19 || h[4]!=294 ||
       h[5]!=sizeof(ArcEnd64) || h[6]!=sizeof(ArcLine64) || h[7]!=4096 ||
       fseek(f,0,SEEK_END) || ftell(f)!=(long)h[2]){
        fclose(f);return NULL;
    }
    *size=h[2];return f;
}
static int arcLoad64(unsigned player,ArcEnd64 *e){
    if(player>18 || player==16)return 0;
    unsigned size;
    FILE *f=arcFile64(&size);
    if(!f)return 0;
    int ok=load48(f,arcIndex64+player*sizeof *e,e,sizeof *e) &&
        e->player==player && e->track==100+player && e->start && e->start<6500 &&
        e->image>=4096 && e->image<size && e->music==e->image+arcPicture64 &&
        e->samples>110*24000 && e->samples<130*24000 &&
        e->music+12008*((e->samples+23999)/24000)<=size &&
        load48(f,e->image,(unsigned char*)ui48->scene+arcPixels64,arcPicture64);
    fclose(f);
    return ok;
}
static void arcImage64(unsigned alpha){
    const uint16_t *src=ui48->scene+arcPixels64/2;
    for(unsigned y=48;y<432;y++){
        uint32_t *dst=ui48->out+640*y+64;
        for(unsigned x=0;x<512;x++){
            unsigned c=*src++,rgb=((c&0xf800)<<8)|((c&0x7e0)<<5)|((c&31)<<3);
            dst[x]=alpha>=256?0xff000000|rgb:blend48(0,rgb,alpha);
        }
    }
}
/* AACC scene 9 draws XM holder 4 on ST_WIN00's unadorned lower
 * strip, with two passes for the shadow and the 20 px FONTL cells.
 * The revised scripts are in the Chinese add-on's private encoding.
 * Their prepared glyphs remain independent of the active story font. */
typedef struct {uint16_t start,end,off,count;} ArcCue65;
#include "arccaptiondata65.inc"
static const ArcCue65 *arcLine65(unsigned actor,unsigned tick){
    if(actor>=19)return NULL;
    for(unsigned i=arcFirst65[actor];i<arcFirst65[actor+1];i++){
        const ArcCue65 *q=arcCues65+i;
        if(tick<q->start)break;
        if(tick<q->end)return q;
    }
    return NULL;
}
static void arcSubtitles65(const ArcCue65 *q){
    if(!q)return;
    const uint16_t *cells=arcCells65+q->off;
    panelAacc54(324,0);
    /* All source rows fit the uncompressed 26-cell AACC grid. */
    int x=0,y=0;
    for(int shadow=1;shadow>=0;shadow--){
        x=speakX55;y=324-winY55+speakTop55(1);
        for(unsigned i=0;i<q->count;i++){
            unsigned id=cells[i];
            if(id==65535){x=speakX55;y+=speakPitch55(1);continue;}
            const uint8_t *g=arcGlyphs65[id];
            for(unsigned j=0;j<20;j++){
                uint32_t *dst=ui48->out+(y+j+shadow)*640+x+shadow;
                for(unsigned k=0;k<20;k++){
                    unsigned a=(g[j*10+k/2]>>(k&1?0:4)&15)*17;
                    if(a)dst[k]=blend48(dst[k],shadow?0x404040:0xffffff,a+(a==255));
                }
            }
            x+=20;
        }
    }
    pageMark55(x,y);
}
#if !defined(MB_READER_TEST) || defined(MB_ARCTIME65)
extern unsigned mb_extra_clock50(void);
extern int mb_extra_live50(void);
#endif
/* The first advance reveals the CG and END, the second leaves it.
 * This also lets short sessions see a CG scheduled late in ENDROLL.TXT. */
static int arcCredits64(unsigned player){
    ArcEnd64 e;
    if(!arcLoad64(player,&e)){
        trace51("arc ED missing",player,0,0);
        return 0; /* Only a live clear may fall back to STORY credits. */
    }
    FILE *f=fopen(MB_ROLL_FILE52,"rb");
    Roll52 r;
    int staff=rollOpen52(f,&r);
    if(!staff)trace51("arc staff missing",player,0,0);
    trace51("arc ED actor/track/tick",player,e.track,e.start);
    mb_line48(65535);mb_track52(e.music,e.samples,~0u,8);
    unsigned origin=now48(),row[12]={0},last=~0u,still=!staff;
#if !defined(MB_READER_TEST) || defined(MB_ARCTIME65)
    unsigned audio=0,stamp=0;
#endif
    for(;;){
        unsigned ms=(now48()-origin)/1000u;
#if !defined(MB_READER_TEST) || defined(MB_ARCTIME65)
        /* Use played samples, never the worker's read-ahead position.
           Let the staff roll finish on short MP3s or a failed audio read. */
        if(!still && ms<130000u){
            unsigned pos=mb_extra_clock50();
            if(pos!=audio){audio=pos;stamp=ms;}
            if(mb_extra_live50() && ms-stamp<2000u)ms=audio;
            else ms=audio+(ms-stamp);
        }
#endif
        unsigned tick=ms>=120000?7200:ms*60/1000;
        unsigned frame=still && tick<7140?0:tick/2;
        if(frame!=last){
            last=frame;
            for(unsigned i=0;i<640*480;i++)ui48->out[i]=0xff000000;
            if(still || tick>e.start)
                arcImage64(still || tick-e.start>=60?256:(tick-e.start)*256/60);
            if(staff && !rollLayer52(f,&r,still && tick<r.end+60?r.end+60:tick,row,0)){
                staff=0;still=1;last=~0u;
                trace51("arc staff read",player,tick,0);continue;
            }
            if(!still)arcSubtitles65(arcLine65(player,tick));
            showEnding119(0);
        }
        if(tick==7200 || ui48->missing==2)break;
        if(edge48()&(back48|SCE_CTRL_START|accept48)){
            if(still)break;
            still=1;last=~0u;
        }
    }
    mb_music_stop34();ui48->track=65535;
    if(f)fclose(f);
    ui48->bg=~0u;
    return 1;
}

