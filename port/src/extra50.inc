/* EXTRA shares the modal reader and the single system mixer. All offsets
 * are generated from the same local add-on build as extra50.bin. */
#include "extra_data50.inc"
#ifndef EXTRA_DIR50
#define EXTRA_DIR50 "ux0:data/mbaacc/extra50/"
#endif
extern void mb_extra_sound50(unsigned,unsigned),mb_extra_pause50(unsigned);
extern unsigned mb_extra_clock50(void);
extern int mb_extra_live50(void),mb_radio_begin50(unsigned),mb_radio_frame50(uint32_t *,unsigned);
extern void mb_radio_close50(void);
extern int mb_chinese50(void);
#define COUNT50(a) (sizeof(a)/sizeof((a)[0]))
static FILE *extraFile50;
static unsigned char *fontExtra50;
static unsigned glyphLoan51;
static uint16_t *codes50;
#include "extra_ui52.inc"
static void stopExtra50(void){mb_extra_sound50(0,0);mb_speech52(0);}
static unsigned char spacing52[extraGlyphs50];
#include "extrabook60.inc"
static int advance52(unsigned k){
    if(k>=extraGlyphs50)return 22;
    if(spacing52[k])return spacing52[k];
    const uint8_t *p=fontExtra50+242*k;
    int lo=22,hi=-1;
    for(int i=0;i<242;i++){
        if(!p[i])continue;
        int x=2*(i%11);if(x<lo)lo=x;if(x+1>hi)hi=x+1;
    }
    return spacing52[k]=hi<0?8:hi-lo<15?hi-lo+4:22;
}
static int loadExtra50(void){
    char magic[8];
    /* openBank81 validates the logical length in both formats. */
    extraFile50=openBank81(EXTRA_DIR50 "extra50.bin","MBXTRA50",extraBytes50,extraBytes50);
    if(!load48(extraFile50,0,magic,8)||memcmp(magic,"MBXTRA50",8))return 0;
    memset(spacing52,0,sizeof spacing52);
    if(loadExtraBook60()){openMod52();return 1;}
    fontExtra50=allocate51(extraBytes50-glyphAt50,&glyphLoan51);
    if(!fontExtra50 || !load48(extraFile50,glyphAt50,fontExtra50,extraBytes50-glyphAt50))return 0;
    openMod52();codes50=(uint16_t*)(fontExtra50+extraGlyphs50*242u);
    return 1;
}
static int extraRoot60;
int mb_extra_active65(void){return extraRoot60 || extraFile50!=NULL;}
static void closeExtra50(void){
    if(!extraRoot60)stopExtra50();
    extraRoot60=0;closeMod52();
    release51(localLines60?(void*)localLines60:fontExtra50,&glyphLoan51);
    if(extraBook60)fclose(extraBook60);
    extraBook60=NULL;localLines60=NULL;fontExtra50=NULL;codes50=NULL;
    closeBank81(extraFile50);
    extraFile50=NULL;
}
static void soundExtra50(unsigned id){
    if(id>=COUNT50(sound50))id=0;
    mb_extra_sound50(sound50[id].offset,sound50[id].samples);
}
static int width50(unsigned id){
    if(id>=COUNT50(lines50))return 0;
    const LineExtra50 *s=extraLine60(id);
    unsigned n=0,max=0;
    for(unsigned j=0;j<s->count;j++){
        n=codes50[s->begin+j]==65535?0:n+advance52(codes50[s->begin+j]);
        if(n>max)max=n;
    }
    return max;
}
/* extra50.bin was wrapped at 21 columns to leave room for an inline
 * portrait. Bits per line flag only those soft breaks, never the source
 * author's own newline. Recreate and verify with tests/talk55.py. */
static const unsigned char softBreak55[]={
    0x00,0x11,0x00,0x10,0x11,0x00,0x01,0x00,0x01,0x11,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x01,0x10,0x00,
    0x10,0x00,0x00,0x00,0x10,0x00,0x11,0x01,0x00,0x00,0x20,0x00,0x00,0x00,0x10,0x10,0x01,0x15,0x00,0x11,
    0x01,0x01,0x00,0x00,0x00,0x10,0x10,0x00,0x10,0x00,0x11,0x00,0x00,0x00,0x10,0x01,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x50,0x10,0x10,0x00,0x11,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x01,
    0x00,0x00,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x11,0x01,0x00,0x11,0x00,0x01,0x00,0x00,0x10,
    0x10,0x00,0x01,0x50,0x15,0x15,0x11,0x11,0x00,0x00,0x10,0x01,0x01,0x00,0x21,0x11,0x00,0x00,0x10,0x00,
    0x00,0x00,0x01,0x01,0x01,0x01,0x10,0x01,0x51,0x01,0x00,0x00,0x01,0x01,0x11,0x05,0x00,0x12,0x01,0x01,
    0x00,0x00,0x10,0x01,0x00,0x11,0x10,0x10,0x11,0x01,0x00,0x00,0x00,0x11,0x01,0x00,0x01,0x00,0x00,0x10,
    0x10,0x00,0x00,0x00,0x11,0x00,0x00,0x00,0x00,0x00,0x00,0x01,0x11,0x00,0x01,0x01,0x51,0x01,0x00,0x00,
    0x00,0x11,0x00,0x00,0x00,0x00,0x10,0x00,0x00,0x00,0x00,0x00,0x10,0x01,0x00,0x01,0x10,0x00,0x10,0x01,
    0x01,0x00,0x00,0x00,0x00,0x11,0x01,0x00,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x15,0x01,0x20,0x00,
    0x01,0x15,0x20,0x01,0x02,0x00,0x00,0x11,0x01,0x01,0x10,0x00,0x01,0x00,0x10,0x11,0x01,0x10,0x00,0x00,
    0x00,0x10,0x00,0x50,0x10,0x10,0x10,0x11,0x01,0x00,0x50,0x11,0x00,0x01,0x01,0x00,0x10,0x01,0x00,0x01,
    0x20,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x25,0x00,0x22,0x00,0x01,0x15,0x10,0x11,0x20,0x00,0x00,0x00,
    0x10,0x01,0x11,0x10,0x10,0x11,0x01,0x00,0x11,0x01,0x00,0x12,0x10,0x11,0x00,0x00,0x10,0x10,0x00,0x00,
    0x01,0x00,0x10,0x10,0x11,0x01,0x10,0x00,0x00,0x01,0x10,0x10,0x10,0x01,0x01,0x00,0x00,0x10,0x01,0x00,
    0x01,0x00,0x00,0x00,0x00,0x00,0x11,0x10,0x01,0x01,0x11,0x11,0x00,0x10,0x11,0x00,0x20,0x01,0x11,0x01,
    0x00,0x00,0x01,0x01,0x00,0x10,0x00,0x00,0x01,0x11,0x11,0x00,0x01,0x00,0x10,0x00,0x01,0x01,0x11,0x10,
    0x00,0x00,0x00,0x11,0x00,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x01,0x01,0x11,0x00,0x00,0x05,0x01,0x01,
    0x00,0x00,0x00,0x10,0x15,0x05,0x52,0x00,0x00,0x11,0x50,0x11,0x11,0x00,0x15,0x00,0x01,0x51,0x01,0x50,
    0x02,0x01,0x00,0x11,0x01,0x01,0x00,0x01,0x01,0x01,0x00,0x15,0x11,0x10,0x10,0x00,0x10,0x11,0x11,0x00,
    0x00,0x10,0x52,0x51,0x00,0x11,0x01,0x01,0x11,0x00,0x01,0x10,0x01,0x01,0x00,0x10,0x01,0x00,0x01,0x00,
    0x00,0x01,0x00,0x00,0x11,0x01,0x10,0x05,0x01,0x21,0x21,0x00,
};
static unsigned speechBreak55(unsigned id){
    return id/2<sizeof softBreak55?(softBreak55[id/2]>>(4*(id&1)))&15u:0u;
}
static void renderRange97(int x,int y,unsigned id,int width,unsigned first,unsigned visible,int speech,int mark){

    if(!codes50 || id>=COUNT50(lines50))return;
    const LineExtra50 *s=extraLine60(id);
    int left=x,raw=0,pitch=25;
    unsigned soft=0;
    if(width){
        unsigned rows=1,mask=soft=localLines60?0:speechBreak55(id);
        int run=0;
        for(unsigned j=0;j<s->count;j++){
            unsigned k=codes50[s->begin+j];
            if(k==65535){
                if(!(mask&1)){rows++;run=0;}
                mask>>=1;
            }else{
                run+=advance52(k);
                if(run>raw)raw=run;
            }
        }
        if(speech){pitch=speakPitch55(rows);y+=speakTop55(rows);}
    }
    int scale=raw>width?((width-2)*65536)/raw:65536;
    /* The Chinese BOSS book uses 20x22 cells at x=64. Keep authored
     * breaks, including mixed-script ligatures in the original font. */
    int bossCell=speech && localLines60 && mb_chinese50() && id>=767 && id<904;
    if(bossCell){
        const int cap=(20*65536+21)/22;
        if(scale>cap)scale=cap;
        y++; /* align the ink with the original top row at 55 */
    }
    int acc=0;
    for(unsigned j=0;j<s->count;j++){
        if(j>=visible)return;
        unsigned k=codes50[s->begin+j];
        if(k==65535){
            if(!(soft&1)){y+=pitch;x=left;acc=0;}
            soft>>=1;continue;
        }
        int span=advance52(k);
        x=left+(((acc-(22-span)/2)*scale)>>16);
        int glyph=(22*scale+32768)>>16;
        if(j>=first && k<extraGlyphs50 && x>-22 && y>-22 && x<width118() && y<480){
            const uint8_t *q=fontExtra50+242*k;
            for(int v=0;v<22;v++)if((unsigned)(y+v)<479)
                for(int u=0;u<glyph;u++)if((unsigned)(x+u)<(unsigned)width118()-1){
                    unsigned a;
                    if(bossCell && glyph==20){
                        /* Area filter, 11 original samples per 10 output pixels. */
                        unsigned t=u%10,i=u+u/10;
                        unsigned l=q[11*v+i/2]>>(i&1?0:4);
                        unsigned r=q[11*v+(i+1)/2]>>(i&1?4:0);
                        a=(((l&15)*(10-t)+(r&15)*(t+1))*17+5)/11;
                        /* Retain fine strokes when narrowing 22px Chinese glyphs. */
                        a+=(a*(255-a))>>8;
                    }else{
                        int source=scale==65536?u:(u*22+11)/glyph;
                        a=((q[11*v+source/2]>>(source%2?0:4))&15)*17;
                    }
                    if(!a)continue;
                    uint32_t *d=row118(y+v)+x+u;
                    d[width118()+1]=blend48(d[width118()+1],0x0a0510,a);*d=blend48(*d,0xfffafa,a);
                }
        }
        acc+=span;
    }
    if(mark && s->count)pageMark55(left+((acc*scale+32768)>>16),y);
}
static void renderLine60(int x,int y,unsigned id,int width,unsigned visible,int speech,int mark){
    renderRange97(x,y,id,width,0,visible,speech,mark);
}
static unsigned visible97(unsigned id,unsigned n){
    if(localLines60 && id<COUNT50(lines50) && n!=~0u && lines50[id].count)
        return (n*extraLine60(id)->count+lines50[id].count-1)/lines50[id].count;
    return n;
}
static void revealText58(int x,int y,unsigned id,int width,unsigned visible){
    renderLine60(x,y,id,width,visible97(id,visible),!!width,!!width);
}
static void fitText54(int x,int y,unsigned id,int width){revealText58(x,y,id,width,~0u);}
static void text50(int x,int y,unsigned id){
    if(localLines60)renderLine60(x,y,id,id>=4907?438:596,~0u,0,0);
    else fitText54(x,y,id,0);
}
static void mid50(int y,unsigned id){
    int w=width50(id),cap=id>=4907?438:596;
    if(localLines60 && w>cap)w=cap;
    text50((width118()-w)/2,y,id);
}
static void paint50(int x,int y,unsigned id){
    if(!id || id>=COUNT50(art50))return;
    const Art50 *a=art50+id;
    if(x<0 || y<0 || x+a->w>640 || y+a->h>480)return;
    if(a->opaque && a->w==640 && a->h==480){
        if(ui48->bg!=10000+id){
            if(!load48(extraFile50,a->pos,ui48->scene,sizeof ui48->scene)){paper48(127);return;}
            ui48->bg=10000+id;
        }
        for(unsigned j=0;j<640*480;j++){
            unsigned c=ui48->scene[j];
            ui48->out[j]=0xff000000|((c&0xf800)<<8)|((c&0x7e0)<<5)|((c&31)<<3);
        }
        return;
    }
    for(unsigned j=0;j<a->h;){
        unsigned n=sizeof(ui48->tile)/(2*a->w);if(n>a->h-j)n=a->h-j;
        if(!load48(extraFile50,a->pos+2*j*a->w,ui48->tile,2*a->w*n))return;
        for(unsigned l=0;l<n;l++)for(unsigned i=0;i<a->w;i++){
            unsigned c=ui48->tile[l*a->w+i],alpha=c>>12;if(!alpha)continue;
            unsigned pix=(((c&3840)<<8)|((c&240)<<4)|(c&15))*17;
            uint32_t *p=ui48->out+(y+j+l)*640+x+i;
            *p=blend48(*p,pix,alpha*17);
        }
        j+=n;
    }
}
enum { skipCaption102=0xffff };
static void labelExtra50(int y,const char *english,unsigned id){
    if(id==skipCaption102){
        extraText60((ExtraCanvas60){ui48->out,640,480,640},320,y+11,52+extraLanguage60(),0xffefdc);
        return;
    }
    if((mb_chinese50() || localLines60) && id)mid50(y,id);else center48(y-3,english,0xffefdc);
}
#include "extra_ui51.inc"
#include "palace117.inc"
static int chooseExtra50(const char *title,unsigned titleId,const char *const *labels,const unsigned short *ids,int n,int cur){
    for(;;){
        if(!strcmp(title,"EXTRA")){field51();extraIndex52(cur);}
        else if(!strcmp(title,"Audio Drama"))root117(0,cur);
        else{
            field51();
            if(strcmp(title,"EXTRA") || mb_chinese50())labelExtra50(92,title,titleId);
            for(int j=0;j<n;j++){
                int y=262-(n*61)/2+j*61;
                tab51(y,51,cur==j);labelExtra50(y+14,labels[j],ids && (j!=4 || strcmp(title,"EXTRA"))?ids[j]:0);
            }
            if(menu52)footer52(0);else bottom51(extraCross109()?"X  CONFIRM       O  BACK":"O  CONFIRM       X  BACK");
        }
        show48();
        unsigned k;do{k=edge48();}while(!k);
        if(k&back48)return -1;
        if(k&accept48)return cur;
#ifndef MB_READER_TEST
        if(cur==1 && n==6 && !strcmp(title,"EXTRA") && (k&SCE_CTRL_SQUARE))return n;
#endif
        if(k&(prev48|next48))cur=(cur+(k&next48?1:n-1))%n;
    }
}
static int askExtra50(int retry){
    static const char *const retryLabels[]={"RETRY","RETURN TO MENU"};
    static const char *const pauseLabels[]={"RESUME","BACK TO INDEX"};
    static const char *const yesNo[]={"NO","YES"};
    const unsigned short labels[]={uiLines50[17],uiLines50[16]};
    for(;;){
        int r=chooseExtra50(retry?"CONTINUE ?":"PAUSE",retry?0:uiLines50[15],retry?retryLabels:pauseLabels,uiLines50+(retry?11:8),2,0);
        if(r<=0)return retry?r==0:1;
        if(retry || chooseExtra50("RETURN TO INDEX ?",uiLines50[10],yesNo,labels,2,0)==1)return 0;
    }
}
#include "sanctuary50.inc"
/* Store only the original scene crop, expanding once per scene change.
 * Keep the RGB bands independent during interpolation. out is free until
 * unpackScene54 and scene is the same 565 frame used by paper48. */
static unsigned mixMap54(unsigned a,unsigned b,int k){
    return ((((a&0xff00ffu)*(4-k)+(b&0xff00ffu)*k+0x020002u)>>2)&0xff00ffu) |
           ((((a&0x00ff00u)*(4-k)+(b&0x00ff00u)*k+0x000200u)>>2)&0x00ff00u);
}
static int mapPaper54(unsigned stage){
    if(stage>=sizeof(mapScene54)/sizeof(*mapScene54) || !mapScene54[stage])return 0;
    if(ui48->bg!=20000+stage){
        FILE *f=fopen(SELECT54_FILE,"rb");
        if(!f)return 0;
        uint32_t *src=ui48->out;
        int ok=load48(f,mapScene54[stage],src,160*120*4);fclose(f);
        if(!ok)return 0;
        uint16_t *out=ui48->scene;
        for(unsigned y=0;y<480;y++){
            const uint32_t *a=src+160*(y/4),*b=y/4==119?a:a+160;
            unsigned c=mixMap54(*a,*b,y%4);
            for(unsigned x=0;x<160;x++){
                unsigned r=x==159?c:mixMap54(a[x+1],b[x+1],y%4);
                for(int k=0;k<4;k++){
                    unsigned v=mixMap54(c,r,k);
                    *out++=((v>>8)&0xf800)|((v>>5)&0x7e0)|((v>>3)&31);
                }
                c=r;
            }
        }
        ui48->bg=20000+stage;
    }
    unpackScene54();return 1;
}


/* ST_FACE tiles in the original EXTRA pack were downsampled to
 * 154px. Expand the original frame, including the -32 left crop,
 * without enlarging the reader or disturbing its background cache. */
/* The PC scripts assign portrait slots independently of the text cursor.
 * An empty FC 99 holder stays empty. Do not replace it with the opponent. */
#include "eventdata56.inc"
#ifdef MB_READER_TEST
#define EVENT_FILE56 "build/event56.bin"
#else
#define EVENT_FILE56 "app0:/event56.bin"
#endif
#include "bossbg98.inc"
static int chapterArt56(void){
    if(ui48->bg!=309700 && !takeNextBoss121(309700)){
        FILE *f=fopen(EVENT_FILE56,"rb");
        char tag[8];
        int ok=load48(f,0,tag,sizeof tag) && !memcmp(tag,"MBEVT056",8) &&
               load48(f,8,ui48->scene,sizeof ui48->scene);
        if(f)fclose(f);
        if(!ok){ui48->bg=~0u;return 0;}
        ui48->bg=309700;
    }
    unpackScene54();
    return 1;
}
static void extraFace56(unsigned face,int side,int active){
    const Art50 *a=art50+face;
    if(!a->w || a->w>256 || !a->h || a->h>256)return;
    for(unsigned j=0;j<a->h;){
        unsigned rows=sizeof(ui48->tile)/(2*a->w);
        if(rows>a->h-j)rows=a->h-j;
        if(!load48(extraFile50,a->pos+2*j*a->w,ui48->tile,2*a->w*rows))return;
        unsigned until=((j+rows)*256+a->h-1)/a->h;
        for(unsigned y=(j*256+a->h-1)/a->h;y<until;y++){
            const uint16_t *src=ui48->tile+(y*a->h/256-j)*a->w;
            uint32_t *dst=ui48->out+(224+y)*640;
            for(unsigned x=0;x<208;x++){
                unsigned c=src[x*a->w/256],alpha=c>>12;
                if(!alpha)continue;
                unsigned rgb=(((c&3840)<<8)|((c&240)<<4)|(c&15))*17;
                unsigned at=side?432+x:207-x;
                dst[at]=blend48(dst[at],shade56(rgb,active),alpha*17);
            }
        }
        j+=rows;
    }
}
#ifdef MB_READER_TEST
#define CLASSIC_BANK84 "build/r84/scene84.bin"
#else
#define CLASSIC_BANK84 "app0:/scene84.bin"
#endif
static FILE *classic84;
static int stageImage84(unsigned id){
    if(!classic84 || id>=COUNT50(backAt84) || !backAt84[id])return 0;
    if(ui48->bg!=30000+id){
        ui48->bg=~0u;
        if(!load48(classic84,backAt84[id],ui48->scene,sizeof ui48->scene))return 0;
        ui48->bg=30000+id;
    }
    unpackScene54();return 1;
}
static void pageBack58(const EventExtra50 *e,unsigned flags){
    if(bossBack98(e,flags))return;
    unsigned stage=e->bg>=60000?e->bg-60000:0;
    if(!stage)stage=session48.stage;
    if((flags&4) && chapterArt56()){ /* XH 9700 overrides GB 44. */ }
    else if(e->bg && e->bg<60000)paint50(0,0,e->bg);
    else if(e->type>=3){paper48(127);box48(0,0,640,480,0x060910,165);}
    else if(!(session48.kind==3 && stageImage84(stage)) && !mapPaper54(stage))paper48(stage && stage<=20?80+stage:81);
}
#include "event58.inc"
static void pageExtra50(const EventExtra50 *e){
    unsigned row=(unsigned)(e-pages50);
    unsigned flags=row<COUNT50(speakers56)?speakers56[row][2]:0;
    pageBack58(e,flags);
    int y=0;
    if(e->type<=2){
        unsigned face[2]={e->a,e->b};
        const unsigned char *names=row<COUNT50(speakers56)?speakers56[row]:NULL;
        for(unsigned side=0;side<2;side++)
            if(!names || names[side]>=99 || face[side]>=COUNT50(art50))face[side]=0;
        if(e->type<2 && (flags&3))stageCast56(extraColor53,flags&3);
        y=e->type==2?324:winY55;
        panelAacc54(y,e->type<2 && face[e->type]?e->type+1:0);
        if(e->type<2)for(unsigned side=0;side<2;side++){
            if(!face[side])continue;
            extraFace56(face[side],side,e->type==side);
            extraName60(names[side],side,e->type==side);
        }
        fitText54(speakX55,y-winY55,e->line,520);
    }else if(e->type==4){
        if(e->a){box48(0,12,640,143,0x140611,149);paint50(10,12,e->a);}
        if(e->b){box48(0,323,640,143,0x140611,150);paint50(480,323,e->b);}
        int upper=e->start?e->start==1:!e->b;
        y=upper?12:323;
        if(!(upper?e->a:e->b))box48(0,y,640,143,0x081129,176);
        text50(upper?167:22,y+11,e->line);
    }else{
        int lines=extraLine60(e->line)->rows;
        y=455-25*lines-28;
        box48(0,y,640,25*lines+32,0x0c0818,179);
        box48(0,y,640,1,0xffd3d9,155);
        text50(20,y+15,e->line);
    }
}
static int readScene50(unsigned id,unsigned palace){
    if(!id || id>=COUNT50(chapters50))return 1;
    const Section50 *c=chapters50+id;
    if(!palace && c->count && c->first+c->count<=COUNT50(speakers56))return readTalk58(id);
    unsigned music=0;
    for(unsigned i=0;i<c->count;i++){
        const EventExtra50 *e=pages50+c->first+i;
        if(e->type==5){
            stopExtra50();music=0;
            if(!sanctuary50(palace,e->start))return 0;
            ui48->bg=~0u;continue;
        }
        pageExtra50(e);show48();
        if(e->snd!=music){
            music=e->snd;
            if(music && music<COUNT50(sound50))mb_track52(sound50[music].offset,sound50[music].samples,0,2);
            else stopExtra50();
        }
        unsigned start=now48();
        for(;;){
            unsigned k=edge48();
            if(ui48->missing==2){stopExtra50();return 0;}
            if(k&back48){
                mb_extra_pause50(1);int again=askExtra50(0);
                mb_extra_pause50(0);
                if(!again){stopExtra50();return 0;}
                pageExtra50(e);show48();start=now48();continue;
            }
            if(k&SCE_CTRL_START){
                if(!palace){if(recap88)jump88=1;stopExtra50();return 1;}
                while(i+1<c->count && pages50[c->first+i+1].type!=5)i++;
                break;
            }
            if(k&accept48)break;
            if((k&SCE_CTRL_SQUARE) && i && pages50[c->first+i-1].type!=5){i-=2;break;}
            if(!palace && e->snd && now48()-start>700000 && !mb_line_live48())break;
        }
    }
    stopExtra50();return 1;
}

/* The mixer clock advances only when samples actually reach the output.
 * Hold a video frame throughout an underrun, a pause or a scene seek. */
static void radioPaint50(const Section50 *s,unsigned ms,int video){
    unsigned bg=0,first=0;
    for(unsigned j=0;j<s->count;j++){
        const EventExtra50 *e=pages50+s->first+j;
        if(e->start>ms)break;
        bg=e->bg;
        if(e->end<=ms)first=j+1;
    }
    if(!bg && s->count)bg=pages50[s->first].bg;
    if(video && mb_radio_frame50(ui48->out,ms)){}
    else if(bg)paint50(0,0,bg);else paper48(127);
    for(unsigned j=first>3?first-3:0;j<s->count;j++){
        const EventExtra50 *e=pages50+s->first+j;
        if(e->start>ms)break;
        if(e->end<=ms)continue;
        unsigned rows=extraLine60(e->line)->rows;
        int ph=25*(rows+1)+10;
        if(ph<126)ph=126;
        int y=video?480-25*(rows+1)-7:465-ph;
        if(e->type)y=video?20:40;
        if(y<0)y=0;
        int h=video?480-y:ph;
        if(video && e->type)h=25*(rows+1)+7;
        if(y+h>480)h=480-y;
        box48(0,y,640,h,0x020414,199);
        if(e->a)paint50(8,y+6,e->a);
        int x=e->a?130:14;
        if(e->b)text50(x,y+2,e->b);
        text50(x,y+27,e->line);
    }
    for(unsigned j=0;j<s->nnotes;j++){
        const Comment50 *n=notes50+s->notes+j;
        if(ms<n->start || ms>=n->end || n->end==n->start)continue;
        int x=640-(int)((uint64_t)(ms-n->start)*(640+width50(n->line))/(n->end-n->start));
        text50(x,(int)(65+n->y%282),n->line);
    }
    show48();
}
#include "drama53.inc"
static int libraryIndex50(int base,int count,int palace,int at){
    int n=at;
    unsigned flags=palace?progressHero53(0,0):0;
    for(;;){
        title117(palace);
        if(!palace)renderLine60(258,69,uiLines50[base==19?7:base==10?6:5],319,~0u,0,0);
        int start=n<3?0:n-2;
        if(start+6>count)start=count>6?count-6:0;
        for(int k=start;k<count && k<start+6;k++){
            int y=138+45*(k-start);
            unsigned id=palace?palaces50[k]:radioScenes50[base+k];
            if(k==n)ribbon117(0,y-18,640,37);
            char num[12];snprintf(num,sizeof num,"%02d",k+1);
            label48(68,y-15,num,k==n?0xffffff:0xbcd6fa);
            if(palace && !unlocked117(flags,k))
                ink117(119,y,palLocked117+extraLanguage60(),1,0xb0b6c5);
            else renderLine60(119,y-11,chapters50[id].title,465,~0u,0,0);
        }
        if(count>6){
            box48(609,120,2,262,0xadb6da,110);
            box48(608,120+262*start/count,4,262*6/count,0xffffff,229);
        }
        show48();
        unsigned k;do{k=edge48();}while(!k);
        if(k&back48)return -1;
        if((k&accept48) && (!palace || unlocked117(flags,n)))return n;
        if(k&(prev48|next48))n=(n+(k&prev48?count-1:1))%count;
    }
}
static void storiesExtra50(int palace){
    static const char *const groups[]={"PYRAMID NIGHT","LADIES IN THE WATER","ROJIURA RADIO"};
    int album=0;
    for(;;){
        if(!palace){
            album=chooseExtra50("Audio Drama",uiLines50[3],groups,uiLines50+5,3,album);
            if(album<0)return;
        }
        int from=palace?0:album==2?19:album==1?10:0;
        int count=palace?13:album==2?2:album==1?9:10;
        int at=0;
        while((at=libraryIndex50(from,count,palace,at))>=0){
            if(palace){
                unsigned flags=progressHero53(0,0);
                if(unlocked117(flags,at) && readScene50(palaces50[at],at+1) && ui48->missing!=2){
                    progressHero53(1,flags|(1u<<at));at=(at+1)%count;
                }
            }
            else {listen50(from,from+count,from+at);return;}
        }
        if(palace)return;
    }
}
#include "heroine53.inc"
#include "ladder53.inc"
#if !defined(MB_READER_TEST) || defined(TEST_MAP56)
#include "map56.inc"
#endif
#if !defined(MB_READER_TEST) || defined(TEST_LIBRARY59)
#include "library59.inc"
#endif
/* The Shiki ladder has a separate opening and five pre-fight scenes.
 * Use a single lookup for both scheduling and consuming the VS handoff. */
static unsigned bossFight98(unsigned round){
    static const unsigned char script[]={4,0,5,0,6,0,7,8};
    if(round>=COUNT50(script) || !script[round] || !bosses50[round].script)return 0;
    return bossScenes50[script[round]];
}
/* Only called on a completed Boss Rush loss. The reader runs once after
 * the results fade, never on a round KO or a redraw of the retry menu. */
static int bossRetry102(Session48 *s){
    if(s->losses102<3)++s->losses102;
    if(s->losses102<3)return askExtra50(1)?0:-1;
    const char *const items[]={"RETRY","SKIP THIS BOSS","RETURN TO MENU"};
    const unsigned short ids[]={uiLines50[11],skipCaption102,uiLines50[12]};
    return chooseExtra50("CONTINUE ?",0,items,ids,3,0);
}
static int campaign50(int resume,unsigned winner){
    Session48 *s=&session48;
    int boss=s->kind==4;
    if(!resume){
#ifndef MB_READER_TEST
        extern int mb_music34(const char *,unsigned);
        /* Play the Ver.B intro once, then loop its authored phrase. */
        if(!boss)mb_track52(verbBgm56,verbSamples56,verbLoop56,5);
        else mb_music34("bgmme99",0);
#endif
        int pick=routeExtra50(boss);
        mb_music_stop34();
        if(pick<0)return 0;
        s->route=pick;
    }
    if(s->route>=(boss?COUNT50(cast53):nPlayers50) || s->table>=4)return 0;
    const Route50 *r=boss?NULL:routes50+s->route;
    s->player=boss?cast53[s->route]:r->player;
    if(s->round>=(boss?COUNT50(bosses50):10u))return 0;
    int skipped=0;
    if(boss){
        if(resume==1 && winner==1){
            int action=bossRetry102(s);
            if(action!=0 && action!=1){s->losses102=0;return 0;}
            skipped=action==1;
        }
        if(resume!=1 || winner!=1 || skipped)s->losses102=0;
    }else if(resume && winner==3)return 0; /* declined in WinnerDemo */
    else if(resume && winner==1 && !askExtra50(1))return 0;
    /* Only advance the ladder. Never rewrite the actual winner or score.
     * A skipped last opponent can finish the story, but cannot unlock it. */
    int advance=resume==1 && (!winner || skipped);
    if(advance && ++s->round==(boss?COUNT50(bosses50):10u)){
        unsigned end=boss?(s->player==7?bossScenes50[9]:0):r->ending;
#if !defined(MB_READER_TEST) || defined(TEST_LIBRARY59)
        if(end && !skipped)record59(boss?65:40+s->route);
#endif
        if(end)readScene50(end,0);
        else if(!skipped){const char *items[]={"BACK TO INDEX"};chooseExtra50("CLEAR",uiLines50[14],items,uiLines50+9,1,0);}
        return 0;
    }
    int fresh=!resume || !winner || skipped;
    unsigned n=s->round;
    const Match50 *m=boss?bosses50+n:opponents50+(4*s->route+s->table)*10+n;
    s->stage=m->stage;s->enemy=m->cpu;s->chapter=0;
    /* Resolve the opening before NEXT STAGE, once per fresh run. */
    if(boss && !n && fresh){
        if(!readScene50(bossScenes50[introBoss53(s->player)],0))return 0;
    }
#if !defined(MB_READER_TEST) || defined(TEST_MAP56)
    if(boss && fresh)map56(s);
#endif
    if(fresh){
        if(boss){
            unsigned chapter=s->player==7?bossFight98(n):0;
#if !defined(MB_READER_TEST) || defined(TEST_POSTVS60)
            s->chapter=chapter;
#else
            /* Standalone reader fixtures have no native VS callback. */
            if(chapter && !readScene50(chapter,0))return 0;
#endif
        }else{
            unsigned id=!n?r->intro:!m->script?0:n==4?r->fifth:n==9?r->tenth:0;
            if(id && !readScene50(id,0))return 0;
#if !defined(MB_READER_TEST) || defined(TEST_MAP56)
            map56(s);
#endif
        }
    }
    return 1;
}
/* Called after the last VS worker slice is retired, before round one.
 * Clear the ticket before opening the reader so retries and repeated
 * end-of-scene calls cannot replay the chapter. */
#if !defined(MB_READER_TEST) || defined(TEST_POSTVS60)
void mb_after_vs60(void){
    if(session48.kind!=4 || session48.player!=7 || !session48.chapter ||
       session48.chapter!=bossFight98(session48.round) || ui48)return;
    unsigned chapter=session48.chapter;
    session48.chapter=0;
    if(!openView57(0,1))return;
    postVs60=1;
    if(loadExtra50())readScene50(chapter,0);
    else trace51("post VS extra failed",chapter,!!fontExtra50,!!extraFile50);
    closeExtra50();
    close48();
    postVs60=0;
}
#endif
#if !defined(MB_READER_TEST) || defined(TEST_REPLAY61)
#include "replayui61.inc"
#endif
static int extras50(int resume,unsigned winner){
    static const char *const items[]={"MBAC VER.B  /  ARCADE","AA BOSS RUSH","Audio Drama","HEROINE SANCTUARY","LIBRARY","REPLAY"};
    int launch=0,sel=session48.kind==4?1:0;
    if(resume)mb_music_stop34();
    /* The root, replay browser and native AA selector only use
       embedded UI masks. Defer the subtitle font, art/track banks and
       MOD sheet until a reader or a custom ladder really needs them. */
    for(;;){
        if(!resume){
#ifdef MB_VITA
            extraRoot60=1;
            mb_menu_sync60(1,mb_song60());
#endif
            sel=chooseExtra50("EXTRA",uiLines50[0],items,uiLines50+1,6,sel);
            if(sel<0)break;
#ifdef MB_VITA
            extraRoot60=0;
            mb_menu_sync60(0,mb_song60());
#endif
            if(sel==5){
#if !defined(MB_READER_TEST) || defined(TEST_REPLAY61)
                replayListUI61();
                if(playReady61 || ui48->missing==2)break;
#endif
                continue;
            }
#ifndef MB_READER_TEST
            /* Circle and Square both use the guest selector. Square keeps
             * the optional MOD starting-stage list after colour selection. */
            if(sel==1 || sel==6){
                session48=(Session48){.kind=4,.route=~0u,.chapter=sel==6};
                launch=1;break;
            }
#endif
        }
        if(!extraFile50 && !loadExtra50()){
            trace51("extra-fail",!!extraFile50,!!fontExtra50,extraBytes50);
            const char *opts[]={"BACK"};
            prompt48("CHECK  UX0:DATA/MBAACC/EXTRA50",opts,1);
            break;
        }
        if(!resume){
            if(sel==4){
#if !defined(MB_READER_TEST) || defined(TEST_LIBRARY59)
                library59();
                if(request59>=0 || ui48->missing==2)break;
#endif
                continue;
            }
            if(sel>=2){if(sel==3)heroine53();else storiesExtra50(0);continue;}
            memset(&session48,0,sizeof session48);
            session48.kind=sel+3;
            if(!sel){
                extern int mb_ver_b_op50(void);
                mb_ver_b_op50();
                ui48->last=poll48();
            }
        }
        if(resume==2){
            /* Resume after PC 427800 has completed the selection fade. */
            int table=0;
            int row=session48.chapter?chooseLadder53(1,session48.route,&table):0;
            session48.chapter=0;
            if(row<0){resume=0;continue;}
            session48.round=row;
        }
        if(campaign50(resume,winner)){launch=1;break;}
        resume=0;
    }
    closeExtra50();
    return launch;
}

