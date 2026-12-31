/* Order is the classic suffix of the Chinese BgList, shared by the map
 * sheets and round captions. Keep the retail IDs for rematches/replays.
 * 68 refers to the real BG00.DAT, distinct from picker row zero (random).
 * The 8 Ver.B maps, BG00 and BG33 already ship in the R112 installation. */
#ifndef MB_BG_VERB50
#define MB_BG_VERB50 "ux0:data/mbaacc/extra50/bg/"
#endif
#ifndef VERB_BG33_PATH
#define VERB_BG33_PATH "app0:/bg33.dat"
#endif
#define CLASSIC113 1
typedef struct { unsigned id,bytes; const char *stem,*path; float light; } Classic113;
static const Classic113 levels113[]={
    {11,6207048,"bg11","app0:/classic113/bg11.dat",.1f},
    {14,5076404,"bg14","app0:/classic113/bg14.dat",.1f},
    {15,5076404,"bg15","app0:/classic113/bg15.dat",.1f},
    {33,9320812,"bg33",VERB_BG33_PATH,.1f},
    {68,5096908,"bg00","ux0:data/mbaacc/ext/0000/BG00.DAT",.1f},
    {69,11076492,"ac28",MB_BG_VERB50 "bg28.dat",.3f},
    {70,4651236,"ac02",MB_BG_VERB50 "bg02.dat",0},
    {71,4317732,"ac03",MB_BG_VERB50 "bg03.dat",.5f},
    {72,7537076,"ac05",MB_BG_VERB50 "bg05.dat",.3f},
    {73,9988352,"ac09",MB_BG_VERB50 "bg09.dat",.1f},
    {74,6289760,"ac16",MB_BG_VERB50 "bg16.dat",-.05f},
    {75,6486148,"ac17",MB_BG_VERB50 "bg17.dat",.1f},
    {76,20402828,"ac26",MB_BG_VERB50 "bg26.dat",0},
    {77,8658812,"re01","app0:/classic113/bg77.dat",0},
    {78,14640736,"re07","app0:/classic113/bg78.dat",0},
    {79,4436876,"re12","app0:/classic113/bg79.dat",-.05f},
    {80,6289760,"re16","app0:/classic113/bg80.dat",-.05f},
    {81,19189016,"re18","app0:/classic113/bg81.dat",.1f},
    {82,4555636,"bg11_s","app0:/classic113/bg82.dat",.1f},
    {83,4317732,"bg15_s","app0:/classic113/bg83.dat",.1f},
    {84,4423332,"bg33_s","app0:/classic113/bg84.dat",.1f}
};
enum { N113=sizeof levels113/sizeof levels113[0] };
static int slot113(unsigned id){
    if(id>=68 && id<=84)return (int)id-64;
    return id==11?0:id==14?1:id==15?2:id==33?3:-1;
}
#ifdef __vita__
static unsigned deny113;
enum { DENY113_BYTES=4*(100+N113+1) };
#endif
static void install113(X86Guest *g){
    if(!pool || !stage_count || RD32(g,TABLE)!=pool)return;
#ifdef __vita__
    if(!deny113)deny113=hle_heap_alloc_noreuse(DENY113_BYTES);
    if(!deny113 || !mb_span(g,deny113,DENY113_BYTES))return;
#endif
    for(unsigned k=0;k<N113;k++){
        const Classic113 *v=levels113+k;
        unsigned id=v->id,addr=pool+id*sizeof(Stage);
        Stage *e=entries+id;
        if(e->stem[0] && strcmp(e->stem,v->stem))continue;
        void *dst=mb_span(g,addr,sizeof *e);
        if(!dst)continue;
        *e=(Stage){.brightness=v->light,.selectable=1};
        memcpy(e->stem,v->stem,strlen(v->stem)+1);
        memcpy(dst,e,sizeof *e);
        WR32(g,TABLE+4*id,addr);
    }
}
#ifdef __vita__
/* 004B48E0 ignores IsSelectAble. Pass a private copy of the deny-list
 * containing the 21 extra IDs, without editing global entries or touching
 * the order of RNG draws. The list uses persistent pool storage. */
unsigned mb_random_list113(X86Guest *g,unsigned list){
    if(!deny113 || (list!=0x54cf68 && list!=0x54cebc))return list;
    unsigned n=0;
    for(;n<100;n++){
        unsigned id=RD32(g,list+4*n);
        if(id==UINT32_MAX)break;
        WR32(g,deny113+4*n,id);
    }
    if(n>=100)return list;
    for(unsigned i=0;i<N113;i++)WR32(g,deny113+4*n++,levels113[i].id);
    WR32(g,deny113+4*n,UINT32_MAX);
    return deny113;
}
#endif
