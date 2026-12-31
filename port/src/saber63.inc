/* VS and training. ID 21 has its own CHARASELECT record, projects, portraits,
 * sound list and replay identity. Install just the vacant live grid cell.
 * The immutable 0x551d28 roster is also read by other modes and random
 * selection. Leave it alone, including when a player returns to the title. */
enum { SABER65_ID=21, SABER65_GRID=48, SABER65_ICON=35, SABER65_NAME=32 };
static unsigned saberSlot63,saberPhase63[2],saberReplay63;
extern void mb_saber_select_voice63(unsigned);
void mb_saber_replay63(unsigned mask){saberSlot63=saberReplay63=mask&3;}
int mb_saber63(unsigned i){return i<2 && (saberSlot63&(1u<<i));}
int mb_saber_slot63(void){return !!saberSlot63;}
extern unsigned mb_hide_saber71(void);
#include "hidden73.inc"
static unsigned saber_mode69(X86Guest *g){
    unsigned mode=RD32(g,0x562a74);
    if(mode!=1 && mode!=0x11 && mode!=0x12 && mode!=0x1010)return 0;
    /* Direct pairing now verifies this setting before either cursor moves. */
    return !mb_hide_saber71();
}
static void saber_grid65(X86Guest *g,unsigned enabled){
    unsigned grid=RD32(g,0x77181c);
    if(!grid || !mb_span(g,grid,63*24))return;
    grid73(g,grid);
    unsigned cell=grid+24*SABER65_GRID+8,id=RD32(g,cell);
    if(!enabled){
        if(id==SABER65_ID)WR32(g,cell,~0u);
        return;
    }
    if(id!=~0u && id!=SABER65_ID)return;
    /* Reject a stale or uninitialized grid / character table rather than
     * letting 0048A720 draw a fighter with no metadata. */
    if(RD32(g,cell+24)!=99 || RD32(g,grid+13*24+8)!=30)return;
    unsigned tbl=RD32(g,0x55df18);
    if(!tbl || !mb_span(g,tbl,16) || RD32(g,tbl+12)<=SABER65_ID)return;
    unsigned base=RD32(g,tbl+4),step=RD32(g,tbl)?4:RD32(g,tbl+8);
    if(!base || !step || step>65536 || !mb_span(g,base,step*(SABER65_ID+1)))return;
    unsigned rec=base+step*SABER65_ID;
    if(RD32(g,tbl))rec=RD32(g,rec);
    if(!rec || !mb_span(g,rec,0x84) || RD32(g,rec)!=SABER65_ID ||
       RD32(g,rec+0x34)!=0x45424153u || RD16(g,rec+0x38)!=0x0052u)return;
    WR32(g,0x5519f8+SABER65_ID*4,SABER65_ICON);
    WR32(g,0x551b90+SABER65_ID*4,SABER65_NAME);
    WR32(g,cell,SABER65_ID);
}
void mb_saber_pad63(X86Guest *g,unsigned scene,unsigned m1,unsigned m2){
    (void)m1;(void)m2;
    if(scene!=1 && scene!=8 && scene!=5)saberReplay63=0;
    unsigned enabled=saber_mode69(g);
    if(scene==20)saber_grid65(g,enabled);
    unsigned mask=0;
    for(unsigned i=0;i<2;i++){
        unsigned p=0x74d8ec+i*36,phase=scene==20?RD32(g,p):0;
        unsigned id=scene==20 && phase<=4?RD32(g,p+16):RD32(g,0x74d840+i*44);
        /* A previous VS pick can survive into a mode without Saber.
         * Repair only a missing or now-hidden live cursor. Keep the remembered
         * fighter, controller owner and the opposite side untouched. */
        if(scene==20 && phase==0 && id!=SABER65_ID)id=restore73(g,i,p,id);
        if(scene==20 && phase==0 && id==SABER65_ID &&
           (RD32(g,p+12)==~0u || (!enabled && RD32(g,p+12)==SABER65_GRID))){
            unsigned grid=RD32(g,0x77181c),slot=12+2*i;
            if(grid && mb_span(g,grid,63*24) && RD32(g,grid+49*24+8)==99){
                if(enabled && RD32(g,grid+SABER65_GRID*24+8)==SABER65_ID){
                    WR32(g,p+12,SABER65_GRID);
                }else if(RD32(g,grid+slot*24+8)==11*i){
                    id=11*i; /* 0048C99B defaults */
                    WR32(g,p+12,slot);WR32(g,p+16,id);
                    WR32(g,p+20,0);WR32(g,p+24,0);
                }
            }
        }
        if(id==SABER65_ID && (enabled || saberReplay63) && scene!=25 && scene!=2 && scene!=100){
            mask|=1u<<i;
            if(phase==2 && saberPhase63[i]==1)mb_saber_select_voice63(i);
        }
        saberPhase63[i]=phase;
    }
    saberSlot63=mask;
}
