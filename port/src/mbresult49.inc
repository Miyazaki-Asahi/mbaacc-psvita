/* Re.ACT only. Include after the 640x480 reader's display and font helpers.
 * File order mirrors the native 07.p WMT records. No MBAACC guest state is
 * accessed here. The game thread reads the artwork; audio stays on its worker. */
extern void mb_win_line49(unsigned);
enum {
    winVoices49=293, winActorCount49=25, winRows49=313, winSheets49=30,
    winMeta49=16*(1+winVoices49), winActors49=winMeta49+32,
    winLines49=winActors49+winActorCount49*4,
    winPanel49=winLines49+winRows49*200,
    winNames49=winPanel49+128*32*2,
    winBox49=winNames49+winActorCount49*192*32*2,
    winPixels49=winBox49+512*160,
    winSound49=winPixels49+winSheets49*512*512*2
};
typedef struct {
    uint8_t opponent,divisor,sheet,reserved;
    uint16_t voice,length,text[96];
} WinQuote49;
_Static_assert(sizeof(WinQuote49)==200,"Unexpected result layout");

/* Check the installed bank before retiring the normal PC result demo. */
static FILE *win_open49(void){
    FILE *f=fopen(MB_DIR48 "results49.bin","rb");
    if(!f)return NULL;
    static const uint32_t layout[8]={49,winActorCount49,winRows49,winSheets49,
                                    winPanel49,winPixels49,winSound49,200};
    uint32_t hdr[4],meta[8];
    if(!load48(f,0,hdr,sizeof hdr) || memcmp(hdr,"MBWIN049",8) ||
       hdr[2]!=winVoices49 || hdr[3]<=winSound49 || hdr[3]>60000000 ||
       !load48(f,winMeta49,meta,sizeof meta) || memcmp(layout,meta,sizeof meta) ||
       fseek(f,0,SEEK_END) || ftell(f)!=(long)hdr[3]){
        fclose(f);return NULL;
    }
    return f;
}
static int win_rows49(FILE *f,unsigned actor,uint16_t span[2]){
    return actor<winActorCount49 && load48(f,winActors49+4*actor,span,4) &&
           span[1] && span[1]<=20 && span[0]+span[1]<=winRows49;
}
static __attribute__((noinline,noclone)) int mb_win_available49(unsigned player,unsigned enemy){
    FILE *f=win_open49();
    if(!f)return 0;
    uint16_t span[2];
    int ok=win_rows49(f,player,span) && win_rows49(f,enemy,span);
    fclose(f);
    return ok;
}

/* In 00412E50 a matching opponent has priority. The original retries a
 * uniformly chosen row with acceptance probability 1/divisor. The four
 * divisors in the supplied WMTs are 0 (always), 1, 3 and 10. */
static int win_choose49(FILE *f,unsigned actor,unsigned other,unsigned seed,WinQuote49 *out){
    uint16_t span[2];WinQuote49 rows[20];
    if(!win_rows49(f,actor,span) ||
       !load48(f,winLines49+span[0]*200u,rows,span[1]*200u))return 0;
    unsigned weights[20],total=0;
    for(unsigned pass=0;pass<2 && !total;pass++){
        unsigned key=pass?255:other;
        for(unsigned j=0;j<span[1];j++){
            const WinQuote49 *q=rows+j;
            unsigned d=q->divisor;
            if(d!=0 && d!=1 && d!=3 && d!=10)return 0;
            weights[j]=q->opponent==key?30/(d?d:1):0;
            total+=weights[j];
        }
    }
    if(!total)return 0;
    unsigned v=seed%total;
    for(unsigned j=0;j<span[1];j++){
        if(v>=weights[j]){v-=weights[j];continue;}
        const WinQuote49 *q=rows+j;
        if(q->sheet>=winSheets49 || q->length>96 ||
           (q->voice!=65535 && q->voice>=winVoices49))return 0;
        for(unsigned i=0;i<q->length;i++)
            if(q->text[i]!=65535 && q->text[i]>=7724)return 0;
        *out=*q;return 1;
    }
    return 0;
}

/* Track 98 is appended to the old music bank. A previous installation may
 * still have only the original twelve cues even when results49 is present. */
static int win_music49(void){
    FILE *f=fopen(MB_DIR48 "music48.bin","rb");
    if(!f)return 0;
    uint32_t hdr[3],cue[3];
    int ok=load48(f,0,hdr,sizeof hdr) && !memcmp(hdr,"MBMUS048",8) &&
           hdr[2]>=13 && load48(f,12+12*12,cue,sizeof cue) &&
           cue[0]==98 && cue[1]==33482400 && cue[2]==978651 &&
           !fseek(f,0,SEEK_END) && ftell(f)>=33974728;
    fclose(f);return ok;
}

/* Read directly into the existing portrait scratch tile in 32 KiB chunks. */
static int win_blit49(FILE *f,unsigned pos,unsigned x,unsigned y,unsigned w,unsigned h){
    if(!w || !h || w>640 || h>480 || x>640-w || y>480-h)return 0;
    for(unsigned first=0;first<h;){
        unsigned n=sizeof(ui48->tile)/(2*w);
        if(n>h-first)n=h-first;
        if(!n || !load48(f,pos,ui48->tile,2*n*w))return 0;
        for(unsigned r=0;r<n;r++){
            uint32_t *dst=ui48->out+(y+first+r)*640+x;
            for(unsigned j=0;j<w;j++){
                unsigned c=ui48->tile[r*w+j],a=c>>12;
                if(!a)continue;
                unsigned rgb=(((c&0xf00)<<8)|((c&0xf0)<<4)|(c&15))*17;
                dst[j]=a==15?0xff000000u|rgb:blend48(dst[j],rgb,a*17);
            }
        }
        first+=n;pos+=2*n*w;
    }
    return 1;
}
static int win_panel49(FILE *f){
    /* Original WIN01_M, source rectangle 512x160 at (45,290), scaled
       to the 550x170 destination specified by 004135A0. */
    uint8_t *mask=(uint8_t*)ui48->tile;
    for(unsigned band=0;band<5;band++){
        if(!load48(f,winBox49+band*32*512,mask,32*512))return 0;
        for(unsigned y=0;y<34;y++){
            const uint8_t *row=mask+(y*32/34)*512;
            uint32_t *dst=ui48->out+(290+34*band+y)*640+45;
            for(unsigned x=0;x<550;x++)dst[x]=blend48(dst[x],0,row[x*512/550]);
        }
    }
    return 1;
}
static int win_draw49(FILE *f,unsigned actor,unsigned stage,const WinQuote49 *q){
    paper48(stage>=1 && stage<=20?80+stage:127);
    box48(0,0,640,480,0x08050f,62);
    /* The source portrait starts at y=-32. Keep the native 512px scale. */
    if(!win_blit49(f,winPixels49+q->sheet*524288u+32*1024u,0,0,512,480) ||
       !win_blit49(f,winPanel49,374,0,128,32) ||
       !win_blit49(f,winNames49+actor*12288u,448,32,192,32))return 0;
    box48(0,31,640,2,0xffffff,224);
    box48(0,462,640,3,0xffffff,224);
    if(q->length){
        if(!win_panel49(f))return 0;
        int x=64,y=325;
        for(unsigned j=0;j<q->length;j++){
            if(q->text[j]==65535){x=64;y+=26;continue;}
            if(x>550 || y>415)return 0;
            glyph48(x,y,q->text[j]);x+=18;
        }
    }
    return 1;
}

static void mb_win_screen49(unsigned winner,unsigned player,unsigned enemy,unsigned stage){
    if(winner>1 || !ui48 || ui48->missing || !ui48->font)return;
    FILE *f=win_open49();
    if(!f)return;
    unsigned actor=winner?enemy:player,other=winner?player:enemy;
    WinQuote49 q;
    int ready=win_choose49(f,actor,other,now48(),&q) && win_draw49(f,actor,stage,&q);
    fclose(f);
    if(!ready)return;
    show48();
    if(ui48->missing)return;
    if(win_music49()){mb_bgm48(98);ui48->track=98;}
    mb_win_line49(q.voice);
    unsigned start=now48(),last=start;
    for(;;){
        unsigned k=edge48(),now=now48();
        if(k&(accept48|back48|SCE_CTRL_START))break;
        if(mb_line_live48())last=now;
        if((now-start>=2400000u && now-last>=550000u) || now-start>=30000000u)break;
    }
    mb_line48(65535);
    if(ui48->track==98){mb_bgm48(65535);ui48->track=65535;}
}
