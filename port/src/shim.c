#include "x86rt.h"
#include <string.h>

static X86Guest G;
int x86_call_ret(X86Guest *g, uint32_t target);

unsigned x86_setup(void *mem, uint32_t base, uint32_t size, uint32_t teb) {
    memset(&G, 0, sizeof(G));
    G.mem = (uint8_t *)mem; G.mem_base = base; G.mem_size = size; G.teb = teb;
    return 1;
}
void x86_reg_set(int i, uint32_t v) { if (i >= 0 && i < 8) G.r[i] = v; }
uint32_t x86_reg_get(int i) { return (i >= 0 && i < 8) ? G.r[i] : 0u; }
void x86_flag_set(int i, unsigned v) {
    switch (i) { case 0: G.CF = (uint8_t)v; break; case 1: G.PF = (uint8_t)v; break;
                 case 2: G.AF = (uint8_t)v; break; case 3: G.ZF = (uint8_t)v; break;
                 case 4: G.SF = (uint8_t)v; break; case 5: G.OF = (uint8_t)v; break; }
}
unsigned x86_flag_get(int i) {
    switch (i) { case 0: return G.CF; case 1: return G.PF; case 2: return G.AF;
                 case 3: return G.ZF; case 4: return G.SF; case 5: return G.OF; }
    return 0u;
}
void hle_init(X86Guest *g);
void x86_hle_init(void) { hle_init(&G); }
int x86_run(uint32_t addr) { return x86_call_ret(&G, addr); }
