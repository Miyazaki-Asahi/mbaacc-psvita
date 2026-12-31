/* Keep the PC network scene (background, rows, cursor, sound, transitions).
   Its original branch targets use a PC-only lobby. Replace just the choice
   dispatch, returning through 42C3B0 and the PC's normal destructor. */
#include "peer63.h"
extern void mb_link_begin63(X86Guest*);
extern int mb_link_live63(void);
extern unsigned mb_device44;
enum { NET63_HOME,NET63_ROOMS,NET63_CODE,NET63_SEARCH,NET63_ERROR };
static struct {
    unsigned page,mode,number,cursor,old,edge,active,hint;
    int status;
} lobby63;
/* 4CAC2A starts a 30-tick cancellation. The PC leaves the widget
   alive until 4CACC0, even when its own labels are fully transparent. */
static unsigned lobbyAlpha72=255;
unsigned mb_lobby_alpha72(void){return lobbyAlpha72;}
unsigned mb_lobby_visible85(void){return lobby63.active;}
static unsigned fadeLobby72(X86Guest *g,unsigned panel){
    unsigned state=RD32(g,panel+12);
    if(state!=4 && state!=1)return state==5?0:255;
    unsigned total=RD32(g,panel+0x430),at=RD32(g,panel+0x434);
    if(!total || total>600)return 255;
    unsigned phase=at>=total?255:(255*at+total/2)/total;
    return state==4?255-phase:phase;
}
void mb_lobby_view63(unsigned *v){
    v[0]=lobby63.active?lobby63.hint:0;
    v[1]=lobby63.number; v[2]=lobby63.cursor;
    v[3]=lobby63.page==NET63_CODE?2:(lobby63.page==NET63_SEARCH && (lobby63.mode==PEER63_HOST || lobby63.mode==PEER63_JOIN));
}
static void labels_net63(X86Guest *g,unsigned panel,unsigned sub){
    /* Native labels have 19 and 13 printable bytes, respectively. */
    const char *a=sub?"CREATE ROOM":"LAN PLAY",*b=sub?"JOIN ROOM":"ONLINE PLAY";
    /* 42C820 already copied the labels via 4CF930. Reuse the allocated
       MSVC strings (including inline buffers), never touch shared literals. */
    if(panel<0x10000 || !mb_span(g,panel,0x438))return;
    WR32(g,panel+0x50,0);
    /* 4D5E05 builds a second, empty 640-wide caption at y=76.
       4D0502 treats this pointer as optional. Leave its embedded object
       and lifetime intact while the translated footer owns the caption. */
    if(RD32(g,panel+0x54)==panel+0x3c8 && RD32(g,panel+0x3e4)==76 &&
       RD32(g,panel+0x3e8)==640)WR32(g,panel+0x54,0);
    for(unsigned i=0;i<2;i++){
        const char *s=i?b:a;
        unsigned row=panel+0x58+0xac*i,cap=RD32(g,row+0x6c),n=strlen(s);
        unsigned dst=cap>=16?RD32(g,row+0x58):row+0x58;
        if(cap<n || cap>1024 || !dst || !mb_span(g,dst,n+1))continue;
        memcpy(mb_span(g,dst,n+1),s,n+1);
        WR32(g,row+0x68,n);
    }
}
void f_0042C600_VITA(X86Guest *g){
    unsigned panel=g->r[6]+0x2f88;
    if(mb_device44 && RD32(g,0x55d1d0)==100){
        memset(&lobby63,0,sizeof lobby63);
        lobby63.active=1;lobbyAlpha72=255;
        labels_net63(g,panel,0);
    }
    f_0042C600(g);
    if(lobby63.active)labels_net63(g,panel,0);
}
void mb_lobby_pad63(X86Guest *g,unsigned *mask,unsigned *dir,unsigned buttons){
    (void)g;
    lobby63.edge|=buttons&~lobby63.old;
    lobby63.old=buttons;
    if(lobby63.page>=NET63_CODE){*mask=*dir=0;}
}
static void reopen63(X86Guest *g,unsigned root,unsigned sub,unsigned sp){
    lobbyAlpha72=255;lobby63.page=sub?NET63_ROOMS:NET63_HOME;
    lobby63.hint=1+sub*2;
    labels_net63(g,root+0x2f88,sub);
    g->r[0]=root+0x2f88;
    g->r[4]=sp-8;
    WR32(g,sp-8,0x42c689);WR32(g,sp-4,0);
    g_x86_insn=0x42c684;
    x86_call(g,0x4caa50);
    labels_net63(g,root+0x2f88,sub);
}
static void status63(int status){
    lobby63.status=status;
    if(status<0){
        lobby63.page=NET63_ERROR;
        lobby63.hint=status==PEER63_OPTIONS?15:status==PEER63_CONFIG?10:status==PEER63_BUSY?11:status==PEER63_TIMEOUT?12:status==PEER63_LEFT?13:14;
        peer63_stop();
    }else{
        lobby63.page=NET63_SEARCH;
        lobby63.hint=peer63_incompatible()?15:status==PEER63_PUNCH?9:lobby63.mode==PEER63_LAN?7:8;
    }
}
void f_0042D7F0_VITA(X86Guest *g){
    if(!mb_device44 || !lobby63.active || RD32(g,0x55d1d0)!=100){f_0042D7F0(g);return;}
    unsigned root=g->r[7],panel=root+0x2f88,sp=g->r[4],ip=g_x86_insn,fn=g_x86_cur;
    unsigned tap=lobby63.edge;
    X86Guest hold=*g;
    lobby63.edge=0;lobbyAlpha72=255;
    if(lobby63.page==NET63_ROOMS && (tap&0x1000u) && !(tap&0x4000u)){
        // Triangle on either native room row. No code or extra PC menu object.
        lobby63.mode=PEER63_AUTO;
        status63(peer63_start(PEER63_AUTO,0));
    }else if(lobby63.page<=NET63_ROOMS){
        unsigned sub=lobby63.page==NET63_ROOMS;
        g->r[6]=panel;g->r[4]=sp-8;
        WR32(g,sp-4,hold.r[6]);WR32(g,sp-8,0x42d7fc);
        g_x86_insn=0x42d7f7;x86_call(g,0x4cab50);
        lobbyAlpha72=fadeLobby72(g,panel);
        unsigned focus=RD32(g,panel+0x48);
        lobby63.hint=focus<2?1+sub*2+focus:0;
        if(RD32(g,panel+12)==5){
            unsigned choice=RD32(g,panel+16);
            if(choice==1 || choice==2){
                lobbyAlpha72=255;
                if(sub){
                    lobby63.mode=choice==1?PEER63_HOST:PEER63_JOIN;
                    lobby63.page=NET63_CODE;
                    lobby63.cursor=0;
                    lobby63.hint=choice+4;
                }else if(choice==2)reopen63(g,root,1,sp);
                else{
                    lobby63.mode=PEER63_LAN;
                    status63(peer63_start(PEER63_LAN,0));
                }
            }else if(sub)reopen63(g,root,0,sp);
            else{
                lobby63.active=0;
                WR8(g,0x55dec3,1); WR32(g,0x55d1d0,25);
            }
        }
    }else if((tap&0x4000u) || (lobby63.page==NET63_ERROR && (tap&0x2008))){
        peer63_stop();
        reopen63(g,root,lobby63.mode!=PEER63_LAN,sp);
    }else if(lobby63.page==NET63_CODE){
        static const unsigned pos[6]={100000,10000,1000,100,10,1};
        if(tap&0xa0)lobby63.cursor=(lobby63.cursor+((tap&0x20)?1:5))%6;
        if(tap&0x50){
            unsigned step=pos[lobby63.cursor],d=lobby63.number/step%10;
            lobby63.number=lobby63.number-d*step+((d+((tap&0x10)?1:9))%10)*step;
        }
        if(tap&0x2008)status63(peer63_start(lobby63.mode,lobby63.number));
    }else if(lobby63.page==NET63_SEARCH){
        int s=peer63_poll();
        if(s==PEER63_READY){
            /* Exactly the setup at the original VS PLAYER menu choice. */
            g->r[4]=sp-8;WR32(g,sp-8,0x42b4c3);WR32(g,sp-4,0);
            g_x86_insn=0x42b4be;x86_call(g,0x42a1b0);
            WR8(g,0x55dec3,1);WR32(g,0x55d1d0,20);
            lobby63.active=0;
            mb_link_begin63(g);
        }else status63(s);
    }
    *g=hold;g->r[4]=sp+4;g_x86_insn=ip;g_x86_cur=fn;
}

