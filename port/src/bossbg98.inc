/* Boss Rush uses the battle camera for its talking scenes. Keep the
 * original 640x480 RGB565 format and share the reader's one-image cache.
 * The special XH 9700 CG and explicit GB 00 blackout stay script-owned. */
#ifdef MB_READER_TEST
#define BOSS_BG98_FILE "build/r98/bossbg98.bin"
#else
#define BOSS_BG98_FILE "app0:/bossbg98.bin"
#endif
/* The lower rim of the original speech panel ends at 176, the first
 * stair starts at 210. Animated poses and text can refresh this isolated
 * region without opening a DAT or touching the side art or portraits. */
static uint16_t bossFire98[9][34][144];
static const unsigned char bossStages98[]={9,22,24,40,44,58};
/* Only three chapters switch backgrounds. Keep one optional next plate
 * in private memory. Never publish partial pixels to scene[], including
 * GB 09's separate fireplace strip. No reader or buffer outlives the talk. */
static struct {
    FILE *f;
    unsigned char *data;
    unsigned loan,key,done,size;
} nextBoss121;
static void closeNextBoss121(void){
    if(nextBoss121.f)fclose(nextBoss121.f);
    if(nextBoss121.data)release51(nextBoss121.data,&nextBoss121.loan);
    memset(&nextBoss121,0,sizeof nextBoss121);
}
static void openNextBoss121(const Section50 *c){
    unsigned first=0,key=0,off=8;
    for(unsigned i=0;i<c->count;i++){
        unsigned row=c->first+i;
        const EventExtra50 *e=pages50+row;
        if(e->type>=2 || e->bg<=60000)continue; /* includes the GB 00 blackout */
        unsigned k=(speakers56[row][2]&4)?309700u:980000u+(e->bg-60000u);
        if(!first)first=k;
        else if(k!=first){key=k;break;}
    }
    if(!key)return;
    if(key!=309700){
        unsigned i=0;
        while(i<COUNT50(bossStages98) && key!=980000u+bossStages98[i])i++;
        if(i==COUNT50(bossStages98))return;
        off+=i*sizeof ui48->scene;
    }
    FILE *f=fopen(key==309700?EVENT_FILE56:BOSS_BG98_FILE,"rb");
    if(!f)return;
    char tag[8];
    nextBoss121.f=f;
    if(!load48(f,0,tag,8) || memcmp(tag,key==309700?"MBEVT056":"BOSSBG98",8) ||
       fseek(f,off,SEEK_SET)){closeNextBoss121();return;}
    nextBoss121.size=sizeof ui48->scene+(key==980009u?sizeof bossFire98:0);
    nextBoss121.data=allocate51(nextBoss121.size,&nextBoss121.loan);
    if(!nextBoss121.data){closeNextBoss121();return;}
    nextBoss121.key=key;
}
static void readNextBoss121(unsigned limit){
    if(!nextBoss121.f)return;
    unsigned done=nextBoss121.done;
    unsigned end=done<sizeof ui48->scene?sizeof ui48->scene:nextBoss121.size;
    unsigned n=end-done;
    if(n>limit)n=limit;
    if((done==sizeof ui48->scene &&
        fseek(nextBoss121.f,8+COUNT50(bossStages98)*sizeof ui48->scene,SEEK_SET)) ||
       fread(nextBoss121.data+done,1,n,nextBoss121.f)!=n){
        closeNextBoss121();return;
    }
    if((nextBoss121.done+=n)==nextBoss121.size){
        fclose(nextBoss121.f);
        nextBoss121.f=NULL;
    }
}
static int takeNextBoss121(unsigned key){
    if(!key || key!=nextBoss121.key)return 0;
    /* A quick skip can arrive before the last chunk. Read only the tail. */
    while(nextBoss121.f)readNextBoss121(nextBoss121.size);
    if(key!=nextBoss121.key || nextBoss121.done!=nextBoss121.size)return 0;
    memcpy(ui48->scene,nextBoss121.data,sizeof ui48->scene);
    if(key==980009u)memcpy(bossFire98,nextBoss121.data+sizeof ui48->scene,sizeof bossFire98);
    ui48->bg=key;
    return 1;
}
static void bossFlame98(unsigned clock){
    if(ui48->bg!=980009u)return;
    unsigned frame=(clock/66667u)%COUNT50(bossFire98);
    for(unsigned y=0;y<34;y++){
        const uint16_t *p=bossFire98[frame][y];
        uint32_t *q=ui48->out+(176+y)*640+250;
        for(unsigned x=0;x<144;x++){
            unsigned c=p[x];
            q[x]=0xff000000u|((c&0xf800)<<8)|((c&0x7e0)<<5)|((c&31)<<3);
        }
    }
}
static int bossBack98(const EventExtra50 *e,unsigned flags){
    if((flags&4) || e->bg<=60000 || e->type>1)return 0;
    const Section50 *first=chapters50+bossScenes50[0];
    const Section50 *last=chapters50+bossScenes50[COUNT50(bossScenes50)-1];
    if((uintptr_t)e<(uintptr_t)(pages50+first->first) ||
       (uintptr_t)e>=(uintptr_t)(pages50+last->first+last->count))return 0;
    unsigned stage=e->bg-60000;
    unsigned i=0;
    while(i<COUNT50(bossStages98) && bossStages98[i]!=stage)i++;
    if(i==COUNT50(bossStages98))return 0;
    unsigned key=980000u+stage;
    if(ui48->bg!=key && !takeNextBoss121(key)){
        FILE *f=fopen(BOSS_BG98_FILE,"rb");
        if(!f)return 0;
        char tag[8];
        ui48->bg=~0u;
        int ok=load48(f,0,tag,8) && !memcmp(tag,"BOSSBG98",8) &&
               load48(f,8+i*sizeof ui48->scene,ui48->scene,sizeof ui48->scene);
        if(ok && stage==9)
            ok=load48(f,8+COUNT50(bossStages98)*sizeof ui48->scene,bossFire98,sizeof bossFire98);
        fclose(f);
        if(!ok)return 0;
        ui48->bg=key;
    }
    unpackScene54();
    if(stage==9)bossFlame98(now48());
    return 1;
}
