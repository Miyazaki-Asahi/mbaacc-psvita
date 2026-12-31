/* Called only for active MB matches at 0043A51E -> 0043AAB0.
 * The preceding state (2) waits for PC WinnerDemo to finish. The result
 * menu is constructed before that demo starts, but its first update is
 * state 10. Retire it with the PC destructor, then enter the original
 * 30-tick fade (0043AB32). Do not enter the modal reader during the fade. */
#include "mb_psvmem.h"
extern int mb_continue48(unsigned winner);
/* WinnerDemo runs before mb_result48, while the direct match still owns
 * the session. Ver.B, Boss Rush and a regular VS share that same scene. */
int mb_react_match59(void){return session48.kind==1 || session48.kind==2;}
static uint32_t mb_pending_result48,mb_pending_winner48;
#ifdef MB_VITA
static unsigned arcContinue74(unsigned winner);
#endif
static __attribute__((noinline,noclone)) int mb_result48(X86Guest *g){
    uint32_t s=g->r[6],sp=g->r[4],m=RD32(g,0x774c38);
    if(RD32(g,0x55d1d0)!=5 || RD32(g,0x562a74)!=0x11 ||
       !mb_span(g,s,0x1838) || RD32(g,s+0x54)!=10 ||
       !mb_span(g,sp,4) || RD32(g,sp)!=0x43a523u)return 0;
    if(m && (!mb_span(g,m,0xd8) || RD32(g,m)!=0x538cc8u))return 0;
    unsigned decision=RD8(g,0x55d200);
#ifdef MB_VITA
    decision=arcContinue74(decision);
    if(decision==4){
        /* Leave the PC menu allocated and stay in state 10. Keep the
           match's stage, score and winner until a decision is made. */
        g->r[0]=1;g->r[4]=sp+4;return 1;
    }
    if(session48.kind>=1 && session48.kind<=3)arcCancel64();
#endif
    mb_pending_winner48=decision;
    mb_pending_result48=s;
    if(m)x86_call(g,0x482e80u); /* consumes this call's return address */
    else g->r[4]=sp+4;
    WR32(g,0x774c10,3); /* return to title if continuation is interrupted */
    WR32(g,s+0x1834,~0u);
    WR32(g,s+0x44,0);
    WR32(g,s+0x54,0x401u);
    return 1;
}
/* 0043A5AA -> 0043B120, one tick after the fully faded frame.
 * Leave the guest stack and register arguments intact for the normal
 * cleanup, which then uses REMATCH or RETURN_TITLE before the direct commit. */
static __attribute__((noinline,noclone)) int mb_after_result48(X86Guest *g){
    uint32_t s=g->r[0],sp=g->r[4];
    if(!mb_pending_result48 || mb_pending_result48!=s ||
       RD32(g,0x55d1d0)!=5 || RD32(g,0x562a74)!=0x11 ||
       !mb_span(g,s,0x1838) || RD32(g,s+0x54)!=255 ||
       !mb_span(g,sp,4) || RD32(g,sp)!=0x43a5afu)return 0;
    mb_pending_result48=0;
    int resume=mb_continue48(mb_pending_winner48);
    WR32(g,0x774c10,resume?0u:3u);
    return resume;
}
