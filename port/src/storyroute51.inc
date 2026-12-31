/* 004C3D4C/004C3EFE choose the face (including expression +5) and
 * speaker name from different arrays. Redirect only those specific
 * textures after upload. Keep all unrelated battle layers in PC order. */
static unsigned story_tex51(X86Guest *g,unsigned addr,StoryArt51 *art){
    unsigned h=RD32(g,addr);
    if(!h || !mb_span(g,h,4))return 0;
    unsigned p=RD32(g,h);
    if(!p || !mb_span(g,p,48))return 0;
    unsigned id=RD32(g,p+8);
    d9_tex *t=id?tex_find(id):NULL;
    if(!t || !t->w || !t->h)return 0;
    unsigned w=RD32(g,p+40),height=RD32(g,p+44);
    if(!w || !height || w>(unsigned)t->w || height>(unsigned)t->h)return 0;
    *art=(StoryArt51){(int)(t-g_tex),w,height,(float)w/t->w,(float)height/t->h};
    return id;
}
static void story_route51(X86Guest *g,StoryPanel46 *panel){
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
    /* Latch only for a valid, uploaded speech page. Do not classify the
       staff roll, map or an ordinary battle as a dialogue background. */
    extern unsigned mb_dialog120;
    mb_dialog120=!panel->ending;
#endif
    unsigned i=RD32(g,0x768b54),rec=0x767738+88*i;
    unsigned actor=RD32(g,rec+48);
    if(actor>=5)actor=i;
    /* 004C3C80 selects the last FC holder on each side independently.
       Slots 2/3 replace the primary speakers, not additional portraits. */
    unsigned peer=RD32(g,0x767e18+4*((i&1)^1)),other=~0u;
    if(!panel->ending && peer<4 && ((peer^i)&1)){
        unsigned r=0x767738+peer*88;
        if(RD32(g,r+64))other=RD32(g,r+48);
    }
    /* Scene 9 keeps FC 4, name and XR credits in their original order.
       Draw the active XW frame once with its caption so the staff roll
       cannot cover it. An omitted frame gets the same 640 x 144 fallback
       as a streamed MG page, without a speech tail. */
    unsigned ids[17]={0};
    StoryArt51 art[17];
    if(!panel->ending)for(unsigned j=0;j<15;j++)ids[j]=story_tex51(g,0x7675a0+j*4,art+j);
    ids[15]=story_tex51(g,0x767628,art+15);
    ids[16]=story_tex51(g,0x76762c,art+16);
    /* Only sample textures already submitted by the PC for this frame.
       A switched or uninitialised holder must not resurrect the last face. */
    for(unsigned q=0;q<queued;q++){
        DrawPass *p=passes+q;
        if(!p->tex || !p->n || p->id<0 || p->id>=D9_TEX_MAX)continue;
        int hit=0;
        for(unsigned k=0;k<17;k++){
            if(p->tex!=ids[k])continue;
            if(panel->ending && !(art[k].w==512 && art[k].h==512) &&
               !(art[k].w==128 && art[k].h==256))continue;
#if defined(__vita__) && defined(MB_GXM)
            if(k<15)detail_mark64(ids[k],2);
#endif
            if(k==actor || k==actor+5)panel->actor=art[k];
            if(k==10+i)panel->name=art[k];
            if(other<4 && other!=actor){
                if(k==other || k==other+5)panel->listener=art[k];
                if(k==10+peer)panel->listener_name=art[k];
            }
            if(k>=15 && art[k].w==128 && art[k].h==256)panel->frame=art[k];
            if(k>=15 && art[k].w==512 && art[k].h==512)panel->mark=art[k];
            hit=1;
        }
        if(hit)p->id=-2;
    }
    /* An FC packet may appear before the holder's visibility flags.
       Keep its speech tail and badge in that case as well. */
    if(!panel->ending && (panel->actor.w || panel->name.w))panel->with_face=1;
}
