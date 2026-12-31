/* White letters with the cobalt outline of MBAC's NAME and PER sheets.
 * Leave the original 15-pixel Roman caption and 2048 x 32 scroll timing
 * intact. No font service, file read or allocation on a rendered frame. */
#include "verbfont87.inc"
static unsigned verbLine87(uint16_t *dst,unsigned pitch,const char *s){
    unsigned x=0,right=0;
    for(;*s;s++){
        unsigned k=(unsigned char)*s-32u;
        if(k>=95)continue;
        const __typeof__(*verbGlyph87) *g=verbGlyph87+k;
        if(x+g->x+g->w>pitch)break;
        const uint8_t *ink=verbInk87+g->pos;
        for(unsigned j=0;j<g->h;j++){
            uint16_t *d=dst+pitch*(g->y+j)+x+g->x;
            for(unsigned i=0;i<g->w;i++){
                unsigned q=*ink++;
                if(q<16)continue;
                /* Adjacent glyphs share the outline. Keep the brighter
                   stroke under a neighboring character's blue edge. */
                unsigned pixel=((q&240)<<8)|((q&15)*0x110)|15;
                if(pixel>d[i])d[i]=(uint16_t)pixel;
                if(x+g->x+i>=right)right=x+g->x+i+1;
            }
        }
        x+=g->step;
    }
    return right;
}
static void verbEnglish87(unsigned pick){
    /* Slots 21..23 share the Neco-Arc Chaos sheet. Slot 24 is Kouma. */
    const char *const *p=verbLines87[pick<21?pick:pick==24?22:21];
    memset(nameB57(),0,256*65*sizeof(uint16_t));
    verbLine87(nameB57(),256,p[0]);
    verbLine87(nameB57()+256*32,256,p[1]);
    memset(bannerB57(),0,scrollWords57*sizeof(uint16_t));
    profileWidth57=verbLine87(bannerB57(),2048,p[2]);
}

