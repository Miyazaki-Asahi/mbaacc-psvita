/* Keep the original 483110 layout, texture ownership and typewriter.
 * Point ESI at our two-byte text before its two consumers run. ESI is
 * immediately overwritten by both callers. ECX selects the temporary
 * FONTL only at 483152. The caller at 43A495 owns playback timing. */
#include "sabervoice63_text.inc"
extern int mb_saber63(unsigned),mb_saber_result_voice63(unsigned);
extern uint32_t hle_heap_alloc_noreuse(uint32_t);
enum { saberFntData63=8+0xfdfe,
       saberGlyphCount63=sizeof saberGlyphs63/sizeof *saberGlyphs63,
       saberFntSize63=saberFntData63+saberGlyphCount63*288,
       saberTextSize63=sizeof saberLines63[0].text };
static unsigned saberFont63,saberLine63,saberWinner63,saberStreak63,saberNext63;
static unsigned saber_prepare63(X86Guest *g){
    if(saberFont63)return saberFont63;
    unsigned addr=hle_heap_alloc_noreuse(saberFntSize63+saberTextSize63);
    unsigned char *font=mb_span(g,addr,saberFntSize63+saberTextSize63);
    if(!font)return 0;
    const uint16_t header[]={saberGlyphCount63,24,24,0x0402};
    memcpy(font,header,sizeof header);
    memset(font+8,255,0xfdfe);
    for(unsigned i=0;i<saberGlyphCount63;i++){
        unsigned off=8+2*(saberGlyphs63[i].key-0x8100u);
        font[off]=(unsigned char)i;font[off+1]=(unsigned char)(i>>8);
        memcpy(font+saberFntData63+i*288,saberGlyphs63[i].mask,288);
    }
    return saberFont63=addr;
}
int mb_saber_win63(X86Guest *g,unsigned target,unsigned site){
    if(target==0x483110u && (site==0x439bd8u || site==0x439c5bu)){
        unsigned side=RD8(g,0x55d200);
        saberLine63=0;
        if(side>1 || !mb_saber63(side)){
            saberStreak63=0;
            return 0;
        }
        if(!saber_prepare63(g))return 0;
        unsigned text=saberFont63+saberFntSize63;
        unsigned char *dst=mb_span(g,text,saberTextSize63);
        if(!dst)return 0;
        if(side!=saberWinner63)saberStreak63=0;
        saberWinner63=side;
        ++saberStreak63;
        unsigned other=RD32(g,0x74d840+44*(side^1u));
        /* No MBLT script interpreter is needed. Match the maids as a
           pair, then the same side's 3rd and 10th consecutive results. */
        unsigned n=other==4?10:saberStreak63==10?9:saberStreak63==3?8:(saberNext63++&7u);
        memcpy(dst,saberLines63[n].text,saberTextSize63);
        g->r[6]=text;
        saberLine63=n+1;
        return 0;
    }
    if(!saberLine63)return 0;
    if(target==0x4192b0u && site==0x483152u && g->r[1]==saberFont63+saberFntSize63){
        g->r[0]=saberFont63;
        return 0;
    }
    if(target==0x4de280u && site==0x43a495u && RD8(g,0x55d200)==saberWinner63 &&
       mb_saber63(saberWinner63)){
        int ok=mb_saber_result_voice63(saberLine63-1);
        WR32(g,0x76e848,ok?100:0);
        g->r[0]=ok;g->r[4]+=4;
        return 1;
    }
    return 0;
}
