/* These helpers are used only by the exact call sites in tools/sites100.py.
 * The primary draw table in x86_call dispatches these same leaves before
 * the HLE pump. Keep the complete dispatcher for probes, pre-roll, loader
 * scheduling, unusual stacks and any unrecognised indirect target. */
/* Audited 00406EFA vertex submission. Keep the edge side effect
 * before the zero-texture check and preserve the original stack pop. */
static inline int vertex108(X86Guest *g){
#if defined(__vita__) && defined(__arm__) && defined(MB_VITA)
        /* 0041AF10 also supplies a pulsing RGBA on the ordinary 8-bit
           actor path (+44 clear). Ghosts explicitly set +44 and EBX
           may already hold an effect in place of the sprite descriptor. */
        if(g->r[7] &&
           g->r[5] && mb_span(g,g->r[5],48) && RD32(g,g->r[5]+40) &&
           mb_span(g,g->r[4],60) && !RD32(g,g->r[4]+0x38) &&
           (RD32(g,g->r[5]+44) ||
             (g->r[3] && mb_span(g,g->r[3],48) && RD32(g,g->r[3]+44)==8))){
            extern void mb_edge_queue80(X86Guest *);
            mb_edge_queue80(g);
        }
#endif
        /* 00406CFF returns EDI=0 for an unavailable BG tile. The
           original call at 00406EFA otherwise submits an opaque quad
           with texture 0. Preserve untextured flashes and hit effects. */
        if(!g->r[7] &&
           g->r[5] && mb_span(g,g->r[5],68) && RD32(g,0x74fea0) &&
           RD32(g,g->r[5]+64)==RD32(g,0x74fea0)){
            g->r[0]=0;g->r[4]+=4;return 1;
        }
    return 0;
}
#if defined(__vita__) && defined(__arm__)
static inline __attribute__((always_inline)) int can_draw100(X86Guest *g){
    return !vsjob38.running && !mb_early41 && !g_probes_on && g_depth<63 &&
           g->r[4]>=0x10000u && g->r[4]<g->mem_size;
}
void mb_draw106_416110(X86Guest *g){
    if(__builtin_expect(!can_draw100(g) || g_x86_insn!=0x406efau,0)){
        x86_call(g,0x416110u);return;
    }
    if(vertex108(g))return;
    uint32_t b=g->r[3],bp=g->r[5],si=g->r[6],di=g->r[7];
    ++g_depth;f_00416110(g);--g_depth;
    g->r[3]=b;g->r[5]=bp;g->r[6]=si;g->r[7]=di;
}
#define SPRITE100(code,fn) \
void mb_draw100_##code(X86Guest *g){ \
    if(__builtin_expect(!can_draw100(g),0)){x86_call(g,0x##code##u);return;} \
    uint32_t b=g->r[3],bp=g->r[5],si=g->r[6],di=g->r[7]; \
    ++g_depth;fn(g);--g_depth; \
    g->r[3]=b;g->r[5]=bp;g->r[6]=si;g->r[7]=di; \
}
SPRITE100(4c0ab0,f_004C0AB0)
SPRITE100(4062f0,visible_cell97)
SPRITE100(4be950,f_004BE950)
SPRITE100(4bea20,f_004BEA20)
SPRITE100(4164c0,f_004164C0)
SPRITE100(4162b0,f_004162B0)
SPRITE100(415f50,f_00415F50)
SPRITE100(4163b0,f_004163B0)
SPRITE100(415ef0,f_00415EF0)
SPRITE100(4c0220,f_004C0220)
SPRITE100(4be090,f_004BE090)
#undef SPRITE100
void mb_draw100_4bdf50(X86Guest *g){
    if(!can_draw100(g) || !mb_quad32(g))x86_call(g,0x4bdf50u);
}
void mb_draw100_4c1b30(X86Guest *g){
    if(!can_draw100(g) || !mb_quad_state32(g))x86_call(g,0x4c1b30u);
}
void mb_draw100_406750(X86Guest *g){
    extern unsigned mb_page_busy71;
    extern int mb_cg_call(X86Guest *,uint32_t);
    if(!can_draw100(g) || mb_page_busy71){x86_call(g,0x406750u);return;}
    if(!mb_cg_call(g,0x406750u))mb_dispatch_slow47(g,0x406750u);
}
void mb_device100(X86Guest *g,uint32_t target){
    extern int d9_dispatch(X86Guest *,uint32_t);
    if(can_draw100(g) && (target==0x2ff0e010u || target==0x2ff0e020u ||
            target==0x2ff04290u || target==0x2ff042a0u || target==0x2ff04390u ||
            target==0x2ff04410u || target==0x2ff04450u || target==0x2ff04540u)){
        if(!d9_dispatch(g,512u+((target-0x2ff04000u)>>4)))mb_dispatch_slow47(g,target);
        return;
    }
    x86_call(g,target);
}
#endif

/* Only primary call sites in sites100.py may use these entries. Preserve
 * the system pump, register order and depth semantics of queue_draw82.
 * Never suppress scheduling during pre-roll, asynchronous reads or probes. */
#if defined(__vita__) && defined(__arm__)
extern void hle_thread_pump(X86Guest *),hle_iat_fast(X86Guest *);
extern unsigned mb_page_busy71;
static inline int ready106(X86Guest *g){
    return can_draw100(g) && g->r[4]>=0x7c0000u && !mb_page_busy71;
}
#define QUEUE106(code,draw) \
void mb_draw106_##code(X86Guest *g){ \
    if(__builtin_expect(!ready106(g),0)){x86_call(g,0x##code##u);return;} \
    uint32_t b=g->r[3],bp=g->r[5],si=g->r[6],di=g->r[7]; \
    hle_iat_fast(g);hle_thread_pump(g); \
    g_xc_phase=2; \
    if(!hle_dispatch(g,0x##code##u)){ \
        ++g_depth;g_xc_phase=12;draw(g);g_xc_phase=14;--g_depth; \
    } \
    g->r[3]=b;g->r[5]=bp;g->r[6]=si;g->r[7]=di; \
}
QUEUE106(4be290,f_004BE290)
QUEUE106(4bead0,f_004BEAD0)
QUEUE106(4c0690,f_004C0690)
QUEUE106(4c0770,f_004C0770)
#undef QUEUE106
void mb_draw106_4b6d10(X86Guest *g){
    if(__builtin_expect(!ready106(g),0)){x86_call(g,0x4b6d10u);return;}
    hle_iat_fast(g);hle_thread_pump(g);
    uint32_t b=g->r[3],bp=g->r[5],si=g->r[6],di=g->r[7];
    ++g_depth;f_004B6D10(g);--g_depth;
    g->r[3]=b;g->r[5]=bp;g->r[6]=si;g->r[7]=di;
}
void mb_draw106_4de55a(X86Guest *g){
    extern int mb_d3dx_math(X86Guest *,uint32_t);
    /* Read the live import just like x86_call. Do not cache a guest
       binding or a transform across characters or even adjacent quads. */
    if(can_draw100(g) && mb_d3dx_math(g,RD32(g,0x51b3ecu)))return;
    x86_call(g,0x4de55au);
}
#endif
