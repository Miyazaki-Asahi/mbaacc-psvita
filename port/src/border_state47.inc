/* Per-side selection advances separately. Keep an unselected opponent
 * on chains until the PC VS scene commits the next match. */
extern void mb_sides47(unsigned,unsigned);
void mb_border_state47(X86Guest *g){
    unsigned scene=RD32(g,0x55d1d0),mode=RD32(g,0x562a74),id[2]={~0u,~0u};
    for(unsigned j=0;j<2;j++){
        unsigned phase=RD32(g,0x74d8ec+j*36);
        int selected=scene==20 && ((phase>=1 && phase<=4) || RD32(g,0x773194)==1);
        if(scene==20 && mode==0x10 && j!=(RD8(g,0x55df0f)&1u))selected=0;
        if(selected || scene==8 || scene==1)id[j]=RD32(g,0x74d840+j*44);
    }
    mb_sides47(id[0],id[1]);
}

