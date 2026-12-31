/* BG41 DropObj_Type=0, 004B5284. Keep the original update gates, every
   respawn and its RNG calls, and the final iteration for flags and x87.
   The loop head always executes the next particle after this helper. */
void mb_petals94(X86Guest *g){
    enum { POS=0x766008, STRIDE=44, MAX_PETALS=100 };
    unsigned scene=RD32(g,0x55d1d0);
    if(g->r[5] || g->r[7]!=1 || RD32(g,0x74fd98)!=41 ||
       (scene!=1 && scene!=5) || RD32(g,0x76e7a8)!=0)return;
    unsigned offset=g->r[6]-(POS+28),sp=g->r[4];
    if(offset>=MAX_PETALS*STRIDE || offset%STRIDE || !mb_span(g,sp,24))return;
    unsigned count=RD32(g,sp+16);
    if(count<2 || count>MAX_PETALS-offset/STRIDE ||
       count+offset/STRIDE!=RD32(g,0x54ce98))return;
    unsigned char *p=mb_span(g,POS+offset,count*STRIDE);
    if(!p || (sp<=POS+MAX_PETALS*STRIDE && sp+24>POS))return;
    int32_t wait=(int32_t)g->r[3],frames=(int32_t)RD32(g,0x76e7b0);
    unsigned n=count;
    for(;n>1;--n,p+=STRIDE){
        float xy[2],motion[4];
        uint32_t anim[3];
        memcpy(xy,p,sizeof xy);
        memcpy(motion,p+28,sizeof motion);
        memcpy(anim,p+12,sizeof anim);
        xy[1]+=motion[1];
        /* 004B52F7 compares zero with the just-stored Y. Fade only for
           positive Y. Let the translated code handle a negative alpha. */
        if(xy[1]>0.f)anim[2]-=16u;
        if((int32_t)anim[2]<0)break;
        xy[0]=motion[0]+xy[0];
        motion[0]=motion[2]+motion[0];
        motion[1]=motion[3]+motion[1];
        if((int32_t)++anim[1]>=wait){
            if((int32_t)++anim[0]>=frames)anim[0]=0;
            anim[1]=0;
        }
        memcpy(p,xy,sizeof xy);
        memcpy(p+12,anim,sizeof anim);
        memcpy(p+28,motion,8);
    }
    g->r[6]+=(count-n)*STRIDE;
    WR32(g,sp+16,n);
}
