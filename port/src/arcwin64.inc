/* Re.ACT and Act Cadenza. Use the original WinnerDemo presentation, but resolve
 * both its two-byte caption and its later sound request from ONE WMT row.
 * The speaker and target are original IDs, before fighter50 resolves aliases. */
#include "mbresult49.inc"
extern uint32_t hle_heap_alloc_noreuse(uint32_t);
enum {arcFontData64=8+0xfdfe,arcFont64Size=arcFontData64+96*288,arcText64Size=200};
static unsigned arcFont64,arcHasLine64,arcSide64,arcVoice64,arcSent64,arcStart64,arcBank73;
#if defined(MB_VITA) || defined(MB_ARC_TEST73)
#include "arcwin73.inc"
#endif
static void arcPlay75(unsigned side){
        if(!arcSent64){
#if defined(MB_VITA) || defined(MB_ARC_TEST73)
            if(arcBank73==2)mb_ac_line73(arcVoice64);
            else
#endif
            mb_win_line49(arcVoice64);
            arcSent64=1;arcStart64=now48();
            trace51("arc voice side/cue/live",side,arcVoice64,mb_line_live48());
        }
}
#ifdef MB_VITA
static unsigned arcActor74,arcDemo74,arcReady74,arcPrompt74,arcSince74,arcLast74;
/* The classic slide reaches its final position on frame 18. Sync the WMT
   cue to that frame, not Current Code's much longer intro. 004831E0 uses
   two ticks per character plus 32 for opacity. Advance only that visual
   counter, once per animation age, preserving input and Continue clocks. */
void mb_arc_cue75(X86Guest *g){
    if(!arcHasLine64 || !arcDemo74 || arcPrompt74 || arcSide64!=RD8(g,0x55d200))return;
    unsigned age=RD32(g,0x774bac);
    if(age<18 || age>=151)return;
    WR32(g,0x774ad4,1);
    unsigned reveal=10+3*(age-18);
    if(reveal>232)reveal=232;
    if(RD32(g,0x774c3c)<reveal)WR32(g,0x774c3c,reveal);
    arcPlay75(arcSide64);
}
#endif
#ifdef MB_VITA
/* The caption and the graphic must have the same owner. Don't show a
 * classic Continue if the alternate sheet couldn't be decoded. Keep
 * voice, timeout and input separate from the GPU's presentation clock. */
unsigned mb_arc_demo74(unsigned *actor,unsigned *side,unsigned *cpu,unsigned *clock){
    if(!arcDemo74 || (!arcHasLine64 && !mb_pending_result48))return 0;
    *actor=arcActor74;*side=arcSide64;
    *cpu=arcSide64 && session48.kind!=0;*clock=0;
    if(arcPrompt74){
        unsigned age=(now48()-arcSince74)/10000u;
        *clock=age<1000?1000-age:1;
    }
    return arcDemo74;
}
void mb_arc_ready74(void){arcReady74=arcDemo74;}
static unsigned arcContinue74(unsigned winner){
    if(winner!=1 || !arcDemo74 || arcReady74!=arcDemo74 || !arcHasLine64 ||
       (session48.kind!=1 && session48.kind!=3))return winner;
    unsigned pad=poll48(),now=now48();
    if(!arcPrompt74){
        arcSince74=now;arcLast74=pad;arcPrompt74=1;
    }
    unsigned edge=pad&~arcLast74;
    arcLast74=pad;
    if((edge&back48) || now-arcSince74>=10000000u)return 3;
    if(edge&(accept48|SCE_CTRL_START))return 2;
    return 4;
}
#endif
static void arcCancel64(void){
    if(arcSent64)mb_line48(65535);
    arcHasLine64=arcSent64=0;
}
static int arcCaption64(X86Guest *g,const WinQuote49 *q){
    unsigned n=0,sig=2166136261u;
    for(unsigned i=0;i<q->length;i++){
        if(q->text[i]==65535)continue;
        sig=(sig^q->text[i])*16777619u;n++;
    }
    if(n>80 || (!n && q->voice!=65535))return 0;
    if(!arcFont64)arcFont64=hle_heap_alloc_noreuse(arcFont64Size+arcText64Size);
    if(!arcFont64)return 0;
    unsigned char *font=mb_span(g,arcFont64,arcFont64Size+arcText64Size);
    if(!font)return 0;
    unsigned char *text=font+arcFont64Size;
    uint16_t header[4]={n?n:1,24,24,0x0402};
    memcpy(font,header,8);
    memset(font+8,255,0xfdfe);
    memset(text,0,arcText64Size);
    if(!n){ /* G. Akiha has no quote or sound in the source. */
        memset(font+arcFontData64,0,288);
        return 1;
    }
    unsigned size,cue=q->voice==65535?293:q->voice;
    FILE *f=arcFile64(&size);
    if(!f)return 0;
    ArcLine64 line;
    unsigned char cols[4];
    int ok=cue<=293 && load48(f,arcLines64+cue*sizeof line,&line,sizeof line) &&
       line.hash==sig && line.pos>=4096 && line.pos<size && line.pos+4+n*288<=size &&
       load48(f,line.pos,cols,4) &&
       load48(f,line.pos+4,font+arcFontData64,288*n);
    fclose(f);
    if(!ok)return 0;
    unsigned index=0;
    for(unsigned y=0;y<4;y++){
        if(!cols[y])break;
        if(cols[y]>20 || index+cols[y]>n)return 0;
        if(y){*text++=0x81;*text++=0xa1;}
        for(unsigned x=0;x<cols[y];x++,index++){
            unsigned key=0x8890+index;
            unsigned offset=8+2*(key-0x8100);
            font[offset]=index;font[offset+1]=0;
            *text++=key>>8;*text++=key;
        }
    }
#if defined(MB_VITA) || defined(TEST_WIN84)
    if(index==n)winCaption84(font,mbText84+cue);
#endif
    return index==n;
}
/* Current Code's giant uses Tohno's victory text only. The original
 * G_AKIHA bank has no voice or matching Tohno expression sheets. */
static int giantWinner100(X86Guest *g,unsigned side){
    if(side>1)return 0;
    return session48.kind?(side?session48.enemy:session48.player)==16:
           RD32(g,0x74d840+44*side)==16;
}
int mb_arc_win64(X86Guest *g,unsigned target,unsigned site){
    if(!mb_device44 || RD32(g,0x55d1d0)!=5)return 0;
    unsigned mode=RD32(g,0x562a74);
    if(mode!=0x11 && mode!=1 && mode!=0x1010)return 0;
    unsigned side=RD8(g,0x55d200);
    if(target==0x483110 && (site==0x439bd8 || site==0x439c5b)){
        arcCancel64();
#ifdef MB_VITA
        arcDemo74=arcPrompt74=arcReady74=0;
#endif
        if(side>1)return 0;
        unsigned actor=side?session48.enemy:session48.player;
        unsigned other=side?session48.player:session48.enemy;
#if defined(MB_VITA) || defined(MB_ARC_TEST73)
        arcBank73=mb_system73();
        if(!arcBank73 || (arcBank73==2 && giantWinner100(g,side))){
            /* The selector has already chosen a 294-byte record. The
             * text pointer follows its 16-bit pose and 32-byte cue.
             * Keep pose 00, do not alias the winner's ID or texture. */
            unsigned record=g->r[6]-0x774c72u;
            if(giantWinner100(g,side) && record<100*294 && !(record%294)){
                WR16(g,0x774c50u+record,0);
                WR8(g,0x774c52u+record,0);
            }
            return 0;
        }
        if(!session48.kind){
            actor=RD32(g,0x74d840+44*side);
            other=RD32(g,0x74d840+44*(side^1u));
            /* Slot 21 is Saber in this build. Re.ACT reserves it as an
               alias, and uses slot 24 only inside its own campaign. */
            if(actor==21 || actor==24)return 0;
        }
        if(arcBank73==2){
            if(!arcAC73(g,arcChoose73(actor,other,now48())))return 0;
        }else
#else
        if(session48.kind!=1)return 0;
        arcBank73=1;
#endif
        {
            if(actor>=winActorCount49)return 0;
            FILE *f=win_open49();
            WinQuote49 q,caption;
            unsigned seed=now48();
            int ok=f && win_choose49(f,actor,other,seed,&q);
            /* Re.ACT's slot 16 is a single empty WMT. Borrow a localized
             * row from slot 3, leaving the giant's own sheet and silence. */
            if(ok && actor==16)ok=win_choose49(f,3,other,seed,&caption);
            if(f)fclose(f);
            if(!ok || !arcCaption64(g,actor==16?&caption:&q)){
                trace51("arc WMT unavailable",actor,other,ok);return 0;
            }
            arcVoice64=q.voice;
#if defined(MB_VITA) || defined(MB_ARC_TEST73)
            arcArtSheet73=q.sheet;
#endif
        }
        g->r[6]=arcFont64+arcFont64Size;
        arcSide64=side;arcHasLine64=1;
#ifdef MB_VITA
        arcActor74=actor;arcDemo74=arcBank73;
#endif
        trace51("arc WMT speaker/other/cue",actor,other,arcVoice64);
        return 0;
    }
    if(target==0x4de280 && site==0x43a495 && !arcHasLine64 && giantWinner100(g,side)){
        WR32(g,0x76e848,0);
        g->r[0]=0;g->r[4]+=4;return 1;
    }
    if(!arcHasLine64 || side!=arcSide64)return 0;
    if(target==0x4192b0 && site==0x483152 && g->r[1]==arcFont64+arcFont64Size){
        g->r[0]=arcFont64;
    }else if(target==0x4de280 && site==0x43a495){
        arcPlay75(side);
        unsigned ok=mb_line_live48();
        WR32(g,0x76e848,ok?100:0);
        g->r[0]=ok;g->r[4]+=4;return 1;
    }else if(target==0x43a700 && site==0x43a4f7 && arcSent64 &&
             mb_line_live48() && now48()-arcStart64<23000000u){
        /* 0043A706 advances after 300 ticks without a PC sound object.
         * Both source banks finish within 21 s. Defer only this timeout.
         * The rest of 0043A700 still handles input, skip and transition. */
        unsigned scene=g->r[6];
        if(mb_span(g,scene,0x58) && !RD32(g,scene+0x54) && RD32(g,scene+0x50)>=300)
            WR32(g,scene+0x50,270);
    }
    return 0;
}

