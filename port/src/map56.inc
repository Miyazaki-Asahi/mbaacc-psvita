/* Next Stage for the non-guest ladders. The active stage, opponent and
 * history all come from the exact same route as commit50. No heap-backed
 * textures or PC scene objects survive a trip back to the reader. */
#include "mapdata56.inc"
#ifdef MB_READER_TEST
#define TOWNFILE56 "build/map56.bin"
#else
#define TOWNFILE56 "app0:/map56.bin"
#endif
#include "mapslide97.h"
#ifdef MB_READER_TEST
#define BOSS_MAP97 "build/r99/boss97.bin"
#else
#define BOSS_MAP97 "app0:/boss97.bin"
#endif
enum { bossFace97=176*106, bossName97=200*24, bossRow97=bossFace97+bossName97 };
/* The fixed stride is the native DDS rectangle minus transparent padding.
 * Only four rows can intersect y>=220. Load all their art before animation. */
static int bossRead97(unsigned first,unsigned count,int cn,uint16_t *out){
    char sig[8];
    FILE *file=fopen(BOSS_MAP97,"rb");
    if(!file)return 0;
    int ok=load48(file,0,sig,8) && !memcmp(sig,"BOSSM097",8)
        && load48(file,8+2*first*bossFace97,out,2*count*bossFace97)
        && load48(file,8+16*bossFace97+2*(first+(cn?8:0))*bossName97,
                  out+count*bossFace97,2*count*bossName97);
    fclose(file);
    return ok;
}
/* 0042EA39 requests BGM_085 ("Across") once after the map is ready.
 * Keep this in the AACC bank. Re.ACT track 85 and the Ver.B loop table
 * are unrelated. The next dialogue must reselect its own music. */
static int mapCue59(void){
#if !defined(MB_READER_TEST) || defined(TEST_STAGE_SOUND59)
    extern int mb_music34(const char *,unsigned);
#ifndef MB_READER_TEST
    if(g_valid_guest && (RD32(g_valid_guest,0x76dff8) || RD32(g_valid_guest,0x54c7a0)>2))return 0;
#endif
    ui48->track=65535;
    return mb_music34("bgmme85",~0u);
#else
    return 0;
#endif
}
static unsigned townOpponent56(const Session48 *s,int row){
    if(s->kind==4)return bosses50[row].cpu;
    if(s->kind==3)return opponents50[(4*s->route+s->table)*10+row].cpu;
    return mbRoutes48[s->route].battles[s->table][row][0];
}
static void townCache56(void){
    for(unsigned j=0;j<640*480;j++){
        unsigned c=ui48->out[j];
        ui48->scene[j]=((c>>8)&0xf800)|((c>>5)&0x7e0)|((c>>3)&31);
    }
    ui48->bg=~0u;
}
/* The AA map has its own packed subtitle, also used in the still fallback. */
static int townPlayerName92(FILE *f,unsigned player,int cn,uint16_t *name){
    if(!load48(f,(cn?townPN1_56:townPN0_56)[player],name,230*60*sizeof *name))return 0;
    if(player==1)for(unsigned y=43;y<=46;y++)
        memset(name+230*y+119,0,7*sizeof *name);
    return 1;
}
static int townBase56(FILE *f,const Session48 *s,int cn){
    unsigned char sig[8];
    unsigned player=castSlot55(s->kind,s->player),ix=index54(player);
    if(player>=52 || ix>=32 || s->stage>=60 || !townBG0_56[s->stage] || !townShade56[player])return 0;
    ui48->bg=~0u;
    if(!load48(f,0,sig,8) || memcmp(sig,"MAP_A058",8) ||
       !load48(f,8,ui48->scene,sizeof ui48->scene))return 0;
    unpackScene54();
    FILE *sel=fopen(SELECT54_FILE,"rb");if(!sel)return 0;
    const unsigned *v=figure55[ix];
    int ok=readStamp54(f,townShade56[player],8,0,384,480,230) &&
           readStamp54(sel,v[0],v[1],v[2],v[3],v[4],256) &&
           townPlayerName92(f,player,cn,ui48->scene);
    if(ok)paintStamp54(ui48->scene,0,383,230,60,256);
    fclose(sel);
    if(ok)townCache56();
    return ok;
}
static int townRoute56(FILE *f,const Session48 *s,int cn){
    int count=s->kind==4?8:10;
    if(s->round>=(unsigned)count || townOpponent56(s,s->round)!=s->enemy)return 0;
    if(!(readStamp54(f,(cn?townBG1_56:townBG0_56)[s->stage],120,18,512,32,256) &&
         readStamp54(f,(cn?townBG1_56:townBG0_56)[s->stage]+32768,376,58,256,32,256) &&
         readStamp54(f,(cn?townBG1_56:townBG0_56)[s->stage]+49152,384,92,256,128,256)))return 0;
    for(int i=0;i<count;i++){
        int x=264-20*(i-(int)s->round),y=326+32*(i-(int)s->round);
        if(y<280 || y+34>480)continue;
        int active=(int)s->round==i;
        unsigned n=active?256:i<(int)s->round?189:156;
        box48(x+28,y+11,271,20,active?0x471a6c:0x0c0d21,active?187:138);
        if(!readStamp54(f,townBar56[i],x,y,333,34,n))return 0;
        if(i>(int)s->round)continue;
        if(s->kind==4){
            uint16_t *pic=(uint16_t *)ui48->portrait50;
            if(bossRead97(i,1,cn,pic)){
                paintStamp54(pic,x+120+52,y-94+20,176,106,n);
                paintStamp54(pic+bossFace97,x+76+28,y+2+6,200,24,n);
                continue;
            }
        }
        unsigned opponent=townOpponent56(s,i);
        if(opponent>=86 || !townFace56[opponent] ||
           !readStamp54(f,townFace56[opponent],x+253,y-17,78,49,n) ||
           !readStamp54(f,(cn?townNames1_56:townNames0_56)[opponent],x+96,y+7,179,25,n))return 0;
    }
    return 1;
}
static void staticMap56(const Session48 *s){
    FILE *f=openBank81(TOWNFILE56,"MAP_A058",townBytes56,townBytes56);if(!f)return;
    int cn=mb_chinese50(),cue=0;
    uint16_t lamp[32*32];
    if(!townBase56(f,s,cn) || !load48(f,townLamp56,lamp,sizeof lamp))goto done;
    cue=mapCue59();
    unsigned at=townPoint56[s->stage],begin=now48(),phase=0;
    int x=at%640,y=at/640;
    /* Reveal the location before the route list covers the town. Skip
     * only this interstitial. Held confirm cannot advance the dialogue. */
    for(;;){
        unsigned now=now48(),ms=(now-begin)/1000;
        if(ms>=2450)break;
        unpackScene54();
        if(ms>=650 && !phase){
            if(!townRoute56(f,s,cn))break;
            townCache56();phase=1;
        }
        unsigned pulse=ms%600;
        if(pulse>300)pulse=600-pulse;
        if(!phase){
            if(!ms || ms<160)readStamp54(f,townIntro56,128,177,384,64,224);
            if(y>=256)readStamp54(f,townRay56,x-16,y-256,32,256,125);
            else readStamp54(f,townRay56+64*(256-y),x-16,0,32,y,125);
        }
        if(!phase || y<185 || x<192)paintStamp54(lamp,x-16,y-16,32,32,96+pulse/2);
        show48();
        do{
            unsigned k=edgeUI65(now);
            if(k&(accept48|back48|SCE_CTRL_START))goto done;
        }while(now48()-now<16667);
    }
done:
    if(cue)mb_music_stop34();
    ui48->bg=~0u;closeBank81(f);
}


#include "mapmotion57.inc"
