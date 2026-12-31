/* Local Vita pad for MBAACC 1.4. Keep the guest's press/release/repeat logic.
 * 0041F080 obtains four 20-byte records. 0041F0C0 and 0041E900 both consume
 * them. Updating a keyboard DIK bitmap instead would also drive player two. */
#include "x86rt.h"
#include "mb_psvmem.h"
#include <psp2/ctrl.h>
extern int d9_frame_count;
extern void f_0041F080(X86Guest *);
extern void f_0043A4C0(X86Guest *);

typedef struct {
    unsigned keys, dir, mask, tap, dodge;
    int lx,ly;
} LocalPad;
static LocalPad current;
static int active, previous_frame=-1, analog, hx, hy;
static uint64_t last_stamp;
static unsigned last_physical;

/* Down/up and left/right together cancel that axis. Physical D-pad takes
 * precedence over stick drift, including while changing direction. */
static int axis(int delta,int old) {
    if (delta>=56) return 1;
    if (delta<=-56) return -1;
    if (delta>36 && old>0) return 1;
    if (delta< -36 && old<0) return -1;
    return 0;
}
unsigned mb_title_block45;
static int battle_mode, training47;
enum { STICK_IDLE96, STICK_DASH96, STICK_DODGE96 };
static int right_stick96;
/* The PC reads the system table even in live training. Reserve one raw
   bit outside all six fighter masks for 477E70's restart command. */
enum { RESET47=0x80, SHOULDERS47=SCE_CTRL_LTRIGGER|SCE_CTRL_RTRIGGER };
static unsigned suppress47;
static int lock_lr47;
static uint64_t shoulder_time47;
static LocalPad shoulder47;

static LocalPad translate(const SceCtrlData *p) {
    LocalPad o={0};
    unsigned b=p->buttons;
    if (b&SCE_CTRL_INTERCEPTED) {
        hx=hy=0; suppress47=lock_lr47=0; shoulder_time47=0; return o;
    }
    if(battle_mode){
        suppress47&=b;
        b&=~suppress47;
    }
    o.keys=b&0xF3F9u;
    o.lx=p->lx; o.ly=p->ly;
    hx=analog ? axis(o.lx-128,hx) : 0;
    hy=analog ? axis(o.ly-128,hy) : 0;
    int x=hx,y=hy;
    if (b&(SCE_CTRL_LEFT|SCE_CTRL_RIGHT|SCE_CTRL_UP|SCE_CTRL_DOWN)) {
        x=!!(b&SCE_CTRL_RIGHT)-!!(b&SCE_CTRL_LEFT);
        y=!!(b&SCE_CTRL_DOWN)-!!(b&SCE_CTRL_UP);
    }
    if (x || y) o.dir=(unsigned)(5+x-3*y);
    /* Masks from 004A01C0, including the two menu aliases on A and B. */
    if(battle_mode){
        if (b&SCE_CTRL_SQUARE)   o.mask|=0x410u;
        if (b&SCE_CTRL_CROSS)    o.mask|=0x820u;
        if (b&SCE_CTRL_CIRCLE)   o.mask|=0x008u;
        if (b&SCE_CTRL_TRIANGLE) o.mask|=0x040u; /* dedicated D, no menu */
        if (b&SCE_CTRL_LTRIGGER) o.mask|=0xc38u; /* L: A+B+C (original pre-R64 mapping). */
        /* Right stick right is the missing PS2 R2. Keep manual A+B. */
        if (right_stick96==STICK_DASH96 && p->rx>=210 && p->ry>=35 && p->ry<=221)o.mask|=0xc30u;
        if (b&SCE_CTRL_RTRIGGER) o.mask|=0x450u; /* R: A+D, directional throw */
    }else{
    /* Japanese menu convention. Keep the PC A/B aliases in sync with bits 0/1. */
    if (b&SCE_CTRL_CIRCLE)   o.mask|=0x410u;
    if (b&SCE_CTRL_CROSS)    o.mask|=0x820u;
    if (b&SCE_CTRL_SQUARE)   o.mask|=0x008u;
    if (b&SCE_CTRL_LTRIGGER) o.mask|=0x080u;
    if (b&SCE_CTRL_RTRIGGER) o.mask|=0xC30u;
    }
    if (training47 && battle_mode){
        if (b&SCE_CTRL_SELECT){o.mask=4;o.dir=0;}
        else if ((b&SHOULDERS47)==SHOULDERS47){o.mask=RESET47;o.dir=0;}
        return o;
    }
    if (b&SCE_CTRL_START)    o.mask|=1u;
    /* Only SELECT may trigger the PC system action checked at 00419A4F. */
    if (b&SCE_CTRL_SELECT) o.mask|=4u;
    return o;
}

/* Retain ordered controller changes for PC motion recognition. A rendered
 * frame can span several pad samples. Queue whole states, never mix samples. */
/* The 200 ms input horizon can hold 13 distinct 60 Hz samples,
 * including both endpoints. Keep complete states in sample order. */
enum { MOTION_SLOTS45=16, MOTION_US45=200000 };
static LocalPad motions[MOTION_SLOTS45], physical;
static uint64_t motion_time[MOTION_SLOTS45];
static unsigned pending,head;
static void motion_reset(LocalPad v){
    head=pending=0;physical=v;
}
static void motion_push(LocalPad v,uint64_t time){
    int changed=physical.mask!=v.mask || physical.dir!=v.dir || physical.dodge!=v.dodge;
    physical=v;
    if(!changed)return;
    if(pending==MOTION_SLOTS45){head=(head+1)%MOTION_SLOTS45;--pending;}
    unsigned idx=(head+pending++)%MOTION_SLOTS45;
    motions[idx]=v;motion_time[idx]=time;
}
/* Allow two sampling intervals for a rolled L+R. A short solo tap is
   kept in order even when the press and release land in one slow frame.
   Consume a chord's trailing L or R until both triggers are up. */
static LocalPad train_sample47(const SceCtrlData *p,int fresh){
    SceCtrlData raw=*p;
    if(fresh){shoulder_time47=0;lock_lr47=0;}
    unsigned buttons=raw.buttons & ~suppress47, lr=buttons&SHOULDERS47;
    if(raw.buttons&SCE_CTRL_INTERCEPTED)return translate(p);
    if(buttons&SCE_CTRL_SELECT){
        lock_lr47=lr?2:0;shoulder_time47=0;
        return translate(p);
    }
    if(lr==SHOULDERS47 && lock_lr47!=2){
        lock_lr47=1;shoulder_time47=0;
        return translate(p);
    }
    if(lock_lr47){
        raw.buttons&=~SHOULDERS47;
        lock_lr47=lr?2:0;
    }else{
        if(shoulder_time47 && (shoulder47.keys&SHOULDERS47)!=lr){
            if(!fresh && p->timeStamp>=shoulder_time47 && p->timeStamp-shoulder_time47<=MOTION_US45)
                motion_push(shoulder47,shoulder_time47);
            shoulder_time47=0;
        }
        if(lr && p->timeStamp){
            if(!shoulder_time47 && (fresh || !(physical.keys&lr))){
                shoulder47=translate(p);
                shoulder_time47=p->timeStamp;
            }
            if(shoulder_time47){
                if(p->timeStamp-shoulder_time47<30000u)raw.buttons&=~SHOULDERS47;
                else shoulder_time47=0;
            }
        }
    }
    return translate(&raw);
}
/* Keep the existing rightward A+B. A downward flick sends one 2+A+B
 * sample through the PC command reader (including its Moon restrictions).
 * Decide once per hardware sample, before any delayed training shoulders.
 * Require a return through the inner dead zone before another flick. */
static LocalPad fight_sample96(const SceCtrlData *p,int fresh){
    int dash=p->rx>=210 && p->ry>=35 && p->ry<=221;
    int down=analog && p->ry>=210 && p->rx>46 && p->rx<210;
    int center=p->rx>=82 && p->rx<=174 && p->ry>=82 && p->ry<=174;
    int edge=0;
    if(fresh || (p->buttons&SCE_CTRL_INTERCEPTED)){
        /* A stick held down through pause/resume must not attack. */
        right_stick96=down?STICK_DODGE96:STICK_IDLE96;
    }
    if(center)right_stick96=STICK_IDLE96;
    else if(right_stick96==STICK_IDLE96){
        if(dash)right_stick96=STICK_DASH96;
        else if(down){right_stick96=STICK_DODGE96;edge=1;}
    }
    LocalPad v=training47?train_sample47(p,fresh):translate(p);
    if(edge && !v.mask && !(p->buttons&(SCE_CTRL_INTERCEPTED|0xf309u)))v.dodge=1;
    return v;
}
static LocalPad motion_next(uint64_t now){
    while(pending && now-motion_time[head]>MOTION_US45){head=(head+1)%MOTION_SLOTS45;--pending;}
    if(!pending){
        /* No newer sample: keep held controls, never replay a flick. */
        physical.dodge=0;
        return physical;
    }
    LocalPad v=motions[head];head=(head+1)%MOTION_SLOTS45;--pending;
    v.tap=pending!=0;
    return v;
}
static void sample_pad(void) {
    static SceCtrlData buf[32];
    static unsigned lines,errors;
    int frame=d9_frame_count;
    static int old_mode;
    int mode=battle_mode+2*training47;
    int changed_mode=mode!=old_mode;
    if(changed_mode){
        shoulder_time47=0;lock_lr47=0;
        /* Do not turn the held menu confirmation into a first-frame
           attack. Directions still pass, including during Round standby. */
        suppress47=((mode==3 && old_mode==2)||(mode==1 && old_mode==0))
                       ?(last_physical&0xF309u):0;
    }
    old_mode=mode;
    if (active && frame==previous_frame && !changed_mode) return; /* 004329A0 can poll twice */
    int first=!active;
    if (first) {
        analog=sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG)>=0;
        active=1;
    }
    previous_frame=frame;
    int count=sceCtrlPeekBufferPositive(0,buf,32);
    LocalPad result={0}, edge={0};
    if (count>0 && count<=32) {
        int step=buf[0].timeStamp<=buf[count-1].timeStamp ? 1 : -1;
        int newest=step==1 ? count-1 : 0;
        uint64_t now=buf[newest].timeStamp;
        if(changed_mode && suppress47 && last_stamp && now>last_stamp){
            /* Preserve a genuine release + new press between polls. */
            for(int i=0;i<count;i++)
                if(buf[i].timeStamp>last_stamp && buf[i].timeStamp<=now)
                    suppress47&=buf[i].buttons;
        }
        if (first || changed_mode || !last_stamp || !now || now<last_stamp || (buf[newest].buttons&SCE_CTRL_INTERCEPTED)) {
            result=battle_mode?fight_sample96(buf+newest,1):translate(buf+newest);
            last_physical=result.keys;
            motion_reset(result);
        } else if(battle_mode){
            for(int i=step==1?0:count-1;i>=0 && i<count;i+=step){
                const SceCtrlData *p=buf+i;
                if(p->timeStamp<=last_stamp)continue;
                LocalPad state=fight_sample96(p,0);
                /* Even after a slow present, only expire the old prefix.
                   A complete recent press/release can follow that gap. */
                if(now-p->timeStamp>MOTION_US45 || (p->buttons&SCE_CTRL_INTERCEPTED)){
                    state.dodge=0;
                    motion_reset(state);
                }
                else motion_push(state,p->timeStamp);
            }
            last_physical=physical.keys;
            result=motion_next(now);
        } else {
            for (int i=step==1?0:count-1;i>=0 && i<count;i+=step) {
                const SceCtrlData *p=buf+i;
                if (p->timeStamp<=last_stamp || now-p->timeStamp>250000u) continue;
                if (p->buttons&SCE_CTRL_INTERCEPTED) { last_physical=0; edge=(LocalPad){0}; continue; }
                unsigned pressed=p->buttons & ~last_physical & 0xF3F9u;
                last_physical=p->buttons;
                if (pressed) edge=translate(p);
            }
            result=translate(buf+newest);
            /* Recover one actual tap between slow frames. Never OR distinct
             * samples into a combination the player did not press. */
            if (!result.mask && edge.mask) {
                result.mask=edge.mask; result.keys=edge.keys; result.tap=1;
                if (!result.dir) result.dir=edge.dir;
            } else if (!result.dir && edge.dir && (edge.keys&0xF0u)) {
                result.dir=edge.dir; result.tap=1;
            }
        }
        last_stamp=now;
    } else {
        if (errors++<3) fprintf(stderr,"[r65-pad-error] frame=%d count=%d\n",frame,count);
        last_stamp=0; last_physical=0; hx=hy=0;motion_reset(result);
    }
    if ((lines<32 && (first || current.keys!=result.keys || current.dir!=result.dir ||
         current.mask!=result.mask || current.tap!=result.tap)) || (frame>0 && frame%300==0)) {
        fprintf(stderr,"[r65-pad] frame=%d keys=%04X stick=%d,%d dir=%u mask=%03X tap=%u analog=%d count=%d\n",
                frame,result.keys,result.lx,result.ly,result.dir,result.mask,result.tap,analog,count);
        ++lines;
    }
    current=result;
}

/* Preserve only a NEW action near the end of the PC input lock.
   The timer still runs to completion. Never carry a press between players,
   phases or scene visits. A fresh command always takes priority. */
static struct {
    unsigned token,pressed,deadline,frame;
} selection_edge;
static void preview_edge(X86Guest *g,unsigned scene,unsigned bits) {
    static unsigned prev,visit;
    unsigned frame=(unsigned)d9_frame_count;
    if(scene!=20 || !visit || frame<selection_edge.frame){
        selection_edge.pressed=0;
        prev=bits;
        visit=scene==20;
    }
    unsigned tap=bits & ~prev & 3;
    prev=bits;
    selection_edge.frame=frame;
    if(current.dir && current.dir!=5){selection_edge.pressed=0;return;}
    if(scene!=20 || !tap)return;
    unsigned p1=RD32(g,0x74d8ec),p2=RD32(g,0x74d910);
    int timer=(int)RD32(g,0x77316c);
    selection_edge.pressed=0;
    if(timer<0 || timer>10 || (tap!=1 && tap!=2) ||
       (p1!=1 && p1!=2 && !(p1==5 && (p2==1 || p2==2))))return;
    selection_edge.token=(p1<<8)|p2;
    selection_edge.deadline=frame+8;
    selection_edge.pressed=tap;
}
void mb_select_buffer(X86Guest *g){
    unsigned edge=selection_edge.pressed;
    if(!edge)return;
    unsigned root=g->r[0];
    unsigned p1=RD32(g,0x74d8ec),p2=RD32(g,0x74d910);
    if(root!=0x773158 || RD32(g,0x55d1d0)!=20 || RD32(g,root+0x3c) ||
       selection_edge.token!=((p1<<8)|p2) || (int)(selection_edge.deadline-(unsigned)d9_frame_count)<0 ||
       RD32(g,root+0x1c) || (RD32(g,root+0x18) && RD32(g,root+0x18)!=5)){
        selection_edge.pressed=0;return;
    }
    if((int)RD32(g,root+0x14)>=0)return;
    selection_edge.pressed=0;
    WR32(g,root+0x1c,edge==1?0x411u:0x822u);
    static unsigned n;
    if(n++<16)fprintf(stderr,"[r65-buffer] frame=%d phase=%u,%u action=%u\n",d9_frame_count,p1,p2,edge);
}
/* 0041F0C0 decodes one raw controller twice. 0046B720 / 0046B660
 * consume the +468 record made with the +068 table. Its first six
 * slots are A B C D E AB, NOT the keyboard bits from 004A01C0.
 * 0046C940 parses command letters with (1 << (letter-'A')).
 * Keep the separate +268 system bindings independent so START does
 * not attack and attacks do not select menu entries. Do not change
 * any file or other player's button table. */
static void local_bindings41(X86Guest *g,unsigned master) {
    static const unsigned fight[]={0x10u,0x20u,8u,0x40u,0u,0u};
    for(unsigned i=0;i<6;i++){
        unsigned addr=master+0x68u+i*4;
        if(RD32(g,addr)!=fight[i])WR32(g,addr,fight[i]);
    }
    /* Restore only the actions the Vita supplies. Both +518 and
       +5C8 go through this table before menu/dialog edge checks. */
    for(unsigned i=0;i<12;i++){
        unsigned addr=master+0x268u+i*4;
        unsigned action=i==6 ? 0u : (1u<<i); /* no Shield in the UI */
        /* 477D90 checks system bit 3 to transfer commands to the dummy,
           477E70 checks system bit 4 to reset. Raw C/A and their aliases
           must stay in the fighting table only. */
        if(training47 && battle_mode && i>=3)action=i==4?RESET47:0u;
        if(RD32(g,addr)!=action)WR32(g,addr,action);
    }
}

extern void mb_measure40(const char *,int);
static void hex41(char *end,unsigned digits,unsigned v){
    while(digits--){ *--end="0123456789ABCDEF"[v&15];v>>=4; }
}
/* Snapshot on the following poll, after both PC readers have run.
   Logging only changes avoids any formatting or I/O in the idle loop. */
static void pad_trace41(X86Guest *g,unsigned master,unsigned scene,unsigned mask) {
    static unsigned have,frame,sc,keys,dir,raw,physical_keys;
    static unsigned last_keys,last_sc,last_fight,last_ui,last_cmd,last_dir,last_frame,lines;
    unsigned now=(unsigned)d9_frame_count;
    if(have && frame==now && sc==scene)return;
    /* A long fight can consume the entire general trace allowance.
       Keep an independent, bounded budget for result input changes. */
    static unsigned result_lines;
    if(have && (sc==5u ? result_lines<96u : lines<420u)){
        unsigned fight=0,ui=0;
        for(unsigned i=0;i<6;i++)fight|=(RD8(g,master+0x469u+i)&1u)<<i;
        for(unsigned i=0;i<3;i++)ui|=(RD8(g,master+0x519u+i)&1u)<<i;
        /* 0046D7EE adds four before +2E8. The slot base +2E8
           instead straddles the directional bytes. */
        unsigned cmd=sc==1u ? RD32(g,0x555134u+0x2e8u)&0x3f03fu : 0;
        unsigned first=sc==5u ? result_lines==0 : lines==0;
        if((sc==1u || sc==5u || first || frame-last_frame>=2u || sc!=last_sc) &&
           (first || sc!=last_sc || keys!=last_keys || dir!=last_dir ||
            fight!=last_fight || ui!=last_ui || cmd!=last_cmd)){
            char line[]="[r65-pad] f=00000000 scene=00 hw=0000 keys=0000 dir=0 raw=000 fight=00 menu=0 actor=00000\n";
#define FIELD41(s,d,v) hex41(line+sizeof(s)-1,d,v)
            FIELD41("[r65-pad] f=00000000",8,frame);
            FIELD41("[r65-pad] f=00000000 scene=00",2,sc);
            FIELD41("[r65-pad] f=00000000 scene=00 hw=0000",4,physical_keys);
            FIELD41("[r65-pad] f=00000000 scene=00 hw=0000 keys=0000",4,keys);
            FIELD41("[r65-pad] f=00000000 scene=00 hw=0000 keys=0000 dir=0",1,dir);
            FIELD41("[r65-pad] f=00000000 scene=00 hw=0000 keys=0000 dir=0 raw=000",3,raw);
            FIELD41("[r65-pad] f=00000000 scene=00 hw=0000 keys=0000 dir=0 raw=000 fight=00",2,fight);
            FIELD41("[r65-pad] f=00000000 scene=00 hw=0000 keys=0000 dir=0 raw=000 fight=00 menu=0",1,ui);
            hex41(line+sizeof(line)-2,5,cmd);
#undef FIELD41
            mb_measure40(line,(int)sizeof(line)-1);
            if(sc==5u)++result_lines;else ++lines;
            last_frame=frame;last_sc=sc;last_keys=keys;last_dir=dir;
            last_fight=fight;last_ui=ui;last_cmd=cmd;
        }
    }
    have=1;frame=now;sc=scene;keys=current.keys;dir=RD32(g,master+0x18u);
    raw=mask;physical_keys=last_physical;
}

#include <string.h>
#ifdef MB_VITA
#include "options60.inc"
#else
static unsigned mb_cross109(void){return 0;}
#endif
#include "platform.h"

/* Physical samples, motion history and player bindings never change.
 * Translate only at UI boundaries. A reset to defaults can change the
 * action of a held key mid-poll, so ignore that key until release. */
static unsigned held109;
unsigned mb_ui_keys109(unsigned b){
    const unsigned faces=SCE_CTRL_CIRCLE|SCE_CTRL_CROSS;
    b&=~held109;
    if((b&faces) && (b&faces)!=faces && mb_cross109())b^=faces;
    return b;
}
unsigned mb_ui_pf109(unsigned b){
    unsigned ui=mb_ui_keys109(((b&PF_BTN_CIRCLE)?SCE_CTRL_CIRCLE:0u)|
                             ((b&PF_BTN_CROSS)?SCE_CTRL_CROSS:0u));
    return (b&~(PF_BTN_CIRCLE|PF_BTN_CROSS))|
           ((ui&SCE_CTRL_CIRCLE)?PF_BTN_CIRCLE:0u)|
           ((ui&SCE_CTRL_CROSS)?PF_BTN_CROSS:0u);
}
static unsigned local_mask63(X86Guest *g,unsigned *dir)
{
    unsigned pause=RD32(g,0x564b50);
    int paused=RD32(g,0x55d1d0u)==1 && pause && mb_span(g,pause,4) && RD32(g,pause)==0x537930;
    training47=RD32(g,0x55d1d0u)==1 && RD32(g,0x562a74)==0x1010;
    if(training47){
        /* Training uses its own menu object at 74D7FC (477F60).
           55D203 covers both opening and submenu navigation. */
        paused=RD8(g,0x55d203)!=0;
        if(RD8(g,0x55df0f))WR8(g,0x55df0f,0);
    }
    battle_mode=RD32(g,0x55d1d0u)==1 && !paused;
    sample_pad();
    *dir=current.dir;
    /* 0042B92D consumes only bits 0 and 1. Do not reinterpret A/B in
       gameplay, and do not turn a held title button into another press. */
    static unsigned prev_keys, blocked;
    static int in_menu;
    unsigned scene=RD32(g,0x55D1D0u);
    /* 00427E2E / 00427E44 read the same two action bits as the menu. */
    /* The PC options, rankings, and replay browser also read the
       menu accept/back bits, independent of the battle controls. */
    /* VS Result: 0043988F -> 0043A51E -> 00482DF8 reads bits 0/1.
       The keyboard aliases 0x410/0x820 alone cannot confirm an entry. */
    int menu=(paused || scene==5u || scene==25u || scene==20u || scene==12u || scene==11u || scene==26u || scene==100u)
             ? (int)scene : 0;
    unsigned mask=current.mask;
    held109&=current.keys;
    unsigned ui109=mb_ui_keys109(current.keys);
    /* Rebuild only the non-gameplay A/B aliases. R still means A+B. */
    if(!battle_mode && ui109!=current.keys && !(current.keys&SCE_CTRL_RTRIGGER)){
        mask&=~0xc30u;
        if(ui109&SCE_CTRL_CIRCLE)mask|=0x410u;
        if(ui109&SCE_CTRL_CROSS)mask|=0x820u;
    }
    /* One physical confirm press advances one Arcade line, including
       while letters are still appearing. Do not leak it into gameplay. */
    static unsigned captured51;
    if(!(ui109&SCE_CTRL_CIRCLE))captured51=0;
    else if((scene==1u || scene==9u || scene==10u) && !paused && RD32(g,0x562a74u)==0x10){
        extern int mb_story_press51(X86Guest *,int);
        static unsigned accepted51;
        unsigned now=(unsigned)d9_frame_count;
        int edge=!(mb_ui_keys109(prev_keys)&SCE_CTRL_CIRCLE) && (!accepted51 || now-accepted51>=6);
        if(mb_story_press51(g,edge)){
            if(edge)accepted51=now;
            captured51=1;
        }
    }
    if(captured51 && !paused && (scene==1u || scene==9u || scene==10u))
        mask&=~(battle_mode?(mb_cross109()?0x820u:0x8u):0x410u);
    if(mb_title_block45){
        if(scene!=2 || !(current.keys&(SCE_CTRL_START|SCE_CTRL_CIRCLE|SCE_CTRL_CROSS)))
            mb_title_block45=0;
        else mask=0;
    }
    /* Round Standby accepts movement via +18. Filter action buttons even
       if the previous input sample was queued. Keep system keys intact. */
    if(battle_mode && RD8(g,0x55d20b)==1 && !RD32(g,0x74e770) &&
       RD8(g,0x61e170) && RD16(g,0x61e178)==1001)mask &= 7u;
    else if(battle_mode && current.dodge &&
            !(RD32(g,0x562a74)==0x10 && RD32(g,0x76e7f0))){
        *dir=2;
        mask|=0xc30u;
    }
    if (menu) {
        if (menu!=in_menu) blocked=prev_keys;
        blocked &= current.keys;
        unsigned allowed=mb_ui_keys109(current.keys & ~blocked);
        /* 0044DCBA uses bits 0/1/2, not attack C. Remove the gameplay
           aliases while paused and do not re-confirm with held START. */
        if(paused)mask=((allowed&SCE_CTRL_START) && !training47 ?1u:0u)|((allowed&SCE_CTRL_SELECT)?4u:0u);
        if (allowed&SCE_CTRL_CIRCLE) mask|=1u;
        if (allowed&SCE_CTRL_CROSS) mask|=2u;
    }
    if(training47 && paused){
        /* 477F60 gives priority to bit 2. Held SELECT from 44C6E0 must
           not close a newly opened panel, nor may START confirm EXIT. */
        mask=(mask&4u)?4u:((mask&2u)?2u:(mask&1u));
    }
#ifdef MB_VITA
    mb_menu_sync60(scene==25u?1:scene==12u?0:-1,mb_song60());
    if(scene==12u && (current.keys&SCE_CTRL_SELECT))mask&=~4u;
    unsigned before109=scene==12u?mb_cross109():0;
    if(settingsInput60(g,scene,in_menu,ui109,mb_ui_keys109(current.keys&~prev_keys),current.dir)){
        mask=0;*dir=0;
    }
    if(scene==12u && before109!=mb_cross109())
        held109|=current.keys&(SCE_CTRL_CIRCLE|SCE_CTRL_CROSS);
#endif
    in_menu=menu;
    prev_keys=current.keys;
    return mask;
}

#include "linkpad63.inc"

void f_0041F080_VITA(X86Guest *g) {
    uint32_t master=g->r[0];
    f_0041F080(g);
    if (g->mem_size<0x678u || !master || master!=RD32(g,0x76E6ACu) || master<g->mem_base ||
        master-g->mem_base>g->mem_size-0x678u) return;
    unsigned scene=RD32(g,0x55d1d0u);
    unsigned mask=0,dir=0,p2mask=0;
    if(link63.live && (scene==25 || scene==2 || scene==100))link_end63(g,0);
    if(link63.live){
        /* The VS movie polls the two controllers independently of the
         * simulation. Neither player may skip ahead with a local button. */
        if(link63.reading){
            mask=link63.one&0xfffu;dir=(link63.one>>12)&15u;
            p2mask=link63.two&0xfffu;
            WR32(g,master+0x2cu,(link63.two>>12)&15u);
            WR32(g,master+0x38u,p2mask);
        }
        local_bindings41(g,master+0x80);
    }else{
        mask=local_mask63(g,&dir);
        if(scene==100)mb_lobby_pad63(g,&mask,&dir,mb_ui_keys109(current.keys));
    }
    local_bindings41(g,master);
    WR32(g,master+0x18u,dir);
    /* 4280A0 moves controller zero to the second cursor in VS CPU.
     * The guest must still receive the input on its original raw slot. */
    if(!link63.live && scene==20 && !RD32(g,0x74d914) && RD32(g,0x74d8f0))
        mb_saber_pad63(g,scene,0,mask);
    else mb_saber_pad63(g,scene,mask,p2mask);
    /* This offline tap buffer uses rendered frames and local stick state.
     * Online input is already delayed and ordered by simulation tick. */
    if(!link63.live)preview_edge(g,scene,mask);
    WR32(g,master+0x24u,mask);
    pad_trace41(g,master,scene,mask);
}

void f_0043A4C0_VITA(X86Guest *g) {
    static unsigned prev=~0u,n;
    uint32_t obj=g->r[2], sp=g->r[4], input=g->r[0];
    unsigned before=RD32(g,obj+0x54u), enabled=RD32(g,sp+8);
    unsigned timer=RD32(g,obj+0x44u);
    f_0043A4C0(g);
    unsigned after=RD32(g,obj+0x54u);
    if (n<100 && (input || before!=after || prev!=before || current.mask ||
        (d9_frame_count%180)==0 || g->r[4]!=sp+16)) {
        fprintf(stderr,"[r65-mode] frame=%d state=%u next=%u timer=%u enabled=%u input=%08X mask=%03X delta=%d\n",
            d9_frame_count,before,after,timer,enabled,input,current.mask,(int)(g->r[4]-sp));
        ++n;
    }
    prev=after;
}

/* WinMain is entered directly. Recreate just the missing globals normally
 * initialized by the PC CRT. Existing controller assignments take priority. */
extern void f_0041EE40(X86Guest *);
extern void f_00438260(X86Guest *);
extern void f_004382C0(X86Guest *);
void mb_local_input_init(X86Guest *g) {
    uint32_t saved[8];
    for (int i=0;i<8;++i) saved[i]=g->r[i];
    uint32_t master=RD32(g,0x76E6ACu);
    if (!master) { master=0x770F30u; WR32(g,0x76E6ACu,master); }
    if (master==0x770F30u) {
        if (!RD32(g,master)) WR32(g,master,0x535A04u);
        if (RD32(g,master)==0x535A04u && !RD32(g,master+0x68u) && !RD32(g,master+0x268u)) {
            g->r[1]=master;
            g->r[4]=saved[4]-4; WR32(g,g->r[4],0x004A3DE4u);
            f_0041EE40(g);
        }
    }
    if (!RD32(g,0x773138u)) {
        g->r[4]=saved[4]-4; WR32(g,g->r[4],0u);
        f_00438260(g);
    }
    for (int i=0;i<8;++i) g->r[i]=saved[i];
    fprintf(stderr,"[r65-init] master=%08X vt=%08X first=%X action=%X options=%08X n=%u\n",
            master,RD32(g,master),RD32(g,master+0x68),RD32(g,master+0x268),RD32(g,0x773138),RD32(g,0x77313C));
}
void f_004382C0_VITA(X86Guest *g) {
    static unsigned n, last=~0u;
    unsigned before=RD32(g,0x77314cu), sp=g->r[4];
    f_004382C0(g);
    uint32_t master=RD32(g,0x76E6ACu), after=RD32(g,0x77314cu);
    uint32_t held=0,pressed=0;
    for (unsigned k=0;k<16;k++) {
        unsigned state=RD8(g,master+0x519u+k);
        if (state&1) held|=1u<<k;
        if (state&2) pressed|=1u<<k;
    }
    if ((n<150 && (before!=after || last!=after || pressed || current.mask || g->r[4]!=sp+4)) ||
        (d9_frame_count%120)==0) {
        fprintf(stderr,"[r65-title-state] frame=%d state=%u next=%u scene=%u option=%u dir=%u raw=%03X held=%03X pressed=%03X delta=%d\n",
            d9_frame_count,before,after,RD32(g,0x55d1d0u),RD32(g,0x773140u),current.dir,current.mask,held,pressed,(int)(g->r[4]-sp));
        ++n;
    }
    last=after;
}


extern void f_0046B720(X86Guest *);
extern void f_00478680(X86Guest *);

/* 46D7A0 may invert the controller ID for the recording dummy. Keep
   the identity of live input local to 1P even in recording modes,
   leaving CPU commands and replay playback to their original readers. */
void f_0046B720_VITA(X86Guest *g) {
    if(RD32(g,0x562a74)==0x1010 && RD32(g,0x55d1d0)==1){
        unsigned ret=RD32(g,g->r[4]);
        if(ret==0x46d87b || ret==0x46d8bd){
            unsigned out=g->r[1]; /* &actor->direction */
            for(unsigned i=0;i<4;i++){
                if(out==0x55541au+i*0xafcu){
                    g->r[2]=i&1u;
                    break;
                }
            }
        }
    }
    f_0046B720(g);
}

/* 4784A0 tears down the training UI on EXIT/CHARACTER_SELECT. 4234F0
   calls the same cleanup at scene destruction. 47AF50 frees the owner
   without nulling 74D7F4. Do not visit that freed tree a second time. */
void f_00478680_VITA(X86Guest *g) {
    unsigned owner=RD32(g,0x74d7f4);
    static unsigned reports;
    int exiting=RD32(g,0x562a74)==0x1010 && (RD32(g,0x55d1d0)==20 || RD32(g,0x55d1d0)==25);
    int trace=exiting && reports++<24;
    if(trace){
        static const char begin[]="[r65-training] exit cleanup begin\n";
        mb_measure40(begin,(int)sizeof(begin)-1);
    }
    f_00478680(g);
    if(owner && RD32(g,0x74d7f4)==owner)WR32(g,0x74d7f4,0);
    if(exiting){
        WR8(g,0x55d256,0);
        shoulder_time47=0;lock_lr47=0;suppress47=0;
        motion_reset((LocalPad){0});
    }
    if(trace){
        static const char end[]="[r65-training] exit cleanup end\n";
        mb_measure40(end,(int)sizeof(end)-1);
    }
}
