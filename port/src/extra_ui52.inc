/* Original icons and translated name plates from the local add-on. Only
 * the menu sheet stays resident; full figures stream through the reader tile. */
#include "extra_tables52.inc"
#ifdef MB_READER_TEST
#define MOD_FILE52 "build/extra52.bin"
#else
#define MOD_FILE52 "app0:/extra52.bin"
#endif
#if defined(MB_READER_TEST) && !defined(TEST_AUDIO52)
static void mb_speech52(unsigned snd){(void)snd;}
static void mb_track52(unsigned pos,unsigned count,unsigned loop,unsigned bank){(void)loop;(void)bank;mb_extra_sound50(pos,count);}
#else
extern void mb_speech52(unsigned);
extern void mb_track52(unsigned,unsigned,unsigned,unsigned);
#endif
#ifdef MB_READER_TEST
static unsigned extraMoon53,extraColor53;
#endif
static FILE *mod52;
static uint8_t *menu52;
enum {group52=296*40+163*32, keys52=8*group52, icons52=keys52+4*250*34, names52=icons52+33*56*57*2};
#include "extraui60.inc"
static void openMod52(void){
    char key[8];mod52=openBank81(MOD_FILE52,"EXMOD052",12718796u,8960292u);
    if(!load48(mod52,0,key,8) || memcmp(key,"EXMOD052",8)){
        if(mod52)closeBank81(mod52);
        mod52=NULL;return;
    }
    menu52=malloc(menuSize52);
    if(menu52 && !load48(mod52,8,menu52,menuSize52)){free(menu52);menu52=NULL;}
}
static void closeMod52(void){
    free(menu52);menu52=NULL;if(mod52)closeBank81(mod52);mod52=NULL;
}
static void mask52(int x,int y,unsigned offset,int w,int h,unsigned color){
    if(!menu52 || x<0 || y<0 || x+w>640 || y+h>480 || offset+w*h>menuSize52)return;
    const uint8_t *src=menu52+offset;
    for(int j=0;j<h;j++){
        uint32_t *p=ui48->out+(y+j)*640+x;
        for(int i=0;i<w;i++,src++)if(*src)p[i]=blend48(p[i],color,*src);
    }
}
static void sprite52(int x,int y,unsigned off,int w,int h){
    if(!mod52 || x<0 || y<0 || x+w>640 || y+h>480 || !w)return;
    while(h){
        int n=sizeof(ui48->tile)/(2*w);if(n>h)n=h;
        const uint16_t *src=ui48->tile;
        if(menu52 && off>=8 && off+2*w*n<=figurePos52)src=(const uint16_t*)(menu52+off-8);
        else if(!load48(mod52,off,ui48->tile,2*w*n))return;
        for(int j=0;j<n;j++){
            uint32_t *p=ui48->out+(y+j)*640+x;
            for(int i=0;i<w;i++){
                unsigned v=*src++;if(!(v>>12))continue;
                unsigned rgb=(((v&3840)<<8)|((v&240)<<4)|(v&15))*17;
                p[i]=blend48(p[i],rgb,(v>>12)*17);
            }
        }
        h-=n;y+=n;off+=2*w*n;
    }
}
static void footer52(int roster){
    box48(38,415,564,1,0xe2c7ff,124);
    extraText60((ExtraCanvas60){ui48->out,640,480,640},320,445,11+7*extraLanguage60()+!!roster,0xfff3ff);
}
static void field51(void);
static void text50(int,int,unsigned);
/* Values index the art sheet, not CharaNo. The PC Ver.B grid has
 * five active columns, with blank cells around the last two rows. */
static const int8_t gridB53[]={
    19, 7, 0,15,24,  8, 2, 1,11, 9,  4, 3,12,13,14,
    16,17,20,10,21, -1, 5,18, 6,-1, -1,-1,99,-1,-1
};
/* 00551D28, translated from CharaNo to cast53 indices. */
static const int8_t gridAA53[]={
    19,7,32,15,24,
    8,2,0,27,11,9,28,
    4,3,1,25,12,13,14,
    26,16,17,29,20,10,21,
    31,5,18,6,30,99
};
static const int8_t *grid53(int boss){return boss?gridAA53:gridB53;}
static int cell53(int boss,int pick){
    const int8_t *grid=grid53(boss);
    if(!boss && (pick==22 || pick==23))pick=21;
    for(int i=0;i<(boss?32:30);i++)if(grid[i]==pick)return i;
    return -1;
}
static int arrow53(int boss,int at,unsigned k){
    int w=boss?8:5,h=boss?4:6,x=at%w,y=at/w;
    int dx=k&SCE_CTRL_RIGHT?1:k&SCE_CTRL_LEFT?-1:0;
    int dy=dx?0:k&SCE_CTRL_DOWN?1:k&SCE_CTRL_UP?-1:0;
    if(boss){
        static const int first[]={0,5,12,19,26,31,32};
        int row=0;
        while(row<5 && at>=first[row+1])row++;
        int size=first[row+1]-first[row],col=at-first[row];
        if(dx)return first[row]+(col+size+dx)%size;
        row=(row+6+dy)%6;
        int n=first[row+1]-first[row];
        col+=(n-size)/2;
        return first[row]+(col<0?0:col>=n?n-1:col);
    }
    for(int i=0;i<(dx?w:h);i++){
        x=(x+dx+w)%w;y=(y+dy+h)%h;
        if(grid53(boss)[y*w+x]>=0)return y*w+x;
    }
    return at;
}
static void hints53(int group){
    box48(22,429,596,43,0x0b061c,214);
    box48(22,429,596,1,0xe2c7ff,160);
    unsigned row=(unsigned)group*2+!!mb_chinese50();
    if(menu52 && row<crossHintsCount109){
        if(extraCross109())
            extraText60((ExtraCanvas60){ui48->out,640,480,640},320,450,crossHints109+row,0xfff3ff);
        else mask52(33,436,tipPos53+row*574*29,574,29,0xfff3ff);
    }else center48(435,extraCross109()?"X CONFIRM   O BACK":"O CONFIRM   X BACK",0xffffff);
}
/* EXTRA indexes the selected player by grid position but CPUs by
 * fighter ID. The three Neco Chaos routes all share fighter 25.
 * Keep Re.ACT's F. Ciel and Ver.B's Hermes separate from the AA slots. */
static const char *fighterName84(unsigned id){
    switch(id){
        case 9:case 59:return "WALLACHIA";
        case 16:return "G AKIHA";
        case 19:return "POWERED CIEL";
        case 20:return "NECO ARC";
        case 25:return "NECO CHAOS";
        case 26:return "DAMIEN";
        case 27:return "G. CHAOS";
        case 28:return "KISHIMA KOUMA";
        case 29:return "SEIFUKU AKIHA";
        case 30:return "RIESBYFE";
        case 31:return "ROA";
        case 32:return "HERMES";
        case 33:return "RYOUGI SHIKI";
        case 34:return "NECO & MECH";
        case 35:case 85:return "KOHA & MECH";
        case 51:return "ARCHETYPE EARTH";
        case 53:return "H. AKIHA";
        case 58:return name48(8);
        case 72:return name48(22);
        case 73:return name48(23);
        default:return name48(id);
    }
}
static const char *playerName84(unsigned pick){
    if(pick==22)return "NECO CHAOS EX";
    if(pick==23)return "X NECO CHAOS";
    if(pick>=COUNT50(cast53))return "RANDOM";
    return fighterName84(cast53[pick]);
}
static int playerPlate84(int x,int y,unsigned pick,unsigned ink){
    if(extraLanguage60()!=2)return 0;
    const char *s=playerName84(pick);
    /* label48 uses a 13px advance with a 16px final glyph. */
    label48(x+(232-3-13*(int)strlen(s))/2,y+2,s,ink);
    return 1;
}
static void panel53(int pick){
    field51();
    box48(16,86,248,312,0x0b061c,214);
    box48(16,86,248,1,0xd9aaff,208);
    box48(16,397,248,1,0xd9aaff,208);
    if(pick==99){label48(104,227,"RANDOM",0xffdeb3);return;}
    sprite52(23,96,figurePos52+pick*234*242*2,234,242);
    box48(25,349,230,1,0xdcb9ff,128);
    if(playerPlate84(24,355,pick,0xffedd3))return;
    if(menu52)mask52(24,355,names52+pick*232*35,232,35,0xffedd3);
    else if(pick<nPlayers50)text50(36,363,routes50[pick].name);
    else{char t[16];snprintf(t,sizeof t,"ID  %02u",cast53[pick]);label48(92,356,t,0xffedd3);}
}
static void icon53(int x,int y,int q,int n,int on){
    box48(x-3,y-3,n+6,n+6,on?0xffde8c:0x160826,256);
    box48(x-1,y-1,n+2,n+2,on?0xffffff:0x8750a6,248);
    if(q==99){label48(x+n/2-6,y+n/2-15,"?",0xffffff);return;}
    const uint16_t *src=menu52?(const uint16_t*)(menu52+icons52+q*56*57*2):ui48->tile;
    if(!menu52 && !load48(mod52,8+icons52+q*56*57*2,ui48->tile,56*57*2))return;
    for(int v=0;v<n;v++){
        uint32_t *p=ui48->out+(v+y)*640+x;
        for(int u=0;u<n;u++){
            unsigned c=src[((2*v+1)*57/(2*n))*56+(2*u+1)*56/(2*n)];
            unsigned rgb=(((c&3840)<<8)|((c&240)<<4)|(c&15))*17;
            p[u]=blend48(p[u],rgb,(c>>12)*(on?17:13));
        }
    }
}
static void roster52(int boss,int pick,int table){
    int8_t slots[32];
    int nslots=boss?32:30;
    for(int i=0;i<nslots;i++){
        int q=grid53(boss)[i];slots[i]=q<0 || q==99?q:cast53[q];
    }
    if(selectDraw54(1+boss,pick==99?99:cast53[pick],extraColor53,extraMoon53,table,
                    slots,nslots,cell53(boss,pick),pick==22,mb_chinese50()))return;
    panel53(pick);
    const int8_t *grid=grid53(boss);
    int active=cell53(boss,pick);
    for(int i=0;i<(boss?32:30);i++){
        if(grid[i]<0)continue;
        int x=boss?277+45*(i%8):300+62*(i%5);
        int y=boss?141+48*(i/8):87+52*(i/5);
        icon53(x,y,grid[i],boss?39:46,i==active);
    }
    char t[36];
    if(boss){
        label48(371,93,"AA BOSS RUSH",0xffe4b5);
        snprintf(t,sizeof t,"%s   %02u",extraMoon53==1?"FULL":extraMoon53==2?"HALF":"CRESCENT",extraColor53+1);
        label48(365,350,t,0xe6ceff);
    }else{
        snprintf(t,sizeof t,"L / R   ROUTE  %d / 4",table+1);
        label48(308,388,t,0xe6ceff);
        if(pick==21 || pick==22)label48(30,397,pick==22?"START  NORMAL":"START  EX",0xffe1a1);
    }
    hints53(boss);
}

