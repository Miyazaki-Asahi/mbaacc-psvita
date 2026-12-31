/* Reuse the actual readers, but never the win, ladder, save or unlock
 * paths. Replay all authored chapters before the original final scene. */
static int storyRequest85;
static int readArc85(unsigned player){
    unsigned ix=0;
    while(ix<COUNT50(mbRoutes48) && mbRoutes48[ix].player!=player)ix++;
    if(ix>=COUNT50(mbRoutes48) || !ui48->art || ui48->book || ui48->font)return 0;
    const MbRoute48 *r=mbRoutes48+ix;
    session48=(Session48){.kind=1,.player=player,.route=ix};
    int ok=loadBook60(ui48),done=ok;
    uint8_t *keepWindow85=ui48->windows49;
    if(ok && ui48->offsets[126] && !keepWindow85){
        unsigned bytes=2*(4+64*256);
        ui48->windows49=malloc(bytes);
        if(ui48->windows49 && !load48(ui48->art,ui48->offsets[126],ui48->windows49,bytes)){
            free(ui48->windows49);ui48->windows49=NULL;
        }
    }
    static const unsigned char at[]={0,3,7,8,9};
    for(int j=0;done && !jump88 && j<5;j++){
        unsigned n=at[j],chapter=r->scenes[j];
        if(chapter>=COUNT50(mbChapters48) || !mbChapters48[chapter].count)continue;
        session48.chapter=chapter;session48.round=n;
        session48.enemy=r->battles[0][n][0];session48.stage=r->battles[0][n][1];
        done=chapter48(chapter,0) && ui48->missing!=2;
    }
    mb_line48(65535);music49(65535);closeBook60(ui48);
    if(!keepWindow85){free(ui48->windows49);ui48->windows49=NULL;}
    return done?arcCredits64(player):ok && ui48->missing!=2;
}
static int readVerB85(unsigned finish){
    if(finish==bossScenes50[9]){
        session48=(Session48){.kind=4,.player=7,.route=7};
        for(int i=3;i<=9;i++){
            static const unsigned char rounds[]={0,0,2,4,6,7,7};
            if(jump88)i=9;
            unsigned n=rounds[i-3];
            session48.round=n;session48.stage=bosses50[n].stage;session48.enemy=bosses50[n].cpu;
            if(!readScene50(bossScenes50[i],0))break;
        }
        return ui48->missing!=2;
    }
    unsigned route=0;
    while(route<COUNT50(routes50) && routes50[route].ending!=finish)route++;
    if(route>=COUNT50(routes50))return 0;
    const Route50 *r=routes50+route;
    session48=(Session48){.kind=3,.player=r->player,.route=route};
    const unsigned scenes[]={r->intro,r->fifth,r->tenth,r->ending};
    const unsigned rounds[]={0,4,9,9};
    for(int j=0;j<4;j++){
        if(jump88)j=3;
        unsigned n=rounds[j];const Match50 *m=opponents50+40*route+n;
        session48.round=n;session48.stage=m->stage;session48.enemy=m->cpu;
        if(scenes[j] && !readScene50(scenes[j],0))break;
    }
    return ui48->missing!=2;
}
static int review85(const GalleryEntry59 *e){
    if(e->tab!=1 || !available59(e->lock))return 0;
    Session48 keep=session48;
    stopExtra50();mb_music_stop34();
    int ok;
    recap88=1;jump88=0;
    if(e->bank==0){
        storyRequest85=1;ok=play59(e);
    }else if(e->bank==1)ok=readVerB85(e->id);
    else if(e->bank==3)ok=readArc85(e->id);
    else if(e->bank==4){
        heroReview85=1;ok=heroEnding66(e->id);heroReview85=0;
    }else ok=play59(e);
    recap88=jump88=0;
    session48=keep;ui48->bg=~0u;ui48->track=65535;
    return ok;
}
