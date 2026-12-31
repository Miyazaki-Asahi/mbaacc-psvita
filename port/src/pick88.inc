/* The modal selectors draw their own composite strips. Replace the main
 * row on a roster/language change only. The original English subtitle,
 * pitch, fade, and slide remain under control of the existing renderer. */
#include "pickdata88.inc"
static int englishPick88(void){
#if !defined(MB_READER_TEST) || defined(EXTRA_TEST50)
    extern int mb_language60(void);
    return mb_language60()==2;
#else
    return 0;
#endif
}
static void pickName88(uint16_t *dst,unsigned index){
    if(index>=50)return;
    unsigned mb=index>=32,pitch=mb?256:168,h=mb?31:32;
    const __typeof__(*nameMasks88) *m=nameMasks88+index;
    const uint8_t *p=nameInk88+m->pos;
    memset(dst,0,h*pitch*sizeof *dst);
    dst+=pitch*((28-m->h)/2)+(mb?7:3);
    unsigned skip=0;
    for(unsigned j=0;j<m->h;j++,dst+=pitch){
        for(unsigned i=0;i<m->w;i++){
            if(skip){--skip;continue;}
            unsigned q=*p++;
            if(q<16){skip=q-1;continue;}
            unsigned ink=q&15;
            unsigned red=mb?12+ink/5:6+(ink*3+2)/5;
            dst[i]=(uint16_t)(((q&240)<<8)|(red<<8)|(ink<<4)|(mb?ink:15));
        }
    }
}
