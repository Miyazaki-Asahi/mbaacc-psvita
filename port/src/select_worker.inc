/* MBAACC 1.4, 00489B80..00489D5A. The PC uses an indefinite worker.
 * Advance one slot per UI tick and return to the guest between polls.
 * Calls still go through the port's format, image, palette and commit paths.
 * The game owns both slots, the stop flag and the result fields. */
static int mb_select_active, mb_select_busy;
static unsigned mb_select_next;
static unsigned mb_select_ticks;
static void mb_select_invoke(X86Guest *g, uint32_t sp,uint32_t site,uint32_t target) {
    WR32(g,sp,site+5);
    g->r[4]=sp;
    g_x86_insn=site;
    x86_call(g,target);
}
static uint32_t mb_select_asset(X86Guest *g, uint32_t sp, uint32_t id, unsigned palette) {
    const uint32_t path=sp+0x28;
    WR32(g,sp+4,path);
    WR32(g,sp+8,palette?0x535b88:0x538f68);
    WR32(g,sp+12,palette?0x538f78:0x538f50);
    WR32(g,sp+16,id);
    mb_select_invoke(g,sp,palette?0x489c4e:0x489c0f,0x4e068b);
    WR32(g,sp,path);
    g->r[0]=20;
    g->r[1]=0x10000;
    mb_select_invoke(g,sp-4,palette?0x489c62:0x489c23,0x4c8aa0);
    return g->r[0];
}
static uint32_t mb_select_info(X86Guest *g,uint32_t id) {
    uint32_t tbl=RD32(g,0x55df18);
    if(!tbl || !X86PTR(g,tbl,16) || id>=RD32(g,tbl+12))return 0;
    uint32_t p=RD32(g,tbl+4);
    uint64_t item=(uint64_t)p+(uint64_t)id*(RD32(g,tbl)?4:RD32(g,tbl+8));
    if(item>0xffffffffu)return 0;
    return RD32(g,tbl)?RD32(g,(uint32_t)item):(uint32_t)item;
}
#ifdef __vita__
/* Pad traces for long matches have their own budget. A selector can be
 * visited long after that budget runs out. Sample at changes and provide
 * a slow heartbeat to distinguish an idle cursor from a stalled worker. */
static void mb_pick_watch49(X86Guest *g,uint32_t pool,unsigned retry){
    extern unsigned mb_device44;
    extern void mb_measure40(const char *,int);
    static unsigned prev[7],next;
    if(!mb_device44 || RD32(g,0x55d1d0)!=20)return;
    unsigned state[]={RD32(g,0x773194),RD32(g,0x74d8ec),RD32(g,0x74d910),
        RD32(g,0x74d8fc),RD32(g,0x74d920),RD32(g,0x74d904),RD32(g,0x74d928)};
    if(!retry && mb_select_ticks>1 && mb_select_ticks<next &&
       !memcmp(prev,state,sizeof state))return;
    memcpy(prev,state,sizeof state);
    next=mb_select_ticks+150;
    char line[240];
    int n=snprintf(line,sizeof line,
        "[r65-select] t=%u state=%u phase=%u,%u id=%u,%u color=%u,%u pad=%d,%d lock=%d act=%x pending=%u,%u retry=%u\n",
        mb_select_ticks,state[0],state[1],state[2],state[3],state[4],state[5],state[6],
        (int)RD32(g,0x74d8f0),(int)RD32(g,0x74d914),(int)RD32(g,0x77316c),RD32(g,0x773174),
        RD32(g,pool+0x18),RD32(g,pool+476+0x18),retry);
    if(n>0 && n<(int)sizeof line)mb_measure40(line,n);
}
#endif
__attribute__((noinline)) void mb_select_tick(X86Guest *g) {
    if(!mb_select_active || mb_select_busy)return;
    if(!RD32(g,0x74d80c)){mb_select_active=0;return;}
    uint32_t pool=RD32(g,0x74d808);
    uint32_t top=g->r[4];
    if(!pool || !X86PTR(g,pool,0x3b8) || top<0x500 || !X86PTR(g,top-0x500,0x500))return;
    ++mb_select_ticks;
    WR32(g,0x74d820,mb_select_ticks);
#ifdef __vita__
    mb_pick_watch49(g,pool,0);
#endif
    for(unsigned pass=0;pass<2;pass++) {
        unsigned idx=(mb_select_next+pass)&1;
        uint32_t slot=pool+idx*0x1dc, id=RD32(g,slot+4);
        if(RD32(g,slot+0x10) || (int32_t)id<0)continue;
        /* Loading (1) is synchronous in this port. No worker owns a
           loading slot once mb_select_busy is clear. Resume an interrupted
           request only before either PC handle was published. Never
           consume a completed request (2) before 0048A6F5 acknowledges it. */
        unsigned status=RD32(g,slot+0x18);
        if(status){
            if(status!=1 || RD32(g,slot+0x1c4) || RD32(g,slot+0x1d0))continue;
#ifdef __vita__
            mb_pick_watch49(g,pool,idx+1);
#endif
        }
        mb_select_busy=1;
        mb_select_next=1-idx;
        X86Guest saved=*g;
        uint32_t pc=g_x86_insn,cur=g_x86_cur,sp=(top-0x180)&~15u;
        WR32(g,slot+0x18,1);
        WR32(g,slot+0x170,0);
        g->r[6]=slot;
        g->r[7]=slot+0x160;
        g->r[5]=0;
        if(!RD32(g,slot+0x14)){
            int native=0;
#ifdef __vita__
            extern int mb_pick_pair49(X86Guest *,unsigned,unsigned);
            native=mb_pick_pair49(g,idx,id);
#endif
            WR32(g,slot+0x1c4,native?0:mb_select_asset(g,sp,id,0));
            WR32(g,slot+0x1d0,native?0:mb_select_asset(g,sp,id,1));
        }
        extern int mb_preview_load(X86Guest *,unsigned,unsigned,uint32_t);
        if(!mb_preview_load(g,idx,id,mb_select_info(g,id)))
        for(unsigned side=0;side<2;side++){
            const uint32_t info=mb_select_info(g,id);
            const unsigned char *p=info?X86PTR(g,info,0x55):NULL;
            g->r[3]=side*32;
            g->r[5]=side;
            g->r[7]=slot+0x1a8+side*12;
            if(p && p[0x34+32*side]!='0' && p[0x34+32*side]!='1'){
                g->r[1]=side;
                g->r[2]=id;
                mb_select_invoke(g,sp,0x489cbe,0x485eb0);
                if(g->r[0]){
                    g->r[1]=side;
                    g->r[2]=id;
                    mb_select_invoke(g,sp,0x489ccc,0x485e00);
                }
            }
            g->r[0]=idx;
            mb_select_invoke(g,sp,0x489cdd,0x4899f0);
        }
        WR32(g,slot+0x18,2);
        WR32(g,slot+0x1c,0);
        *g=saved;
        g_x86_insn=pc;g_x86_cur=cur;
        mb_select_busy=0;
        static unsigned logs;
        if(logs++<24)fprintf(stderr,"[r65-select] poll=%u slot=%u id=%u char=%08X palette=%08X state=%u\n",
            mb_select_ticks,idx,id,RD32(g,slot+0x1c4),RD32(g,slot+0x1d0),RD32(g,slot+0x18));
        break;
    }
}
__attribute__((noinline)) uint32_t mb_select_start(X86Guest *g,uint32_t tid) {
    mb_select_active=1;
    mb_select_ticks=mb_select_next=0;
    WR32(g,0x74d820,0);
    if(tid)WR32(g,tid,0x489b80u);
    fprintf(stderr,"[r65-select] start pool=%08X enabled=%u\n",RD32(g,0x74d808),RD32(g,0x74d80c));
    return 0x690;
}


/* PC CRT constructor 00426D00 owns [00773158,00774974). The WinMain
 * entry used by the port bypasses the array initialization in the CRT.
 * Run the original constructors with their original vector strides. */
static int mb_ctor_elements(X86Guest *g) {
    uint32_t sp=g->r[4];
    if(!X86PTR(g,sp,24))return 0;
    uint32_t start=RD32(g,sp+4),step=RD32(g,sp+8),n=RD32(g,sp+12),ctor=RD32(g,sp+16);
    switch(g_x86_insn){
    case 0x426d65:if(ctor!=0x428ca0 || n!=2 || step!=0x10)return 0;break;
    case 0x48fb3d:if(ctor!=0x48fc10 || n!=2 || step!=0x680)return 0;break;
    case 0x4d0b5f:case 0x4d137f:case 0x4d0e2f:
        if(ctor!=0x4cfc00 || n!=6 || step!=0xc0)return 0;
        break;
    case 0x4d0e51:if(ctor!=0x4cf680 || n!=2 || step!=0xac)return 0;break;
    default:return 0;
    }
    if(!start || !X86PTR(g,start,step*n))return 0;
    uint32_t saved_pc=g_x86_insn;
    for(uint32_t k=0;k<n;k++){
        uint32_t p=start+k*step;
        g->r[1]=p;
        if(ctor==0x428ca0){
            /* 00428ca0: player input. Preserve the three padding bytes. */
            WR32(g,p,0);WR8(g,p+4,0);WR32(g,p+8,0);WR32(g,p+12,0);
            g->r[0]=p;g->r[1]=0;
        }else if(ctor==0x48fc10){
            /* 0048fc10: the member constructor uses a stack argument. */
            WR32(g,sp-8,p+4);
            mb_select_invoke(g,sp-12,0x48fc19,0x4d0de0);
            WR32(g,p+4,0x53c61c);
            g->r[0]=p;g->r[1]=p;
        }else{
            WR32(g,sp-4,0x4e1cbe);
            g->r[4]=sp-4;g_x86_insn=0x4e1cbb;
            x86_call(g,ctor);
        }
    }
    g_x86_insn=saved_pc;
    g->r[4]=sp+24;
    return 1;
}
__attribute__((noinline)) void mb_init_selection(X86Guest *g){
    const uint32_t root=0x773158;
    if(!X86PTR(g,root,0x181c) || RD32(g,root))return;
    if(g->r[4]<0x1000 || !X86PTR(g,g->r[4]-0x1000,0x1000))return;
    X86Guest saved=*g;
    uint32_t pc=g_x86_insn,cur=g_x86_cur;
    g->r[4]-=4;
    WR32(g,g->r[4],0);
    f_00426D00(g);
    uint32_t final_sp=g->r[4];
    *g=saved;
    g_x86_insn=pc;g_x86_cur=cur;
    fprintf(stderr,"[r65-ctor] root=%08X vt=%08X update=%08X players=%08X/%08X controller=%08X stack_delta=%d\n",
        root,RD32(g,root),RD32(g,RD32(g,root)+16),RD32(g,root+0x6c),RD32(g,root+0x6ec),RD32(g,root+0x17e8),(int)(final_sp-g->r[4]));
}

/* The original WinMain expects these objects to have been created before
 * its first call. Scene 1 and scene 5 dispatch through slot +16. */
__attribute__((noinline)) void mb_init_local_scenes(X86Guest *g){
    if(g->r[4]<0x1000 || !X86PTR(g,g->r[4]-0x1000,0x1000))return;
    X86Guest saved=*g;
    uint32_t pc=g_x86_insn,cur=g_x86_cur;
    static const struct {
        uint32_t root,size;
        void (*init)(X86Guest *);
    } scene_objects[]={
        {0x774974u,0x3cu,f_004232A0},
        {0x771888u,0x187cu,f_004391F0},
        {0x77c6c0u,0x70u,f_0049DFC0}
    };
    for(unsigned k=0;k<sizeof scene_objects/sizeof scene_objects[0];k++){
        const uint32_t r=scene_objects[k].root;
        if(!X86PTR(g,r,scene_objects[k].size) || RD32(g,r))continue;
        g->r[4]-=4;
        WR32(g,g->r[4],0);
        scene_objects[k].init(g);
        uint32_t vt=RD32(g,r);
        fprintf(stderr,"[r65-local] root=%08X vt=%08X slot4=%08X stack_delta=%d\n",
            r,vt,RD32(g,vt+16),(int)(g->r[4]-saved.r[4]));
        *g=saved;
        g_x86_insn=pc;g_x86_cur=cur;
    }
}


/* MBAACC 1.4 MSVC array helpers 004E1C34/004E1C97, normal return paths.
 * Their EH prologue assigns EBP, contrary to the cached EBP in the lift.
 * Read arguments relative to the actual entry stack. Preserve the original
 * thiscall order, callback sites and callee-clean stack (ret 16/20).
 * Embedded arrays have at most 32 elements, largest stride 0x680. */
static int mb_array46(X86Guest *g,uint32_t target) {
    const int ctor=target==0x004e1c97u;
    const uint32_t sp=g->r[4], bytes=ctor?24:20;
    if(sp<64 || !X86PTR(g,sp-64,bytes+64))return 0;
    uint32_t base=RD32(g,sp+4),step=RD32(g,sp+8),n=RD32(g,sp+12),fn=RD32(g,sp+16);
    const uint32_t pc=g_x86_insn,cur=g_x86_cur;
    if(n && (!step || step>0x680 || n>32 || !base ||
            !X86PTR(g,base,n*step) || fn<0x401000 || fn>=0x51b000)){
        static unsigned reports;
        if(reports++<8)fprintf(stderr,"[array46] invalid caller=%08X base=%08X stride=%u count=%u fn=%08X\n",pc,base,step,n,fn);
        g->r[0]=0; g->r[4]=sp+bytes;
        return 1;
    }
    uint32_t bp=g->r[5],si=g->r[6];
    WR32(g,sp-4,bp);
    g->r[0]=ctor?0:n*step;
    for(uint32_t k=0;k<n;k++){
        uint32_t p=base+step*(ctor?k:n-1-k);
        g->r[5]=sp-4;
        g->r[6]=ctor?p:step;
        if(ctor)g->r[0]=k;
        g->r[1]=p;
        WR32(g,sp+4,p);
        if(!ctor)WR32(g,sp+12,n-1-k);
        g->r[4]=sp-(ctor?56:52);
        WR32(g,g->r[4],ctor?0x4e1cbe:0x4e1c62);
        g_x86_insn=ctor?0x4e1cbb:0x4e1c5f;
        /* The PC passes these tiny callbacks only as data. They have no
         * direct-code entries in the static dispatch map. */
        if(ctor && fn==0x428ca0u && step==16){
            WR32(g,p,0); WR8(g,p+4,0); WR32(g,p+8,0); WR32(g,p+12,0);
        }else if(ctor && ((fn==0x41f2c0u && step==44) ||
                 (fn==0x49f9b0u && step==48) || (fn==0x4922b0u && step==12))){
            memset(mb_span(g,p,step),0,step);
            if(fn==0x49f9b0u)WR32(g,p,0xffffffffu);
        }else if(ctor && fn==0x4955b0u && step==32){
            WR32(g,p,0x53939cu); WR32(g,p+4,0xffffffffu);
            WR32(g,p+8,0); WR32(g,p+12,0xffffffffu);
            WR32(g,p+16,0); WR32(g,p+20,0);
            WR32(g,p+24,0xffffffffu); WR32(g,p+28,0xffffffffu);
            g->r[2]=0;
        }else if(!ctor && fn==0x495600u && step==32){
            WR32(g,p,0x53939cu);
        }else if(!ctor && fn==0x48fc30u && step==0x680){
            WR32(g,p+4,0x53c61cu);
            g->r[1]=p+4;x86_call(g,0x4d0ea0);
        }else x86_call(g,fn);
    }
    if(ctor){WR32(g,sp+4,base+n*step);g->r[0]=n;}
    else WR32(g,sp+12,0xffffffffu);
    g->r[4]=sp+bytes;
    g->r[5]=bp;g->r[6]=si;
    g->r[1]=ctor?0x4e1ce1:0x4e1c7c;
    g_x86_insn=pc;g_x86_cur=cur;
    return 1;
}

/* PC 0048C310 tests the per-player data/NAME_n.txt, including the second
 * actor of tag pairs. PSV uses the installed MBI1 index, not Win32 archive
 * attributes. Keep the real cursor, easing, SFX and final style assignment
 * in 0048DE30. It retries forever on an empty list, so test that once. */
static int mb_style46(X86Guest *g,unsigned side,unsigned style) {
    extern int mb_indexed_asset(X86Guest *,uint32_t);
    if(side>1 || style>2 || g->r[4]<64)return 0;
    uint32_t info=mb_select_info(g,RD32(g,0x74d840+44*side));
    if(!info || !mb_span(g,info,0x74))return 0;
    unsigned char *scratch=mb_span(g,g->r[4]-64,48);
    if(!scratch)return 0;
    for(unsigned j=0;j<2;j++){
        const unsigned char *p=mb_span(g,info+0x34+j*32,32);
        unsigned i=0;
        while(i<32 && p[i]){
            unsigned c=p[i];
            if((c>='A' && c<='Z') || (c>='a' && c<='z') ||
               (c>='0' && c<='9') || c=='_')scratch[i++]=(unsigned char)c;
            else break;
        }
        if(!i || i==32 || p[i] || (i==1 && (p[0]=='0'||p[0]=='1')))continue;
        scratch[i]='_';scratch[i+1]=(unsigned char)('0'+style);
        memcpy(scratch+i+2,".TXT",5);
        if(mb_indexed_asset(g,g->r[4]-64))return 1;
    }
    return 0;
}
static int mb_moon46(X86Guest *g,uint32_t target){
    uint32_t sp=g->r[4],side=RD32(g,sp+4);
    if(target==0x48c310u){
        g->r[0]=mb_style46(g,side,g->r[3]);
        g->r[4]=sp+4;
        return 1;
    }
    uint32_t step=RD32(g,sp+8);
    if((step==1 || step==0xffffffffu) && g->r[6] && mb_span(g,g->r[6],24)){
        for(unsigned m=0;m<3;m++)if(mb_style46(g,side,m))return 0;
    }
    /* Still allow Back/Cancel on a broken/missing roster record. */
    g->r[0]=0;g->r[4]=sp+12;
    return 1;
}
