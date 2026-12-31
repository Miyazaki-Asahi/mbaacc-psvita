/* PC menu and battle bridge. Keep the original ARCADE_MODE and its state intact.
 * The reader is modal and only runs at committed menu/result boundaries. */
#include "x86rt.h"
#include "mb_psvmem.h"
#include "language50.inc"
extern uint32_t hle_heap_alloc(uint32_t);
extern unsigned mb_device44;
extern void f_0042BA50(X86Guest *),f_00429020(X86Guest *);
extern void f_0042B460(X86Guest *),f_0043B120(X86Guest *);
extern void mb_stage_prepare47(X86Guest *,unsigned);
extern void mb_ex_map53(X86Guest *,int);
typedef struct {
    unsigned kind,player,enemy,stage,route,table,round,chapter,losses102;
} Session48;
static Session48 session48;
static unsigned extraMoon53,extraColor53,colorMB56,moonMB57;
/* A crash or a failed stdio redirect must not lose menu diagnostics.
 * Use the display thread's bounded performance ring, never the render queue. */
static __attribute__((noinline)) void trace51(const char *phase,unsigned x,unsigned y,unsigned z){
    extern void mb_measure40(const char *,int);
    static const char hex[]="0123456789ABCDEF";
    char msg[112]="[r65-mb] ";unsigned len=9;
    while(*phase && len<72)msg[len++]=*phase++;
    unsigned values[]={x,y,z};
    for(unsigned i=0;i<3;i++){
        msg[len++]=' ';
        for(int n=28;n>=0;n-=4)msg[len++]=hex[(values[i]>>n)&15];
    }
    msg[len++]='\n';mb_measure40(msg,len);
}
#include "rare50.inc"
#include "replay61.inc"
/* 0 Current Code, 1 Re.ACT, 2 Act Cadenza Ver.B. The legacy
 * story sessions select their presentation. Never change live peer semantics. */
int mb_system73(void){
#if defined(MB_VITA) && defined(__arm__)
    /* Network presentation is Current Code from lobby entry to disconnect.
     * The saved offline theme remains untouched. */
    extern int mb_link_live63(void);
    if(mb_link_live63() || (g_valid_guest && RD32(g_valid_guest,0x55d1d0)==100))return 0;
#endif
    if(session48.kind==1 || session48.kind==2)return 1;
    if(session48.kind==3)return 2;
    if(session48.kind)return 0;
#if defined(MB_VITA) && defined(__arm__)
    extern int mb_replay_system73(void);
    int replay=mb_replay_system73();
    if(replay>=0)return replay;
    if(!systemPref73 || !g_valid_guest)return 0;
    unsigned m=RD32(g_valid_guest,0x562a74);
    if(m==1 || m==0x11 || m==0x1010)return systemPref73;
#endif
    return 0;
}
int mb_ver_b50(void){return session48.kind==3;}
int mb_boss_rush58(void){return session48.kind==4;}
static int reader48(unsigned resume,unsigned winner);
#ifdef MB_VITA
static void arcCancel64(void);
#endif
#include "results48.inc"

static void assign48(X86Guest *g,unsigned field,const char *s,unsigned len){
    unsigned char *p=mb_span(g,field,24);
    memset(p,0,16);memcpy(p,s,len);
    WR32(g,field+16,len);WR32(g,field+20,15);
}
static void insert48(X86Guest *g){
    unsigned vec=g->r[6],slot=g->r[3];
    if(!mb_span(g,vec,16) || !mb_span(g,slot,4))return;
    unsigned b=RD32(g,vec+4),e=RD32(g,vec+8);
    if(!mb_span(g,b,4) || e-b!=4)return;
    unsigned first=RD32(g,b);
    unsigned char *from=mb_span(g,first,0x58);
    if(!from || RD32(g,first)!=0x53604c || memcmp(from+0x40,"ARCADE_MODE",12) ||
       RD32(g,first+0x38)!=15 || RD32(g,first+0x54)!=15)return;
    for(unsigned extra=0;extra<2;extra++){
    unsigned item=hle_heap_alloc(0x58);
    unsigned char *dest=mb_span(g,item,0x58);
    if(!dest)return;
    memcpy(dest,from,0x58);
    assign48(g,item+0x24,extra?"EXTRA":"MELTY BLOOD",extra?5:11);
    assign48(g,item+0x40,extra?"MB_EXTRA":"MB_REACT",8);
    /* PC grows the vector, creates its label list and later destroys each item.
       Preserve the second insertion's stack slot even on vector relocation. */
    unsigned orig=RD32(g,slot),ip=g_x86_insn,fn=g_x86_cur;
    X86Guest saved=*g;
    WR32(g,slot,item);
    f_0042BA50(g);
    *g=saved;
    WR32(g,slot,orig);
    /* 429710 accepts only keys registered in the group's 28-byte
       string vector. Use the original allocator and destructor for both. */
    unsigned sp=g->r[4]-8;
    g->r[4]=sp;g->r[2]=item+0x40;
    WR32(g,sp,0x429f1e);WR32(g,sp+4,vec-0x48);
    f_00429020(g);*g=saved;
    g_x86_insn=ip;g_x86_cur=fn;
    }
}
__attribute__((noinline,noclone)) int mb_continue48(unsigned winner){
    return reader48(1,winner);
}
/* Story and preassigned ladders bypass the entire scene 20 constructor.
 * 4288D0 builds both match records and populates 76FC20/770EC0. A scene
 * switch alone would leave the previous opponent and battle tables active. */
static unsigned fighter50(unsigned id){
    if(session48.kind<=2 && id==24)return 19; /* Re.ACT Powered Ciel */
    if(session48.kind==3 && (id==26 || id==27) && id!=rareActor50)return 25;
    if(id==82)return 32;                     /* boss table aliases HERMES */
    return id;
}
static unsigned style50(unsigned id){
    switch(id){
    case 53:return 8; /* B_AKIHA_8.TXT */
    case 16:case 58:case 59:case 72:case 73:case 85:return 9;
    default:return 0;
    }
}
static int pair50(unsigned id){
    return ((rareActor50==26 && id==26) || id<=20 || id==22 || id==23 || id==25 || id==27 ||
            (id>=28 && id<=35) || id==51 || id==53 || id==58 ||
            id==59 || id==72 || id==73 || id==85);
}
static __attribute__((noinline,noclone)) int commit50(X86Guest *g){
    unsigned stage=session48.stage;
    const unsigned obj=0x773158u,sp=g->r[4];
    if(!mb_device44 || session48.kind<1 || session48.kind>5 ||
       RD32(g,0x562a74)!=0x11 || (RD32(g,0x55d1d0)!=20 && RD32(g,0x55d1d0)!=8) ||
       sp<16 || !mb_span(g,sp-8,8))return 0;
    rarePrepare50(g);
    mb_ex_map53(g,session48.kind==3 && stage==33 && session48.enemy==27);
    unsigned ids[2]={fighter50(session48.player),fighter50(session48.enemy)};
    if(!pair50(ids[0]) || !pair50(ids[1])){
        fprintf(stderr,"[r65-mb] invalid pairing %u %u\n",ids[0],ids[1]);
        memset(&session48,0,sizeof session48);
        WR32(g,0x55d1d0,25);WR8(g,0x55dec3,1);return 0;
    }
    if(session48.kind<=2){
        if(stage==11)stage=10;
        if(stage==14 || stage==15)stage=3;
    }
    if(!stage || stage>99 || !RD32(g,0x74fc08+4*stage))stage=8;
    WR32(g,0x74fd98,stage);mb_stage_prepare47(g,stage);
    WR32(g,0x76e988,stage);
    WR32(g,0x74d99c,1);WR32(g,0x74d9b8,1);
    /* This path bypasses 0048C880. Recreate the VS_CPU ownership and
       option fields it writes at 0048C8EF, 0048CA7F and 0048CAA1.
       004289B0 sets the controller number but never sets the CPU flag.
       00449080 copies that flag into the loader; 00448D82 in turn binds
       actor+7 to either the local input reader or the PC AI. */
    WR8(g,0x55df0f,0);
    unsigned cfg=RD32(g,0x554140);
    unsigned setting=cfg && mb_span(g,cfg,0x164)?RD32(g,cfg+0x160):2u;
    for(unsigned side=0;side<2;side++){
        unsigned slot=0x74d83c+44*side, cursor=0x74d8ec+36*side;
        WR32(g,slot-4,side);WR32(g,slot+0x1c,setting);
        WR32(g,0x74d978+side*4,1u-side);
        unsigned color=side && ids[0]==ids[1],style=style50(ids[side]);
        if(session48.kind==1){
            if(!side){color=colorMB56;style=moonMB57<3?moonMB57:0;}
            else if(ids[0]==ids[1])color=!colorMB56;
        }else if(session48.kind==3 || session48.kind==4){
            if(!side){
                color=extraColor53<36?extraColor53:0;
                if(extraMoon53<3)style=extraMoon53;
            }else if(ids[0]==ids[1])color=!extraColor53;
        }
        /* Re.ACT retains its classic lock. Ver.B's chosen 1P style must
           reach both the VS cursor and the worker on every ladder round. */
        if(session48.kind<=2 && style<=2)style=0;
        WR32(g,slot,color);WR32(g,slot+4,ids[side]);WR32(g,slot+8,0);
        WR32(g,slot+12,side);WR32(g,slot+16,style);WR32(g,slot+20,1);
        WR32(g,cursor,5);WR32(g,cursor+4,0);WR32(g,cursor+16,ids[side]);
        WR32(g,cursor+20,style);WR32(g,cursor+24,color);
    }
    /* A temporary guest call frame, never an update, draw, input or
       character-select allocation. 4288D0 only reads obj+0x38 in VS_CPU. */
    X86Guest saved=*g;
    unsigned ip=g_x86_insn,fn=g_x86_cur,prev=RD32(g,obj+0x38);
    WR32(g,obj+0x38,0);
    g->r[4]=sp-8;g->r[6]=obj;
    WR32(g,sp-8,0x4276e4);WR32(g,sp-4,obj);g_x86_insn=0x4276df;
    x86_call(g,0x4288d0u);
    g->r[4]=sp-4;g->r[6]=obj;
    WR32(g,sp-4,0x4278c0);g_x86_insn=0x4278bb;
    x86_call(g,0x428ae0u);
    *g=saved;g_x86_insn=ip;g_x86_cur=fn;
    WR32(g,obj+0x38,prev);
    fprintf(stderr,"[r65-mb] direct kind=%u p1=%u cpu=%u stage=%u round=%u chapter=%u scene=%u\n",
            session48.kind,ids[0],ids[1],stage,session48.round,session48.chapter,RD32(g,0x55d1d0));
    return 1;
}
static int awaitingBoss57(void){return session48.kind==4 && session48.route==~0u;}
static int finishBoss57(X86Guest *g);
/* 42A060 is ARCADE_MODE's original setup. With "versus on entry"
 * configured it can start a two-player mode. Override just that option
 * during setup for this single-player ladder and restore it immediately. */
static unsigned single57(X86Guest *g,unsigned *slot){
    unsigned cfg=RD32(g,0x554140);
    *slot=cfg && mb_span(g,cfg,0x150)?cfg+0x14c:0;
    if(!*slot)return 0;
    unsigned old=RD32(g,*slot);
    WR32(g,*slot,0);return old;
}
static void reenter57(X86Guest *g){
    X86Guest old=*g;
    unsigned ip=g_x86_insn,fn=g_x86_cur,sp=g->r[4],slot;
    if(sp<16 || !mb_span(g,sp-8,8))return;
    unsigned setting=single57(g,&slot);
    WR8(g,0x55df0f,0);
    g->r[4]=sp-8;WR32(g,sp-8,0x42b486);WR32(g,sp-4,0);
    g_x86_insn=0x42b481;
    x86_call(g,0x42a060);
    *g=old;g_x86_insn=ip;g_x86_cur=fn;
    if(slot)WR32(g,slot,setting);
    WR32(g,0x55d1d0,20);WR8(g,0x55dec3,1);
}
static int mb_launch50(X86Guest *g,unsigned root){
    int boss=awaitingBoss57();
    const char *key=boss?"ARCADE_MODE":"VS_CPU";
    unsigned n=boss?11:6,slot=0,setting=boss?single57(g,&slot):0;
    if(RD32(g,root+0x38)>=16){
        /* Retain the PC string's allocation so 42B9A4 can release it. */
        memcpy(mb_span(g,RD32(g,root+0x24),n+1),key,n+1);
        WR32(g,root+0x34,n);
    }else assign48(g,root+0x24,key,n);
    WR8(g,0x55df0f,0);
    f_0042B460(g); /* use PC menu setup and the caller's real return slot */
    if(slot)WR32(g,slot,setting);
    if(!boss)commit50(g);
    return 1;
}


static int startEnding59(X86Guest *);
static int endingHook59(X86Guest *,unsigned);
static void restoreEnding59(X86Guest *);
#include <stdlib.h>
#include "goodbye65.inc"
static int choose48(X86Guest *g){
    unsigned root=RD32(g,0x76e6d4);
    if(!mb_span(g,root,0x40))return 0;
    unsigned n=RD32(g,root+0x34),cap=RD32(g,root+0x38);
    unsigned address=cap>=16?RD32(g,root+0x24):root+0x24;
    const char *key=(const char*)mb_span(g,address,8);
#ifdef MB_VITA
    if(n==9 && cap>=9 && mb_span(g,address,9) && !memcmp(key,"EXIT_GAME",9)){
        goodbye65();g->r[0]=1;g->r[4]+=4;return 1;
    }
#endif
    if(!key || n!=8 || cap<n)return 0;
    int extra=!memcmp(key,"MB_EXTRA",8);
    if(!extra && memcmp(key,"MB_REACT",8))return 0;
    trace51("enter extra/cap/site",extra,cap,g_x86_insn);
#ifdef MB_VITA
    if(!extra)mb_menu_sync60(-1,mb_song60());
#endif
#if defined(__vita__) && defined(__arm__)
    extern void mb_extra_boundary71(int),mb_title_close(void);
    mb_title_close();
    if(extra)mb_extra_boundary71(1);
#endif
    int launch=reader48(extra?2:0,0);
    trace51("leave extra/launch/kind",extra,launch,session48.kind);
    if(launch){
        return mb_launch50(g,root);
    }
    if(extra && (repStart61(g) || startEnding59(g))){
        g->r[0]=1;g->r[4]+=4;return 1;
    }
#if defined(__vita__) && defined(__arm__)
    if(extra)mb_extra_boundary71(0);
#endif
    /* PC releases this menu object at 42B994. Reconstruct on the next tick. */
    WR32(g,0x55d1d0,25);WR8(g,0x55dec3,1);
    g->r[0]=1;g->r[4]+=4;
    return 1;
}
/* CHARACTER_SELECT from pause (44C9A2) and results (43B25B/43B2E3)
 * already retired the match. Redirect at the *first* selector update,
 * before 426F20 allocates a two-seat VS_CPU roster. Never intercept a
 * live selection, a pending boss selection or the native mode paths. */
static int reselect117(X86Guest *g){
    unsigned kind=session48.kind,sp=g->r[4];
    if(kind<1 || kind>4 || awaitingBoss57() || g->r[1]!=0x773158u ||
       RD32(g,0x55d1d0)!=20 || RD32(g,0x562a74)!=0x11 ||
       RD8(g,0x55dec3)!=1 || sp<16 || !mb_span(g,sp-8,12))return 0;
    mb_ex_map53(g,0);
    rareReset50(g);
    mb_pending_result48=0;
    session48=(Session48){.kind=kind};
    if(kind==4){
        session48.route=~0u;
        reenter57(g);
        return 0; /* run the guest single-seat selector on this very tick */
    }
    if(!reader48(4,0) || !commit50(g)){
        memset(&session48,0,sizeof session48);
        WR32(g,0x55d1d0,25);WR8(g,0x55dec3,1);
    }
    g->r[4]=sp+4;g->r[0]=0;
    return 1;
}
int mb_hook48(X86Guest *g,unsigned t){
    if(!mb_device44)return 0;
    if(t==0x427170)return reselect117(g);
    if(t==0x4824e0 && g_x86_insn==0x43aadd){repMenu72(g);return 0;}
    if(t==0x441350 || t==0x446c90 || t==0x4c1ec0 || t==0x4d8ca0)return repSaveHook61(g,t);
    if(t==0x437a80 && RD32(g,0x55d1d0)==26 && RD32(g,g->r[4])==0x433888)return repBrowserHook61(g);
    if(t==0x4c2d70 || t==0x438000)return endingHook59(g,t);
    if(t==0x42ba50 && g_x86_insn==0x42a497 && RD32(g,0x55d1d0)==25){
        restoreEnding59(g);
        mb_ex_map53(g,0);
        rareReset50(g);
        mb_pending_result48=0;
        memset(&session48,0,sizeof session48);
        insert48(g);
    }else if(t==0x42b460 && RD32(g,0x55d1d0)==25){
        unsigned sp=g->r[4],root=RD32(g,0x76e6d4);
        unsigned ret=mb_span(g,sp,4)?RD32(g,sp):0;
        trace51("commit site/ret/root",g_x86_insn,ret,root);
        if(g_x86_insn==0x42b98f || ret==0x42b994)return choose48(g);
    }else if(session48.kind>=1 && session48.kind<=5){
        if(t==0x428ae0 && g_x86_insn==0x4278bb && awaitingBoss57())return finishBoss57(g);
        if(t==0x43aab0 && g_x86_insn==0x43a51e)return mb_result48(g);
        if(t==0x43b120 && g_x86_insn==0x43a5aa && mb_after_result48(g)){
            f_0043B120(g); /* retire the old VS scene before replacing its pair */
            if(awaitingBoss57())reenter57(g);else commit50(g);
            return 1;
        }
    }
    return 0;
}
#include "reader48.inc"
#ifdef MB_VITA
unsigned mb_scene75(void){
    return g_valid_guest?RD32(g_valid_guest,0x55d1d0):0;
}
unsigned mb_select_song75(unsigned *count){
    *count=mbSamples56;return mbBgm56;
}
#endif
#ifdef MB_VITA
#include "arcwin64.inc"
#endif
#include "librarybridge59.inc"


/* Intercept the outgoing 427800 call only after 4288D0 has committed
 * the guest's random draw, moon and palette. Do not run 4C6C00 (regular
 * Arcade route). The nested VS_CPU commit has a resolved route and
 * therefore cannot re-enter this gate. */
static int finishBoss57(X86Guest *g){
    unsigned sp=g->r[4];
    if(RD32(g,0x55d1d0)!=20 || RD32(g,0x562a74)!=0x10 ||
       !mb_span(g,sp,4) || RD32(g,sp)!=0x4278c0)return 0;
    unsigned id=RD32(g,0x74d840),route=0;
    while(route<COUNT50(cast53) && cast53[route]!=id)route++;
    unsigned moon=RD32(g,0x74d84c),color=RD32(g,0x74d83c);
    trace51("boss select id/moon/color",id,moon,color);
    g->r[4]=sp+4;
    if(route<COUNT50(cast53) && moon<3 && color<36){
        session48.route=route;
        extraMoon53=moon;extraColor53=color;
        if(reader48(3,0)){
            if(awaitingBoss57()){reenter57(g);return 1;}
            WR32(g,0x562a74,0x11);
            if(commit50(g))return 1;
        }
    }
    memset(&session48,0,sizeof session48);
    WR32(g,0x55d1d0,25);WR8(g,0x55dec3,1);
    return 1;
}
