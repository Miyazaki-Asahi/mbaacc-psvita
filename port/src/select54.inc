/* Modal campaigns keep their own route tables. Use the AACC artwork
 * without constructing the VS selector or taking ownership of the CPU. */
#include "selectdata54.inc"
#include "pick88.inc"
#ifdef MB_READER_TEST
#define SELECT54_FILE "build/select54.bin"
#else
#define SELECT54_FILE "app0:/select54.bin"
#endif
static unsigned index54(unsigned id){
    for(unsigned i=0;i<32;i++)if(selectIds54[i]==id)return i;
    return 32;
}
#include "storylayout55.inc"
/* Boss costumes have their own battle IDs, but share the original
 * idle CSEL sheet. Never pass these aliases back to the match loader. */
static unsigned castSlot55(unsigned mode,unsigned id){
    if(mode==1 && id==24)return 19;
    if(mode==4)switch(id){
        case 53:case 58:case 59:case 72:case 73:case 85:return id-50;
        case 16:return 3;
    }
    if(mode==3 && (id==26 || id==27))return 25;
    return id;
}
/* Reuse one CSEL decode buffer for both actors until this dialogue ends.
 * The reader is synchronous. No native fighter or texture handles change. */
static uint32_t *idlePixels60;
static unsigned idleLoan60;
static void beginCast60(void){
    if(!idlePixels60){
        idlePixels60=allocate51(192u*192u*sizeof *idlePixels60,&idleLoan60);
        if(idlePixels60)idlePixels60[0]=idlePixels60[192u*96u]=0;
    }
}
static void endCast60(void){
    release51(idlePixels60,&idleLoan60);idlePixels60=NULL;
}
/* The RASH05 script disables fighter 6 but keeps her partner on
 * stage. Do not change the 85 / 35 team used by actual matches. */
static unsigned dialogueSlot98(unsigned kind,unsigned id){
    return kind==4 && id==85?14:castSlot55(kind,id);
}
static unsigned talkPose60(unsigned mask,unsigned stamp){
    unsigned pose=0;
#if !defined(MB_READER_TEST) || defined(TEST_TALK55)
    extern unsigned mb_talk_pose60(unsigned,unsigned);
    unsigned kind=session48.kind;
    if(kind!=1 && kind!=3 && kind!=4)return 0;
    if(mask&1)pose=mb_talk_pose60(dialogueSlot98(kind,session48.player),stamp);
    if(mask&2)pose|=mb_talk_pose60(dialogueSlot98(kind,session48.enemy),stamp)<<14;
#else
    (void)mask;(void)stamp;
#endif
    return pose;
}
static void stageCast56(unsigned palette,unsigned mask){
#if !defined(MB_READER_TEST) || defined(TEST_TALK55)
    extern int mb_talk_stand55(unsigned,unsigned,unsigned,unsigned,uint32_t *);
    extern int mb_talk_pixels60(unsigned,unsigned,unsigned,unsigned,uint32_t *,uint32_t *);
    unsigned kind=session48.kind;
    if(kind!=1 && kind!=3 && kind!=4)return;
    unsigned p=dialogueSlot98(kind,session48.player),q=dialogueSlot98(kind,session48.enemy);
    if(palette>=36)palette=0;
    unsigned stamp=now48();
    for(unsigned side=0;side<2;side++)if(mask&(1u<<side)){
        unsigned id=side?q:p,color=side?(q==p && !palette):palette;
        if(kind==4){
            extern int mb_boss_pixels98(unsigned,unsigned,unsigned,unsigned,uint32_t *,uint32_t *);
            mb_boss_pixels98(id,side^bossRight98(),color,stamp,idlePixels60,ui48->out);
        }else if(idlePixels60)mb_talk_pixels60(id,side,color,stamp,idlePixels60,ui48->out);
        else mb_talk_stand55(id,side,color,stamp,ui48->out);
    }
#else
    (void)palette;(void)mask;
#endif
}
static void pageMark55(int x,int y){
    x+=3;y+=3;
    if(x<0 || x+19>width118() || y<0 || y+19>480)return;
    for(int v=0;v<18;v++)for(int u=0;u<18;u++){
        uint32_t *d=row118(y+v)+x+u;
        if(pageBits55[v]&(1u<<(17-u))){
            d[width118()+1]=0xff161616;*d=0xfffafafa;
        }else if(u<=v+13)*d=blend48(*d,0x030309,160);
    }
}
/* Reduce luminance before blending. A transparent portrait would reveal
 * the stage through the listener, unlike the MOD's dimmed second speaker. */
static uint32_t shade56(uint32_t c,int active){
    return active?c:((c&0xfcfcfcu)>>2)+((c&0xf8f8f8u)>>3);
}
static void stampName60(const uint16_t *tile,int side,int active){
    int lo=128,hi=-1;
    for(int j=0;j<32;j++)for(int i=0;i<128;i++)if(tile[128*j+i]>>12){
        if(i<lo)lo=i;
        if(i>hi)hi=i;
    }
    if(hi<lo)return;
    int x=(side?445:195)-(hi+lo)/2;
    for(int j=0;j<32;j++)for(int i=lo;i<=hi;i++){
        unsigned c=tile[128*j+i],a=c>>12;
        if(!a)continue;
        unsigned rgb=(((c&3840)<<8)|((c&240)<<4)|(c&15))*17;
        uint32_t *d=ui48->out+(nameY55+j)*640+x+i;
        *d=blend48(*d,shade56(rgb,active),a*17);
    }
    for(int i=0;i<256;i++){
        unsigned fade=i<=78?256:(256-i)*256/178;
        box48(side?639-i:i,lineY55,1,2,active?0xffffff:0x707070,fade);
    }
}
static void name56(FILE *file,unsigned position,int side,int active){
    if(load48(file,position,ui48->tile,128*32*2))stampName60(ui48->tile,side,active);
}
static void panelAacc54(int y,int face){
    if(y==winY55 || y==324){
        /* ST_WIN00: eight pixels of bleed above and below the rules,
           then the 26x62 tail. Leave the artwork visible in its notch. */
        box48(0,y,640,winHeight55,0,138);
        box48(0,y+8,640,2,0xffffff,256);
        if(!face){box48(0,y+134,640,2,0xffffff,256);return;}
        int right=face==2;
        int left=right?640-tailX55-28:tailX55;
        box48(0,y+134,left,2,0xffffff,256);
        box48(left+28,y+134,640-left-28,2,0xffffff,256);
        for(int j=0;j<63;j++){
            int span=26*(62-j)/62,base=left+(right?26-span:0);
            if(j>=10 && span>2)box48(base+2,y+134+j,span-2,1,0,138);
            box48(base,y+134+j,2,1,0xffffff,256);
            box48(base+span,y+134+j,2,1,0xffffff,256);
        }
        return;
    }
    /* Re.ACT STORY keeps the previously authored upper/lower holders. */
    box48(0,y,640,204,0x060814,190);
    if(face)box48(4,y+166,174,34,0x060814,150);
    box48(0,y,640,1,0xf0f5ff,216);
    box48(0,y+203,640,1,0xf0f5ff,216);
}
static void paintStamp54(const uint16_t *b,int x,int y,int w,int h,unsigned opacity){
    if(x<0 || y<0 || x+w>width118() || y+h>480)return;
    for(int j=0;j<h;j++){
        uint32_t *d=row118(y+j)+x;
        for(int i=0;i<w;i++){
            unsigned c=*b++,a=c>>12;if(!a)continue;
            unsigned rgb=(((c&3840)<<8)|((c&240)<<4)|(c&15))*17;
            d[i]=a==15 && opacity==256?0xff000000u|rgb:blend48(d[i],rgb,(a*17*opacity)>>8);
        }
    }
}
static int readStamp54(FILE *f,unsigned pos,int x,int y,int w,int h,unsigned opacity){
    Bank81 *bank=findBank81(f);
    if(!f || (!bank && fseek(f,(long)pos,SEEK_SET)))return 0;
    int rows=sizeof(ui48->tile)/(2*w);
    for(int j=0;j<h;){
        int n=h-j;if(n>rows)n=rows;
        if(bank){
            if(!readBank81(bank,pos+2u*w*j,ui48->tile,2u*w*n))return 0;
        }else if(fread(ui48->tile,2*w,n,f)!=(size_t)n)return 0;
        paintStamp54(ui48->tile,x,y+j,w,n,opacity);j+=n;
    }
    return 1;
}
static void mbName54(int y,unsigned id){
    if(id>=32)return;
    if(id==24)id=19;
    FILE *f=fopen(SELECT54_FILE,"rb");
    if(!f)return;
    readStamp54(f,selactorNames54+id*8192,27,y+166,128,32,256);
    fclose(f);
}


static void unpackScene54(void){expand119(ui48->out,ui48->scene,640*480);}
static unsigned char still54;
static unsigned previewId54,previewColor54;
/* CSEL layers 306 / 356 / 456. The selected actor is drawn between
 * the grid and the name plates. Cache the small foreground layers
 * so repeated animation frames do not re-open the atlas. */
/* PC 00486460: six stacked pages of six. The original player-one
 * strips extend beyond the left edge. Clip them before rasterizing. */
typedef struct {
    uint16_t strips[3][16][304],digits[16][160],random[16][80];
    unsigned colors[36],index,wild;
} Cards56;
typedef struct {
    uint16_t cursor[5][64*64],one[32*32],name[168*52];
    union { uint8_t caption[8][18*512]; Cards56 cards; };
} CselFront55;
static CselFront55 front55;
static int focusX55,focusY55,valid55,editing55,showRoute55;
static unsigned scriptStart55,routeWhen55;
static void script55(unsigned now){
    unsigned t=(now-scriptStart55)/24000;
    for(unsigned row=0;row<2;row++){
        unsigned offset=t+(row?0u:190u);
        int x=404-(int)(offset%1056),y=360+row*18;
        const uint8_t *a=front55.caption[(row+2*(offset/1056))&7];
        for(int j=0;j<18;j++){
            int left=x<0?-x:0,right=x+512>640?640-x:512;
            for(int k=left;k<right;k++){
                if(x+k>=300 && x+k<340 && y+j>=358 && y+j<380)continue;
                unsigned w=a[j*512+k];
                if(!w)continue;
                uint32_t *dst=ui48->out+(j+y)*640+x+k;
                *dst=blend48(*dst,0xd8b2b2,(w*195)>>8);
            }
        }
    }
}
static void stripe56(const uint16_t *p,int pitch,int x,int y,int width,unsigned opacity){
    int cut=x<0?-x:0;
    for(int j=0;j<16;j++)paintStamp54(p+j*pitch+cut,x+cut,y+j,width-cut,1,opacity);
}
static void cards56(void){
    Cards56 *c=&front55.cards;
    for(int page=5;page>=0;--page){
        int col=(c->index/6+page)%6;
        unsigned alpha=page?116:256;
        for(int j=0;j<7;j++){
            int i=col*6+j;
            int match=!page && (j==6?c->wild:(!c->wild && c->index==(unsigned)i));
            int x=-128+4*j+16*page+(match?32:0),y=290+16*j+3*page;
            stripe56(&c->strips[match?0:j==6?2:1][0][0],304,x,y,304,alpha);
            if(j==6){
                stripe56(&c->random[0][0],80,x+208,y,80,alpha);
            }else{
                box48(x+254,y+1,40,14,c->colors[i],alpha);
                if(!page){
                    stripe56(&c->digits[0][16*((i+1)/10)],160,x+258,y,16,256);
                    stripe56(&c->digits[0][16*((i+1)%10)],160,x+272,y,16,256);
                }
            }
        }
    }
}

static void frontSelect55(unsigned now){
    if(!valid55)return;
    if(!editing55){
        int x=focusX55,y=focusY55;
        unsigned step=((now-scriptStart55)/64000)%10;
        if(step>=5)step=9-step;
        paintStamp54(front55.cursor[step],x-8,y,64,64,256);
        paintStamp54(front55.one,x-8,y+31,32,32,256);
        if(showRoute55 && now-routeWhen55<1200000){
            char msg[24];snprintf(msg,sizeof msg,"ROUTE %d",showRoute55);
            label48(524,422,msg,0xf5decf);
        }
    }
    if(editing55==3)cards56();
    if(still54)paintStamp54(front55.name,20,400,168,52,256);
}
/* Both the icon coordinates and their 48x64 UV rectangles use the same
 * 40x45 pitch as the stock 63-slot selector. Empty slots stay transparent. */
static void cellPos55(unsigned page,int i,int *x,int *y){
    int col,row;
    if(page==2){
        row=i<5?0:i<26?1+(i-5)/7:i<31?4:5;
        col=row==0?i-2:row==5?0:row==4?i-28:(i-5)%7-3;
    }else if(page==1){row=i/5;col=i%5-2;}
    else{row=1+i/6;col=i%6-3;}
    *x=296+col*40+(page==0?20:0);*y=38+row*45;
}
static int selectDraw54(unsigned page,unsigned id,unsigned color,unsigned style,
                        int table,const int8_t *slots,int count,int active,int ex,int cn){
    FILE *f=fopen(SELECT54_FILE,"rb");uint8_t sig[8];
    still54=valid55=0;
    if(!f)return 0;
    ui48->bg=~0u;
    if(!load48(f,0,sig,8) || memcmp(sig,"SEL_A055",8) ||
       !load48(f,8,ui48->scene,sizeof ui48->scene))goto failed;
    unpackScene54();
    unsigned ix=index54(id);
    if(ix<32){
        const unsigned *v=figure55[ix];
        if(!readStamp54(f,v[0],v[1],v[2],v[3],v[4],256) ||
           !load48(f,sellabels54+ix*sizeof front55.name,front55.name,sizeof front55.name))goto failed;
        if(id==1){
            /* ARGB4444 subtitle. Keep the violet falloff of an interword gap. */
            static const unsigned char alpha[7]={13,8,3,1,1,4,9};
            for(unsigned y=33;y<49;y++)for(unsigned x=0;x<7;x++){
                uint16_t *pixel=&front55.name[168*y+63+x];
                unsigned a=((*pixel>>12)*alpha[x]+7)/15;
                *pixel=(uint16_t)((a<<12)|0x70f);
            }
        }
        if(englishPick88())pickName88(front55.name,ix);
    }
    if(!load48(f,selpointer54,&front55,sizeof front55.cursor+sizeof front55.one) ||
       (!editing55 && !load48(f,selscript54,front55.caption,sizeof front55.caption)))goto failed;
    if(editing55==3 && !load48(f,selcards54,&front55.cards,
       sizeof front55.cards.strips+sizeof front55.cards.digits+sizeof front55.cards.random))goto failed;
    if(!editing55){
        unsigned bytes=sellabels54-selicons54;
        uint16_t *icons=malloc(bytes);
        if(icons && !load48(f,selicons54,icons,bytes)){free(icons);icons=NULL;}
        int found=0;
        for(int i=0;i<count;i++){
            if(slots[i]<0)continue;
            unsigned k=index54((unsigned)slots[i]);
            int x,y;cellPos55(page,i,&x,&y);
            if(icons)paintStamp54(icons+k*48*64,x,y,48,64,256);
            else if(!readStamp54(f,selicons54+k*48*64*2,x,y,48,64,256))goto failed;
            if(i==active){focusX55=x;focusY55=y;found=1;}
        }
        free(icons);
        if(!found)goto failed;
        if(ex)label48(185,405,"EX",0xffdd81);
    }else{
        if(page==2 && editing55!=3){
            readStamp54(f,seloptions54+112*32*6+96*16*2,264,56,112,16,256);
            for(unsigned k=0;k<3;k++){
                if(style==k)box48(244,80+42*k,152,36,0x34165c,196);
                readStamp54(f,seloptions54+112*32*2*k,264,82+42*k,112,32,style==k?256:140);
            }
        }
        if(editing55==3){
            readStamp54(f,seloptions54+112*32*6,48,268,96,16,256);
            readStamp54(f,seloptions54+112*32*2*style,52,229,112,32,256);
        }else if(editing55!=2)readStamp54(f,seloptions54+112*32*6,272,212,96,16,256);
    }
    fclose(f);
    still54=ix<32;previewId54=id;previewColor54=color;valid55=1;
    (void)table;(void)cn;
    return 1;
failed:
    fclose(f);return 0;
}
static unsigned waitSelect54(void){
#if !defined(MB_READER_TEST) || defined(TEST_CAST54)
    extern int mb_cast54(unsigned,unsigned,unsigned,uint32_t *,uint32_t *);
    if(valid55){
        uint32_t *pixels=still54?malloc(192*192*4):NULL;
        for(int j=0;j<640*480;j++){
            unsigned c=ui48->out[j];
            ui48->scene[j]=((c>>8)&0xf800)|((c>>5)&0x7e0)|((c>>3)&31);
        }
        ui48->bg=~0u;
        unsigned start=now48(),prev=start,button=0;
        for(;;){
            if(!editing55)script55(prev);
            if(pixels)mb_cast54(previewId54,previewColor54,prev-start,pixels,ui48->out);
            frontSelect55(prev);show48();
            do{button=edgeUI65(prev);}while(!button && now48()-prev<16667);
            if(button)break;
            prev=now48();unpackScene54();
        }
        free(pixels);return button;
    }
#endif
    if(valid55){script55(now48());frontSelect55(now48());}
    show48();
    unsigned k;do{k=edge48();}while(!k);return k;
}

