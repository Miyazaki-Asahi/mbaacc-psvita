/* 004329A0 is the original conditional input/update gate for character
 * select (427224), battle (4235C3) and results (43975E). During a wait the battle
 * caller skips the draw as well as the game update. Never tick on partial
 * input. Its two 41F080 polls must return the same paired sample. */
#include "peer63.h"
extern void f_004329A0(X86Guest *);
extern void f_00438D40(X86Guest *);
extern void f_00421AF0(X86Guest *);
extern void mb_lobby_pad63(X86Guest *,unsigned *,unsigned *,unsigned);
extern void mb_saber_pad63(X86Guest *,unsigned,unsigned,unsigned);

/* PC defaults from 401490. 4487D0 first reads the general rules, then
 * 448884 uses the VS win count at +1C. Leave audio and display untouched. */
static const unsigned rule_off63[]={4,8,12,16,0x1c,0x160,0x14c,0x170};
static const unsigned rule_value63[]={2,2,2,2,2,2,0,0};
static struct {
    int live, sampled, reading, cancelled;
    unsigned master, scene, local, one, two, seed;
    unsigned displayFrame121;
    int displayStep121;
    unsigned config, rules[sizeof rule_off63/sizeof rule_off63[0]];
    unsigned last_stage, last_pick[2][3];
    unsigned char mappings[2][0x100];
} link63;

int mb_link_live63(void) { return link63.live; }
unsigned mb_link_seat63(void){
    return link63.live && link63.scene==20 ? (peer63_host()?1u:2u):0u;
}

/* 004233B3 initializes all eleven PC random streams before a network
 * fight. Use its actual routine without enabling the PC socket reader.
 * Preserve the caller's registers, stack scratch and dispatch address. */
static int link_seed63(X86Guest *g,unsigned seed)
{
    unsigned sp=g->r[4], ip=g_x86_insn, fn=g_x86_cur;
    if(sp<32 || !mb_span(g,sp-32,32))return 0;
    X86Guest saved=*g;
    unsigned char stack[32];
    memcpy(stack,mb_span(g,sp-32,32),32);
    seed&=0x7ffffffu;
    for(unsigned i=0;i<11;i++){
        g->r[4]=sp-4;WR32(g,sp-4,0x4233bfu);
        g->r[0]=seed+i;g->r[1]=i;
        f_00421AF0(g);
    }
    WR32(g,0x563778,seed);WR32(g,0x56377c,0);
    memcpy(mb_span(g,sp-32,32),stack,32);
    *g=saved;g_x86_insn=ip;g_x86_cur=fn;
    return 1;
}

static void link_reset_keys63(X86Guest *g,unsigned master)
{
    /* Forget stale press/release, direction repeat and carried menu taps.
     * No writes to the third or fourth controller. */
    memset(mb_span(g,master+0x18,40),0,40);
    for(unsigned i=0;i<3;i++)
        memset(mb_span(g,master+0x468+i*0xb0,88),0,88);
    motion_reset((LocalPad){0});
    last_stamp=0;previous_frame=-1;
    selection_edge.pressed=0;
}

/* 48CA57 otherwise restores each console's last fighter, palette and
 * moon before input starts. Keep the offline choices across the match. */
static void link_defaults63(X86Guest *g,int restore)
{
    unsigned cfg=RD32(g,0x554140);
    if(!restore){
        link63.config=cfg;
        link63.last_stage=RD32(g,0x74fd98);
    }
    WR32(g,0x74fd98,restore?link63.last_stage:0);
    for(unsigned side=0;side<2;side++){
        unsigned a=0x76fc20+side*0x12a0;
        for(unsigned j=0;j<3;j++){
            if(!restore)link63.last_pick[side][j]=RD32(g,a+4*j);
            WR32(g,a+4*j,restore?link63.last_pick[side][j]:(side && !j?11u:0u));
        }
    }
    if(cfg==link63.config && mb_span(g,cfg,0x174)){
        for(unsigned i=0;i<sizeof rule_off63/sizeof rule_off63[0];i++){
            unsigned address=cfg+rule_off63[i];
            if(!restore)link63.rules[i]=RD32(g,address);
            WR32(g,address,restore?link63.rules[i]:rule_value63[i]);
        }
    }
}

static void link_end63(X86Guest *g,int error)
{
    unsigned master=link63.master;
    fprintf(stderr,"[r65-link] exit scene=%u tick=%u result=%d\n",
            link63.scene,peer63_frame(),error);
    if(link63.live)link_defaults63(g,1);
    if(link63.live && master==RD32(g,0x76e6ac) && mb_span(g,master,0x678)){
        for(unsigned i=0;i<2;i++)
            memcpy(mb_span(g,master+0x68+0x200*i,0x100),link63.mappings[i],0x100);
        link_reset_keys63(g,master);
    }
    memset(&link63,0,sizeof link63);
    peer63_stop();
    if(error){
        WR32(g,0x55d1d0,25);
        WR8(g,0x55dec3,1);
    }
}

void mb_link_begin63(X86Guest *g)
{
    unsigned master=RD32(g,0x76e6ac);
    if(link63.live)return;
    if(!mb_span(g,master,0x678) || peer63_poll()!=PEER63_READY ||
       !link_seed63(g,peer63_seed())){
        link_end63(g,PEER63_NET);
        return;
    }
    link63.live=1;
    link63.master=master;
    link63.seed=peer63_seed();
    link_defaults63(g,0);
    /* 42A1B0 local VS with two human controllers. 77BFF0 would branch
     * to Winsock instead of the local raw pad decoder in 004329A0. */
    WR32(g,0x77bff0,0);
    WR8(g,0x55df0f,0);
    WR32(g,0x77bff4,0);
    for(unsigned i=0;i<2;i++){
        unsigned char *maps=mb_span(g,master+0x68+i*0x200,0x100);
        memcpy(link63.mappings[i],maps,0x100);
        memset(maps,0,0x100);
    }
    link_reset_keys63(g,master);
    fprintf(stderr,"[r65-link] paired p=%d\n",peer63_host()?1:2);
}

static int link_cancel63(void)
{
    SceCtrlData p;
    unsigned chord=SCE_CTRL_START|SCE_CTRL_SELECT;
    return sceCtrlPeekBufferPositive(0,&p,1)==1 &&
           !(p.buttons&SCE_CTRL_INTERCEPTED) && (p.buttons&chord)==chord;
}

static unsigned link_key63(X86Guest *g,unsigned scene)
{
    unsigned key=scene;
#if defined(__vita__) && defined(__arm__)
    if(scene==20){
        extern unsigned mb_link_maps122(X86Guest *,unsigned);
        key=mb_link_maps122(g,key);
    }
#endif
    if(scene==8 || scene==1){
        key=key*16777619u^RD32(g,0x74fd98);
        extern int mb_saber_slot63(void);
        if(mb_saber_slot63())key^=0x53414252u;
        for(unsigned side=0;side<2;side++){
            unsigned slot=0x74d83c+side*44;
            key=key*16777619u^RD32(g,slot);       /* palette */
            key=key*16777619u^RD32(g,slot+4);     /* fighter */
            key=key*16777619u^RD32(g,slot+16);    /* moon */
        }
    }
    if(scene==5)key=key*16777619u^RD8(g,0x55d200);
    return key;
}

static int link_gate63(X86Guest *g,unsigned scene)
{
    if(link63.cancelled || link_cancel63())return PEER63_LEFT;
    if(link63.master!=RD32(g,0x76e6ac))return PEER63_DESYNC;
    if(link63.scene==scene)return 1;
    int result=peer63_barrier(link_key63(g,scene));
    if(result!=1)return result;
    link63.scene=scene;
    link63.sampled=0;
    link_reset_keys63(g,link63.master);
    /* Asset preparation can take different numbers of rendered frames. */
    if(!link_seed63(g,link63.seed+peer63_frame()*13u+scene))return PEER63_NET;
    fprintf(stderr,"[r65-link] sync scene=%u tick=%u\n",scene,peer63_frame());
    return 1;
}

/* On a missing input 427224 skips 4286E0 (picker) and 4235C3 skips
 * 423860 (battle). A Present can still follow a clear, a partial draw
 * or a CPU fallback. Scope the hold to the caller and the current
 * Present, with a committed step winning over any repeat poll. */
int mb_link_hold121(unsigned scene)
{
    return link63.live && (scene==1 || scene==20) &&
           link63.displayStep121==-(int)scene &&
           link63.displayFrame121==(unsigned)d9_frame_count;
}
int mb_link_hold120(void){return mb_link_hold121(1);}
static void link_display121(unsigned scene,int advanced)
{
    if(scene!=1 && scene!=20)return;
    unsigned now=(unsigned)d9_frame_count;
    if(!advanced && now==link63.displayFrame121 && link63.displayStep121==(int)scene)return;
    link63.displayFrame121=now;
    link63.displayStep121=advanced?(int)scene:-(int)scene;
}

static void link_wait63(X86Guest *g,int result)
{
    if(result<0)link_end63(g,result);
    else if(!result)link_display121(RD32(g,0x55d1d0),0);
    g->r[0]=0;
    g->r[4]+=4;
}

void f_004329A0_VITA(X86Guest *g)
{
    if(!link63.live){f_004329A0(g);return;}
    unsigned scene=RD32(g,0x55d1d0);
    int result=link_gate63(g,scene);
    if(result!=1){link_wait63(g,result);return;}
    if(!link63.sampled){
        unsigned dir=0;
        unsigned mask=local_mask63(g,&dir);
        link63.local=(mask&0xfffu)|((dir&15u)<<12);
        link63.sampled=1;
    }
    result=peer63_step(link63.local,&link63.one,&link63.two);
    if(result!=1){link_wait63(g,result);return;}
    link63.sampled=0;
    link_display121(scene,1);
#if defined(__vita__) && defined(__arm__)
    /* Keep the two preview slots on the paired cursor clock. A missing
       peer packet must not replace one player's portrait or process a
       second palette while the PC is still showing the previous tick. */
    if(scene==20){
        extern void mb_select_tick(X86Guest *);
        mb_select_tick(g);
    }
#endif
    link63.reading=1;
    f_004329A0(g);
    link63.reading=0;
}

/* 00438D40 starts the VS loading job on the first tick. Wait together
 * before creating it, then let it finish at the local rate. A second
 * barrier in 004329A0 prevents the faster Vita starting a fight early. */
void f_00438D40_VITA(X86Guest *g)
{
    if(link63.live && RD32(g,0x55d1d0)==8){
        if(link63.scene!=8){
            int wait=link_gate63(g,8);
            if(wait!=1){link_wait63(g,wait);return;}
        }else if(!link63.cancelled && (link_cancel63() || peer63_poll()<0)){
            /* Never abandon a loader with a live worker. */
            peer63_stop();
            link63.cancelled=1;
        }
    }
    f_00438D40(g);
}
