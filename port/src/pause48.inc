/* A pause cursor change may retire / lock the old text texture after the
 * scene has already queued a draw from it. Copy that generation only, then
 * let the original texture be released or rewritten by the guest. The
 * private descriptors live through submission and are never guest-bound. */
static struct {
    uint32_t version[4],last_menu;
    unsigned count,bytes,holding,holds,reports;
} pause48;
static unsigned pause_menu48(X86Guest *g){
    if(RD32(g,0x55d1d0)!=1)return 0;
    unsigned m=RD32(g,0x564b50);
    if(m && mb_span(g,m,0xcc) && RD32(g,m)==0x537930)return m;
    m=RD32(g,0x74d7fc);
    if(m && mb_span(g,m,0xe0) && RD32(g,m)==0x53870c && RD8(g,0x55d203))return m;
    return 0;
}
static void pause_mark48(unsigned reason,unsigned slot,unsigned bytes){
#if defined(__vita__) && defined(__arm__)
    extern void mb_measure40(const char *,int);
    if(pause48.reports++<24){
        char msg[128];
        int n=snprintf(msg,sizeof msg,"[r65-pause] frame=%d reason=%u slot=%u copy=%u held=%u\n",
            d9_frame_count,reason,slot,bytes,pause48.holds);
        if(n>0 && n<(int)sizeof msg)mb_measure40(msg,n);
    }
#endif
}
static int pause_copy48(X86Guest *g,d9_tex *t){
    if(!pause_menu48(g) || pause48.count>=4 || !t->used || !t->va ||
       !t->pix_va || !t->w || !t->h || t->pitch!=4u*t->w)return 0;
    uint64_t size=(uint64_t)t->pitch*t->h;
    if(!size || size>(1024u*1024u)-pause48.bytes)return 0;
    const unsigned char *src=mb_span(g,t->pix_va,size);
    if(!src)return 0;
    unsigned refs=0;
    for(unsigned i=0;i<queued;i++){
        DrawPass *p=passes+i;
        if(p->rt && tex_find(p->rt)==t)return 0;
        refs+=p->n && p->tex==t->va;
    }
    if(!refs)return 0;
    unsigned char *copy=malloc((unsigned)size);
    if(!copy)return 0;
    uint32_t va=d9_tex_create(g,t->w,t->h);
    d9_tex *temp=tex_find(va);
    if(!temp){free(copy);return 0;}
    memcpy(copy,src,(unsigned)size);
    map_native46[temp-g_tex]=copy;
    mb_gpu_dirty((unsigned)(temp-g_tex));
    pause48.version[pause48.count++]=va;
    pause48.bytes+=(unsigned)size;
    for(unsigned i=0;i<queued;i++)if(passes[i].tex==t->va)passes[i].tex=va;
    pinned[t-g_tex]=0;
    pause_mark48(0,(unsigned)(t-g_tex),(unsigned)size);
    return 1;
}
/* If the source is a render target, the allocation is unavailable, or the
 * one-off submission is incomplete, keep one fully composed pause frame.
 * A second failure must use the normal fallback. Never repeat a stale row
 * indefinitely or retry an input event. */
static int pause_hold48(X86Guest *g,unsigned why){
    if(!pause48.last_menu || pause48.holding || pause48.holds ||
       pause_menu48(g)!=pause48.last_menu)return 0;
    pause48.holding=pause48.holds=1;
    queued=nv_saved=0;
    memset(pinned,0,sizeof pinned);
    pause_mark48(why,~0u,0);
    return 1;
}
static void pause_finish48(X86Guest *g){
    if(!pause48.holding){
        pause48.last_menu=on_gpu?pause_menu48(g):0;
        pause48.holds=0;
    }else{
        on_gpu=1;
        pause48.holding=0;
    }
    while(pause48.count){
        unsigned va=pause48.version[--pause48.count];
        tex_release(tex_find(va));
    }
    pause48.bytes=0;
}

