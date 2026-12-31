/* Re.ACT command stream, portrait cache and UTF-16-sized FONT.FNT indices.
 * Never touch controller bindings or run a second video/audio driver. */
#include "mb_data48.inc"
#ifndef MB_READER_TEST
#include <psp2/ctrl.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/kernel/processmgr.h>
#define MB_DIR48 "ux0:data/mbaacc/mb48/"
#define MB_MENU48 "app0:/mbmenu48.bin"
#define MB_SAVE48 "ux0:data/mbaacc/mb48.sav"
static unsigned poll48(void){
    SceCtrlData pad={0};
    extern unsigned mb_ui_keys109(unsigned);
    return sceCtrlPeekBufferPositive(0,&pad,1)>0 ? mb_ui_keys109(pad.buttons) : 0;
}
static void rest48(void){sceKernelDelayThread(14000);}
static unsigned now48(void){return sceKernelGetProcessTimeLow();}
#endif
static int crossReader109(void){
#ifdef MB_READER_TEST
    return 0;
#else
    extern unsigned mb_cross109(void);
    return mb_cross109()!=0;
#endif
}
extern int mb_opening48(void);
extern void mb_line48(unsigned),mb_music_stop34(void),mb_bgm48(unsigned);
extern int mb_line_live48(void);
extern int mb_op_frame37(unsigned char *,unsigned);
enum { accept48=SCE_CTRL_CIRCLE, back48=SCE_CTRL_CROSS|SCE_CTRL_SELECT,
       prev48=SCE_CTRL_UP|SCE_CTRL_LEFT, next48=SCE_CTRL_DOWN|SCE_CTRL_RIGHT };
typedef struct {
    FILE *art,*book;
    unsigned seq,bg,track,last,missing;
    unsigned bookGlyphs60,bookStart60,bookEnd60,bookLanguage60;
    uint32_t offsets[128+4096];
    uint8_t glyphs[96*16*30],*font,*windows49;
    union { uint16_t tile[128*128]; uint32_t portrait50[112*156]; };
    uint16_t scene[640*480];
    /* The classic selector and intermission can store their static RGB565
       layer in the same memory while the live canvas is being submitted. */
    union { uint32_t out[640*480]; uint16_t saved118[848*480]; };
} Screen48;
static Screen48 *ui48;
static uint32_t *plane118,*classic118;
static inline int width118(void){return plane118?848:640;}
static inline int mid118(void){return plane118?104:0;}
static inline uint32_t *image118(void){return plane118?plane118:ui48->out;}
static inline uint32_t *row118(int y){return image118()+width118()*y;}
#include "readerwide117.inc"
static unsigned frameFaces82;
/* Only synchronous gallery readers set these. A skip finishes the
   whole route, even if the next entry is another pre-battle scene. */
static int recap88,jump88;
#if defined(__vita__) && defined(__arm__)
unsigned mb_face_scene82(const unsigned char *p){
    return ui48 && p==(const unsigned char*)ui48->out?frameFaces82:0;
}
#endif
static unsigned endings48;
#include "roster79.inc"
static const char *name48(unsigned id){return id<25?actors48[id]:"?";}
#include "banks81.inc"
static int load48(FILE *f,unsigned off,void *buf,unsigned size){
    Bank81 *b=findBank81(f);
    if(b)return readBank81(b,off,buf,size);
    return f && !fseek(f,(long)off,SEEK_SET) && fread(buf,1,size,f)==size;
}
#ifdef MB_READER_TEST
#define trace51(phase,a,b,c) ((void)0)
#endif
/* Avoid keeping the 1.25 MB Re.ACT book resident while choosing a mode
 * or using EXTRA, which has a separate glyph bank. If libc is fragmented,
 * borrow a verified guest allocation until the synchronous reader exits. */
static unsigned screenLoan51,fontLoan51;
static void *allocate51(unsigned n,unsigned *loan){
    void *p=malloc(n);*loan=0;
#ifndef MB_READER_TEST
    if(!p && g_valid_guest){
        extern uint32_t hle_heap_size(uint32_t);
        unsigned va=hle_heap_alloc(n);
        if(va && hle_heap_size(va)>=n)p=mb_span(g_valid_guest,va,n);
        if(p)*loan=va;
        else if(va)hle_heap_free(va);
    }
#endif
    return p;
}
static void release51(void *p,unsigned *loan){
#ifndef MB_READER_TEST
    if(*loan){hle_heap_free(*loan);*loan=0;return;}
#endif
    free(p);
}
#include "canvas118.inc"
/* MB60 keeps the existing 18x18 masks. The English edition stores two
 * fixed-width Latin characters per mask. The directory follows the font
 * in the same allocation, and the book holds the translated flow sheet. */
enum {bookPages60=sizeof mbPages48/sizeof *mbPages48,bookLabels60=48};
static void closeBook60(Screen48 *u){
    if(u->book)fclose(u->book);
    u->book=NULL;
    release51(u->font,&fontLoan51);u->font=NULL;
    u->bookGlyphs60=u->bookStart60=u->bookEnd60=u->bookLanguage60=0;
}
static int loadBook60(Screen48 *u){
#if defined(MB_VITA) || defined(TEST_MBBOOK60)
    extern int mb_language60(void);
    int lang=mb_language60();
    if((unsigned)lang<=2){
#ifndef MB_BOOK_ROOT60
#define MB_BOOK_ROOT60 "app0:/"
#endif
        u->book=fopen(lang==1?MB_BOOK_ROOT60 "mb_zh85.bin":lang==2?MB_BOOK_ROOT60 "mb_en60.bin":MB_BOOK_ROOT60 "mb_ja60.bin","rb");
        uint32_t h[6];
        if(load48(u->book,0,h,sizeof h) && !memcmp(h,"MB60",4) && h[1]==(unsigned)lang &&
           h[2] && h[2]<=7724 && h[3]==bookPages60 && h[4]<=(8u<<20) && h[5]<=sizeof u->scene &&
           !fseek(u->book,0,SEEK_END) && ftell(u->book)==(long)(h[4]+h[5])){
            unsigned size=h[2]*162u+bookPages60*8u+bookLabels60*40u;
            if(h[4]>=sizeof h+size && (u->font=allocate51(size,&fontLoan51)) &&
               load48(u->book,sizeof h,u->font,size)){
                u->bookLanguage60=lang;u->bookGlyphs60=h[2];
                u->bookStart60=sizeof h+size;u->bookEnd60=h[4];
                return 1;
            }
        }
        trace51("localized book unavailable",lang,!!u->book,!!u->font);
        closeBook60(u);
    }
#endif
    u->book=fopen(MB_DIR48 "story48.bin","rb");
    return u->book && (u->font=allocate51(1251288,&fontLoan51)) && load48(u->book,0,u->font,1251288);
}
static void close48(void){
    endClassic118();
    frameFaces82=0;
    Screen48 *u=ui48;
    if(!u)return;
    mb_line48(65535);if(u->track!=65535)mb_bgm48(65535);
    if(u->art)closeBank81(u->art);
    closeBook60(u);
    free(u->windows49);release51(u,&screenLoan51);ui48=NULL;
}
static int openView57(int story,int extra){
    Screen48 *u=ui48=allocate51(sizeof(Screen48),&screenLoan51);
    if(!u){trace51("screen-fail",story,sizeof(Screen48),0);return 0;}
    memset(u,0,sizeof *u);
    u->bg=~0u;u->track=65535;
    /* The first offset is part of the verified eight-byte MBA8 header.
       Preserve legacy raw files and the guest's absolute byte offsets. */
    u->art=openBank81(MB_DIR48 "art48.bin","MBA8\x0c\x56\xc6\0",96528140,96528140);
    unsigned sig=0;
    int ready=load48(u->art,0,&sig,4) && sig==0x3841424d &&
       load48(u->art,4,u->offsets,sizeof u->offsets) &&
       load48(u->art,4+sizeof u->offsets,u->glyphs,sizeof u->glyphs) &&
       (extra || load48(u->art,u->offsets[127],u->scene,sizeof u->scene));
    if(!ready){
        trace51("art-fail story/file/sig",story,!!u->art,sig);
        if(u->art){closeBank81(u->art);u->art=NULL;}
        FILE *m=fopen(MB_MENU48,"rb");
        memset(u->offsets,0,sizeof u->offsets);
        int ok=load48(m,0,u->glyphs,sizeof u->glyphs) && (extra || load48(m,sizeof u->glyphs,u->scene,sizeof u->scene));
        if(m)fclose(m);
        if(!ok){trace51("fallback-fail",story,0,0);close48();return 0;}
        if(story)u->missing=1;
    }
    if(ready && story){
        if(!loadBook60(u)){
            trace51("book-fail file/font",!!u->book,!!u->font,0);u->missing=1;
        }else if(u->offsets[126]){
            unsigned size=2*(4+64*256);
            u->windows49=malloc(size);
            if(u->windows49 && !load48(u->art,u->offsets[126],u->windows49,size)){
                free(u->windows49);u->windows49=NULL;
            }
        }
    }
    u->bg=extra?~0u:127;u->last=poll48();
    trace51("ready story/loan/pad",story,!!screenLoan51+2*!!fontLoan51,u->last);
    return 1;
}
static int openPart51(int story){return openView57(story,0);}
static int open48(void){return openPart51(1);}
static unsigned blend48(unsigned a,unsigned b,unsigned w){
    unsigned u=256-w;
    return 0xff000000|((((a&0xff00ff)*u+(b&0xff00ff)*w)>>8)&0xff00ff)|
                       ((((a&0xff00)*u+(b&0xff00)*w)>>8)&0xff00);
}
static void box48(int x,int y,int w,int h,unsigned c,unsigned opacity){
    if(x<0 || y<0 || w<0 || h<0 || x+w>width118() || y+h>480)return;
#if defined(__ARM_NEON)
    /* Large fades and dialogue panels. Keep small labels on the scalar
       path. Compute floor((dst*(256-w)+ink*w)/256) per channel, including
       alpha=0 (the 32-bit output still requires an opaque alpha byte). */
    if(w>=64 && opacity<=256){
        unsigned step=width118();
        uint32_t *dst=row118(y)+x;
        uint32x4_t opaque=vdupq_n_u32(c|0xff000000u);
        uint8x8_t inverse=vdup_n_u8((uint8_t)(256-opacity));
        uint16x8_t b=vdupq_n_u16((c&255)*opacity);
        uint16x8_t g=vdupq_n_u16(((c>>8)&255)*opacity);
        uint16x8_t r=vdupq_n_u16(((c>>16)&255)*opacity);
        for(int j=0;j<h;j++){
            uint32_t *p=dst+step*j;
            int i=0;
            if(opacity==256){
                for(;i+8<=w;i+=8){
                    vst1q_u32(p+i,opaque);vst1q_u32(p+i+4,opaque);
                }
            }else if(opacity){
                for(;i+8<=w;i+=8){
                    uint8x8x4_t pixel=vld4_u8((const uint8_t *)(p+i));
                    pixel.val[0]=vshrn_n_u16(vmlal_u8(b,pixel.val[0],inverse),8);
                    pixel.val[1]=vshrn_n_u16(vmlal_u8(g,pixel.val[1],inverse),8);
                    pixel.val[2]=vshrn_n_u16(vmlal_u8(r,pixel.val[2],inverse),8);
                    pixel.val[3]=vdup_n_u8(255);
                    vst4_u8((uint8_t *)(p+i),pixel);
                }
            }else{
                uint32x4_t a=vdupq_n_u32(0xff000000u);
                for(;i+4<=w;i+=4)vst1q_u32(p+i,vorrq_u32(vld1q_u32(p+i),a));
            }
            for(;i<w;i++)p[i]=blend48(p[i],c,opacity);
        }
        return;
    }
#endif
    for(int j=0;j<h;j++){
        uint32_t *p=row118(y+j)+x;
        for(int i=0;i<w;i++)p[i]=blend48(p[i],c,opacity);
    }
}
static void paper48(unsigned id){
    frameFaces82=0;
    Screen48 *u=ui48;
    if(id>=4224 || !u->offsets[id])id=127;
    if(id!=u->bg){
        if(!load48(u->art,u->offsets[id],u->scene,sizeof u->scene))memset(u->scene,0,sizeof u->scene);
        u->bg=id;
    }
    expand119(u->out,u->scene,640*480);
}
static void label48(int x,int y,const char *s,unsigned ink){
    for(;*s && x<width118();s++,x+=13){
        unsigned k=(unsigned char)*s-32;
        if(k>=96 || x<0 || x>width118()-16 || y<0 || y>450)continue;
        for(int j=0;j<30;j++)for(int i=0;i<16;i++){
            unsigned a=ui48->glyphs[j*1536+k*16+i];
            uint32_t *p=row118(y+j)+x+i;
            if(a)*p=blend48(*p,ink,a);
        }
    }
}
static void center48(int y,const char *s,unsigned ink){
#if defined(MB_VITA) && defined(__arm__) && !defined(MB_READER_TEST)
    extern int mb_caption80(uint32_t *,int,const char *,unsigned);
    if(mb_caption80(ui48->out,y,s,ink))return;
#endif
    label48((640-(int)strlen(s)*13)/2,y,s,ink);
}
static void show48(void){
    for(unsigned attempt=0;attempt<3;attempt++){
        if(mb_op_frame37((unsigned char *)ui48->out,++ui48->seq)){
#if (defined(__vita__) && defined(__arm__)) || defined(TEST_READER_WIDE117)
            listEdges117=0;
#endif
            if(ui48->seq==1 || attempt)trace51("shown seq/retry/bg",ui48->seq,attempt,ui48->bg);
            return;
        }
        trace51("upload-fail seq/retry/bg",ui48->seq,attempt,ui48->bg);
        rest48();
    }
#if (defined(__vita__) && defined(__arm__)) || defined(TEST_READER_WIDE117)
    listEdges117=0;
#endif
    ui48->missing=2;
}
static unsigned sampleEdge56(void){
    unsigned p=poll48(),edge=p&~ui48->last;ui48->last=p;
    if((edge&(accept48|back48)) && ui48->seq<=4)trace51("edge raw/new/seq",p,edge,ui48->seq);
    return ui48->missing==2?SCE_CTRL_CROSS:edge;
}
static unsigned edge48(void){rest48();return sampleEdge56();}
/* Timed animations poll at most every 14ms. Sleep only the remaining
 * fraction of a frame on the final poll, including time spent drawing. */
static unsigned edgeDue65(unsigned start,unsigned interval){
#ifdef MB_READER_TEST
    (void)start;return edge48();
#else
    unsigned dt=now48()-start;
    if(dt<interval){
        unsigned left=interval-dt;
        sceKernelDelayThread(left<14000?left:14000);
    }
    return sampleEdge56();
#endif
}
static unsigned edgeFrame56(unsigned start){return edgeDue65(start,33333);}
static unsigned edgeUI65(unsigned start){return edgeDue65(start,16667);}
#include "portrait99.inc"
static void face48(unsigned arcade,unsigned id,unsigned pose,unsigned x,unsigned y,unsigned size){
    if(id>=32 || pose>=64 || x+size>640 || y+size>480)return;
    unsigned first=128+arcade*2048+id*64,off=ui48->offsets[first+pose];
    if(!off)off=ui48->offsets[first];
    if(!off || !size)return;
    if(ui48->offsets[4223]==0x3530424du){
        if(!load48(ui48->art,off,ui48->portrait50,sizeof ui48->portrait50))return;
        unsigned width=(size*112+78)/156,left=x+(size-width)/2;
        drawFace99(ui48->portrait50,width,size,left,y,1,0,1);
        return;
    }
    if(!load48(ui48->art,off,ui48->tile,sizeof ui48->tile))return;
    for(unsigned j=0;j<size;j++)for(unsigned i=0;i<size;i++){
        unsigned c=ui48->tile[(j*128/size)*128+i*128/size];
        if(c&32768)ui48->out[(j+y)*640+i+x]=0xff000000|((c&0x7c00)<<9)|((c&992)<<6)|((c&31)<<3);
    }
}
static void bookGlyph60(int x,int y,unsigned k,unsigned ink){
    if(k>=(ui48->bookGlyphs60?ui48->bookGlyphs60:7724) || x<0 || y<0 || x>width118()-19 || y>461)return;
    const unsigned char *src=ui48->font+162*k;
    for(int j=0;j<18;j++)for(int i=0;i<18;i++){
        unsigned a=(src[j*9+i/2]>>(i%2?0:4)&15)*17;
        if(!a)continue;
        uint32_t *p=row118(y+j)+x+i;
        p[width118()+1]=blend48(p[width118()+1],0x050611,a);*p=blend48(*p,ink,a);
    }
}
static void glyph48(int x,int y,unsigned k){bookGlyph60(x,y,k,0xfffaf6);}
static int bookLabel60(unsigned id,int center,int y,unsigned ink){
    if(!ui48->bookGlyphs60 || id>=bookLabels60)return 0;
    const uint16_t *label=(const uint16_t*)(ui48->font+162*ui48->bookGlyphs60+bookPages60*8+id*40);
    unsigned n=label[0];
    if(!n || n>19)return 0;
    int x=center-9*(int)n;
    /* The Japanese confirmation legend uses single-cell button symbols
       at columns 3 and 8. Keep every other book record intact. */
    int flip=id==34 && n==9 && !ui48->bookLanguage60 && crossReader109();
    for(unsigned i=0;i<n;i++){
        unsigned col=flip && i==3?8:flip && i==8?3:i;
        bookGlyph60(x+18*i,y,label[1+col],ink);
    }
    return 1;
}
static void promptLabel60(int y,const char *s,unsigned ink){
    if(ui48->bookGlyphs60 && !ui48->bookLanguage60){
        static const char *const labels[]={"ARCADE","STORY","O  CONFIRM       X  BACK",
            "PAUSE","RESUME","RETURN TO MENU","RETRY","CONTINUE ?","GAME OVER",
            "RETRY CHAPTER","ARCADE CLEAR","BACK","SKIP","MOON STYLE","ENDING","QUIT"};
        for(unsigned i=0;i<16;i++)if(!strcmp(s,labels[i]) && bookLabel60(32+i,320,y+6,ink))return;
        if(!strncmp(s,"ENDING  ",8) && bookLabel60(46,304,y+6,ink)){
            label48(372,y,s+8,ink);return;
        }
    }
    if(!strcmp(s,"O  CONFIRM       X  BACK") && crossReader109())s="X  CONFIRM       O  BACK";
    center48(y,s,ink);
}
static void footer48(const char *text){
    box48(38,427,564,1,0xf5d9d1,130);
    promptLabel60(438,text,0xe4d7d7);
}
static void ribbon117(int x,int y,int w,int h){
#if (defined(__vita__) && defined(__arm__)) || defined(TEST_READER_WIDE117)
    if(listEdges117 && x==0 && w==640){listFocusY117=y;listFocusH117=h;}
#endif
    for(int i=0;i<w;i+=4){
        unsigned a=239-(209*i/w);
        int n=i+4<=w?4:w-i;
        box48(x+i,y,n,h,0xf20c13,a);
        box48(x+i,y,n,1,0xff9398,a);
        box48(x+i,y+h-1,n,1,0xff8390,a/2);
    }
}
static void glass117(int x,int y,int w,int h,int alpha){
    box48(x,y,w,h,0x030719,alpha);
    box48(x,y,w,1,0xe6f8ff,222);
    box48(x,y+h-1,w,1,0xe6f8ff,211);
}
/* Return the vertical centre of the title. Option centres follow at step.
 * The modal is centred independently of the current number of actions. */
static int panel120(int count,int selected,int step,int opacity){
    int h=step*(count+1)+18,y=(480-h)/2;
    int left=116+mid118();
    glass117(left,y,408,h,opacity);
    box48(left,y+step+8,408,1,0xb4d0f1,124);
    if(selected>=0)ribbon117(left,y+11+step*(1+selected),408,step-4);
    return y+9+step/2;
}

static int modal117(int count,int selected,int step){
    box48(0,0,width118(),480,0x00020a,89);
    return panel120(count,selected,step,231);
}
/* MB freezes the current page. Dim it once and repaint only the plate on
 * input. An opaque backing prevents a previous cursor or confirmation
 * from bleeding through, without another framebuffer on Vita. */
static int exitPlate120(int rows,int selected){
    int title=panel120(rows+1,selected,46,256);
    box48(116,title+rows*46+23,408,1,0xb4d0f1,124);
    return title;
}
static int exitChoice120(const char *title,const char **items,int count){
    int sel=0;
    for(;;){
        int y=exitPlate120(count,sel);
        promptLabel60(y-15,title,0xffffff);
        for(int j=0;j<count;j++)
            promptLabel60(y+46*(j+1)-15,items[j],sel==j?0xffffff:0xdce7ff);
        promptLabel60(y+46*(count+1)-15,"O  CONFIRM       X  BACK",0xc6d9f0);
        show48();
        unsigned k;
        do{k=edge48();}while(!(k&(prev48|next48|accept48|back48)));
        if(k&back48)return -1;
        if(k&accept48)return sel;
        sel=(sel+((k&next48)?1:count-1))%count;
    }
}
static int resumeMB120(void){
    const char *opts[]={"RESUME","RETURN TO MENU"};
    return exitChoice120("PAUSE",opts,2)==1?-1:0;
}
static int prompt48(const char *title,const char **list,int count){
    int sel=0;
    for(;;){
        paper48(127);
        promptLabel60(155,title,0xf9b99d);
        for(int i=0;i<count;i++){
            int y=251+(1-count)*27+54*i;
            box48(130,y,380,44,i==sel?0xb0122e:0x140e17,198);
            if(i==sel){box48(130,y,3,44,0xffefdf,256);box48(133,y,377,1,0xf4a98f,212);}
            promptLabel60(y+7,list[i],i==sel?0xffffff:0xd9bfc1);
        }
        footer48("O  CONFIRM       X  BACK");
        show48();
        unsigned k;
        do{k=edge48();}while(!(k&(prev48|next48|accept48|back48)));
        if(k&back48)return -1;
        if(k&accept48)return sel;
        sel=(sel+((k&next48)?1:count-1))%count;
    }
}
/* Only the central BOSS conversation is staged from the right.
   Keep player input, combat slots and side art in their normal order. */
static int bossRight98(void){return 1;}
#include "select54.inc"
#include "select56.inc"
static int roster48(void){
    int chosen56=selectMB56();if(chosen56!=-2)return chosen56;
    scriptStart55=now48();showRoute55=0;
    int pick=0,table=0;
    for(;;){
        int8_t slots[18];for(int i=0;i<18;i++)slots[i]=mbRoutes48[i].player;
        int cn=0;
#if !defined(MB_READER_TEST) || defined(EXTRA_TEST50)
        cn=mb_chinese50();
#endif
        if(!selectDraw54(0,slots[pick],0,0,table,slots,18,pick,0,cn)){
            char buf[42];
            paper48(127);center48(121,"ARCADE   /   SELECT CHARACTER",0xf5decf);
            for(int k=0;k<18;k++){
                int x=72+84*(k%6),y=158+82*(k/6);
                box48(x,y,76,76,k==pick?0xffc993:0x181726,246);
                box48(x+2,y+2,72,72,k==pick?0xb42533:0x3d2939,256);
                if(mbRoutes48[k].player==4){
                    face48(1,5,0,x-4,y+2,56);
                    face48(1,6,0,x+24,y+18,56);
                }else face48(1,mbRoutes48[k].player,0,x+2,y+2,72);
                if(k!=pick)box48(x+2,y+2,72,72,0x060315,78);
            }
            center48(399,name48(mbRoutes48[pick].player),0xffe4c0);
            int flip=crossReader109();
            snprintf(buf,sizeof buf,"L / R  ROUTE %d     %c  OK     %c  BACK",table+1,flip?'X':'O',flip?'O':'X');footer48(buf);
        }
        unsigned k=waitSelect54();
        if(k&back48)return -1;
        if(k&accept48){
            moonMB57=0;
            if(!chooseMoonFallback57(&moonMB57))continue;
            session48.table=table;return pick;
        }
        if(k&SCE_CTRL_LTRIGGER)table=(table+3)%4;
        if(k&SCE_CTRL_RTRIGGER)table=(table+1)%4;
        if(k&(SCE_CTRL_LTRIGGER|SCE_CTRL_RTRIGGER)){showRoute55=table+1;routeWhen55=now48();}
        int d=(k&SCE_CTRL_RIGHT)?1:(k&SCE_CTRL_LEFT)?-1:(k&SCE_CTRL_UP)?-6:(k&SCE_CTRL_DOWN)?6:0;
        pick=(pick+d+18)%18;
    }
}

static int pause53(unsigned id);
static int read53(unsigned id);
#include "touch123.inc"
#include "theater49.inc"
#include "branch52.inc"
#include "roll52.inc"
#if !defined(MB_READER_TEST) || defined(MB_ARC_TEST64) || defined(TEST_LIBRARY59)
#include "arcroll64.inc"
#endif
#if !defined(MB_READER_TEST) || defined(TEST_LIBRARY59)
static void record59(unsigned);
static void recordArcade66(const Session48 *);
#endif
static int taleChapter123(unsigned id){
    touchBegin123();
    int ok=chapter48(id,0);
    touchEnd123();
    return ok;
}
static int tale48(unsigned resume,unsigned winner){
    unsigned checkpoint=loadsave48(),at;
    /* 0044FE40 retains the last BT until a destination script starts
       another battle. RT can return directly to that exact matchup. */
    unsigned battle78=session48.chapter;
    if(resume){
        if(session48.chapter>=59)return 0;
        at=branch52(mbChapters48+session48.chapter,winner,visited52);
    }else{
        int selected=storyEntry52(checkpoint);
        if(selected<0)return 0;
        at=selected;
        /* Replaying a cleared ending from the chart must not replace an
           active Continue entry. Use the same read-only mode as EXTRA. */
        if(at<59 && at!=checkpoint && mbChapters48[at].ending && read53(at)){
            Session48 saved=session48;
            session48=(Session48){.chapter=at,.stage=mbChapters48[at].stage};
            if(taleChapter123(at))storyCredits122(at);
            session48=saved;
            return 0;
        }
    }
    for(unsigned guard=0;guard<59 && at<59;guard++){
        const MbChapter48 *c=mbChapters48+at;
        session48.chapter=at;session48.stage=c->stage;
        if(c->win<59 || c->ending){checkpoint=at;save48(at);}
        if(!taleChapter123(at))return 0;
        if(c->pcpu!=255 && c->nchoice){
            int pick=c->nchoice>1?hero52(c):0;
            if(pick<0)return 0;
            if(c->nchoice>1){
                const Tail49 *after=tails49+at;
                if(play49(after->begin,after->count)&back48)return 0;
                mb_story_se78(0);
            }
            visited52|=1ULL<<at;save48(at);
            session48.player=c->choice[pick];session48.enemy=c->pcpu;
            return 1;
        }
        visited52|=1ULL<<at;
        if(c->win==255){
            if(c->ending){
                endings48|=1u<<c->ending;
#if !defined(MB_READER_TEST) || defined(TEST_LIBRARY59)
                record59(70+at);
#endif
                save48(255);
                storyCredits122(at);
                return 0;
            }
            /* Chart playback is not a battle result. Don't overwrite a
               live checkpoint, refund credits or offer a phantom retry. */
            if(!resume || winner!=1 || battle78>=59 ||
               mbChapters48[battle78].lose!=at){
                retry53(0);
                return 0;
            }
            /* 00414956 clears Continue as soon as credits run out.
               Otherwise keep the source chapter as the checkpoint. */
            save48(retries53?battle78:255);
            if(!retry53((int)retries53))return 0;
            /* 00414C10 -> 0044FE80 restores the last BT, including the
               MS choice. It never replays MD or asks for a new fighter. */
            const MbChapter48 *fight=mbChapters48+battle78;
            session48.chapter=battle78;
            session48.stage=fight->stage;
            session48.enemy=fight->pcpu;
            --retries53;
            save48(battle78);
            return 1;
        }
        at=branch52(c,0,visited52);
    }
    return 0;
}
#if !defined(MB_READER_TEST) || defined(TEST_MAP56)
static void map56(const Session48 *);
#endif
static int tour48(unsigned resume,unsigned winner){
    Session48 *s=&session48;
    if(!resume){
        int pick=roster48();if(pick<0)return 0;
        s->route=pick;s->round=0;
    }else if(winner==0){
        if(++s->round==10){
#if !defined(MB_READER_TEST) || defined(TEST_LIBRARY59)
            recordArcade66(s);
#endif
#if !defined(MB_READER_TEST) || defined(MB_ARC_TEST64) || defined(TEST_LIBRARY59)
            /* Save first. A live clear plays the same player-specific
               ending as the gallery, then goes straight to scene 25.
               No new book, menu image or CLEAR confirmation is needed. */
            if(ui48 || openView57(0,1))arcCredits64(s->player);
#endif
            return 0;
        }
    }else if(winner==3)return 0; /* declined in WinnerDemo */
    else if(winner==1){
        const char *list[]={"RETRY","RETURN TO MENU"};
        paper48(127);if(exitChoice120("CONTINUE ?",list,2)!=0)return 0;
    }
    const MbRoute48 *r=mbRoutes48+s->route;
    const unsigned char *match=r->battles[s->table][s->round];
    s->player=r->player;s->enemy=match[0];s->stage=match[1];
    int k=s->round==0?0:s->round==3?1:s->round==7?2:s->round==8?3:s->round==9?4:-1;
    if(k>=0 && (!resume || winner==0) && (!s->round || match[2])){
        s->chapter=r->scenes[k];
        if(!chapter48(s->chapter,0))return 0;
    }
#if !defined(MB_READER_TEST) || defined(TEST_MAP56)
    if(!resume || winner==0)map56(s);
#endif
    return 1;
}
#if !defined(MB_READER_TEST) || defined(EXTRA_TEST50)
#include "extra50.inc"
#endif
static __attribute__((noinline,noclone)) int reader48(unsigned resume,unsigned winner){
    static const char *menu[]={"ARCADE","STORY"};
    int launch=0;
    /* The final win records the unlock before opening the ED surface. */
    if(resume==1 && session48.kind==1 && !winner && session48.round==9){
        mb_music_stop34();
        launch=tour48(resume,winner);
        goto done;
    }
    /* EXTRA draws its own sheet and never uses the Re.ACT menu image.
       Skip the 614400-byte card read at entry and after every match. */
    int reselect=resume==4;
    if(!openView57((resume==1 || reselect) && session48.kind<=2,
                   reselect?session48.kind>=3:resume>=2 || (resume==1 && session48.kind>=3)))goto done;
    if(ui48->missing){
        const char *opts[]={"RETURN TO MENU"};
        fprintf(stderr,"[r65-mb] missing or invalid data\n");
        prompt48("CHECK  UX0:DATA/MBAACC/MB48",opts,1);
        goto done;
    }
    fprintf(stderr,"[r65-mb] reader resume=%u winner=%u chapter=%u round=%u\n",resume,winner,session48.chapter,session48.round);
#if !defined(MB_READER_TEST) || defined(EXTRA_TEST50)
    if(reselect){
        mb_music_stop34();
        if(session48.kind==1)launch=tour48(0,0);
        else if(session48.kind==2)launch=tale48(0,0);
        else if(session48.kind==3){
            if(loadExtra50())launch=campaign50(0,0);
            closeExtra50();
        }
        goto done;
    }
    if(resume==2 || resume==3 || (resume==1 && session48.kind>=3)){
        launch=extras50(resume==3?2:resume==1,winner);goto done;
    }
#endif
    if(!resume){
#if defined(MB_VITA) || defined(TEST_MBBOOK60)
        extern int mb_language60(void);
        if(!mb_language60() && !ui48->book)loadBook60(ui48);
#endif
        int pick=prompt48("MELTY BLOOD  /  RE.ACT",menu,2);
        if(pick<0)goto done;
        memset(&session48,0,sizeof session48);session48.kind=pick+1;
        close48();mb_music_stop34();
        int err=mb_opening48();
        if(!open48())goto done;
        if(ui48->missing){
            const char *opts[]={"RETURN TO MENU"};
            prompt48("CHECK  UX0:DATA/MBAACC/MB48",opts,1);goto done;
        }
        if(err<0)fprintf(stderr,"[r65-mb] opening failed %d\n",err);
    }else mb_music_stop34();
    if(session48.kind==1)launch=tour48(resume,winner);
    if(session48.kind==2)launch=tale48(resume,winner);
done:
    close48();
    if(!launch)memset(&session48,0,sizeof session48);
    return launch;
}

