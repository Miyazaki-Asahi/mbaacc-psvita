/* The owner is the selected character, not the foreground sprite. 495
   branches away before frame 7 on failure. In the contact branch the
   72-tick inset ends before the three slashes and cannot outlive a pause. */
extern void mb_arc_request67(unsigned want,unsigned tick,unsigned mirror);
static void mb_arc_state67(X86Guest *g){
    unsigned scene=RD32(g,0x55d1d0),want=0;
    if(scene==8 || scene==1)for(unsigned side=0;side<2;side++){
        if(RD32(g,0x74d840+side*44)!=21)continue;
        want=1;
        if(scene!=1)continue;
        unsigned p=0x555130+side*0xafc;
        if(RD32(g,p+16)!=495)continue;
        unsigned pose=RD32(g,p+20);
        if(pose>=43 && pose<74){
            /* Controller-relative clocks follow hit stop, pause, playback
               and either player. No unskippable movie or wall timer. */
            unsigned delta=RD32(g,p+28);
            unsigned base=pose==43?0:pose==44?193:199+(pose-45)*3+(pose==73);
            unsigned length=pose==43?193:pose==44?6:pose==72?4:3;
            unsigned time=base+(delta<length?delta:length-1);
            if(time<254)mb_arc_request67(1,256+time,RD8(g,p+0x2f4)&1);
            else mb_arc_request67(1,128,0);
            return;
        }
        if(pose<11 || pose>=26)continue;
        static const unsigned char begin[]={14,24,29,34,39,52,58,64,67,70,73,76,79,82,85,88};
        unsigned j=pose-11,sub=RD32(g,p+28),t=begin[j];
        if(sub<begin[j+1]-t)t+=sub;else t=begin[j+1]-1;
        if(t<16)break;
        mb_arc_request67(1,((t-16)*128u+36u)/72u,RD8(g,p+0x2f4)&1);
        return;
    }
    mb_arc_request67(want,128,0);
}

