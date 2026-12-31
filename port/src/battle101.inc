/* The two compiled battle callers need the wind and sparse sprite guards,
 * then take the same guest entry every time. Preserve loader scheduling,
 * register saves, device maintenance and the ordinary call limit. */
#if defined(__vita__) && defined(__arm__)
static int battle_sprite101(X86Guest *g){
    extern unsigned mb_page_busy71;
    extern int mb_wind67(X86Guest *,unsigned,void (*)(X86Guest *));
    extern void hle_thread_pump(X86Guest *);
    extern void hle_iat_fast(X86Guest *);
    unsigned site=g_x86_insn;
    if((site!=0x4077feu && site!=0x4b7ce7u) || !can_draw100(g) ||
       mb_page_busy71 || g->r[4]<0x7c0000u || g->r[4]>0xd080000u ||
       g_call_total>=g_call_budget || !mb_span(g,g->r[4],8))return 0;
    unsigned scene=RD32(g,0x55d1d0u),cmd=RD32(g,g->r[4]+4u);
    if((scene!=1u && scene!=9u) || !cmd || !mb_span(g,cmd,68) ||
       RD32(g,cmd+56u)>=3000u)return 0;
    if(site==0x4077feu && scene==1u){
        ++g_depth;
        int wind=mb_wind67(g,cmd,f_00406AE0);
        --g_depth;
        if(wind)return 1;
    }
    unsigned b=g->r[3],bp=g->r[5],si=g->r[6],di=g->r[7];
    ++g_call_total;
    hle_iat_fast(g);hle_thread_pump(g);
    g_xc_phase=2;
    if(!hle_dispatch(g,0x406ae0u)){
        ++g_depth;g_xc_phase=12;
        f_00406AE0(g);
        g_xc_phase=14;--g_depth;
    }
    g->r[3]=b;g->r[5]=bp;g->r[6]=si;g->r[7]=di;
    return 1;
}
#endif
