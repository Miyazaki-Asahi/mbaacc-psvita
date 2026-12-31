/* Scene 9 is the PC ending interpreter. Use its actual commands and
 * soundtrack, but never run the post-victory flow on a library replay. */
static int replay59,hasDialogue86;
static unsigned oldMode59,oldExit59;
static uint32_t tail88;
static int held88;
/* In the gallery GB fades and the real ending run in the same scene.
   Match the live script cursor, even on the tick that consumes its last
   dialogue. Ending-only entries have no chapter separator (tail = 0). */
int mb_story_review86(void){
    if(!replay59 || !hasDialogue86 || !tail88 || !g_valid_guest)return 0;
    unsigned base=RD32(g_valid_guest,0x767734),cur=RD32(g_valid_guest,0x76e7f0);
    return base && cur>=base && cur<tail88;
}
/* The final chapter is copied verbatim, including comments and the
   original per-character lead-in. Only the review builder emits this
   sequence between chapters. Do not mistake a text "ED" for a token. */
static unsigned endingOffset88(const unsigned char *s,unsigned size){
    static const char boundary[]="EF 0 1 18\r\nMC\r\nFS 0\r\nFS 1\r\nFS 2\r\nFS 3\r\nFS 4\r\n";
    static const char close[]="XW 0 18\r\n";
    for(unsigned i=size;i>sizeof(boundary)-1;i--){
        unsigned j=i-(sizeof(boundary)-1);
        if(s[j]!='E' || memcmp(s+j,boundary,sizeof(boundary)-1))continue;
        if(size-i>=sizeof(close)-1 && !memcmp(s+i,close,sizeof(close)-1))i+=sizeof(close)-1;
        return i<size?i:0;
    }
    return 0;
}
/* Called before the first interpreter instruction, never from a draw
   callback. Keep the one allocation owned by 437ED0 across the reset. */
void mb_review_input88(X86Guest *g){
    if(!replay59 || !hasDialogue86 || (!tail88 && !held88))return;
    int start=(poll48()&SCE_CTRL_START)!=0;
    if(start){
        unsigned in=g->r[1];
        if(in && mb_span(g,in,20)){
            WR32(g,in+8,0);WR32(g,in+12,0);WR32(g,in+16,0);
        }
    }
    int edge=start && !held88;held88=start;
    unsigned base=RD32(g,0x767734),cur=RD32(g,0x76e7f0);
    if(!base || cur<base || cur>=tail88){tail88=0;return;}
    if(!edge)return;
    X86Guest keep=*g;
    unsigned sp=g->r[4],ip=g_x86_insn,fn=g_x86_cur;
    if(sp<0x10100 || !mb_span(g,sp-4,4))return;
    extern void mb_cancel_review88(void);
    mb_cancel_review88();
    WR32(g,0x767734,0);
    g->r[4]=sp-4;WR32(g,sp-4,0x4c6b90);g_x86_insn=0x4c6b8b;x86_call(g,0x4c2900);
    WR32(g,0x768794,0);WR32(g,0x767734,base);WR32(g,0x76e7f0,tail88);
    g->r[0]=tail88;g->r[4]=sp-4;WR32(g,sp-4,0x4c6bc4);g_x86_insn=0x4c6bbf;x86_call(g,0x4c2d70);
    *g=keep;g_x86_insn=ip;g_x86_cur=fn;tail88=0;
}
/* The gallery reader is closed before scene 9. Make a single guest
 * allocation with the same guard bytes and lifetime as mb_arc_read38. */
static uint32_t readReview85(X86Guest *g,unsigned id,int alternate){
    unsigned lang=extraLanguage60();
    if(lang>=3 || id>=COUNT50(scripts59))return 0;
    unsigned route=alternate && id==1?34:alternate && id==25?35:id;
    FILE *f=fopen("app0:/review85.bin","rb");
    if(!f)return 0;
    uint32_t h[4],row[3],at=0;
    if(load48(f,0,h,sizeof h) && !memcmp(h,"REVIEW85",8) && h[2]==108 &&
       h[3]==16+108*12 && load48(f,16+12*(36*lang+route),row,sizeof row) &&
       row[0]>=h[3] && row[0]<=(8u<<20) && row[1] && row[1]<=65535){
        at=hle_heap_alloc(row[1]+16);
        unsigned char *dst=at?mb_span(g,at,row[1]+16):NULL;
        if(dst && load48(f,row[0],dst,row[1]) && checkBank81(dst,row[1])==row[2])
        {
            memset(dst+row[1],0,16);
            unsigned end=endingOffset88(dst,row[1]);
            if(end)tail88=at+end;
        }
        else if(at){hle_heap_free(at);at=0;}
    }
    fclose(f);
    return at;
}
static int startEnding59(X86Guest *g){
    int id=request59,story=storyRequest85;request59=-1;storyRequest85=0;
    if(id<0 || (unsigned)id>=COUNT50(scripts59) || !available59(id))return 0;
    X86Guest old=*g;
    unsigned ip=g_x86_insn,fn=g_x86_cur,sp=g->r[4];
    char *path=sp>0x10100?(char*)mb_span(g,sp-256,256):NULL;
    if(!path)return 0;
    snprintf(path,256,".\\story\\battle\\%s",scripts59[id]);
    extern uint32_t mb_arc_read38(X86Guest *,uint32_t);
    held88=0;tail88=0;
    uint32_t at=story?readReview85(g,id,story==2):0;
    hasDialogue86=at!=0;
    if(!at)at=mb_arc_read38(g,sp-256);
    if(!at)return 0;
    oldMode59=RD32(g,0x562a74);oldExit59=RD32(g,0x5585fc);replay59=1;
    WR32(g,0x562a74,0x10);
    /* A replay can follow an abandoned Blood Heat or a previous ending.
       Clear their compositor latches before the first GB or XH. */
    WR32(g,0x767194,0);WR32(g,0x768794,0);
    g->r[4]=sp-4;WR32(g,sp-4,0x4c6b90);g_x86_insn=0x4c6b8b;x86_call(g,0x4c2900);
    WR32(g,0x767734,at);WR32(g,0x76e7f0,at);
    g->r[0]=at;g->r[4]=sp-4;WR32(g,sp-4,0x4c6bc4);g_x86_insn=0x4c6bbf;x86_call(g,0x4c2d70);
    *g=old;g_x86_insn=ip;g_x86_cur=fn;
    WR32(g,0x55d1d0,9);WR8(g,0x55dec3,1);WR32(g,0x5585fc,1);
    trace51("library scene9",id,at,sp);return 1;
}
static void restoreEnding59(X86Guest *g){
    if(!replay59)return;
    WR32(g,0x562a74,oldMode59);WR32(g,0x5585fc,oldExit59);
    replay59=hasDialogue86=held88=0;tail88=0;
}
static int endingHook59(X86Guest *g,unsigned t){
    if(t==0x4c2d70 && g_x86_insn==0x4c6bbf && !replay59 && RD32(g,0x562a74)==0x10 &&
       RD32(g,0x767734) && RD32(g,0x76e7f0)==RD32(g,0x767734)){
        /* The path made by 4C6B83 is still at ESP+4 on successful load. */
        const char *p=(const char*)mb_span(g,g->r[4]+4,128);
        int id=p && memchr(p,0,128)?route59(p):-1;
        if(id>=0)record59((unsigned)id);
    }
    if(t==0x438000 && g_x86_insn==0x437e95 && replay59 && RD32(g,0x55d1d0)==9 &&
       g->r[2]-0xfeu<=2u){
        /* 437ED0 must still free the script and textures before the menu. */
        WR32(g,0x55d1d0,25);WR8(g,0x55dec3,1);
        g->r[0]=1;g->r[4]+=4;return 1;
    }
    return 0;
}

