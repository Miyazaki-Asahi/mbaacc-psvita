#include "x86rt.h"
#include <stdio.h>
#include <stdlib.h>

void f_00515C41_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515C41u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515C41u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004cfc60u, &&L_004cfc60 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515C41u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x404u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004cfc60;
L_004cfc60: x86_call(g, 0x4cfc60u); return;
}

void f_00515C41(X86Guest *g) { f_00515C41_enter(g, 0x00515C41u); }

void f_00515C70_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515C70u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515C70u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d0100u, &&L_004d0100 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515C70u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -16 + _ebp));
    goto L_004d0100;
L_004d0100: x86_call(g, 0x4d0100u); return;
}

void f_00515C70(X86Guest *g) { f_00515C70_enter(g, 0x00515C70u); }

void f_00515C78_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515C78u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515C78u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[4] -= 4; WR32(g, g->r[4], 0x4CFC60u); ESP_REC(0x00515C78u, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0x6u); ESP_REC(0x00515C7Du, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0xC0u); ESP_REC(0x00515C7Fu, g->r[4]);
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x44u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00515C8Au, g->r[4]);
    g_x86_insn = 0x00515C8Bu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00515C90u); ESP_REC(0x00515C8Bu, g->r[4]); x86_call(g, 0x004e1c34); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00515C78(X86Guest *g) { f_00515C78_enter(g, 0x00515C78u); }

void f_00515CB0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515CB0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515CB0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d0100u, &&L_004d0100 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515CB0u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004d0100;
L_004d0100: x86_call(g, 0x4d0100u); return;
}

void f_00515CB0(X86Guest *g) { f_00515CB0_enter(g, 0x00515CB0u); }

void f_00515CB8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515CB8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515CB8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[4] -= 4; WR32(g, g->r[4], 0x4CFC60u); ESP_REC(0x00515CB8u, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0x6u); ESP_REC(0x00515CBDu, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0xC0u); ESP_REC(0x00515CBFu, g->r[4]);
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x44u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00515CCAu, g->r[4]);
    g_x86_insn = 0x00515CCBu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00515CD0u); ESP_REC(0x00515CCBu, g->r[4]); x86_call(g, 0x004e1c34); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00515CB8(X86Guest *g) { f_00515CB8_enter(g, 0x00515CB8u); }

void f_00515CD1_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515CD1u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515CD1u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[4] -= 4; WR32(g, g->r[4], 0x4CF7D0u); ESP_REC(0x00515CD1u, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0x2u); ESP_REC(0x00515CD6u, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0xACu); ESP_REC(0x00515CD8u, g->r[4]);
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x4C4u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00515CE5u, g->r[4]);
    g_x86_insn = 0x00515CE6u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00515CEBu); ESP_REC(0x00515CE6u, g->r[4]); x86_call(g, 0x004e1c34); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00515CD1(X86Guest *g) { f_00515CD1_enter(g, 0x00515CD1u); }

void f_00515D10_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515D10u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515D10u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d0100u, &&L_004d0100 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515D10u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -16 + _ebp));
    goto L_004d0100;
L_004d0100: x86_call(g, 0x4d0100u); return;
}

void f_00515D10(X86Guest *g) { f_00515D10_enter(g, 0x00515D10u); }

void f_00515D40_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515D40u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515D40u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d0100u, &&L_004d0100 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515D40u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004d0100;
L_004d0100: x86_call(g, 0x4d0100u); return;
}

void f_00515D40(X86Guest *g) { f_00515D40_enter(g, 0x00515D40u); }

void f_00515D48_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515D48u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515D48u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[4] -= 4; WR32(g, g->r[4], 0x4CFC60u); ESP_REC(0x00515D48u, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0x6u); ESP_REC(0x00515D4Du, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0xC0u); ESP_REC(0x00515D4Fu, g->r[4]);
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x44u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00515D5Au, g->r[4]);
    g_x86_insn = 0x00515D5Bu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00515D60u); ESP_REC(0x00515D5Bu, g->r[4]); x86_call(g, 0x004e1c34); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00515D48(X86Guest *g) { f_00515D48_enter(g, 0x00515D48u); }

void f_00515D80_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515D80u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515D80u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004c8cd0u, &&L_004c8cd0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515D80u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004c8cd0;
L_004c8cd0: x86_call(g, 0x4c8cd0u); return;
}

void f_00515D80(X86Guest *g) { f_00515D80_enter(g, 0x00515D80u); }

void f_00515D88_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515D88u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515D88u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004c8910u, &&L_004c8910 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515D88u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x14u, 4); g->r[0] = (uint32_t)(_t); }
    goto L_004c8910;
L_004c8910: x86_call(g, 0x4c8910u); return;
}

void f_00515D88(X86Guest *g) { f_00515D88_enter(g, 0x00515D88u); }

void f_00515DB0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515DB0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515DB0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004c8cd0u, &&L_004c8cd0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515DB0u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004c8cd0;
L_004c8cd0: x86_call(g, 0x4c8cd0u); return;
}

void f_00515DB0(X86Guest *g) { f_00515DB0_enter(g, 0x00515DB0u); }

void f_00515DB8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515DB8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515DB8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004c8910u, &&L_004c8910 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515DB8u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x14u, 4); g->r[0] = (uint32_t)(_t); }
    goto L_004c8910;
L_004c8910: x86_call(g, 0x4c8910u); return;
}

void f_00515DB8(X86Guest *g) { f_00515DB8_enter(g, 0x00515DB8u); }

void f_00515DE0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515DE0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515DE0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00498d40u, &&L_00498d40 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515DE0u) return;
    }
    g->r[1] = (uint32_t)(-80 + _ebp);
    goto L_00498d40;
L_00498d40: x86_call(g, 0x498d40u); return;
}

void f_00515DE0(X86Guest *g) { f_00515DE0_enter(g, 0x00515DE0u); }

void f_00515DE8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515DE8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515DE8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00498e90u, &&L_00498e90 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515DE8u) return;
    }
    g->r[6] = (uint32_t)(-72 + _ebp);
    goto L_00498e90;
L_00498e90: x86_call(g, 0x498e90u); return;
}

void f_00515DE8(X86Guest *g) { f_00515DE8_enter(g, 0x00515DE8u); }

void f_00515DF0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515DF0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515DF0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0049b610u, &&L_0049b610 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515DF0u) return;
    }
    g->r[1] = (uint32_t)(-100 + _ebp);
    goto L_0049b610;
L_0049b610: x86_call(g, 0x49b610u); return;
}

void f_00515DF0(X86Guest *g) { f_00515DF0_enter(g, 0x00515DF0u); }

void f_00515E20_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515E20u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515E20u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00515e38u, &&L_00515e38 },
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515E20u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, -48 + _ebp));
    { uint32_t _t = g->r[0]; op_logic_sz(g, &_t, 0x1u, 4, 0); g->r[0] = (uint32_t)(_t); }
    if (cc_e(g)) goto L_00515e38;
    { uint32_t _t = RD32(g, -48 + _ebp); op_logic_sz(g, &_t, 0xFFFFFFFEu, 4, 0); WR32(g, -48 + _ebp, (uint32_t)(_t)); }
    g->r[1] = (uint32_t)(RD32(g, -44 + _ebp));
    goto L_00407850;
L_00515e38: ;
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515E20(X86Guest *g) { f_00515E20_enter(g, 0x00515E20u); }

void f_00515E39_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515E39u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515E39u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515E39u) return;
    }
    g->r[1] = (uint32_t)(-40 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515E39(X86Guest *g) { f_00515E39_enter(g, 0x00515E39u); }

void f_00515E60_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515E60u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515E60u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515E60u) return;
    }
    g->r[1] = (uint32_t)(4294966940 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515E60(X86Guest *g) { f_00515E60_enter(g, 0x00515E60u); }

void f_00515E6B_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515E6Bu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515E6Bu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515E6Bu) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515E6B(X86Guest *g) { f_00515E6B_enter(g, 0x00515E6Bu); }

void f_00515E76_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515E76u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515E76u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515E76u) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515E76(X86Guest *g) { f_00515E76_enter(g, 0x00515E76u); }

void f_00515E81_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515E81u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515E81u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515E81u) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515E81(X86Guest *g) { f_00515E81_enter(g, 0x00515E81u); }

void f_00515E8C_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515E8Cu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515E8Cu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515E8Cu) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515E8C(X86Guest *g) { f_00515E8C_enter(g, 0x00515E8Cu); }

void f_00515E97_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515E97u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515E97u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515E97u) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515E97(X86Guest *g) { f_00515E97_enter(g, 0x00515E97u); }

void f_00515EA2_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515EA2u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515EA2u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515EA2u) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515EA2(X86Guest *g) { f_00515EA2_enter(g, 0x00515EA2u); }

void f_00515EAD_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515EADu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515EADu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515EADu) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515EAD(X86Guest *g) { f_00515EAD_enter(g, 0x00515EADu); }

void f_00515EB8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515EB8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515EB8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515EB8u) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515EB8(X86Guest *g) { f_00515EB8_enter(g, 0x00515EB8u); }

void f_00515EC3_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515EC3u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515EC3u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515EC3u) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515EC3(X86Guest *g) { f_00515EC3_enter(g, 0x00515EC3u); }

void f_00515ECE_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515ECEu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515ECEu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515ECEu) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515ECE(X86Guest *g) { f_00515ECE_enter(g, 0x00515ECEu); }

void f_00515ED9_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515ED9u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515ED9u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515ED9u) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515ED9(X86Guest *g) { f_00515ED9_enter(g, 0x00515ED9u); }

void f_00515EE4_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515EE4u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515EE4u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515EE4u) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515EE4(X86Guest *g) { f_00515EE4_enter(g, 0x00515EE4u); }

void f_00515EEF_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515EEFu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515EEFu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515EEFu) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515EEF(X86Guest *g) { f_00515EEF_enter(g, 0x00515EEFu); }

void f_00515EFA_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515EFAu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515EFAu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515EFAu) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515EFA(X86Guest *g) { f_00515EFA_enter(g, 0x00515EFAu); }

void f_00515F05_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515F05u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515F05u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515F05u) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515F05(X86Guest *g) { f_00515F05_enter(g, 0x00515F05u); }

void f_00515F10_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515F10u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515F10u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515F10u) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515F10(X86Guest *g) { f_00515F10_enter(g, 0x00515F10u); }

void f_00515F1B_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515F1Bu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515F1Bu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515F1Bu) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515F1B(X86Guest *g) { f_00515F1B_enter(g, 0x00515F1Bu); }

void f_00515F26_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515F26u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515F26u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515F26u) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515F26(X86Guest *g) { f_00515F26_enter(g, 0x00515F26u); }

void f_00515F31_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515F31u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515F31u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515F31u) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515F31(X86Guest *g) { f_00515F31_enter(g, 0x00515F31u); }

void f_00515F3C_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515F3Cu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515F3Cu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515F3Cu) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515F3C(X86Guest *g) { f_00515F3C_enter(g, 0x00515F3Cu); }

void f_00515F47_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515F47u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515F47u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515F47u) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515F47(X86Guest *g) { f_00515F47_enter(g, 0x00515F47u); }

void f_00515F52_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515F52u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515F52u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515F52u) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515F52(X86Guest *g) { f_00515F52_enter(g, 0x00515F52u); }

void f_00515F5D_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515F5Du;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515F5Du;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515F5Du) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515F5D(X86Guest *g) { f_00515F5D_enter(g, 0x00515F5Du); }

void f_00515F68_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515F68u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515F68u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515F68u) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515F68(X86Guest *g) { f_00515F68_enter(g, 0x00515F68u); }

void f_00515FB0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515FB0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515FB0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004295b0u, &&L_004295b0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515FB0u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004295b0;
L_004295b0: x86_call(g, 0x4295b0u); return;
}

void f_00515FB0(X86Guest *g) { f_00515FB0_enter(g, 0x00515FB0u); }

void f_00515FE0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515FE0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515FE0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00515ff8u, &&L_00515ff8 },
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515FE0u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, -48 + _ebp));
    { uint32_t _t = g->r[0]; op_logic_sz(g, &_t, 0x1u, 4, 0); g->r[0] = (uint32_t)(_t); }
    if (cc_e(g)) goto L_00515ff8;
    { uint32_t _t = RD32(g, -48 + _ebp); op_logic_sz(g, &_t, 0xFFFFFFFEu, 4, 0); WR32(g, -48 + _ebp, (uint32_t)(_t)); }
    g->r[1] = (uint32_t)(RD32(g, -44 + _ebp));
    goto L_00407850;
L_00515ff8: ;
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515FE0(X86Guest *g) { f_00515FE0_enter(g, 0x00515FE0u); }

void f_00515FF9_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00515FF9u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00515FF9u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00515FF9u) return;
    }
    g->r[1] = (uint32_t)(-40 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00515FF9(X86Guest *g) { f_00515FF9_enter(g, 0x00515FF9u); }

void f_00516001_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516001u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516001u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516001u) return;
    }
    g->r[1] = (uint32_t)(-40 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516001(X86Guest *g) { f_00516001_enter(g, 0x00516001u); }

void f_00516030_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516030u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516030u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004da5c0u, &&L_004da5c0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516030u) return;
    }
    g->r[6] = (uint32_t)(-76 + _ebp);
    goto L_004da5c0;
L_004da5c0: x86_call(g, 0x4da5c0u); return;
}

void f_00516030(X86Guest *g) { f_00516030_enter(g, 0x00516030u); }

void f_00516060_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516060u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516060u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516060u) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516060(X86Guest *g) { f_00516060_enter(g, 0x00516060u); }

void f_00516090_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516090u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516090u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d7c70u, &&L_004d7c70 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516090u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -16 + _ebp));
    goto L_004d7c70;
L_004d7c70: x86_call(g, 0x4d7c70u); return;
}

void f_00516090(X86Guest *g) { f_00516090_enter(g, 0x00516090u); }

void f_005160C0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005160C0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005160C0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004506f0u, &&L_004506f0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005160C0u) return;
    }
    g->r[6] = (uint32_t)(-116 + _ebp);
    goto L_004506f0;
L_004506f0: x86_call(g, 0x4506f0u); return;
}

void f_005160C0(X86Guest *g) { f_005160C0_enter(g, 0x005160C0u); }

void f_005160F0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005160F0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005160F0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004506f0u, &&L_004506f0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005160F0u) return;
    }
    g->r[6] = (uint32_t)(4 + _ebp);
    goto L_004506f0;
L_004506f0: x86_call(g, 0x4506f0u); return;
}

void f_005160F0(X86Guest *g) { f_005160F0_enter(g, 0x005160F0u); }

void f_00516120_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516120u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516120u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0044fbc0u, &&L_0044fbc0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516120u) return;
    }
    g->r[6] = (uint32_t)(-28 + _ebp);
    goto L_0044fbc0;
L_0044fbc0: x86_call(g, 0x44fbc0u); return;
}

void f_00516120(X86Guest *g) { f_00516120_enter(g, 0x00516120u); }

void f_00516150_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516150u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516150u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d5ef0u, &&L_004d5ef0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516150u) return;
    }
    goto L_004d5ef0;
L_004d5ef0: x86_call(g, 0x4d5ef0u); return;
}

void f_00516150(X86Guest *g) { f_00516150_enter(g, 0x00516150u); }

void f_00516170_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516170u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516170u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00516191u, &&L_00516191 },
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516170u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4294967088 + _ebp));
    { uint32_t _t = g->r[0]; op_logic_sz(g, &_t, 0x1u, 4, 0); g->r[0] = (uint32_t)(_t); }
    if (cc_e(g)) goto L_00516191;
    { uint32_t _t = RD32(g, 4294967088 + _ebp); op_logic_sz(g, &_t, 0xFFFFFFFEu, 4, 0); WR32(g, 4294967088 + _ebp, (uint32_t)(_t)); }
    g->r[1] = (uint32_t)(RD32(g, 4294967108 + _ebp));
    goto L_00407850;
L_00516191: ;
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516170(X86Guest *g) { f_00516170_enter(g, 0x00516170u); }

void f_00516192_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516192u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516192u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516192u) return;
    }
    g->r[1] = (uint32_t)(-128 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516192(X86Guest *g) { f_00516192_enter(g, 0x00516192u); }

void f_0051619A_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051619Au;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051619Au;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x0051619Au) return;
    }
    g->r[1] = (uint32_t)(4294967112 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_0051619A(X86Guest *g) { f_0051619A_enter(g, 0x0051619Au); }

void f_005161A5_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005161A5u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005161A5u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005161A5u) return;
    }
    g->r[1] = (uint32_t)(-72 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005161A5(X86Guest *g) { f_005161A5_enter(g, 0x005161A5u); }

void f_005161AD_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005161ADu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005161ADu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005161ADu) return;
    }
    g->r[1] = (uint32_t)(4294967140 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005161AD(X86Guest *g) { f_005161AD_enter(g, 0x005161ADu); }

void f_005161B8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005161B8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005161B8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005161B8u) return;
    }
    g->r[1] = (uint32_t)(-100 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005161B8(X86Guest *g) { f_005161B8_enter(g, 0x005161B8u); }

void f_005161C0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005161C0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005161C0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005161C0u) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005161C0(X86Guest *g) { f_005161C0_enter(g, 0x005161C0u); }

void f_005161F0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005161F0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005161F0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0043c280u, &&L_0043c280 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005161F0u) return;
    }
    g->r[3] = (uint32_t)(-40 + _ebp);
    goto L_0043c280;
L_0043c280: x86_call(g, 0x43c280u); return;
}

void f_005161F0(X86Guest *g) { f_005161F0_enter(g, 0x005161F0u); }

void f_00516220_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516220u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516220u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0043c280u, &&L_0043c280 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516220u) return;
    }
    g->r[3] = (uint32_t)(4 + _ebp);
    goto L_0043c280;
L_0043c280: x86_call(g, 0x43c280u); return;
}

void f_00516220(X86Guest *g) { f_00516220_enter(g, 0x00516220u); }

void f_00516250_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516250u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516250u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0043c280u, &&L_0043c280 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516250u) return;
    }
    g->r[3] = (uint32_t)(-32 + _ebp);
    goto L_0043c280;
L_0043c280: x86_call(g, 0x43c280u); return;
}

void f_00516250(X86Guest *g) { f_00516250_enter(g, 0x00516250u); }

void f_005162A0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005162A0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005162A0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005162A0u) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005162A0(X86Guest *g) { f_005162A0_enter(g, 0x005162A0u); }

void f_005162AB_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005162ABu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005162ABu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005162ABu) return;
    }
    g->r[1] = (uint32_t)(4294966932 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005162AB(X86Guest *g) { f_005162AB_enter(g, 0x005162ABu); }

void f_005162F0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005162F0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005162F0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005162F0u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -16 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x10u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005162F0(X86Guest *g) { f_005162F0_enter(g, 0x005162F0u); }

void f_005162FB_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005162FBu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005162FBu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005162FBu) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -16 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x2Cu, 4); g->r[1] = (uint32_t)(_t); }
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005162FB(X86Guest *g) { f_005162FB_enter(g, 0x005162FBu); }

void f_00516306_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516306u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516306u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0042b9c0u, &&L_0042b9c0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516306u) return;
    }
    g->r[6] = (uint32_t)(RD32(g, -16 + _ebp));
    { uint32_t _t = g->r[6]; op_add_sz(g, &_t, 0x48u, 4); g->r[6] = (uint32_t)(_t); }
    goto L_0042b9c0;
L_0042b9c0: x86_call(g, 0x42b9c0u); return;
}

void f_00516306(X86Guest *g) { f_00516306_enter(g, 0x00516306u); }

void f_00516311_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516311u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516311u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0042b9c0u, &&L_0042b9c0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516311u) return;
    }
    g->r[6] = (uint32_t)(RD32(g, -16 + _ebp));
    { uint32_t _t = g->r[6]; op_add_sz(g, &_t, 0x58u, 4); g->r[6] = (uint32_t)(_t); }
    goto L_0042b9c0;
L_0042b9c0: x86_call(g, 0x42b9c0u); return;
}

void f_00516311(X86Guest *g) { f_00516311_enter(g, 0x00516311u); }

void f_0051631C_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051631Cu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051631Cu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0042b9c0u, &&L_0042b9c0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x0051631Cu) return;
    }
    g->r[6] = (uint32_t)(RD32(g, -16 + _ebp));
    { uint32_t _t = g->r[6]; op_add_sz(g, &_t, 0x68u, 4); g->r[6] = (uint32_t)(_t); }
    goto L_0042b9c0;
L_0042b9c0: x86_call(g, 0x42b9c0u); return;
}

void f_0051631C(X86Guest *g) { f_0051631C_enter(g, 0x0051631Cu); }

void f_00516327_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516327u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516327u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0042b9c0u, &&L_0042b9c0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516327u) return;
    }
    g->r[6] = (uint32_t)(RD32(g, -16 + _ebp));
    { uint32_t _t = g->r[6]; op_add_sz(g, &_t, 0x90u, 4); g->r[6] = (uint32_t)(_t); }
    goto L_0042b9c0;
L_0042b9c0: x86_call(g, 0x42b9c0u); return;
}

void f_00516327(X86Guest *g) { f_00516327_enter(g, 0x00516327u); }

void f_00516350_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516350u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516350u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516350u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x10u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516350(X86Guest *g) { f_00516350_enter(g, 0x00516350u); }

void f_0051635B_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051635Bu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051635Bu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x0051635Bu) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x2Cu, 4); g->r[1] = (uint32_t)(_t); }
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_0051635B(X86Guest *g) { f_0051635B_enter(g, 0x0051635Bu); }

void f_00516366_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516366u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516366u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0042b9c0u, &&L_0042b9c0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516366u) return;
    }
    g->r[6] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[6]; op_add_sz(g, &_t, 0x48u, 4); g->r[6] = (uint32_t)(_t); }
    goto L_0042b9c0;
L_0042b9c0: x86_call(g, 0x42b9c0u); return;
}

void f_00516366(X86Guest *g) { f_00516366_enter(g, 0x00516366u); }

void f_00516371_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516371u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516371u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0042b9c0u, &&L_0042b9c0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516371u) return;
    }
    g->r[6] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[6]; op_add_sz(g, &_t, 0x58u, 4); g->r[6] = (uint32_t)(_t); }
    goto L_0042b9c0;
L_0042b9c0: x86_call(g, 0x42b9c0u); return;
}

void f_00516371(X86Guest *g) { f_00516371_enter(g, 0x00516371u); }

void f_0051637C_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051637Cu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051637Cu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0042b9c0u, &&L_0042b9c0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x0051637Cu) return;
    }
    g->r[6] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[6]; op_add_sz(g, &_t, 0x68u, 4); g->r[6] = (uint32_t)(_t); }
    goto L_0042b9c0;
L_0042b9c0: x86_call(g, 0x42b9c0u); return;
}

void f_0051637C(X86Guest *g) { f_0051637C_enter(g, 0x0051637Cu); }

void f_00516387_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516387u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516387u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0042b9c0u, &&L_0042b9c0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516387u) return;
    }
    g->r[6] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[6]; op_add_sz(g, &_t, 0x90u, 4); g->r[6] = (uint32_t)(_t); }
    goto L_0042b9c0;
L_0042b9c0: x86_call(g, 0x42b9c0u); return;
}

void f_00516387(X86Guest *g) { f_00516387_enter(g, 0x00516387u); }

void f_00516395_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516395u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516395u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0043fe90u, &&L_0043fe90 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516395u) return;
    }
    g->r[7] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[7]; op_add_sz(g, &_t, 0xB4u, 4); g->r[7] = (uint32_t)(_t); }
    goto L_0043fe90;
L_0043fe90: x86_call(g, 0x43fe90u); return;
}

void f_00516395(X86Guest *g) { f_00516395_enter(g, 0x00516395u); }

void f_005163C0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005163C0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005163C0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005163C0u) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005163C0(X86Guest *g) { f_005163C0_enter(g, 0x005163C0u); }

void f_005163F0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005163F0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005163F0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00429240u, &&L_00429240 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005163F0u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_00429240;
L_00429240: x86_call(g, 0x429240u); return;
}

void f_005163F0(X86Guest *g) { f_005163F0_enter(g, 0x005163F0u); }

void f_00516420_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516420u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516420u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00429240u, &&L_00429240 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516420u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_00429240;
L_00429240: x86_call(g, 0x429240u); return;
}

void f_00516420(X86Guest *g) { f_00516420_enter(g, 0x00516420u); }

void f_00516428_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516428u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516428u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516428u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x58u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516428(X86Guest *g) { f_00516428_enter(g, 0x00516428u); }

void f_00516450_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516450u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516450u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516450u) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516450(X86Guest *g) { f_00516450_enter(g, 0x00516450u); }

void f_00516480_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516480u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516480u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d5ef0u, &&L_004d5ef0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516480u) return;
    }
    goto L_004d5ef0;
L_004d5ef0: x86_call(g, 0x4d5ef0u); return;
}

void f_00516480(X86Guest *g) { f_00516480_enter(g, 0x00516480u); }

void f_005164A0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005164A0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005164A0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967016 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005164A6u, g->r[4]);
    g_x86_insn = 0x005164A7u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005164ACu); ESP_REC(0x005164A7u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005164A0(X86Guest *g) { f_005164A0_enter(g, 0x005164A0u); }

void f_005164E0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005164E0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005164E0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0042b9c0u, &&L_0042b9c0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005164E0u) return;
    }
    g->r[6] = (uint32_t)(-96 + _ebp);
    goto L_0042b9c0;
L_0042b9c0: x86_call(g, 0x42b9c0u); return;
}

void f_005164E0(X86Guest *g) { f_005164E0_enter(g, 0x005164E0u); }

void f_005164E8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005164E8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005164E8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005164E8u) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005164E8(X86Guest *g) { f_005164E8_enter(g, 0x005164E8u); }

void f_005164F0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005164F0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005164F0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005164F0u) return;
    }
    g->r[1] = (uint32_t)(-72 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005164F0(X86Guest *g) { f_005164F0_enter(g, 0x005164F0u); }

void f_005164F8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005164F8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005164F8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0042b9c0u, &&L_0042b9c0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005164F8u) return;
    }
    g->r[6] = (uint32_t)(-96 + _ebp);
    goto L_0042b9c0;
L_0042b9c0: x86_call(g, 0x42b9c0u); return;
}

void f_005164F8(X86Guest *g) { f_005164F8_enter(g, 0x005164F8u); }

void f_00516500_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516500u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516500u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516500u) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516500(X86Guest *g) { f_00516500_enter(g, 0x00516500u); }

void f_00516508_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516508u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516508u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516508u) return;
    }
    g->r[1] = (uint32_t)(-72 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516508(X86Guest *g) { f_00516508_enter(g, 0x00516508u); }

void f_00516540_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516540u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516540u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294966620 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00516546u, g->r[4]);
    g_x86_insn = 0x00516547u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051654Cu); ESP_REC(0x00516547u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00516540(X86Guest *g) { f_00516540_enter(g, 0x00516540u); }

void f_0051654E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051654Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051654Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004da5c0u, &&L_004da5c0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x0051654Eu) return;
    }
    g->r[6] = (uint32_t)(4294966640 + _ebp);
    goto L_004da5c0;
L_004da5c0: x86_call(g, 0x4da5c0u); return;
}

void f_0051654E(X86Guest *g) { f_0051654E_enter(g, 0x0051654Eu); }

void f_00516590_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516590u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516590u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516590u) return;
    }
    g->r[1] = (uint32_t)(-40 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516590(X86Guest *g) { f_00516590_enter(g, 0x00516590u); }

void f_005165C0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005165C0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005165C0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d7c70u, &&L_004d7c70 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005165C0u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -16 + _ebp));
    goto L_004d7c70;
L_004d7c70: x86_call(g, 0x4d7c70u); return;
}

void f_005165C0(X86Guest *g) { f_005165C0_enter(g, 0x005165C0u); }

void f_005165F0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005165F0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005165F0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004c8cd0u, &&L_004c8cd0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005165F0u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004c8cd0;
L_004c8cd0: x86_call(g, 0x4c8cd0u); return;
}

void f_005165F0(X86Guest *g) { f_005165F0_enter(g, 0x005165F0u); }

void f_00516620_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516620u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516620u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004c8cd0u, &&L_004c8cd0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516620u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004c8cd0;
L_004c8cd0: x86_call(g, 0x4c8cd0u); return;
}

void f_00516620(X86Guest *g) { f_00516620_enter(g, 0x00516620u); }

void f_00516628_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516628u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516628u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004ce1a0u, &&L_004ce1a0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516628u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x18u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004ce1a0;
L_004ce1a0: x86_call(g, 0x4ce1a0u); return;
}

void f_00516628(X86Guest *g) { f_00516628_enter(g, 0x00516628u); }

void f_00516650_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516650u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516650u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004c8cd0u, &&L_004c8cd0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516650u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004c8cd0;
L_004c8cd0: x86_call(g, 0x4c8cd0u); return;
}

void f_00516650(X86Guest *g) { f_00516650_enter(g, 0x00516650u); }

void f_00516658_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516658u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516658u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004ce1a0u, &&L_004ce1a0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516658u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x18u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004ce1a0;
L_004ce1a0: x86_call(g, 0x4ce1a0u); return;
}

void f_00516658(X86Guest *g) { f_00516658_enter(g, 0x00516658u); }

void f_00516680_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516680u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516680u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004c8cd0u, &&L_004c8cd0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516680u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004c8cd0;
L_004c8cd0: x86_call(g, 0x4c8cd0u); return;
}

void f_00516680(X86Guest *g) { f_00516680_enter(g, 0x00516680u); }

void f_00516688_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516688u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516688u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d3bd0u, &&L_004d3bd0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516688u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x18u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004d3bd0;
L_004d3bd0: x86_call(g, 0x4d3bd0u); return;
}

void f_00516688(X86Guest *g) { f_00516688_enter(g, 0x00516688u); }

void f_005166B0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005166B0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005166B0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004c8cd0u, &&L_004c8cd0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005166B0u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004c8cd0;
L_004c8cd0: x86_call(g, 0x4c8cd0u); return;
}

void f_005166B0(X86Guest *g) { f_005166B0_enter(g, 0x005166B0u); }

void f_005166B8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005166B8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005166B8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d3bd0u, &&L_004d3bd0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005166B8u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x18u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004d3bd0;
L_004d3bd0: x86_call(g, 0x4d3bd0u); return;
}

void f_005166B8(X86Guest *g) { f_005166B8_enter(g, 0x005166B8u); }

void f_005166E0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005166E0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005166E0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00401d90u, &&L_00401d90 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005166E0u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, -116 + _ebp));
    goto L_00401d90;
L_00401d90: x86_call(g, 0x401d90u); return;
}

void f_005166E0(X86Guest *g) { f_005166E0_enter(g, 0x005166E0u); }

void f_005166E8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005166E8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005166E8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00413cd0u, &&L_00413cd0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005166E8u) return;
    }
    g->r[1] = (uint32_t)(-112 + _ebp);
    goto L_00413cd0;
L_00413cd0: x86_call(g, 0x413cd0u); return;
}

void f_005166E8(X86Guest *g) { f_005166E8_enter(g, 0x005166E8u); }

void f_00516710_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516710u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516710u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00516713u, g->r[4]);
    g_x86_insn = 0x00516714u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00516719u); ESP_REC(0x00516714u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00516710(X86Guest *g) { f_00516710_enter(g, 0x00516710u); }

void f_00516740_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516740u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516740u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 8 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00516743u, g->r[4]);
    g_x86_insn = 0x00516744u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00516749u); ESP_REC(0x00516744u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00516740(X86Guest *g) { f_00516740_enter(g, 0x00516740u); }

void f_0051674B_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051674Bu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051674Bu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 8 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051674Eu, g->r[4]);
    g_x86_insn = 0x0051674Fu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00516754u); ESP_REC(0x0051674Fu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051674B(X86Guest *g) { f_0051674B_enter(g, 0x0051674Bu); }

void f_00516780_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516780u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516780u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0049b8d0u, &&L_0049b8d0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516780u) return;
    }
    g->r[1] = (uint32_t)(-96 + _ebp);
    goto L_0049b8d0;
L_0049b8d0: x86_call(g, 0x49b8d0u); return;
}

void f_00516780(X86Guest *g) { f_00516780_enter(g, 0x00516780u); }

void f_00516788_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516788u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516788u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0049bce0u, &&L_0049bce0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516788u) return;
    }
    g->r[1] = (uint32_t)(4294967096 + _ebp);
    goto L_0049bce0;
L_0049bce0: x86_call(g, 0x49bce0u); return;
}

void f_00516788(X86Guest *g) { f_00516788_enter(g, 0x00516788u); }

void f_00516793_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516793u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516793u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0049c070u, &&L_0049c070 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516793u) return;
    }
    g->r[1] = (uint32_t)(4294967152 + _ebp);
    goto L_0049c070;
L_0049c070: x86_call(g, 0x49c070u); return;
}

void f_00516793(X86Guest *g) { f_00516793_enter(g, 0x00516793u); }

void f_005167C0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005167C0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005167C0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[4] -= 4; WR32(g, g->r[4], 0x48FC30u); ESP_REC(0x005167C0u, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0x2u); ESP_REC(0x005167C5u, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0x680u); ESP_REC(0x005167C7u, g->r[4]);
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x18u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005167D2u, g->r[4]);
    g_x86_insn = 0x005167D3u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005167D8u); ESP_REC(0x005167D3u, g->r[4]); x86_call(g, 0x004e1c34); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_005167C0(X86Guest *g) { f_005167C0_enter(g, 0x005167C0u); }

void f_005167D9_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005167D9u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005167D9u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d1790u, &&L_004d1790 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005167D9u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0xD18u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004d1790;
L_004d1790: x86_call(g, 0x4d1790u); return;
}

void f_005167D9(X86Guest *g) { f_005167D9_enter(g, 0x005167D9u); }

void f_005167E7_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005167E7u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005167E7u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d0bb0u, &&L_004d0bb0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005167E7u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x1228u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004d0bb0;
L_004d0bb0: x86_call(g, 0x4d0bb0u); return;
}

void f_005167E7(X86Guest *g) { f_005167E7_enter(g, 0x005167E7u); }

void f_005167F5_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005167F5u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005167F5u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004c8910u, &&L_004c8910 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005167F5u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x1740u, 4); g->r[0] = (uint32_t)(_t); }
    goto L_004c8910;
L_004c8910: x86_call(g, 0x4c8910u); return;
}

void f_005167F5(X86Guest *g) { f_005167F5_enter(g, 0x005167F5u); }

void f_00516802_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516802u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516802u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004c8910u, &&L_004c8910 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516802u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x1764u, 4); g->r[0] = (uint32_t)(_t); }
    goto L_004c8910;
L_004c8910: x86_call(g, 0x4c8910u); return;
}

void f_00516802(X86Guest *g) { f_00516802_enter(g, 0x00516802u); }

void f_00516830_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516830u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516830u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00413cd0u, &&L_00413cd0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516830u) return;
    }
    g->r[1] = (uint32_t)(-112 + _ebp);
    goto L_00413cd0;
L_00413cd0: x86_call(g, 0x413cd0u); return;
}

void f_00516830(X86Guest *g) { f_00516830_enter(g, 0x00516830u); }

void f_00516860_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516860u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516860u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d7c70u, &&L_004d7c70 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516860u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -16 + _ebp));
    goto L_004d7c70;
L_004d7c70: x86_call(g, 0x4d7c70u); return;
}

void f_00516860(X86Guest *g) { f_00516860_enter(g, 0x00516860u); }

void f_00516890_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516890u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516890u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294966956 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00516896u, g->r[4]);
    g_x86_insn = 0x00516897u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051689Cu); ESP_REC(0x00516897u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00516890(X86Guest *g) { f_00516890_enter(g, 0x00516890u); }

void f_005168D0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005168D0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005168D0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00413cd0u, &&L_00413cd0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005168D0u) return;
    }
    g->r[1] = (uint32_t)(4294967160 + _ebp);
    goto L_00413cd0;
L_00413cd0: x86_call(g, 0x413cd0u); return;
}

void f_005168D0(X86Guest *g) { f_005168D0_enter(g, 0x005168D0u); }

void f_00516910_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516910u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516910u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00413cd0u, &&L_00413cd0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516910u) return;
    }
    g->r[1] = (uint32_t)(-112 + _ebp);
    goto L_00413cd0;
L_00413cd0: x86_call(g, 0x413cd0u); return;
}

void f_00516910(X86Guest *g) { f_00516910_enter(g, 0x00516910u); }

void f_00516940_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516940u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516940u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d5ef0u, &&L_004d5ef0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516940u) return;
    }
    goto L_004d5ef0;
L_004d5ef0: x86_call(g, 0x4d5ef0u); return;
}

void f_00516940(X86Guest *g) { f_00516940_enter(g, 0x00516940u); }

void f_00516980_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516980u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516980u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004435e0u, &&L_004435e0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516980u) return;
    }
    g->r[6] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[6]; op_add_sz(g, &_t, 0x11Cu, 4); g->r[6] = (uint32_t)(_t); }
    goto L_004435e0;
L_004435e0: x86_call(g, 0x4435e0u); return;
}

void f_00516980(X86Guest *g) { f_00516980_enter(g, 0x00516980u); }

void f_005169B0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005169B0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005169B0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0042b9c0u, &&L_0042b9c0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005169B0u) return;
    }
    g->r[6] = (uint32_t)(-56 + _ebp);
    goto L_0042b9c0;
L_0042b9c0: x86_call(g, 0x42b9c0u); return;
}

void f_005169B0(X86Guest *g) { f_005169B0_enter(g, 0x005169B0u); }

void f_005169E0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005169E0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005169E0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0042b9c0u, &&L_0042b9c0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005169E0u) return;
    }
    g->r[6] = (uint32_t)(4 + _ebp);
    goto L_0042b9c0;
L_0042b9c0: x86_call(g, 0x42b9c0u); return;
}

void f_005169E0(X86Guest *g) { f_005169E0_enter(g, 0x005169E0u); }

void f_00516A10_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516A10u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516A10u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516A10u) return;
    }
    g->r[1] = (uint32_t)(4294966792 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516A10(X86Guest *g) { f_00516A10_enter(g, 0x00516A10u); }

void f_00516A1B_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516A1Bu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516A1Bu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516A1Bu) return;
    }
    g->r[1] = (uint32_t)(4294966820 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516A1B(X86Guest *g) { f_00516A1B_enter(g, 0x00516A1Bu); }

void f_00516A26_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516A26u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516A26u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516A26u) return;
    }
    g->r[1] = (uint32_t)(4294966848 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516A26(X86Guest *g) { f_00516A26_enter(g, 0x00516A26u); }

void f_00516A31_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516A31u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516A31u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516A31u) return;
    }
    g->r[1] = (uint32_t)(4294966876 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516A31(X86Guest *g) { f_00516A31_enter(g, 0x00516A31u); }

void f_00516A3C_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516A3Cu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516A3Cu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516A3Cu) return;
    }
    g->r[1] = (uint32_t)(4294966904 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516A3C(X86Guest *g) { f_00516A3C_enter(g, 0x00516A3Cu); }

void f_00516A47_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516A47u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516A47u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516A47u) return;
    }
    g->r[1] = (uint32_t)(4294966932 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516A47(X86Guest *g) { f_00516A47_enter(g, 0x00516A47u); }

void f_00516A52_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516A52u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516A52u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516A52u) return;
    }
    g->r[1] = (uint32_t)(4294966960 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516A52(X86Guest *g) { f_00516A52_enter(g, 0x00516A52u); }

void f_00516A5D_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516A5Du;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516A5Du;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516A5Du) return;
    }
    g->r[1] = (uint32_t)(4294966988 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516A5D(X86Guest *g) { f_00516A5D_enter(g, 0x00516A5Du); }

void f_00516A68_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516A68u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516A68u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516A68u) return;
    }
    g->r[1] = (uint32_t)(4294967016 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516A68(X86Guest *g) { f_00516A68_enter(g, 0x00516A68u); }

void f_00516A73_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516A73u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516A73u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516A73u) return;
    }
    g->r[1] = (uint32_t)(4294967044 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516A73(X86Guest *g) { f_00516A73_enter(g, 0x00516A73u); }

void f_00516A7E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516A7Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516A7Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516A7Eu) return;
    }
    g->r[1] = (uint32_t)(4294967072 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516A7E(X86Guest *g) { f_00516A7E_enter(g, 0x00516A7Eu); }

void f_00516A89_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516A89u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516A89u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516A89u) return;
    }
    g->r[1] = (uint32_t)(4294967100 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516A89(X86Guest *g) { f_00516A89_enter(g, 0x00516A89u); }

void f_00516A94_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516A94u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516A94u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516A94u) return;
    }
    g->r[1] = (uint32_t)(4294967128 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516A94(X86Guest *g) { f_00516A94_enter(g, 0x00516A94u); }

void f_00516A9F_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516A9Fu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516A9Fu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516A9Fu) return;
    }
    g->r[1] = (uint32_t)(4294967156 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516A9F(X86Guest *g) { f_00516A9F_enter(g, 0x00516A9Fu); }

void f_00516AAA_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516AAAu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516AAAu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516AAAu) return;
    }
    g->r[1] = (uint32_t)(-112 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516AAA(X86Guest *g) { f_00516AAA_enter(g, 0x00516AAAu); }

void f_00516AB2_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516AB2u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516AB2u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516AB2u) return;
    }
    g->r[1] = (uint32_t)(-84 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516AB2(X86Guest *g) { f_00516AB2_enter(g, 0x00516AB2u); }

void f_00516ABA_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516ABAu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516ABAu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[4] -= 4; WR32(g, g->r[4], 0x407850u); ESP_REC(0x00516ABAu, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0x11u); ESP_REC(0x00516ABFu, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0x1Cu); ESP_REC(0x00516AC1u, g->r[4]);
    g->r[0] = (uint32_t)(4294966792 + _ebp);
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00516AC9u, g->r[4]);
    g_x86_insn = 0x00516ACAu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00516ACFu); ESP_REC(0x00516ACAu, g->r[4]); x86_call(g, 0x004e1c34); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00516ABA(X86Guest *g) { f_00516ABA_enter(g, 0x00516ABAu); }

void f_00516AD0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516AD0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516AD0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516AD0u) return;
    }
    g->r[1] = (uint32_t)(4294966540 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516AD0(X86Guest *g) { f_00516AD0_enter(g, 0x00516AD0u); }

void f_00516ADB_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516ADBu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516ADBu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516ADBu) return;
    }
    g->r[1] = (uint32_t)(4294966708 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516ADB(X86Guest *g) { f_00516ADB_enter(g, 0x00516ADBu); }

void f_00516AE6_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516AE6u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516AE6u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516AE6u) return;
    }
    g->r[1] = (uint32_t)(4294966484 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516AE6(X86Guest *g) { f_00516AE6_enter(g, 0x00516AE6u); }

void f_00516AF1_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516AF1u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516AF1u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516AF1u) return;
    }
    g->r[1] = (uint32_t)(4294966652 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516AF1(X86Guest *g) { f_00516AF1_enter(g, 0x00516AF1u); }

void f_00516AFC_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516AFCu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516AFCu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516AFCu) return;
    }
    g->r[1] = (uint32_t)(4294966400 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516AFC(X86Guest *g) { f_00516AFC_enter(g, 0x00516AFCu); }

void f_00516B07_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516B07u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516B07u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516B07u) return;
    }
    g->r[1] = (uint32_t)(4294966764 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516B07(X86Guest *g) { f_00516B07_enter(g, 0x00516B07u); }

void f_00516B12_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516B12u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516B12u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516B12u) return;
    }
    g->r[1] = (uint32_t)(4294966596 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516B12(X86Guest *g) { f_00516B12_enter(g, 0x00516B12u); }

void f_00516B1D_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516B1Du;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516B1Du;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516B1Du) return;
    }
    g->r[1] = (uint32_t)(4294966428 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516B1D(X86Guest *g) { f_00516B1D_enter(g, 0x00516B1Du); }

void f_00516B28_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516B28u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516B28u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516B28u) return;
    }
    g->r[1] = (uint32_t)(4294966456 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516B28(X86Guest *g) { f_00516B28_enter(g, 0x00516B28u); }

void f_00516B33_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516B33u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516B33u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516B33u) return;
    }
    g->r[1] = (uint32_t)(4294966512 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516B33(X86Guest *g) { f_00516B33_enter(g, 0x00516B33u); }

void f_00516B3E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516B3Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516B3Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516B3Eu) return;
    }
    g->r[1] = (uint32_t)(4294966568 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516B3E(X86Guest *g) { f_00516B3E_enter(g, 0x00516B3Eu); }

void f_00516B49_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516B49u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516B49u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516B49u) return;
    }
    g->r[1] = (uint32_t)(4294966624 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516B49(X86Guest *g) { f_00516B49_enter(g, 0x00516B49u); }

void f_00516B54_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516B54u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516B54u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516B54u) return;
    }
    g->r[1] = (uint32_t)(4294966680 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516B54(X86Guest *g) { f_00516B54_enter(g, 0x00516B54u); }

void f_00516B5F_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516B5Fu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516B5Fu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516B5Fu) return;
    }
    g->r[1] = (uint32_t)(4294966736 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516B5F(X86Guest *g) { f_00516B5F_enter(g, 0x00516B5Fu); }

void f_00516BA0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516BA0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516BA0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004435e0u, &&L_004435e0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516BA0u) return;
    }
    g->r[6] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[6]; op_add_sz(g, &_t, 0x11Cu, 4); g->r[6] = (uint32_t)(_t); }
    goto L_004435e0;
L_004435e0: x86_call(g, 0x4435e0u); return;
}

void f_00516BA0(X86Guest *g) { f_00516BA0_enter(g, 0x00516BA0u); }

void f_00516BAE_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516BAEu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516BAEu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0042b9c0u, &&L_0042b9c0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516BAEu) return;
    }
    g->r[6] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[6]; op_add_sz(g, &_t, 0x130u, 4); g->r[6] = (uint32_t)(_t); }
    goto L_0042b9c0;
L_0042b9c0: x86_call(g, 0x42b9c0u); return;
}

void f_00516BAE(X86Guest *g) { f_00516BAE_enter(g, 0x00516BAEu); }

void f_00516BE0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516BE0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516BE0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516BE0u) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516BE0(X86Guest *g) { f_00516BE0_enter(g, 0x00516BE0u); }

void f_00516C10_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516C10u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516C10u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516C10u) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516C10(X86Guest *g) { f_00516C10_enter(g, 0x00516C10u); }

void f_00516C18_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516C18u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516C18u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516C18u) return;
    }
    g->r[1] = (uint32_t)(-104 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516C18(X86Guest *g) { f_00516C18_enter(g, 0x00516C18u); }

void f_00516C20_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516C20u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516C20u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516C20u) return;
    }
    g->r[1] = (uint32_t)(-104 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516C20(X86Guest *g) { f_00516C20_enter(g, 0x00516C20u); }

void f_00516C28_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516C28u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516C28u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516C28u) return;
    }
    g->r[1] = (uint32_t)(-104 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516C28(X86Guest *g) { f_00516C28_enter(g, 0x00516C28u); }

void f_00516C30_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516C30u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516C30u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516C30u) return;
    }
    g->r[1] = (uint32_t)(-104 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516C30(X86Guest *g) { f_00516C30_enter(g, 0x00516C30u); }

void f_00516C38_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516C38u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516C38u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516C38u) return;
    }
    g->r[1] = (uint32_t)(-104 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516C38(X86Guest *g) { f_00516C38_enter(g, 0x00516C38u); }

void f_00516C40_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516C40u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516C40u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516C40u) return;
    }
    g->r[1] = (uint32_t)(-104 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516C40(X86Guest *g) { f_00516C40_enter(g, 0x00516C40u); }

void f_00516C48_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516C48u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516C48u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516C48u) return;
    }
    g->r[1] = (uint32_t)(-104 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516C48(X86Guest *g) { f_00516C48_enter(g, 0x00516C48u); }

void f_00516C50_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516C50u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516C50u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516C50u) return;
    }
    g->r[1] = (uint32_t)(-104 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516C50(X86Guest *g) { f_00516C50_enter(g, 0x00516C50u); }

void f_00516C80_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516C80u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516C80u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516C80u) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516C80(X86Guest *g) { f_00516C80_enter(g, 0x00516C80u); }

void f_00516CB0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516CB0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516CB0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00446010u, &&L_00446010 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516CB0u) return;
    }
    g->r[1] = (uint32_t)(4294966836 + _ebp);
    goto L_00446010;
L_00446010: x86_call(g, 0x446010u); return;
}

void f_00516CB0(X86Guest *g) { f_00516CB0_enter(g, 0x00516CB0u); }

void f_00516CF0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516CF0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516CF0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0042b9c0u, &&L_0042b9c0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516CF0u) return;
    }
    g->r[6] = (uint32_t)(-28 + _ebp);
    goto L_0042b9c0;
L_0042b9c0: x86_call(g, 0x42b9c0u); return;
}

void f_00516CF0(X86Guest *g) { f_00516CF0_enter(g, 0x00516CF0u); }

void f_00516CF8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516CF8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516CF8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0042b9c0u, &&L_0042b9c0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516CF8u) return;
    }
    g->r[6] = (uint32_t)(-28 + _ebp);
    goto L_0042b9c0;
L_0042b9c0: x86_call(g, 0x42b9c0u); return;
}

void f_00516CF8(X86Guest *g) { f_00516CF8_enter(g, 0x00516CF8u); }

void f_00516D20_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516D20u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516D20u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00446010u, &&L_00446010 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516D20u) return;
    }
    g->r[1] = (uint32_t)(4294967100 + _ebp);
    goto L_00446010;
L_00446010: x86_call(g, 0x446010u); return;
}

void f_00516D20(X86Guest *g) { f_00516D20_enter(g, 0x00516D20u); }

void f_00516D2B_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516D2Bu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516D2Bu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516D2Bu) return;
    }
    g->r[1] = (uint32_t)(4294967072 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516D2B(X86Guest *g) { f_00516D2B_enter(g, 0x00516D2Bu); }

void f_00516D36_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516D36u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516D36u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516D36u) return;
    }
    g->r[1] = (uint32_t)(4294967044 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516D36(X86Guest *g) { f_00516D36_enter(g, 0x00516D36u); }

void f_00516D41_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516D41u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516D41u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516D41u) return;
    }
    g->r[1] = (uint32_t)(4294967016 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516D41(X86Guest *g) { f_00516D41_enter(g, 0x00516D41u); }

void f_00516D80_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516D80u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516D80u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516D80u) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516D80(X86Guest *g) { f_00516D80_enter(g, 0x00516D80u); }

void f_00516D88_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516D88u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516D88u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516D88u) return;
    }
    g->r[1] = (uint32_t)(-72 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00516D88(X86Guest *g) { f_00516D88_enter(g, 0x00516D88u); }

void f_00516DC0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516DC0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516DC0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d7c70u, &&L_004d7c70 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516DC0u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -16 + _ebp));
    goto L_004d7c70;
L_004d7c70: x86_call(g, 0x4d7c70u); return;
}

void f_00516DC0(X86Guest *g) { f_00516DC0_enter(g, 0x00516DC0u); }

void f_00516DC8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516DC8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516DC8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0042b9c0u, &&L_0042b9c0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516DC8u) return;
    }
    g->r[6] = (uint32_t)(RD32(g, -16 + _ebp));
    { uint32_t _t = g->r[6]; op_add_sz(g, &_t, 0xCCu, 4); g->r[6] = (uint32_t)(_t); }
    goto L_0042b9c0;
L_0042b9c0: x86_call(g, 0x42b9c0u); return;
}

void f_00516DC8(X86Guest *g) { f_00516DC8_enter(g, 0x00516DC8u); }

void f_00516E00_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516E00u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516E00u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d5ef0u, &&L_004d5ef0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516E00u) return;
    }
    goto L_004d5ef0;
L_004d5ef0: x86_call(g, 0x4d5ef0u); return;
}

void f_00516E00(X86Guest *g) { f_00516E00_enter(g, 0x00516E00u); }

void f_00516E20_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516E20u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516E20u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00410650u, &&L_00410650 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516E20u) return;
    }
    g->r[6] = (uint32_t)(4294966936 + _ebp);
    goto L_00410650;
L_00410650: x86_call(g, 0x410650u); return;
}

void f_00516E20(X86Guest *g) { f_00516E20_enter(g, 0x00516E20u); }

void f_00516E60_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516E60u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516E60u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00410650u, &&L_00410650 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516E60u) return;
    }
    g->r[6] = (uint32_t)(4294966936 + _ebp);
    goto L_00410650;
L_00410650: x86_call(g, 0x410650u); return;
}

void f_00516E60(X86Guest *g) { f_00516E60_enter(g, 0x00516E60u); }

void f_00516EA0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516EA0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516EA0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004a19e0u, &&L_004a19e0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516EA0u) return;
    }
    g->r[1] = (uint32_t)(-112 + _ebp);
    goto L_004a19e0;
L_004a19e0: x86_call(g, 0x4a19e0u); return;
}

void f_00516EA0(X86Guest *g) { f_00516EA0_enter(g, 0x00516EA0u); }

void f_00516ED0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516ED0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516ED0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00401d90u, &&L_00401d90 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516ED0u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, -96 + _ebp));
    goto L_00401d90;
L_00401d90: x86_call(g, 0x401d90u); return;
}

void f_00516ED0(X86Guest *g) { f_00516ED0_enter(g, 0x00516ED0u); }

void f_00516F00_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516F00u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516F00u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -104 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00516F03u, g->r[4]);
    g_x86_insn = 0x00516F04u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00516F09u); ESP_REC(0x00516F04u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00516F00(X86Guest *g) { f_00516F00_enter(g, 0x00516F00u); }

void f_00516F40_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516F40u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516F40u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d8c00u, &&L_004d8c00 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516F40u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -16 + _ebp));
    goto L_004d8c00;
L_004d8c00: x86_call(g, 0x4d8c00u); return;
}

void f_00516F40(X86Guest *g) { f_00516F40_enter(g, 0x00516F40u); }

void f_00516F70_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516F70u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516F70u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004295b0u, &&L_004295b0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516F70u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004295b0;
L_004295b0: x86_call(g, 0x4295b0u); return;
}

void f_00516F70(X86Guest *g) { f_00516F70_enter(g, 0x00516F70u); }

void f_00516F78_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516F78u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516F78u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 8 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00516F7Bu, g->r[4]);
    g_x86_insn = 0x00516F7Cu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00516F81u); ESP_REC(0x00516F7Cu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00516F78(X86Guest *g) { f_00516F78_enter(g, 0x00516F78u); }

void f_00516F83_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516F83u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516F83u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 8 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00516F86u, g->r[4]);
    g_x86_insn = 0x00516F87u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00516F8Cu); ESP_REC(0x00516F87u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00516F83(X86Guest *g) { f_00516F83_enter(g, 0x00516F83u); }

void f_00516F8E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516F8Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516F8Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 8 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00516F91u, g->r[4]);
    g_x86_insn = 0x00516F92u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00516F97u); ESP_REC(0x00516F92u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00516F8E(X86Guest *g) { f_00516F8E_enter(g, 0x00516F8Eu); }

void f_00516F99_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516F99u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516F99u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00516F9Cu, g->r[4]);
    g_x86_insn = 0x00516F9Du;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00516FA2u); ESP_REC(0x00516F9Du, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00516F99(X86Guest *g) { f_00516F99_enter(g, 0x00516F99u); }

void f_00516FA4_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516FA4u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516FA4u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 8 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00516FA7u, g->r[4]);
    g_x86_insn = 0x00516FA8u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00516FADu); ESP_REC(0x00516FA8u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00516FA4(X86Guest *g) { f_00516FA4_enter(g, 0x00516FA4u); }

void f_00516FAF_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516FAFu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516FAFu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 8 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00516FB2u, g->r[4]);
    g_x86_insn = 0x00516FB3u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00516FB8u); ESP_REC(0x00516FB3u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00516FAF(X86Guest *g) { f_00516FAF_enter(g, 0x00516FAFu); }

void f_00516FE0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00516FE0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00516FE0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004c8290u, &&L_004c8290 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00516FE0u) return;
    }
    g->r[1] = (uint32_t)(4294966976 + _ebp);
    goto L_004c8290;
L_004c8290: x86_call(g, 0x4c8290u); return;
}

void f_00516FE0(X86Guest *g) { f_00516FE0_enter(g, 0x00516FE0u); }

void f_00517020_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517020u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517020u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[4] -= 4; WR32(g, g->r[4], 0x48FC30u); ESP_REC(0x00517020u, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0x2u); ESP_REC(0x00517025u, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0x680u); ESP_REC(0x00517027u, g->r[4]);
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x18u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517032u, g->r[4]);
    g_x86_insn = 0x00517033u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517038u); ESP_REC(0x00517033u, g->r[4]); x86_call(g, 0x004e1c34); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00517020(X86Guest *g) { f_00517020_enter(g, 0x00517020u); }

void f_00517039_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517039u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517039u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d1790u, &&L_004d1790 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517039u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0xD18u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004d1790;
L_004d1790: x86_call(g, 0x4d1790u); return;
}

void f_00517039(X86Guest *g) { f_00517039_enter(g, 0x00517039u); }

void f_00517047_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517047u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517047u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d0bb0u, &&L_004d0bb0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517047u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x1228u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004d0bb0;
L_004d0bb0: x86_call(g, 0x4d0bb0u); return;
}

void f_00517047(X86Guest *g) { f_00517047_enter(g, 0x00517047u); }

void f_00517055_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517055u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517055u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004c8910u, &&L_004c8910 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517055u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x1740u, 4); g->r[0] = (uint32_t)(_t); }
    goto L_004c8910;
L_004c8910: x86_call(g, 0x4c8910u); return;
}

void f_00517055(X86Guest *g) { f_00517055_enter(g, 0x00517055u); }

void f_00517062_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517062u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517062u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004c8910u, &&L_004c8910 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517062u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x1764u, 4); g->r[0] = (uint32_t)(_t); }
    goto L_004c8910;
L_004c8910: x86_call(g, 0x4c8910u); return;
}

void f_00517062(X86Guest *g) { f_00517062_enter(g, 0x00517062u); }

void f_00517090_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517090u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517090u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00413cd0u, &&L_00413cd0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517090u) return;
    }
    g->r[1] = (uint32_t)(4294966672 + _ebp);
    goto L_00413cd0;
L_00413cd0: x86_call(g, 0x413cd0u); return;
}

void f_00517090(X86Guest *g) { f_00517090_enter(g, 0x00517090u); }

void f_005170D0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005170D0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005170D0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d7c70u, &&L_004d7c70 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005170D0u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004d7c70;
L_004d7c70: x86_call(g, 0x4d7c70u); return;
}

void f_005170D0(X86Guest *g) { f_005170D0_enter(g, 0x005170D0u); }

void f_005170D8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005170D8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005170D8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005170DBu, g->r[4]);
    g_x86_insn = 0x005170DCu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005170E1u); ESP_REC(0x005170DCu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005170D8(X86Guest *g) { f_005170D8_enter(g, 0x005170D8u); }

void f_005170E3_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005170E3u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005170E3u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005170E6u, g->r[4]);
    g_x86_insn = 0x005170E7u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005170ECu); ESP_REC(0x005170E7u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005170E3(X86Guest *g) { f_005170E3_enter(g, 0x005170E3u); }

void f_005170EE_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005170EEu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005170EEu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005170F1u, g->r[4]);
    g_x86_insn = 0x005170F2u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005170F7u); ESP_REC(0x005170F2u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005170EE(X86Guest *g) { f_005170EE_enter(g, 0x005170EEu); }

void f_005170F9_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005170F9u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005170F9u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005170FCu, g->r[4]);
    g_x86_insn = 0x005170FDu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517102u); ESP_REC(0x005170FDu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005170F9(X86Guest *g) { f_005170F9_enter(g, 0x005170F9u); }

void f_00517104_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517104u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517104u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517107u, g->r[4]);
    g_x86_insn = 0x00517108u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051710Du); ESP_REC(0x00517108u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517104(X86Guest *g) { f_00517104_enter(g, 0x00517104u); }

void f_0051710F_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051710Fu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051710Fu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517112u, g->r[4]);
    g_x86_insn = 0x00517113u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517118u); ESP_REC(0x00517113u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051710F(X86Guest *g) { f_0051710F_enter(g, 0x0051710Fu); }

void f_0051711A_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051711Au;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051711Au;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051711Du, g->r[4]);
    g_x86_insn = 0x0051711Eu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517123u); ESP_REC(0x0051711Eu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051711A(X86Guest *g) { f_0051711A_enter(g, 0x0051711Au); }

void f_00517125_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517125u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517125u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 8 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517128u, g->r[4]);
    g_x86_insn = 0x00517129u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051712Eu); ESP_REC(0x00517129u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517125(X86Guest *g) { f_00517125_enter(g, 0x00517125u); }

void f_00517150_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517150u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517150u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d8c00u, &&L_004d8c00 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517150u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004d8c00;
L_004d8c00: x86_call(g, 0x4d8c00u); return;
}

void f_00517150(X86Guest *g) { f_00517150_enter(g, 0x00517150u); }

void f_00517158_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517158u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517158u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051715Bu, g->r[4]);
    g_x86_insn = 0x0051715Cu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517161u); ESP_REC(0x0051715Cu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517158(X86Guest *g) { f_00517158_enter(g, 0x00517158u); }

void f_00517180_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517180u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517180u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d7c70u, &&L_004d7c70 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517180u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004d7c70;
L_004d7c70: x86_call(g, 0x4d7c70u); return;
}

void f_00517180(X86Guest *g) { f_00517180_enter(g, 0x00517180u); }

void f_00517188_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517188u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517188u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051718Bu, g->r[4]);
    g_x86_insn = 0x0051718Cu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517191u); ESP_REC(0x0051718Cu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517188(X86Guest *g) { f_00517188_enter(g, 0x00517188u); }

void f_00517193_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517193u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517193u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517196u, g->r[4]);
    g_x86_insn = 0x00517197u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051719Cu); ESP_REC(0x00517197u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517193(X86Guest *g) { f_00517193_enter(g, 0x00517193u); }

void f_0051719E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051719Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051719Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005171A1u, g->r[4]);
    g_x86_insn = 0x005171A2u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005171A7u); ESP_REC(0x005171A2u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051719E(X86Guest *g) { f_0051719E_enter(g, 0x0051719Eu); }

void f_005171A9_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005171A9u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005171A9u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005171ACu, g->r[4]);
    g_x86_insn = 0x005171ADu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005171B2u); ESP_REC(0x005171ADu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005171A9(X86Guest *g) { f_005171A9_enter(g, 0x005171A9u); }

void f_005171B4_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005171B4u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005171B4u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005171B7u, g->r[4]);
    g_x86_insn = 0x005171B8u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005171BDu); ESP_REC(0x005171B8u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005171B4(X86Guest *g) { f_005171B4_enter(g, 0x005171B4u); }

void f_005171BF_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005171BFu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005171BFu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005171C2u, g->r[4]);
    g_x86_insn = 0x005171C3u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005171C8u); ESP_REC(0x005171C3u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005171BF(X86Guest *g) { f_005171BF_enter(g, 0x005171BFu); }

void f_005171CA_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005171CAu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005171CAu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005171CDu, g->r[4]);
    g_x86_insn = 0x005171CEu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005171D3u); ESP_REC(0x005171CEu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005171CA(X86Guest *g) { f_005171CA_enter(g, 0x005171CAu); }

void f_005171D5_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005171D5u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005171D5u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005171D8u, g->r[4]);
    g_x86_insn = 0x005171D9u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005171DEu); ESP_REC(0x005171D9u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005171D5(X86Guest *g) { f_005171D5_enter(g, 0x005171D5u); }

void f_005171E0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005171E0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005171E0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005171E3u, g->r[4]);
    g_x86_insn = 0x005171E4u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005171E9u); ESP_REC(0x005171E4u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005171E0(X86Guest *g) { f_005171E0_enter(g, 0x005171E0u); }

void f_005171EB_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005171EBu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005171EBu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005171EEu, g->r[4]);
    g_x86_insn = 0x005171EFu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005171F4u); ESP_REC(0x005171EFu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005171EB(X86Guest *g) { f_005171EB_enter(g, 0x005171EBu); }

void f_005171F6_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005171F6u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005171F6u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005171F9u, g->r[4]);
    g_x86_insn = 0x005171FAu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005171FFu); ESP_REC(0x005171FAu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005171F6(X86Guest *g) { f_005171F6_enter(g, 0x005171F6u); }

void f_00517220_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517220u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517220u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d7c70u, &&L_004d7c70 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517220u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004d7c70;
L_004d7c70: x86_call(g, 0x4d7c70u); return;
}

void f_00517220(X86Guest *g) { f_00517220_enter(g, 0x00517220u); }

void f_00517228_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517228u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517228u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051722Bu, g->r[4]);
    g_x86_insn = 0x0051722Cu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517231u); ESP_REC(0x0051722Cu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517228(X86Guest *g) { f_00517228_enter(g, 0x00517228u); }

void f_00517233_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517233u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517233u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517236u, g->r[4]);
    g_x86_insn = 0x00517237u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051723Cu); ESP_REC(0x00517237u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517233(X86Guest *g) { f_00517233_enter(g, 0x00517233u); }

void f_0051723E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051723Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051723Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517241u, g->r[4]);
    g_x86_insn = 0x00517242u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517247u); ESP_REC(0x00517242u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051723E(X86Guest *g) { f_0051723E_enter(g, 0x0051723Eu); }

void f_00517249_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517249u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517249u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051724Cu, g->r[4]);
    g_x86_insn = 0x0051724Du;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517252u); ESP_REC(0x0051724Du, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517249(X86Guest *g) { f_00517249_enter(g, 0x00517249u); }

void f_00517254_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517254u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517254u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517257u, g->r[4]);
    g_x86_insn = 0x00517258u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051725Du); ESP_REC(0x00517258u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517254(X86Guest *g) { f_00517254_enter(g, 0x00517254u); }

void f_0051725F_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051725Fu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051725Fu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517262u, g->r[4]);
    g_x86_insn = 0x00517263u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517268u); ESP_REC(0x00517263u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051725F(X86Guest *g) { f_0051725F_enter(g, 0x0051725Fu); }

void f_0051726A_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051726Au;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051726Au;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051726Du, g->r[4]);
    g_x86_insn = 0x0051726Eu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517273u); ESP_REC(0x0051726Eu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051726A(X86Guest *g) { f_0051726A_enter(g, 0x0051726Au); }

void f_00517275_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517275u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517275u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517278u, g->r[4]);
    g_x86_insn = 0x00517279u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051727Eu); ESP_REC(0x00517279u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517275(X86Guest *g) { f_00517275_enter(g, 0x00517275u); }

void f_00517280_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517280u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517280u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517283u, g->r[4]);
    g_x86_insn = 0x00517284u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517289u); ESP_REC(0x00517284u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517280(X86Guest *g) { f_00517280_enter(g, 0x00517280u); }

void f_0051728B_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051728Bu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051728Bu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051728Eu, g->r[4]);
    g_x86_insn = 0x0051728Fu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517294u); ESP_REC(0x0051728Fu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051728B(X86Guest *g) { f_0051728B_enter(g, 0x0051728Bu); }

void f_00517296_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517296u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517296u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517299u, g->r[4]);
    g_x86_insn = 0x0051729Au;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051729Fu); ESP_REC(0x0051729Au, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517296(X86Guest *g) { f_00517296_enter(g, 0x00517296u); }

void f_005172A1_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005172A1u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005172A1u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005172A4u, g->r[4]);
    g_x86_insn = 0x005172A5u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005172AAu); ESP_REC(0x005172A5u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005172A1(X86Guest *g) { f_005172A1_enter(g, 0x005172A1u); }

void f_005172AC_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005172ACu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005172ACu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005172AFu, g->r[4]);
    g_x86_insn = 0x005172B0u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005172B5u); ESP_REC(0x005172B0u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005172AC(X86Guest *g) { f_005172AC_enter(g, 0x005172ACu); }

void f_005172B7_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005172B7u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005172B7u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005172BAu, g->r[4]);
    g_x86_insn = 0x005172BBu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005172C0u); ESP_REC(0x005172BBu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005172B7(X86Guest *g) { f_005172B7_enter(g, 0x005172B7u); }

void f_005172C2_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005172C2u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005172C2u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005172C5u, g->r[4]);
    g_x86_insn = 0x005172C6u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005172CBu); ESP_REC(0x005172C6u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005172C2(X86Guest *g) { f_005172C2_enter(g, 0x005172C2u); }

void f_005172CD_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005172CDu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005172CDu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005172D0u, g->r[4]);
    g_x86_insn = 0x005172D1u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005172D6u); ESP_REC(0x005172D1u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005172CD(X86Guest *g) { f_005172CD_enter(g, 0x005172CDu); }

void f_005172D8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005172D8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005172D8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005172DBu, g->r[4]);
    g_x86_insn = 0x005172DCu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005172E1u); ESP_REC(0x005172DCu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005172D8(X86Guest *g) { f_005172D8_enter(g, 0x005172D8u); }

void f_005172E3_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005172E3u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005172E3u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005172E6u, g->r[4]);
    g_x86_insn = 0x005172E7u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005172ECu); ESP_REC(0x005172E7u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005172E3(X86Guest *g) { f_005172E3_enter(g, 0x005172E3u); }

void f_005172EE_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005172EEu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005172EEu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005172F1u, g->r[4]);
    g_x86_insn = 0x005172F2u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005172F7u); ESP_REC(0x005172F2u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005172EE(X86Guest *g) { f_005172EE_enter(g, 0x005172EEu); }

void f_005172F9_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005172F9u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005172F9u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005172FCu, g->r[4]);
    g_x86_insn = 0x005172FDu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517302u); ESP_REC(0x005172FDu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005172F9(X86Guest *g) { f_005172F9_enter(g, 0x005172F9u); }

void f_00517304_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517304u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517304u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517307u, g->r[4]);
    g_x86_insn = 0x00517308u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051730Du); ESP_REC(0x00517308u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517304(X86Guest *g) { f_00517304_enter(g, 0x00517304u); }

void f_0051730F_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051730Fu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051730Fu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517312u, g->r[4]);
    g_x86_insn = 0x00517313u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517318u); ESP_REC(0x00517313u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051730F(X86Guest *g) { f_0051730F_enter(g, 0x0051730Fu); }

void f_0051731A_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051731Au;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051731Au;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051731Du, g->r[4]);
    g_x86_insn = 0x0051731Eu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517323u); ESP_REC(0x0051731Eu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051731A(X86Guest *g) { f_0051731A_enter(g, 0x0051731Au); }

void f_00517325_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517325u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517325u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517328u, g->r[4]);
    g_x86_insn = 0x00517329u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051732Eu); ESP_REC(0x00517329u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517325(X86Guest *g) { f_00517325_enter(g, 0x00517325u); }

void f_00517330_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517330u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517330u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517333u, g->r[4]);
    g_x86_insn = 0x00517334u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517339u); ESP_REC(0x00517334u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517330(X86Guest *g) { f_00517330_enter(g, 0x00517330u); }

void f_0051733B_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051733Bu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051733Bu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051733Eu, g->r[4]);
    g_x86_insn = 0x0051733Fu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517344u); ESP_REC(0x0051733Fu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051733B(X86Guest *g) { f_0051733B_enter(g, 0x0051733Bu); }

void f_00517346_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517346u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517346u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517349u, g->r[4]);
    g_x86_insn = 0x0051734Au;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051734Fu); ESP_REC(0x0051734Au, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517346(X86Guest *g) { f_00517346_enter(g, 0x00517346u); }

void f_00517351_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517351u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517351u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517354u, g->r[4]);
    g_x86_insn = 0x00517355u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051735Au); ESP_REC(0x00517355u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517351(X86Guest *g) { f_00517351_enter(g, 0x00517351u); }

void f_0051735C_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051735Cu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051735Cu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051735Fu, g->r[4]);
    g_x86_insn = 0x00517360u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517365u); ESP_REC(0x00517360u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051735C(X86Guest *g) { f_0051735C_enter(g, 0x0051735Cu); }

void f_00517367_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517367u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517367u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051736Au, g->r[4]);
    g_x86_insn = 0x0051736Bu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517370u); ESP_REC(0x0051736Bu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517367(X86Guest *g) { f_00517367_enter(g, 0x00517367u); }

void f_00517372_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517372u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517372u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517375u, g->r[4]);
    g_x86_insn = 0x00517376u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051737Bu); ESP_REC(0x00517376u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517372(X86Guest *g) { f_00517372_enter(g, 0x00517372u); }

void f_0051737D_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051737Du;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051737Du;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517380u, g->r[4]);
    g_x86_insn = 0x00517381u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517386u); ESP_REC(0x00517381u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051737D(X86Guest *g) { f_0051737D_enter(g, 0x0051737Du); }

void f_00517388_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517388u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517388u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051738Bu, g->r[4]);
    g_x86_insn = 0x0051738Cu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517391u); ESP_REC(0x0051738Cu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517388(X86Guest *g) { f_00517388_enter(g, 0x00517388u); }

void f_00517393_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517393u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517393u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517396u, g->r[4]);
    g_x86_insn = 0x00517397u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051739Cu); ESP_REC(0x00517397u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517393(X86Guest *g) { f_00517393_enter(g, 0x00517393u); }

void f_0051739E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051739Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051739Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005173A1u, g->r[4]);
    g_x86_insn = 0x005173A2u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005173A7u); ESP_REC(0x005173A2u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051739E(X86Guest *g) { f_0051739E_enter(g, 0x0051739Eu); }

void f_005173A9_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005173A9u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005173A9u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005173ACu, g->r[4]);
    g_x86_insn = 0x005173ADu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005173B2u); ESP_REC(0x005173ADu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005173A9(X86Guest *g) { f_005173A9_enter(g, 0x005173A9u); }

void f_005173B4_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005173B4u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005173B4u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005173B7u, g->r[4]);
    g_x86_insn = 0x005173B8u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005173BDu); ESP_REC(0x005173B8u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005173B4(X86Guest *g) { f_005173B4_enter(g, 0x005173B4u); }

void f_005173BF_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005173BFu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005173BFu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005173C2u, g->r[4]);
    g_x86_insn = 0x005173C3u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005173C8u); ESP_REC(0x005173C3u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005173BF(X86Guest *g) { f_005173BF_enter(g, 0x005173BFu); }

void f_005173CA_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005173CAu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005173CAu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005173CDu, g->r[4]);
    g_x86_insn = 0x005173CEu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005173D3u); ESP_REC(0x005173CEu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005173CA(X86Guest *g) { f_005173CA_enter(g, 0x005173CAu); }

void f_005173D5_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005173D5u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005173D5u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005173D8u, g->r[4]);
    g_x86_insn = 0x005173D9u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005173DEu); ESP_REC(0x005173D9u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005173D5(X86Guest *g) { f_005173D5_enter(g, 0x005173D5u); }

void f_005173E0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005173E0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005173E0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005173E3u, g->r[4]);
    g_x86_insn = 0x005173E4u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005173E9u); ESP_REC(0x005173E4u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005173E0(X86Guest *g) { f_005173E0_enter(g, 0x005173E0u); }

void f_00517410_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517410u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517410u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d7c70u, &&L_004d7c70 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517410u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -76 + _ebp));
    goto L_004d7c70;
L_004d7c70: x86_call(g, 0x4d7c70u); return;
}

void f_00517410(X86Guest *g) { f_00517410_enter(g, 0x00517410u); }

void f_00517418_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517418u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517418u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517418u) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00517418(X86Guest *g) { f_00517418_enter(g, 0x00517418u); }

void f_00517420_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517420u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517420u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -88 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517423u, g->r[4]);
    g_x86_insn = 0x00517424u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517429u); ESP_REC(0x00517424u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517420(X86Guest *g) { f_00517420_enter(g, 0x00517420u); }

void f_0051742B_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051742Bu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051742Bu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -88 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051742Eu, g->r[4]);
    g_x86_insn = 0x0051742Fu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517434u); ESP_REC(0x0051742Fu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051742B(X86Guest *g) { f_0051742B_enter(g, 0x0051742Bu); }

void f_00517436_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517436u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517436u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -88 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517439u, g->r[4]);
    g_x86_insn = 0x0051743Au;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051743Fu); ESP_REC(0x0051743Au, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517436(X86Guest *g) { f_00517436_enter(g, 0x00517436u); }

void f_00517441_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517441u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517441u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -88 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517444u, g->r[4]);
    g_x86_insn = 0x00517445u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051744Au); ESP_REC(0x00517445u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517441(X86Guest *g) { f_00517441_enter(g, 0x00517441u); }

void f_0051744C_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051744Cu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051744Cu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -88 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051744Fu, g->r[4]);
    g_x86_insn = 0x00517450u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517455u); ESP_REC(0x00517450u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051744C(X86Guest *g) { f_0051744C_enter(g, 0x0051744Cu); }

void f_00517457_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517457u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517457u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -88 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051745Au, g->r[4]);
    g_x86_insn = 0x0051745Bu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517460u); ESP_REC(0x0051745Bu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517457(X86Guest *g) { f_00517457_enter(g, 0x00517457u); }

void f_00517462_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517462u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517462u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -88 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517465u, g->r[4]);
    g_x86_insn = 0x00517466u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051746Bu); ESP_REC(0x00517466u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517462(X86Guest *g) { f_00517462_enter(g, 0x00517462u); }

void f_0051746D_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051746Du;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051746Du;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -88 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517470u, g->r[4]);
    g_x86_insn = 0x00517471u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517476u); ESP_REC(0x00517471u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051746D(X86Guest *g) { f_0051746D_enter(g, 0x0051746Du); }

void f_00517478_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517478u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517478u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -88 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051747Bu, g->r[4]);
    g_x86_insn = 0x0051747Cu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517481u); ESP_REC(0x0051747Cu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517478(X86Guest *g) { f_00517478_enter(g, 0x00517478u); }

void f_00517483_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517483u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517483u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -88 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517486u, g->r[4]);
    g_x86_insn = 0x00517487u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051748Cu); ESP_REC(0x00517487u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517483(X86Guest *g) { f_00517483_enter(g, 0x00517483u); }

void f_0051748E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051748Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051748Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -88 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517491u, g->r[4]);
    g_x86_insn = 0x00517492u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517497u); ESP_REC(0x00517492u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051748E(X86Guest *g) { f_0051748E_enter(g, 0x0051748Eu); }

void f_00517499_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517499u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517499u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -88 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051749Cu, g->r[4]);
    g_x86_insn = 0x0051749Du;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005174A2u); ESP_REC(0x0051749Du, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517499(X86Guest *g) { f_00517499_enter(g, 0x00517499u); }

void f_005174A4_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005174A4u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005174A4u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -88 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005174A7u, g->r[4]);
    g_x86_insn = 0x005174A8u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005174ADu); ESP_REC(0x005174A8u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005174A4(X86Guest *g) { f_005174A4_enter(g, 0x005174A4u); }

void f_005174AF_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005174AFu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005174AFu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -88 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005174B2u, g->r[4]);
    g_x86_insn = 0x005174B3u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005174B8u); ESP_REC(0x005174B3u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005174AF(X86Guest *g) { f_005174AF_enter(g, 0x005174AFu); }

void f_005174BA_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005174BAu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005174BAu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005174BAu) return;
    }
    g->r[1] = (uint32_t)(-72 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005174BA(X86Guest *g) { f_005174BA_enter(g, 0x005174BAu); }

void f_005174C2_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005174C2u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005174C2u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -84 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005174C5u, g->r[4]);
    g_x86_insn = 0x005174C6u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005174CBu); ESP_REC(0x005174C6u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005174C2(X86Guest *g) { f_005174C2_enter(g, 0x005174C2u); }

void f_005174CD_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005174CDu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005174CDu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -84 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005174D0u, g->r[4]);
    g_x86_insn = 0x005174D1u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005174D6u); ESP_REC(0x005174D1u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005174CD(X86Guest *g) { f_005174CD_enter(g, 0x005174CDu); }

void f_005174D8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005174D8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005174D8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -84 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005174DBu, g->r[4]);
    g_x86_insn = 0x005174DCu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005174E1u); ESP_REC(0x005174DCu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005174D8(X86Guest *g) { f_005174D8_enter(g, 0x005174D8u); }

void f_005174E3_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005174E3u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005174E3u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -84 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005174E6u, g->r[4]);
    g_x86_insn = 0x005174E7u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005174ECu); ESP_REC(0x005174E7u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005174E3(X86Guest *g) { f_005174E3_enter(g, 0x005174E3u); }

void f_005174EE_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005174EEu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005174EEu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -84 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005174F1u, g->r[4]);
    g_x86_insn = 0x005174F2u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005174F7u); ESP_REC(0x005174F2u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005174EE(X86Guest *g) { f_005174EE_enter(g, 0x005174EEu); }

void f_005174F9_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005174F9u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005174F9u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -84 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005174FCu, g->r[4]);
    g_x86_insn = 0x005174FDu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517502u); ESP_REC(0x005174FDu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005174F9(X86Guest *g) { f_005174F9_enter(g, 0x005174F9u); }

void f_00517504_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517504u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517504u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -84 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517507u, g->r[4]);
    g_x86_insn = 0x00517508u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051750Du); ESP_REC(0x00517508u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517504(X86Guest *g) { f_00517504_enter(g, 0x00517504u); }

void f_0051750F_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051750Fu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051750Fu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -84 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517512u, g->r[4]);
    g_x86_insn = 0x00517513u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517518u); ESP_REC(0x00517513u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051750F(X86Guest *g) { f_0051750F_enter(g, 0x0051750Fu); }

void f_0051751A_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051751Au;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051751Au;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -84 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051751Du, g->r[4]);
    g_x86_insn = 0x0051751Eu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517523u); ESP_REC(0x0051751Eu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051751A(X86Guest *g) { f_0051751A_enter(g, 0x0051751Au); }

void f_00517525_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517525u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517525u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -84 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517528u, g->r[4]);
    g_x86_insn = 0x00517529u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051752Eu); ESP_REC(0x00517529u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517525(X86Guest *g) { f_00517525_enter(g, 0x00517525u); }

void f_00517530_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517530u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517530u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -84 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517533u, g->r[4]);
    g_x86_insn = 0x00517534u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517539u); ESP_REC(0x00517534u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517530(X86Guest *g) { f_00517530_enter(g, 0x00517530u); }

void f_0051753B_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051753Bu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051753Bu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -84 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051753Eu, g->r[4]);
    g_x86_insn = 0x0051753Fu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517544u); ESP_REC(0x0051753Fu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051753B(X86Guest *g) { f_0051753B_enter(g, 0x0051753Bu); }

void f_00517546_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517546u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517546u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -84 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517549u, g->r[4]);
    g_x86_insn = 0x0051754Au;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051754Fu); ESP_REC(0x0051754Au, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517546(X86Guest *g) { f_00517546_enter(g, 0x00517546u); }

void f_00517551_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517551u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517551u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -84 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517554u, g->r[4]);
    g_x86_insn = 0x00517555u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051755Au); ESP_REC(0x00517555u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517551(X86Guest *g) { f_00517551_enter(g, 0x00517551u); }

void f_0051755C_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051755Cu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051755Cu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -84 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051755Fu, g->r[4]);
    g_x86_insn = 0x00517560u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517565u); ESP_REC(0x00517560u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051755C(X86Guest *g) { f_0051755C_enter(g, 0x0051755Cu); }

void f_00517590_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517590u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517590u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d8c00u, &&L_004d8c00 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517590u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004d8c00;
L_004d8c00: x86_call(g, 0x4d8c00u); return;
}

void f_00517590(X86Guest *g) { f_00517590_enter(g, 0x00517590u); }

void f_00517598_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517598u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517598u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051759Bu, g->r[4]);
    g_x86_insn = 0x0051759Cu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005175A1u); ESP_REC(0x0051759Cu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517598(X86Guest *g) { f_00517598_enter(g, 0x00517598u); }

void f_005175C0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005175C0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005175C0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d7c70u, &&L_004d7c70 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005175C0u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004d7c70;
L_004d7c70: x86_call(g, 0x4d7c70u); return;
}

void f_005175C0(X86Guest *g) { f_005175C0_enter(g, 0x005175C0u); }

void f_005175C8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005175C8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005175C8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005175CBu, g->r[4]);
    g_x86_insn = 0x005175CCu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005175D1u); ESP_REC(0x005175CCu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005175C8(X86Guest *g) { f_005175C8_enter(g, 0x005175C8u); }

void f_005175D3_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005175D3u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005175D3u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005175D6u, g->r[4]);
    g_x86_insn = 0x005175D7u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005175DCu); ESP_REC(0x005175D7u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005175D3(X86Guest *g) { f_005175D3_enter(g, 0x005175D3u); }

void f_005175DE_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005175DEu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005175DEu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005175E1u, g->r[4]);
    g_x86_insn = 0x005175E2u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005175E7u); ESP_REC(0x005175E2u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005175DE(X86Guest *g) { f_005175DE_enter(g, 0x005175DEu); }

void f_005175E9_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005175E9u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005175E9u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005175ECu, g->r[4]);
    g_x86_insn = 0x005175EDu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005175F2u); ESP_REC(0x005175EDu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005175E9(X86Guest *g) { f_005175E9_enter(g, 0x005175E9u); }

void f_005175F4_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005175F4u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005175F4u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005175F7u, g->r[4]);
    g_x86_insn = 0x005175F8u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005175FDu); ESP_REC(0x005175F8u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005175F4(X86Guest *g) { f_005175F4_enter(g, 0x005175F4u); }

void f_005175FF_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005175FFu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005175FFu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517602u, g->r[4]);
    g_x86_insn = 0x00517603u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517608u); ESP_REC(0x00517603u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005175FF(X86Guest *g) { f_005175FF_enter(g, 0x005175FFu); }

void f_0051760A_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051760Au;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051760Au;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051760Du, g->r[4]);
    g_x86_insn = 0x0051760Eu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517613u); ESP_REC(0x0051760Eu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051760A(X86Guest *g) { f_0051760A_enter(g, 0x0051760Au); }

void f_00517615_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517615u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517615u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517618u, g->r[4]);
    g_x86_insn = 0x00517619u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051761Eu); ESP_REC(0x00517619u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517615(X86Guest *g) { f_00517615_enter(g, 0x00517615u); }

void f_00517620_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517620u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517620u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517623u, g->r[4]);
    g_x86_insn = 0x00517624u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517629u); ESP_REC(0x00517624u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517620(X86Guest *g) { f_00517620_enter(g, 0x00517620u); }

void f_0051762B_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051762Bu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051762Bu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051762Eu, g->r[4]);
    g_x86_insn = 0x0051762Fu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517634u); ESP_REC(0x0051762Fu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051762B(X86Guest *g) { f_0051762B_enter(g, 0x0051762Bu); }

void f_00517636_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517636u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517636u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517639u, g->r[4]);
    g_x86_insn = 0x0051763Au;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051763Fu); ESP_REC(0x0051763Au, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517636(X86Guest *g) { f_00517636_enter(g, 0x00517636u); }

void f_00517641_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517641u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517641u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517644u, g->r[4]);
    g_x86_insn = 0x00517645u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051764Au); ESP_REC(0x00517645u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517641(X86Guest *g) { f_00517641_enter(g, 0x00517641u); }

void f_0051764C_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051764Cu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051764Cu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051764Fu, g->r[4]);
    g_x86_insn = 0x00517650u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517655u); ESP_REC(0x00517650u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051764C(X86Guest *g) { f_0051764C_enter(g, 0x0051764Cu); }

void f_00517657_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517657u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517657u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051765Au, g->r[4]);
    g_x86_insn = 0x0051765Bu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517660u); ESP_REC(0x0051765Bu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517657(X86Guest *g) { f_00517657_enter(g, 0x00517657u); }

void f_00517662_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517662u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517662u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517665u, g->r[4]);
    g_x86_insn = 0x00517666u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051766Bu); ESP_REC(0x00517666u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517662(X86Guest *g) { f_00517662_enter(g, 0x00517662u); }

void f_0051766D_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051766Du;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051766Du;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517670u, g->r[4]);
    g_x86_insn = 0x00517671u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517676u); ESP_REC(0x00517671u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051766D(X86Guest *g) { f_0051766D_enter(g, 0x0051766Du); }

void f_00517678_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517678u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517678u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051767Bu, g->r[4]);
    g_x86_insn = 0x0051767Cu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517681u); ESP_REC(0x0051767Cu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517678(X86Guest *g) { f_00517678_enter(g, 0x00517678u); }

void f_00517683_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517683u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517683u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517686u, g->r[4]);
    g_x86_insn = 0x00517687u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051768Cu); ESP_REC(0x00517687u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517683(X86Guest *g) { f_00517683_enter(g, 0x00517683u); }

void f_0051768E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051768Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051768Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517691u, g->r[4]);
    g_x86_insn = 0x00517692u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517697u); ESP_REC(0x00517692u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051768E(X86Guest *g) { f_0051768E_enter(g, 0x0051768Eu); }

void f_00517699_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517699u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517699u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051769Cu, g->r[4]);
    g_x86_insn = 0x0051769Du;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005176A2u); ESP_REC(0x0051769Du, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517699(X86Guest *g) { f_00517699_enter(g, 0x00517699u); }

void f_005176A4_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005176A4u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005176A4u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005176A7u, g->r[4]);
    g_x86_insn = 0x005176A8u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005176ADu); ESP_REC(0x005176A8u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005176A4(X86Guest *g) { f_005176A4_enter(g, 0x005176A4u); }

void f_005176AF_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005176AFu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005176AFu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005176B2u, g->r[4]);
    g_x86_insn = 0x005176B3u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005176B8u); ESP_REC(0x005176B3u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005176AF(X86Guest *g) { f_005176AF_enter(g, 0x005176AFu); }

void f_005176BA_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005176BAu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005176BAu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005176BDu, g->r[4]);
    g_x86_insn = 0x005176BEu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005176C3u); ESP_REC(0x005176BEu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005176BA(X86Guest *g) { f_005176BA_enter(g, 0x005176BAu); }

void f_005176C5_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005176C5u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005176C5u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005176C8u, g->r[4]);
    g_x86_insn = 0x005176C9u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005176CEu); ESP_REC(0x005176C9u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005176C5(X86Guest *g) { f_005176C5_enter(g, 0x005176C5u); }

void f_005176D0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005176D0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005176D0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005176D3u, g->r[4]);
    g_x86_insn = 0x005176D4u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005176D9u); ESP_REC(0x005176D4u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005176D0(X86Guest *g) { f_005176D0_enter(g, 0x005176D0u); }

void f_005176DB_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005176DBu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005176DBu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005176DEu, g->r[4]);
    g_x86_insn = 0x005176DFu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005176E4u); ESP_REC(0x005176DFu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005176DB(X86Guest *g) { f_005176DB_enter(g, 0x005176DBu); }

void f_005176E6_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005176E6u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005176E6u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005176E9u, g->r[4]);
    g_x86_insn = 0x005176EAu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005176EFu); ESP_REC(0x005176EAu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005176E6(X86Guest *g) { f_005176E6_enter(g, 0x005176E6u); }

void f_005176F1_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005176F1u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005176F1u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005176F4u, g->r[4]);
    g_x86_insn = 0x005176F5u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005176FAu); ESP_REC(0x005176F5u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005176F1(X86Guest *g) { f_005176F1_enter(g, 0x005176F1u); }

void f_005176FC_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005176FCu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005176FCu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005176FFu, g->r[4]);
    g_x86_insn = 0x00517700u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517705u); ESP_REC(0x00517700u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005176FC(X86Guest *g) { f_005176FC_enter(g, 0x005176FCu); }

void f_00517707_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517707u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517707u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051770Au, g->r[4]);
    g_x86_insn = 0x0051770Bu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517710u); ESP_REC(0x0051770Bu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517707(X86Guest *g) { f_00517707_enter(g, 0x00517707u); }

void f_00517712_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517712u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517712u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517715u, g->r[4]);
    g_x86_insn = 0x00517716u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051771Bu); ESP_REC(0x00517716u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517712(X86Guest *g) { f_00517712_enter(g, 0x00517712u); }

void f_0051771D_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051771Du;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051771Du;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517720u, g->r[4]);
    g_x86_insn = 0x00517721u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517726u); ESP_REC(0x00517721u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051771D(X86Guest *g) { f_0051771D_enter(g, 0x0051771Du); }

void f_00517728_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517728u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517728u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051772Bu, g->r[4]);
    g_x86_insn = 0x0051772Cu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517731u); ESP_REC(0x0051772Cu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517728(X86Guest *g) { f_00517728_enter(g, 0x00517728u); }

void f_00517733_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517733u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517733u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517736u, g->r[4]);
    g_x86_insn = 0x00517737u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051773Cu); ESP_REC(0x00517737u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517733(X86Guest *g) { f_00517733_enter(g, 0x00517733u); }

void f_0051773E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051773Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051773Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517741u, g->r[4]);
    g_x86_insn = 0x00517742u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517747u); ESP_REC(0x00517742u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051773E(X86Guest *g) { f_0051773E_enter(g, 0x0051773Eu); }

void f_00517749_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517749u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517749u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051774Cu, g->r[4]);
    g_x86_insn = 0x0051774Du;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517752u); ESP_REC(0x0051774Du, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517749(X86Guest *g) { f_00517749_enter(g, 0x00517749u); }

void f_00517754_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517754u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517754u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517757u, g->r[4]);
    g_x86_insn = 0x00517758u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051775Du); ESP_REC(0x00517758u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517754(X86Guest *g) { f_00517754_enter(g, 0x00517754u); }

void f_0051775F_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051775Fu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051775Fu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517762u, g->r[4]);
    g_x86_insn = 0x00517763u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517768u); ESP_REC(0x00517763u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051775F(X86Guest *g) { f_0051775F_enter(g, 0x0051775Fu); }

void f_0051776A_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051776Au;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051776Au;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051776Du, g->r[4]);
    g_x86_insn = 0x0051776Eu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517773u); ESP_REC(0x0051776Eu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051776A(X86Guest *g) { f_0051776A_enter(g, 0x0051776Au); }

void f_00517775_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517775u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517775u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517778u, g->r[4]);
    g_x86_insn = 0x00517779u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051777Eu); ESP_REC(0x00517779u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517775(X86Guest *g) { f_00517775_enter(g, 0x00517775u); }

void f_00517780_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517780u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517780u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517783u, g->r[4]);
    g_x86_insn = 0x00517784u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517789u); ESP_REC(0x00517784u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517780(X86Guest *g) { f_00517780_enter(g, 0x00517780u); }

void f_0051778B_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051778Bu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051778Bu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051778Eu, g->r[4]);
    g_x86_insn = 0x0051778Fu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517794u); ESP_REC(0x0051778Fu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051778B(X86Guest *g) { f_0051778B_enter(g, 0x0051778Bu); }

void f_00517796_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517796u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517796u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517799u, g->r[4]);
    g_x86_insn = 0x0051779Au;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051779Fu); ESP_REC(0x0051779Au, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517796(X86Guest *g) { f_00517796_enter(g, 0x00517796u); }

void f_005177A1_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005177A1u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005177A1u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005177A4u, g->r[4]);
    g_x86_insn = 0x005177A5u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005177AAu); ESP_REC(0x005177A5u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005177A1(X86Guest *g) { f_005177A1_enter(g, 0x005177A1u); }

void f_005177AC_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005177ACu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005177ACu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005177AFu, g->r[4]);
    g_x86_insn = 0x005177B0u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005177B5u); ESP_REC(0x005177B0u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005177AC(X86Guest *g) { f_005177AC_enter(g, 0x005177ACu); }

void f_005177B7_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005177B7u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005177B7u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005177BAu, g->r[4]);
    g_x86_insn = 0x005177BBu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005177C0u); ESP_REC(0x005177BBu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005177B7(X86Guest *g) { f_005177B7_enter(g, 0x005177B7u); }

void f_005177C2_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005177C2u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005177C2u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005177C5u, g->r[4]);
    g_x86_insn = 0x005177C6u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005177CBu); ESP_REC(0x005177C6u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005177C2(X86Guest *g) { f_005177C2_enter(g, 0x005177C2u); }

void f_005177CD_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005177CDu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005177CDu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005177D0u, g->r[4]);
    g_x86_insn = 0x005177D1u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005177D6u); ESP_REC(0x005177D1u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005177CD(X86Guest *g) { f_005177CD_enter(g, 0x005177CDu); }

void f_005177D8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005177D8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005177D8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005177DBu, g->r[4]);
    g_x86_insn = 0x005177DCu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005177E1u); ESP_REC(0x005177DCu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005177D8(X86Guest *g) { f_005177D8_enter(g, 0x005177D8u); }

void f_005177E3_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005177E3u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005177E3u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005177E6u, g->r[4]);
    g_x86_insn = 0x005177E7u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005177ECu); ESP_REC(0x005177E7u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005177E3(X86Guest *g) { f_005177E3_enter(g, 0x005177E3u); }

void f_005177EE_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005177EEu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005177EEu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005177F1u, g->r[4]);
    g_x86_insn = 0x005177F2u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005177F7u); ESP_REC(0x005177F2u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005177EE(X86Guest *g) { f_005177EE_enter(g, 0x005177EEu); }

void f_005177F9_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005177F9u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005177F9u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005177FCu, g->r[4]);
    g_x86_insn = 0x005177FDu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517802u); ESP_REC(0x005177FDu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005177F9(X86Guest *g) { f_005177F9_enter(g, 0x005177F9u); }

void f_00517804_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517804u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517804u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517807u, g->r[4]);
    g_x86_insn = 0x00517808u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051780Du); ESP_REC(0x00517808u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517804(X86Guest *g) { f_00517804_enter(g, 0x00517804u); }

void f_0051780F_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051780Fu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051780Fu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517812u, g->r[4]);
    g_x86_insn = 0x00517813u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517818u); ESP_REC(0x00517813u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051780F(X86Guest *g) { f_0051780F_enter(g, 0x0051780Fu); }

void f_0051781A_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051781Au;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051781Au;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051781Du, g->r[4]);
    g_x86_insn = 0x0051781Eu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517823u); ESP_REC(0x0051781Eu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051781A(X86Guest *g) { f_0051781A_enter(g, 0x0051781Au); }

void f_00517825_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517825u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517825u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517828u, g->r[4]);
    g_x86_insn = 0x00517829u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051782Eu); ESP_REC(0x00517829u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517825(X86Guest *g) { f_00517825_enter(g, 0x00517825u); }

void f_00517850_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517850u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517850u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d7c70u, &&L_004d7c70 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517850u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004d7c70;
L_004d7c70: x86_call(g, 0x4d7c70u); return;
}

void f_00517850(X86Guest *g) { f_00517850_enter(g, 0x00517850u); }

void f_00517858_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517858u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517858u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051785Bu, g->r[4]);
    g_x86_insn = 0x0051785Cu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517861u); ESP_REC(0x0051785Cu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517858(X86Guest *g) { f_00517858_enter(g, 0x00517858u); }

void f_00517863_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517863u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517863u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517866u, g->r[4]);
    g_x86_insn = 0x00517867u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051786Cu); ESP_REC(0x00517867u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517863(X86Guest *g) { f_00517863_enter(g, 0x00517863u); }

void f_0051786E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051786Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051786Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517871u, g->r[4]);
    g_x86_insn = 0x00517872u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517877u); ESP_REC(0x00517872u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051786E(X86Guest *g) { f_0051786E_enter(g, 0x0051786Eu); }

void f_00517879_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517879u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517879u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051787Cu, g->r[4]);
    g_x86_insn = 0x0051787Du;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517882u); ESP_REC(0x0051787Du, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517879(X86Guest *g) { f_00517879_enter(g, 0x00517879u); }

void f_00517884_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517884u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517884u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517887u, g->r[4]);
    g_x86_insn = 0x00517888u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051788Du); ESP_REC(0x00517888u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517884(X86Guest *g) { f_00517884_enter(g, 0x00517884u); }

void f_0051788F_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051788Fu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051788Fu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517892u, g->r[4]);
    g_x86_insn = 0x00517893u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517898u); ESP_REC(0x00517893u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051788F(X86Guest *g) { f_0051788F_enter(g, 0x0051788Fu); }

void f_0051789A_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051789Au;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051789Au;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051789Du, g->r[4]);
    g_x86_insn = 0x0051789Eu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005178A3u); ESP_REC(0x0051789Eu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051789A(X86Guest *g) { f_0051789A_enter(g, 0x0051789Au); }

void f_005178A5_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005178A5u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005178A5u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005178A8u, g->r[4]);
    g_x86_insn = 0x005178A9u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005178AEu); ESP_REC(0x005178A9u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005178A5(X86Guest *g) { f_005178A5_enter(g, 0x005178A5u); }

void f_005178B0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005178B0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005178B0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005178B3u, g->r[4]);
    g_x86_insn = 0x005178B4u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005178B9u); ESP_REC(0x005178B4u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005178B0(X86Guest *g) { f_005178B0_enter(g, 0x005178B0u); }

void f_005178BB_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005178BBu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005178BBu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005178BEu, g->r[4]);
    g_x86_insn = 0x005178BFu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005178C4u); ESP_REC(0x005178BFu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005178BB(X86Guest *g) { f_005178BB_enter(g, 0x005178BBu); }

void f_005178C6_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005178C6u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005178C6u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005178C9u, g->r[4]);
    g_x86_insn = 0x005178CAu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005178CFu); ESP_REC(0x005178CAu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005178C6(X86Guest *g) { f_005178C6_enter(g, 0x005178C6u); }

void f_005178D1_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005178D1u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005178D1u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005178D4u, g->r[4]);
    g_x86_insn = 0x005178D5u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005178DAu); ESP_REC(0x005178D5u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005178D1(X86Guest *g) { f_005178D1_enter(g, 0x005178D1u); }

void f_005178DC_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005178DCu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005178DCu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005178DFu, g->r[4]);
    g_x86_insn = 0x005178E0u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005178E5u); ESP_REC(0x005178E0u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005178DC(X86Guest *g) { f_005178DC_enter(g, 0x005178DCu); }

void f_005178E7_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005178E7u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005178E7u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005178EAu, g->r[4]);
    g_x86_insn = 0x005178EBu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005178F0u); ESP_REC(0x005178EBu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005178E7(X86Guest *g) { f_005178E7_enter(g, 0x005178E7u); }

void f_005178F2_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005178F2u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005178F2u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005178F5u, g->r[4]);
    g_x86_insn = 0x005178F6u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005178FBu); ESP_REC(0x005178F6u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005178F2(X86Guest *g) { f_005178F2_enter(g, 0x005178F2u); }

void f_00517920_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517920u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517920u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294966868 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517926u, g->r[4]);
    g_x86_insn = 0x00517927u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051792Cu); ESP_REC(0x00517927u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517920(X86Guest *g) { f_00517920_enter(g, 0x00517920u); }

void f_0051792E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051792Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051792Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004506f0u, &&L_004506f0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x0051792Eu) return;
    }
    g->r[6] = (uint32_t)(4294966872 + _ebp);
    goto L_004506f0;
L_004506f0: x86_call(g, 0x4506f0u); return;
}

void f_0051792E(X86Guest *g) { f_0051792E_enter(g, 0x0051792Eu); }

void f_00517970_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517970u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517970u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d7c70u, &&L_004d7c70 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517970u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004d7c70;
L_004d7c70: x86_call(g, 0x4d7c70u); return;
}

void f_00517970(X86Guest *g) { f_00517970_enter(g, 0x00517970u); }

void f_00517978_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517978u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517978u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051797Bu, g->r[4]);
    g_x86_insn = 0x0051797Cu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517981u); ESP_REC(0x0051797Cu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517978(X86Guest *g) { f_00517978_enter(g, 0x00517978u); }

void f_00517983_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517983u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517983u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517986u, g->r[4]);
    g_x86_insn = 0x00517987u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051798Cu); ESP_REC(0x00517987u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517983(X86Guest *g) { f_00517983_enter(g, 0x00517983u); }

void f_0051798E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051798Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051798Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517991u, g->r[4]);
    g_x86_insn = 0x00517992u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517997u); ESP_REC(0x00517992u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051798E(X86Guest *g) { f_0051798E_enter(g, 0x0051798Eu); }

void f_00517999_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517999u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517999u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051799Cu, g->r[4]);
    g_x86_insn = 0x0051799Du;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005179A2u); ESP_REC(0x0051799Du, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517999(X86Guest *g) { f_00517999_enter(g, 0x00517999u); }

void f_005179A4_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005179A4u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005179A4u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005179A7u, g->r[4]);
    g_x86_insn = 0x005179A8u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005179ADu); ESP_REC(0x005179A8u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005179A4(X86Guest *g) { f_005179A4_enter(g, 0x005179A4u); }

void f_005179AF_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005179AFu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005179AFu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005179B2u, g->r[4]);
    g_x86_insn = 0x005179B3u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005179B8u); ESP_REC(0x005179B3u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005179AF(X86Guest *g) { f_005179AF_enter(g, 0x005179AFu); }

void f_005179BA_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005179BAu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005179BAu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005179BDu, g->r[4]);
    g_x86_insn = 0x005179BEu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005179C3u); ESP_REC(0x005179BEu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005179BA(X86Guest *g) { f_005179BA_enter(g, 0x005179BAu); }

void f_005179C5_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005179C5u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005179C5u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005179C8u, g->r[4]);
    g_x86_insn = 0x005179C9u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005179CEu); ESP_REC(0x005179C9u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005179C5(X86Guest *g) { f_005179C5_enter(g, 0x005179C5u); }

void f_005179D0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005179D0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005179D0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005179D3u, g->r[4]);
    g_x86_insn = 0x005179D4u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005179D9u); ESP_REC(0x005179D4u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005179D0(X86Guest *g) { f_005179D0_enter(g, 0x005179D0u); }

void f_005179DB_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005179DBu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005179DBu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005179DEu, g->r[4]);
    g_x86_insn = 0x005179DFu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005179E4u); ESP_REC(0x005179DFu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005179DB(X86Guest *g) { f_005179DB_enter(g, 0x005179DBu); }

void f_005179E6_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005179E6u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005179E6u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005179E9u, g->r[4]);
    g_x86_insn = 0x005179EAu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005179EFu); ESP_REC(0x005179EAu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005179E6(X86Guest *g) { f_005179E6_enter(g, 0x005179E6u); }

void f_005179F1_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005179F1u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005179F1u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005179F4u, g->r[4]);
    g_x86_insn = 0x005179F5u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005179FAu); ESP_REC(0x005179F5u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005179F1(X86Guest *g) { f_005179F1_enter(g, 0x005179F1u); }

void f_005179FC_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005179FCu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005179FCu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005179FFu, g->r[4]);
    g_x86_insn = 0x00517A00u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517A05u); ESP_REC(0x00517A00u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005179FC(X86Guest *g) { f_005179FC_enter(g, 0x005179FCu); }

void f_00517A07_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517A07u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517A07u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517A0Au, g->r[4]);
    g_x86_insn = 0x00517A0Bu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517A10u); ESP_REC(0x00517A0Bu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517A07(X86Guest *g) { f_00517A07_enter(g, 0x00517A07u); }

void f_00517A12_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517A12u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517A12u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517A15u, g->r[4]);
    g_x86_insn = 0x00517A16u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517A1Bu); ESP_REC(0x00517A16u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517A12(X86Guest *g) { f_00517A12_enter(g, 0x00517A12u); }

void f_00517A1D_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517A1Du;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517A1Du;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517A20u, g->r[4]);
    g_x86_insn = 0x00517A21u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517A26u); ESP_REC(0x00517A21u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517A1D(X86Guest *g) { f_00517A1D_enter(g, 0x00517A1Du); }

void f_00517A28_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517A28u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517A28u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517A2Bu, g->r[4]);
    g_x86_insn = 0x00517A2Cu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517A31u); ESP_REC(0x00517A2Cu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517A28(X86Guest *g) { f_00517A28_enter(g, 0x00517A28u); }

void f_00517A50_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517A50u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517A50u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d5ef0u, &&L_004d5ef0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517A50u) return;
    }
    goto L_004d5ef0;
L_004d5ef0: x86_call(g, 0x4d5ef0u); return;
}

void f_00517A50(X86Guest *g) { f_00517A50_enter(g, 0x00517A50u); }

void f_00517A70_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517A70u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517A70u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294966988 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517A76u, g->r[4]);
    g_x86_insn = 0x00517A77u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517A7Cu); ESP_REC(0x00517A77u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517A70(X86Guest *g) { f_00517A70_enter(g, 0x00517A70u); }

void f_00517A7E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517A7Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517A7Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517A7Eu) return;
    }
    g->r[1] = (uint32_t)(4294966992 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00517A7E(X86Guest *g) { f_00517A7E_enter(g, 0x00517A7Eu); }

void f_00517AC0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517AC0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517AC0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517AC0u) return;
    }
    g->r[1] = (uint32_t)(-48 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00517AC0(X86Guest *g) { f_00517AC0_enter(g, 0x00517AC0u); }

void f_00517AC8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517AC8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517AC8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00517ae0u, &&L_00517ae0 },
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517AC8u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, -72 + _ebp));
    { uint32_t _t = g->r[0]; op_logic_sz(g, &_t, 0x1u, 4, 0); g->r[0] = (uint32_t)(_t); }
    if (cc_e(g)) goto L_00517ae0;
    { uint32_t _t = RD32(g, -72 + _ebp); op_logic_sz(g, &_t, 0xFFFFFFFEu, 4, 0); WR32(g, -72 + _ebp, (uint32_t)(_t)); }
    g->r[1] = (uint32_t)(RD32(g, -52 + _ebp));
    goto L_00407850;
L_00517ae0: ;
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00517AC8(X86Guest *g) { f_00517AC8_enter(g, 0x00517AC8u); }

void f_00517B10_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517B10u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517B10u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00432950u, &&L_00432950 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517B10u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_00432950;
L_00432950: x86_call(g, 0x432950u); return;
}

void f_00517B10(X86Guest *g) { f_00517B10_enter(g, 0x00517B10u); }

void f_00517B18_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517B18u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517B18u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00490940u, &&L_00490940 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517B18u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x68u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_00490940;
L_00490940: x86_call(g, 0x490940u); return;
}

void f_00517B18(X86Guest *g) { f_00517B18_enter(g, 0x00517B18u); }

void f_00517B23_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517B23u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517B23u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x84u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517B2Bu, g->r[4]);
    g_x86_insn = 0x00517B2Cu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517B31u); ESP_REC(0x00517B2Cu, g->r[4]); x86_call(g, 0x0048fc40); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00517B23(X86Guest *g) { f_00517B23_enter(g, 0x00517B23u); }

void f_00517B50_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517B50u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517B50u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00432950u, &&L_00432950 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517B50u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -16 + _ebp));
    goto L_00432950;
L_00432950: x86_call(g, 0x432950u); return;
}

void f_00517B50(X86Guest *g) { f_00517B50_enter(g, 0x00517B50u); }

void f_00517B58_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517B58u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517B58u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00490940u, &&L_00490940 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517B58u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -16 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x68u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_00490940;
L_00490940: x86_call(g, 0x490940u); return;
}

void f_00517B58(X86Guest *g) { f_00517B58_enter(g, 0x00517B58u); }

void f_00517B80_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517B80u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517B80u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d7c70u, &&L_004d7c70 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517B80u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -48 + _ebp));
    goto L_004d7c70;
L_004d7c70: x86_call(g, 0x4d7c70u); return;
}

void f_00517B80(X86Guest *g) { f_00517B80_enter(g, 0x00517B80u); }

void f_00517B88_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517B88u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517B88u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0042b9c0u, &&L_0042b9c0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517B88u) return;
    }
    g->r[6] = (uint32_t)(RD32(g, -48 + _ebp));
    { uint32_t _t = g->r[6]; op_add_sz(g, &_t, 0xCCu, 4); g->r[6] = (uint32_t)(_t); }
    goto L_0042b9c0;
L_0042b9c0: x86_call(g, 0x42b9c0u); return;
}

void f_00517B88(X86Guest *g) { f_00517B88_enter(g, 0x00517B88u); }

void f_00517B96_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517B96u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517B96u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517B99u, g->r[4]);
    g_x86_insn = 0x00517B9Au;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517B9Fu); ESP_REC(0x00517B9Au, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517B96(X86Guest *g) { f_00517B96_enter(g, 0x00517B96u); }

void f_00517BA1_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517BA1u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517BA1u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517BA4u, g->r[4]);
    g_x86_insn = 0x00517BA5u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517BAAu); ESP_REC(0x00517BA5u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517BA1(X86Guest *g) { f_00517BA1_enter(g, 0x00517BA1u); }

void f_00517BAC_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517BACu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517BACu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517BAFu, g->r[4]);
    g_x86_insn = 0x00517BB0u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517BB5u); ESP_REC(0x00517BB0u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517BAC(X86Guest *g) { f_00517BAC_enter(g, 0x00517BACu); }

void f_00517BB7_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517BB7u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517BB7u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517BBAu, g->r[4]);
    g_x86_insn = 0x00517BBBu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517BC0u); ESP_REC(0x00517BBBu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517BB7(X86Guest *g) { f_00517BB7_enter(g, 0x00517BB7u); }

void f_00517BC2_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517BC2u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517BC2u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517BC5u, g->r[4]);
    g_x86_insn = 0x00517BC6u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517BCBu); ESP_REC(0x00517BC6u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517BC2(X86Guest *g) { f_00517BC2_enter(g, 0x00517BC2u); }

void f_00517BCD_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517BCDu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517BCDu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517BD0u, g->r[4]);
    g_x86_insn = 0x00517BD1u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517BD6u); ESP_REC(0x00517BD1u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517BCD(X86Guest *g) { f_00517BCD_enter(g, 0x00517BCDu); }

void f_00517BD8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517BD8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517BD8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517BDBu, g->r[4]);
    g_x86_insn = 0x00517BDCu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517BE1u); ESP_REC(0x00517BDCu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517BD8(X86Guest *g) { f_00517BD8_enter(g, 0x00517BD8u); }

void f_00517BE3_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517BE3u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517BE3u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517BE6u, g->r[4]);
    g_x86_insn = 0x00517BE7u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517BECu); ESP_REC(0x00517BE7u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517BE3(X86Guest *g) { f_00517BE3_enter(g, 0x00517BE3u); }

void f_00517BEE_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517BEEu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517BEEu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517BF1u, g->r[4]);
    g_x86_insn = 0x00517BF2u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517BF7u); ESP_REC(0x00517BF2u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517BEE(X86Guest *g) { f_00517BEE_enter(g, 0x00517BEEu); }

void f_00517BF9_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517BF9u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517BF9u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517BFCu, g->r[4]);
    g_x86_insn = 0x00517BFDu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517C02u); ESP_REC(0x00517BFDu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517BF9(X86Guest *g) { f_00517BF9_enter(g, 0x00517BF9u); }

void f_00517C04_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517C04u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517C04u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517C07u, g->r[4]);
    g_x86_insn = 0x00517C08u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517C0Du); ESP_REC(0x00517C08u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517C04(X86Guest *g) { f_00517C04_enter(g, 0x00517C04u); }

void f_00517C0F_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517C0Fu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517C0Fu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517C12u, g->r[4]);
    g_x86_insn = 0x00517C13u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517C18u); ESP_REC(0x00517C13u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517C0F(X86Guest *g) { f_00517C0F_enter(g, 0x00517C0Fu); }

void f_00517C1A_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517C1Au;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517C1Au;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517C1Du, g->r[4]);
    g_x86_insn = 0x00517C1Eu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517C23u); ESP_REC(0x00517C1Eu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517C1A(X86Guest *g) { f_00517C1A_enter(g, 0x00517C1Au); }

void f_00517C25_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517C25u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517C25u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517C28u, g->r[4]);
    g_x86_insn = 0x00517C29u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517C2Eu); ESP_REC(0x00517C29u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517C25(X86Guest *g) { f_00517C25_enter(g, 0x00517C25u); }

void f_00517C30_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517C30u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517C30u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517C33u, g->r[4]);
    g_x86_insn = 0x00517C34u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517C39u); ESP_REC(0x00517C34u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517C30(X86Guest *g) { f_00517C30_enter(g, 0x00517C30u); }

void f_00517C3B_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517C3Bu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517C3Bu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517C3Eu, g->r[4]);
    g_x86_insn = 0x00517C3Fu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517C44u); ESP_REC(0x00517C3Fu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517C3B(X86Guest *g) { f_00517C3B_enter(g, 0x00517C3Bu); }

void f_00517C46_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517C46u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517C46u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517C49u, g->r[4]);
    g_x86_insn = 0x00517C4Au;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517C4Fu); ESP_REC(0x00517C4Au, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517C46(X86Guest *g) { f_00517C46_enter(g, 0x00517C46u); }

void f_00517C51_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517C51u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517C51u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517C54u, g->r[4]);
    g_x86_insn = 0x00517C55u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517C5Au); ESP_REC(0x00517C55u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517C51(X86Guest *g) { f_00517C51_enter(g, 0x00517C51u); }

void f_00517C5C_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517C5Cu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517C5Cu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517C5Fu, g->r[4]);
    g_x86_insn = 0x00517C60u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517C65u); ESP_REC(0x00517C60u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517C5C(X86Guest *g) { f_00517C5C_enter(g, 0x00517C5Cu); }

void f_00517C67_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517C67u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517C67u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517C6Au, g->r[4]);
    g_x86_insn = 0x00517C6Bu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517C70u); ESP_REC(0x00517C6Bu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517C67(X86Guest *g) { f_00517C67_enter(g, 0x00517C67u); }

void f_00517C72_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517C72u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517C72u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517C75u, g->r[4]);
    g_x86_insn = 0x00517C76u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517C7Bu); ESP_REC(0x00517C76u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517C72(X86Guest *g) { f_00517C72_enter(g, 0x00517C72u); }

void f_00517C7D_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517C7Du;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517C7Du;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517C80u, g->r[4]);
    g_x86_insn = 0x00517C81u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517C86u); ESP_REC(0x00517C81u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517C7D(X86Guest *g) { f_00517C7D_enter(g, 0x00517C7Du); }

void f_00517C88_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517C88u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517C88u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517C8Bu, g->r[4]);
    g_x86_insn = 0x00517C8Cu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517C91u); ESP_REC(0x00517C8Cu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517C88(X86Guest *g) { f_00517C88_enter(g, 0x00517C88u); }

void f_00517C93_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517C93u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517C93u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517C96u, g->r[4]);
    g_x86_insn = 0x00517C97u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517C9Cu); ESP_REC(0x00517C97u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517C93(X86Guest *g) { f_00517C93_enter(g, 0x00517C93u); }

void f_00517C9E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517C9Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517C9Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517CA1u, g->r[4]);
    g_x86_insn = 0x00517CA2u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517CA7u); ESP_REC(0x00517CA2u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517C9E(X86Guest *g) { f_00517C9E_enter(g, 0x00517C9Eu); }

void f_00517CA9_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517CA9u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517CA9u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517CACu, g->r[4]);
    g_x86_insn = 0x00517CADu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517CB2u); ESP_REC(0x00517CADu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517CA9(X86Guest *g) { f_00517CA9_enter(g, 0x00517CA9u); }

void f_00517CB4_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517CB4u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517CB4u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517CB7u, g->r[4]);
    g_x86_insn = 0x00517CB8u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517CBDu); ESP_REC(0x00517CB8u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517CB4(X86Guest *g) { f_00517CB4_enter(g, 0x00517CB4u); }

void f_00517CBF_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517CBFu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517CBFu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517CC2u, g->r[4]);
    g_x86_insn = 0x00517CC3u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517CC8u); ESP_REC(0x00517CC3u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517CBF(X86Guest *g) { f_00517CBF_enter(g, 0x00517CBFu); }

void f_00517CCA_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517CCAu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517CCAu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517CCDu, g->r[4]);
    g_x86_insn = 0x00517CCEu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517CD3u); ESP_REC(0x00517CCEu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517CCA(X86Guest *g) { f_00517CCA_enter(g, 0x00517CCAu); }

void f_00517CD5_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517CD5u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517CD5u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517CD8u, g->r[4]);
    g_x86_insn = 0x00517CD9u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517CDEu); ESP_REC(0x00517CD9u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517CD5(X86Guest *g) { f_00517CD5_enter(g, 0x00517CD5u); }

void f_00517CE0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517CE0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517CE0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517CE0u) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00517CE0(X86Guest *g) { f_00517CE0_enter(g, 0x00517CE0u); }

void f_00517CE8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517CE8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517CE8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517CEBu, g->r[4]);
    g_x86_insn = 0x00517CECu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517CF1u); ESP_REC(0x00517CECu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517CE8(X86Guest *g) { f_00517CE8_enter(g, 0x00517CE8u); }

void f_00517CF3_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517CF3u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517CF3u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517CF6u, g->r[4]);
    g_x86_insn = 0x00517CF7u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517CFCu); ESP_REC(0x00517CF7u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517CF3(X86Guest *g) { f_00517CF3_enter(g, 0x00517CF3u); }

void f_00517CFE_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517CFEu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517CFEu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517D01u, g->r[4]);
    g_x86_insn = 0x00517D02u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517D07u); ESP_REC(0x00517D02u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517CFE(X86Guest *g) { f_00517CFE_enter(g, 0x00517CFEu); }

void f_00517D09_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517D09u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517D09u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517D09u) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00517D09(X86Guest *g) { f_00517D09_enter(g, 0x00517D09u); }

void f_00517D11_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517D11u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517D11u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517D14u, g->r[4]);
    g_x86_insn = 0x00517D15u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517D1Au); ESP_REC(0x00517D15u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517D11(X86Guest *g) { f_00517D11_enter(g, 0x00517D11u); }

void f_00517D1C_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517D1Cu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517D1Cu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517D1Fu, g->r[4]);
    g_x86_insn = 0x00517D20u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517D25u); ESP_REC(0x00517D20u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517D1C(X86Guest *g) { f_00517D1C_enter(g, 0x00517D1Cu); }

void f_00517D27_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517D27u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517D27u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517D2Au, g->r[4]);
    g_x86_insn = 0x00517D2Bu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517D30u); ESP_REC(0x00517D2Bu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517D27(X86Guest *g) { f_00517D27_enter(g, 0x00517D27u); }

void f_00517D32_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517D32u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517D32u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00429240u, &&L_00429240 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517D32u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -64 + _ebp));
    goto L_00429240;
L_00429240: x86_call(g, 0x429240u); return;
}

void f_00517D32(X86Guest *g) { f_00517D32_enter(g, 0x00517D32u); }

void f_00517D3A_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517D3Au;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517D3Au;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517D3Du, g->r[4]);
    g_x86_insn = 0x00517D3Eu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517D43u); ESP_REC(0x00517D3Eu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517D3A(X86Guest *g) { f_00517D3A_enter(g, 0x00517D3Au); }

void f_00517D45_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517D45u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517D45u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517D48u, g->r[4]);
    g_x86_insn = 0x00517D49u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517D4Eu); ESP_REC(0x00517D49u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517D45(X86Guest *g) { f_00517D45_enter(g, 0x00517D45u); }

void f_00517D50_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517D50u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517D50u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517D53u, g->r[4]);
    g_x86_insn = 0x00517D54u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517D59u); ESP_REC(0x00517D54u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517D50(X86Guest *g) { f_00517D50_enter(g, 0x00517D50u); }

void f_00517D5B_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517D5Bu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517D5Bu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00429240u, &&L_00429240 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517D5Bu) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -64 + _ebp));
    goto L_00429240;
L_00429240: x86_call(g, 0x429240u); return;
}

void f_00517D5B(X86Guest *g) { f_00517D5B_enter(g, 0x00517D5Bu); }

void f_00517D63_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517D63u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517D63u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517D66u, g->r[4]);
    g_x86_insn = 0x00517D67u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517D6Cu); ESP_REC(0x00517D67u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517D63(X86Guest *g) { f_00517D63_enter(g, 0x00517D63u); }

void f_00517D6E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517D6Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517D6Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517D71u, g->r[4]);
    g_x86_insn = 0x00517D72u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517D77u); ESP_REC(0x00517D72u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517D6E(X86Guest *g) { f_00517D6E_enter(g, 0x00517D6Eu); }

void f_00517D79_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517D79u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517D79u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517D7Cu, g->r[4]);
    g_x86_insn = 0x00517D7Du;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517D82u); ESP_REC(0x00517D7Du, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517D79(X86Guest *g) { f_00517D79_enter(g, 0x00517D79u); }

void f_00517D84_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517D84u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517D84u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517D87u, g->r[4]);
    g_x86_insn = 0x00517D88u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517D8Du); ESP_REC(0x00517D88u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517D84(X86Guest *g) { f_00517D84_enter(g, 0x00517D84u); }

void f_00517D8F_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517D8Fu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517D8Fu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517D92u, g->r[4]);
    g_x86_insn = 0x00517D93u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517D98u); ESP_REC(0x00517D93u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517D8F(X86Guest *g) { f_00517D8F_enter(g, 0x00517D8Fu); }

void f_00517D9A_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517D9Au;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517D9Au;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00429240u, &&L_00429240 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517D9Au) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -64 + _ebp));
    goto L_00429240;
L_00429240: x86_call(g, 0x429240u); return;
}

void f_00517D9A(X86Guest *g) { f_00517D9A_enter(g, 0x00517D9Au); }

void f_00517DA2_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517DA2u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517DA2u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517DA5u, g->r[4]);
    g_x86_insn = 0x00517DA6u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517DABu); ESP_REC(0x00517DA6u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517DA2(X86Guest *g) { f_00517DA2_enter(g, 0x00517DA2u); }

void f_00517DAD_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517DADu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517DADu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517DB0u, g->r[4]);
    g_x86_insn = 0x00517DB1u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517DB6u); ESP_REC(0x00517DB1u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517DAD(X86Guest *g) { f_00517DAD_enter(g, 0x00517DADu); }

void f_00517DB8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517DB8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517DB8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517DBBu, g->r[4]);
    g_x86_insn = 0x00517DBCu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517DC1u); ESP_REC(0x00517DBCu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517DB8(X86Guest *g) { f_00517DB8_enter(g, 0x00517DB8u); }

void f_00517DC3_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517DC3u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517DC3u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00429240u, &&L_00429240 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517DC3u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -64 + _ebp));
    goto L_00429240;
L_00429240: x86_call(g, 0x429240u); return;
}

void f_00517DC3(X86Guest *g) { f_00517DC3_enter(g, 0x00517DC3u); }

void f_00517DCB_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517DCBu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517DCBu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517DCEu, g->r[4]);
    g_x86_insn = 0x00517DCFu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517DD4u); ESP_REC(0x00517DCFu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517DCB(X86Guest *g) { f_00517DCB_enter(g, 0x00517DCBu); }

void f_00517DD6_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517DD6u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517DD6u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517DD9u, g->r[4]);
    g_x86_insn = 0x00517DDAu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517DDFu); ESP_REC(0x00517DDAu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517DD6(X86Guest *g) { f_00517DD6_enter(g, 0x00517DD6u); }

void f_00517DE1_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517DE1u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517DE1u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517DE4u, g->r[4]);
    g_x86_insn = 0x00517DE5u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517DEAu); ESP_REC(0x00517DE5u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517DE1(X86Guest *g) { f_00517DE1_enter(g, 0x00517DE1u); }

void f_00517DEC_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517DECu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517DECu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00429240u, &&L_00429240 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517DECu) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -64 + _ebp));
    goto L_00429240;
L_00429240: x86_call(g, 0x429240u); return;
}

void f_00517DEC(X86Guest *g) { f_00517DEC_enter(g, 0x00517DECu); }

void f_00517DF4_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517DF4u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517DF4u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517DF7u, g->r[4]);
    g_x86_insn = 0x00517DF8u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517DFDu); ESP_REC(0x00517DF8u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517DF4(X86Guest *g) { f_00517DF4_enter(g, 0x00517DF4u); }

void f_00517DFF_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517DFFu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517DFFu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517E02u, g->r[4]);
    g_x86_insn = 0x00517E03u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517E08u); ESP_REC(0x00517E03u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517DFF(X86Guest *g) { f_00517DFF_enter(g, 0x00517DFFu); }

void f_00517E0A_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517E0Au;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517E0Au;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517E0Du, g->r[4]);
    g_x86_insn = 0x00517E0Eu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517E13u); ESP_REC(0x00517E0Eu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517E0A(X86Guest *g) { f_00517E0A_enter(g, 0x00517E0Au); }

void f_00517E15_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517E15u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517E15u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517E18u, g->r[4]);
    g_x86_insn = 0x00517E19u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517E1Eu); ESP_REC(0x00517E19u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517E15(X86Guest *g) { f_00517E15_enter(g, 0x00517E15u); }

void f_00517E20_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517E20u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517E20u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00429240u, &&L_00429240 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517E20u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -64 + _ebp));
    goto L_00429240;
L_00429240: x86_call(g, 0x429240u); return;
}

void f_00517E20(X86Guest *g) { f_00517E20_enter(g, 0x00517E20u); }

void f_00517E28_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517E28u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517E28u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517E2Bu, g->r[4]);
    g_x86_insn = 0x00517E2Cu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517E31u); ESP_REC(0x00517E2Cu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517E28(X86Guest *g) { f_00517E28_enter(g, 0x00517E28u); }

void f_00517E33_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517E33u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517E33u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517E36u, g->r[4]);
    g_x86_insn = 0x00517E37u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517E3Cu); ESP_REC(0x00517E37u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517E33(X86Guest *g) { f_00517E33_enter(g, 0x00517E33u); }

void f_00517E3E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517E3Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517E3Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517E41u, g->r[4]);
    g_x86_insn = 0x00517E42u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517E47u); ESP_REC(0x00517E42u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517E3E(X86Guest *g) { f_00517E3E_enter(g, 0x00517E3Eu); }

void f_00517E49_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517E49u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517E49u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517E4Cu, g->r[4]);
    g_x86_insn = 0x00517E4Du;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517E52u); ESP_REC(0x00517E4Du, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517E49(X86Guest *g) { f_00517E49_enter(g, 0x00517E49u); }

void f_00517E54_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517E54u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517E54u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517E57u, g->r[4]);
    g_x86_insn = 0x00517E58u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517E5Du); ESP_REC(0x00517E58u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517E54(X86Guest *g) { f_00517E54_enter(g, 0x00517E54u); }

void f_00517E5F_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517E5Fu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517E5Fu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517E62u, g->r[4]);
    g_x86_insn = 0x00517E63u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517E68u); ESP_REC(0x00517E63u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517E5F(X86Guest *g) { f_00517E5F_enter(g, 0x00517E5Fu); }

void f_00517E6A_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517E6Au;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517E6Au;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517E6Du, g->r[4]);
    g_x86_insn = 0x00517E6Eu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517E73u); ESP_REC(0x00517E6Eu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517E6A(X86Guest *g) { f_00517E6A_enter(g, 0x00517E6Au); }

void f_00517E75_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517E75u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517E75u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517E78u, g->r[4]);
    g_x86_insn = 0x00517E79u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517E7Eu); ESP_REC(0x00517E79u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517E75(X86Guest *g) { f_00517E75_enter(g, 0x00517E75u); }

void f_00517E80_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517E80u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517E80u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00429240u, &&L_00429240 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517E80u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -64 + _ebp));
    goto L_00429240;
L_00429240: x86_call(g, 0x429240u); return;
}

void f_00517E80(X86Guest *g) { f_00517E80_enter(g, 0x00517E80u); }

void f_00517E88_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517E88u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517E88u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517E8Bu, g->r[4]);
    g_x86_insn = 0x00517E8Cu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517E91u); ESP_REC(0x00517E8Cu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517E88(X86Guest *g) { f_00517E88_enter(g, 0x00517E88u); }

void f_00517E93_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517E93u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517E93u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517E96u, g->r[4]);
    g_x86_insn = 0x00517E97u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517E9Cu); ESP_REC(0x00517E97u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517E93(X86Guest *g) { f_00517E93_enter(g, 0x00517E93u); }

void f_00517E9E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517E9Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517E9Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517EA1u, g->r[4]);
    g_x86_insn = 0x00517EA2u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517EA7u); ESP_REC(0x00517EA2u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517E9E(X86Guest *g) { f_00517E9E_enter(g, 0x00517E9Eu); }

void f_00517EA9_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517EA9u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517EA9u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -64 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517EACu, g->r[4]);
    g_x86_insn = 0x00517EADu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517EB2u); ESP_REC(0x00517EADu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517EA9(X86Guest *g) { f_00517EA9_enter(g, 0x00517EA9u); }

void f_00517EB4_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517EB4u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517EB4u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00429240u, &&L_00429240 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517EB4u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -64 + _ebp));
    goto L_00429240;
L_00429240: x86_call(g, 0x429240u); return;
}

void f_00517EB4(X86Guest *g) { f_00517EB4_enter(g, 0x00517EB4u); }

void f_00517EBC_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517EBCu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517EBCu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517EBCu) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00517EBC(X86Guest *g) { f_00517EBC_enter(g, 0x00517EBCu); }

void f_00517EC4_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517EC4u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517EC4u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -60 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517EC7u, g->r[4]);
    g_x86_insn = 0x00517EC8u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517ECDu); ESP_REC(0x00517EC8u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517EC4(X86Guest *g) { f_00517EC4_enter(g, 0x00517EC4u); }

void f_00517ECF_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517ECFu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517ECFu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -60 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517ED2u, g->r[4]);
    g_x86_insn = 0x00517ED3u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517ED8u); ESP_REC(0x00517ED3u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517ECF(X86Guest *g) { f_00517ECF_enter(g, 0x00517ECFu); }

void f_00517EDA_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517EDAu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517EDAu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -60 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517EDDu, g->r[4]);
    g_x86_insn = 0x00517EDEu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517EE3u); ESP_REC(0x00517EDEu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517EDA(X86Guest *g) { f_00517EDA_enter(g, 0x00517EDAu); }

void f_00517EE5_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517EE5u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517EE5u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -60 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517EE8u, g->r[4]);
    g_x86_insn = 0x00517EE9u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517EEEu); ESP_REC(0x00517EE9u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517EE5(X86Guest *g) { f_00517EE5_enter(g, 0x00517EE5u); }

void f_00517EF0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517EF0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517EF0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -60 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517EF3u, g->r[4]);
    g_x86_insn = 0x00517EF4u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517EF9u); ESP_REC(0x00517EF4u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517EF0(X86Guest *g) { f_00517EF0_enter(g, 0x00517EF0u); }

void f_00517EFB_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517EFBu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517EFBu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -60 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517EFEu, g->r[4]);
    g_x86_insn = 0x00517EFFu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517F04u); ESP_REC(0x00517EFFu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517EFB(X86Guest *g) { f_00517EFB_enter(g, 0x00517EFBu); }

void f_00517F06_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517F06u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517F06u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -60 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517F09u, g->r[4]);
    g_x86_insn = 0x00517F0Au;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517F0Fu); ESP_REC(0x00517F0Au, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517F06(X86Guest *g) { f_00517F06_enter(g, 0x00517F06u); }

void f_00517F11_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517F11u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517F11u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -60 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517F14u, g->r[4]);
    g_x86_insn = 0x00517F15u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517F1Au); ESP_REC(0x00517F15u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517F11(X86Guest *g) { f_00517F11_enter(g, 0x00517F11u); }

void f_00517F1C_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517F1Cu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517F1Cu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -60 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517F1Fu, g->r[4]);
    g_x86_insn = 0x00517F20u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517F25u); ESP_REC(0x00517F20u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00517F1C(X86Guest *g) { f_00517F1C_enter(g, 0x00517F1Cu); }

void f_00517F50_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517F50u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517F50u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00432950u, &&L_00432950 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517F50u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -16 + _ebp));
    goto L_00432950;
L_00432950: x86_call(g, 0x432950u); return;
}

void f_00517F50(X86Guest *g) { f_00517F50_enter(g, 0x00517F50u); }

void f_00517F58_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517F58u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517F58u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[4] -= 4; WR32(g, g->r[4], 0x4D5EF0u); ESP_REC(0x00517F58u, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0x2u); ESP_REC(0x00517F5Du, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0x10u); ESP_REC(0x00517F5Fu, g->r[4]);
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x14u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517F67u, g->r[4]);
    g_x86_insn = 0x00517F68u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517F6Du); ESP_REC(0x00517F68u, g->r[4]); x86_call(g, 0x004e1c34); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00517F58(X86Guest *g) { f_00517F58_enter(g, 0x00517F58u); }

void f_00517F6E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517F6Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517F6Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x50u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517F74u, g->r[4]);
    g_x86_insn = 0x00517F75u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517F7Au); ESP_REC(0x00517F75u, g->r[4]); x86_call(g, 0x0048fc40); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00517F6E(X86Guest *g) { f_00517F6E_enter(g, 0x00517F6Eu); }

void f_00517F7B_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517F7Bu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517F7Bu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00490940u, &&L_00490940 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517F7Bu) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -16 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x17E8u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_00490940;
L_00490940: x86_call(g, 0x490940u); return;
}

void f_00517F7B(X86Guest *g) { f_00517F7B_enter(g, 0x00517F7Bu); }

void f_00517F89_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517F89u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517F89u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x0043c270u, &&L_0043c270 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517F89u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x17F0u, 4); g->r[0] = (uint32_t)(_t); }
    goto L_0043c270;
L_0043c270: x86_call(g, 0x43c270u); return;
}

void f_00517F89(X86Guest *g) { f_00517F89_enter(g, 0x00517F89u); }

void f_00517FC0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517FC0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517FC0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00432950u, &&L_00432950 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00517FC0u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -16 + _ebp));
    goto L_00432950;
L_00432950: x86_call(g, 0x432950u); return;
}

void f_00517FC0(X86Guest *g) { f_00517FC0_enter(g, 0x00517FC0u); }

void f_00517FC8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00517FC8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00517FC8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[4] -= 4; WR32(g, g->r[4], 0x4D5EF0u); ESP_REC(0x00517FC8u, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0x2u); ESP_REC(0x00517FCDu, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0x10u); ESP_REC(0x00517FCFu, g->r[4]);
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x14u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00517FD7u, g->r[4]);
    g_x86_insn = 0x00517FD8u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00517FDDu); ESP_REC(0x00517FD8u, g->r[4]); x86_call(g, 0x004e1c34); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00517FC8(X86Guest *g) { f_00517FC8_enter(g, 0x00517FC8u); }

void f_00518000_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518000u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518000u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518000u) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518000(X86Guest *g) { f_00518000_enter(g, 0x00518000u); }

void f_00518008_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518008u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518008u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518008u) return;
    }
    g->r[1] = (uint32_t)(-100 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518008(X86Guest *g) { f_00518008_enter(g, 0x00518008u); }

void f_00518010_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518010u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518010u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518010u) return;
    }
    g->r[1] = (uint32_t)(-72 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518010(X86Guest *g) { f_00518010_enter(g, 0x00518010u); }

void f_00518040_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518040u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518040u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d0100u, &&L_004d0100 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518040u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004d0100;
L_004d0100: x86_call(g, 0x4d0100u); return;
}

void f_00518040(X86Guest *g) { f_00518040_enter(g, 0x00518040u); }

void f_00518048_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518048u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518048u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[4] -= 4; WR32(g, g->r[4], 0x4CF7D0u); ESP_REC(0x00518048u, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0x4u); ESP_REC(0x0051804Du, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0xACu); ESP_REC(0x0051804Fu, g->r[4]);
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x48u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051805Au, g->r[4]);
    g_x86_insn = 0x0051805Bu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518060u); ESP_REC(0x0051805Bu, g->r[4]); x86_call(g, 0x004e1c34); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00518048(X86Guest *g) { f_00518048_enter(g, 0x00518048u); }

void f_00518061_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518061u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518061u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004cfc60u, &&L_004cfc60 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518061u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x304u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004cfc60;
L_004cfc60: x86_call(g, 0x4cfc60u); return;
}

void f_00518061(X86Guest *g) { f_00518061_enter(g, 0x00518061u); }

void f_0051806F_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051806Fu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051806Fu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004cedd0u, &&L_004cedd0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x0051806Fu) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x3C4u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004cedd0;
L_004cedd0: x86_call(g, 0x4cedd0u); return;
}

void f_0051806F(X86Guest *g) { f_0051806F_enter(g, 0x0051806Fu); }

void f_0051807D_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051807Du;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051807Du;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518080u, g->r[4]);
    g_x86_insn = 0x00518081u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518086u); ESP_REC(0x00518081u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051807D(X86Guest *g) { f_0051807D_enter(g, 0x0051807Du); }

void f_005180B0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005180B0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005180B0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d0100u, &&L_004d0100 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005180B0u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004d0100;
L_004d0100: x86_call(g, 0x4d0100u); return;
}

void f_005180B0(X86Guest *g) { f_005180B0_enter(g, 0x005180B0u); }

void f_005180B8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005180B8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005180B8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[4] -= 4; WR32(g, g->r[4], 0x4CF7D0u); ESP_REC(0x005180B8u, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0x5u); ESP_REC(0x005180BDu, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0xACu); ESP_REC(0x005180BFu, g->r[4]);
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x48u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005180CAu, g->r[4]);
    g_x86_insn = 0x005180CBu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005180D0u); ESP_REC(0x005180CBu, g->r[4]); x86_call(g, 0x004e1c34); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_005180B8(X86Guest *g) { f_005180B8_enter(g, 0x005180B8u); }

void f_005180D1_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005180D1u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005180D1u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004cfc60u, &&L_004cfc60 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005180D1u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x3C4u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004cfc60;
L_004cfc60: x86_call(g, 0x4cfc60u); return;
}

void f_005180D1(X86Guest *g) { f_005180D1_enter(g, 0x005180D1u); }

void f_005180DF_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005180DFu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005180DFu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004cedd0u, &&L_004cedd0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005180DFu) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x484u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004cedd0;
L_004cedd0: x86_call(g, 0x4cedd0u); return;
}

void f_005180DF(X86Guest *g) { f_005180DF_enter(g, 0x005180DFu); }

void f_005180ED_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005180EDu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005180EDu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005180F0u, g->r[4]);
    g_x86_insn = 0x005180F1u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005180F6u); ESP_REC(0x005180F1u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005180ED(X86Guest *g) { f_005180ED_enter(g, 0x005180EDu); }

void f_00518120_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518120u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518120u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d0100u, &&L_004d0100 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518120u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004d0100;
L_004d0100: x86_call(g, 0x4d0100u); return;
}

void f_00518120(X86Guest *g) { f_00518120_enter(g, 0x00518120u); }

void f_00518128_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518128u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518128u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[4] -= 4; WR32(g, g->r[4], 0x4CF7D0u); ESP_REC(0x00518128u, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0x5u); ESP_REC(0x0051812Du, g->r[4]);
    g->r[4] -= 4; WR32(g, g->r[4], 0xACu); ESP_REC(0x0051812Fu, g->r[4]);
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x48u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051813Au, g->r[4]);
    g_x86_insn = 0x0051813Bu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518140u); ESP_REC(0x0051813Bu, g->r[4]); x86_call(g, 0x004e1c34); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00518128(X86Guest *g) { f_00518128_enter(g, 0x00518128u); }

void f_00518141_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518141u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518141u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004cfc60u, &&L_004cfc60 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518141u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x3B4u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004cfc60;
L_004cfc60: x86_call(g, 0x4cfc60u); return;
}

void f_00518141(X86Guest *g) { f_00518141_enter(g, 0x00518141u); }

void f_0051814F_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051814Fu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051814Fu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004cedd0u, &&L_004cedd0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x0051814Fu) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x474u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004cedd0;
L_004cedd0: x86_call(g, 0x4cedd0u); return;
}

void f_0051814F(X86Guest *g) { f_0051814F_enter(g, 0x0051814Fu); }

void f_0051815D_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051815Du;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051815Du;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518160u, g->r[4]);
    g_x86_insn = 0x00518161u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518166u); ESP_REC(0x00518161u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051815D(X86Guest *g) { f_0051815D_enter(g, 0x0051815Du); }

void f_00518190_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518190u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518190u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d20b0u, &&L_004d20b0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518190u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004d20b0;
L_004d20b0: x86_call(g, 0x4d20b0u); return;
}

void f_00518190(X86Guest *g) { f_00518190_enter(g, 0x00518190u); }

void f_00518198_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518198u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518198u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d1850u, &&L_004d1850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518198u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x510u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004d1850;
L_004d1850: x86_call(g, 0x4d1850u); return;
}

void f_00518198(X86Guest *g) { f_00518198_enter(g, 0x00518198u); }

void f_005181A6_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005181A6u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005181A6u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d1850u, &&L_004d1850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005181A6u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0xA20u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004d1850;
L_004d1850: x86_call(g, 0x4d1850u); return;
}

void f_005181A6(X86Guest *g) { f_005181A6_enter(g, 0x005181A6u); }

void f_005181D0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005181D0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005181D0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d20b0u, &&L_004d20b0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005181D0u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_004d20b0;
L_004d20b0: x86_call(g, 0x4d20b0u); return;
}

void f_005181D0(X86Guest *g) { f_005181D0_enter(g, 0x005181D0u); }

void f_005181D8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005181D8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005181D8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d1850u, &&L_004d1850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005181D8u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x510u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004d1850;
L_004d1850: x86_call(g, 0x4d1850u); return;
}

void f_005181D8(X86Guest *g) { f_005181D8_enter(g, 0x005181D8u); }

void f_005181E6_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005181E6u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005181E6u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d1850u, &&L_004d1850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005181E6u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0xA20u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004d1850;
L_004d1850: x86_call(g, 0x4d1850u); return;
}

void f_005181E6(X86Guest *g) { f_005181E6_enter(g, 0x005181E6u); }

void f_005181F4_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005181F4u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005181F4u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d0ea0u, &&L_004d0ea0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005181F4u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0xF30u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004d0ea0;
L_004d0ea0: x86_call(g, 0x4d0ea0u); return;
}

void f_005181F4(X86Guest *g) { f_005181F4_enter(g, 0x005181F4u); }

void f_00518220_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518220u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518220u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518220u) return;
    }
    g->r[1] = (uint32_t)(-48 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518220(X86Guest *g) { f_00518220_enter(g, 0x00518220u); }

void f_00518228_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518228u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518228u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518228u) return;
    }
    g->r[1] = (uint32_t)(-76 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518228(X86Guest *g) { f_00518228_enter(g, 0x00518228u); }

void f_00518230_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518230u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518230u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518230u) return;
    }
    g->r[1] = (uint32_t)(-76 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518230(X86Guest *g) { f_00518230_enter(g, 0x00518230u); }

void f_00518238_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518238u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518238u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518238u) return;
    }
    g->r[1] = (uint32_t)(-76 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518238(X86Guest *g) { f_00518238_enter(g, 0x00518238u); }

void f_00518240_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518240u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518240u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518240u) return;
    }
    g->r[1] = (uint32_t)(-76 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518240(X86Guest *g) { f_00518240_enter(g, 0x00518240u); }

void f_00518248_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518248u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518248u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518248u) return;
    }
    g->r[1] = (uint32_t)(-76 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518248(X86Guest *g) { f_00518248_enter(g, 0x00518248u); }

void f_00518250_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518250u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518250u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518250u) return;
    }
    g->r[1] = (uint32_t)(-76 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518250(X86Guest *g) { f_00518250_enter(g, 0x00518250u); }

void f_00518258_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518258u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518258u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518258u) return;
    }
    g->r[1] = (uint32_t)(-76 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518258(X86Guest *g) { f_00518258_enter(g, 0x00518258u); }

void f_00518260_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518260u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518260u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518260u) return;
    }
    g->r[1] = (uint32_t)(-76 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518260(X86Guest *g) { f_00518260_enter(g, 0x00518260u); }

void f_00518268_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518268u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518268u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518268u) return;
    }
    g->r[1] = (uint32_t)(-76 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518268(X86Guest *g) { f_00518268_enter(g, 0x00518268u); }

void f_005182A0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005182A0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005182A0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294966952 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005182A6u, g->r[4]);
    g_x86_insn = 0x005182A7u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005182ACu); ESP_REC(0x005182A7u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005182A0(X86Guest *g) { f_005182A0_enter(g, 0x005182A0u); }

void f_005182E0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005182E0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005182E0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294966964 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005182E6u, g->r[4]);
    g_x86_insn = 0x005182E7u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005182ECu); ESP_REC(0x005182E7u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005182E0(X86Guest *g) { f_005182E0_enter(g, 0x005182E0u); }

void f_005182EE_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005182EEu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005182EEu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005182EEu) return;
    }
    g->r[1] = (uint32_t)(4294967164 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005182EE(X86Guest *g) { f_005182EE_enter(g, 0x005182EEu); }

void f_005182F9_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005182F9u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005182F9u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005182F9u) return;
    }
    g->r[1] = (uint32_t)(-76 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005182F9(X86Guest *g) { f_005182F9_enter(g, 0x005182F9u); }

void f_00518301_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518301u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518301u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518301u) return;
    }
    g->r[1] = (uint32_t)(-48 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518301(X86Guest *g) { f_00518301_enter(g, 0x00518301u); }

void f_00518309_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518309u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518309u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518309u) return;
    }
    g->r[1] = (uint32_t)(-104 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518309(X86Guest *g) { f_00518309_enter(g, 0x00518309u); }

void f_00518311_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518311u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518311u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518311u) return;
    }
    g->r[1] = (uint32_t)(4294967136 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518311(X86Guest *g) { f_00518311_enter(g, 0x00518311u); }

void f_0051831C_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051831Cu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051831Cu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x0051831Cu) return;
    }
    g->r[1] = (uint32_t)(4294966968 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_0051831C(X86Guest *g) { f_0051831C_enter(g, 0x0051831Cu); }

void f_00518327_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518327u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518327u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518327u) return;
    }
    g->r[1] = (uint32_t)(4294966996 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518327(X86Guest *g) { f_00518327_enter(g, 0x00518327u); }

void f_00518332_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518332u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518332u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518332u) return;
    }
    g->r[1] = (uint32_t)(4294967052 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518332(X86Guest *g) { f_00518332_enter(g, 0x00518332u); }

void f_0051833D_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051833Du;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051833Du;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x0051833Du) return;
    }
    g->r[1] = (uint32_t)(4294967108 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_0051833D(X86Guest *g) { f_0051833D_enter(g, 0x0051833Du); }

void f_00518348_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518348u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518348u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518348u) return;
    }
    g->r[1] = (uint32_t)(4294967024 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518348(X86Guest *g) { f_00518348_enter(g, 0x00518348u); }

void f_00518353_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518353u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518353u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518353u) return;
    }
    g->r[1] = (uint32_t)(4294967080 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518353(X86Guest *g) { f_00518353_enter(g, 0x00518353u); }

void f_0051835E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051835Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051835Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294966964 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518364u, g->r[4]);
    g_x86_insn = 0x00518365u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051836Au); ESP_REC(0x00518365u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051835E(X86Guest *g) { f_0051835E_enter(g, 0x0051835Eu); }

void f_005183A0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005183A0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005183A0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005183A0u) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005183A0(X86Guest *g) { f_005183A0_enter(g, 0x005183A0u); }

void f_005183A8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005183A8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005183A8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005183A8u) return;
    }
    g->r[1] = (uint32_t)(-72 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005183A8(X86Guest *g) { f_005183A8_enter(g, 0x005183A8u); }

void f_005183E0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005183E0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005183E0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005183E0u) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005183E0(X86Guest *g) { f_005183E0_enter(g, 0x005183E0u); }

void f_005183E8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005183E8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005183E8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00518400u, &&L_00518400 },
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005183E8u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, -108 + _ebp));
    { uint32_t _t = g->r[0]; op_logic_sz(g, &_t, 0x1u, 4, 0); g->r[0] = (uint32_t)(_t); }
    if (cc_e(g)) goto L_00518400;
    { uint32_t _t = RD32(g, -108 + _ebp); op_logic_sz(g, &_t, 0xFFFFFFFEu, 4, 0); WR32(g, -108 + _ebp, (uint32_t)(_t)); }
    g->r[1] = (uint32_t)(RD32(g, -104 + _ebp));
    goto L_00407850;
L_00518400: ;
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005183E8(X86Guest *g) { f_005183E8_enter(g, 0x005183E8u); }

void f_00518401_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518401u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518401u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518401u) return;
    }
    g->r[1] = (uint32_t)(-72 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518401(X86Guest *g) { f_00518401_enter(g, 0x00518401u); }

void f_00518409_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518409u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518409u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518409u) return;
    }
    g->r[1] = (uint32_t)(-100 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518409(X86Guest *g) { f_00518409_enter(g, 0x00518409u); }

void f_00518440_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518440u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518440u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d5ef0u, &&L_004d5ef0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518440u) return;
    }
    goto L_004d5ef0;
L_004d5ef0: x86_call(g, 0x4d5ef0u); return;
}

void f_00518440(X86Guest *g) { f_00518440_enter(g, 0x00518440u); }

void f_00518460_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518460u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518460u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00440b70u, &&L_00440b70 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518460u) return;
    }
    g->r[6] = (uint32_t)(4294966952 + _ebp);
    goto L_00440b70;
L_00440b70: x86_call(g, 0x440b70u); return;
}

void f_00518460(X86Guest *g) { f_00518460_enter(g, 0x00518460u); }

void f_00518490_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518490u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518490u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00440b70u, &&L_00440b70 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518490u) return;
    }
    g->r[6] = (uint32_t)(4294966960 + _ebp);
    goto L_00440b70;
L_00440b70: x86_call(g, 0x440b70u); return;
}

void f_00518490(X86Guest *g) { f_00518490_enter(g, 0x00518490u); }

void f_005184C0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005184C0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005184C0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005184C0u) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005184C0(X86Guest *g) { f_005184C0_enter(g, 0x005184C0u); }

void f_005184C8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005184C8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005184C8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005184C8u) return;
    }
    g->r[1] = (uint32_t)(-72 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005184C8(X86Guest *g) { f_005184C8_enter(g, 0x005184C8u); }

void f_005184D0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005184D0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005184D0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005184D0u) return;
    }
    g->r[1] = (uint32_t)(-72 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005184D0(X86Guest *g) { f_005184D0_enter(g, 0x005184D0u); }

void f_00518500_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518500u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518500u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967148 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518506u, g->r[4]);
    g_x86_insn = 0x00518507u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051850Cu); ESP_REC(0x00518507u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518500(X86Guest *g) { f_00518500_enter(g, 0x00518500u); }

void f_0051850E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051850Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051850Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967124 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518514u, g->r[4]);
    g_x86_insn = 0x00518515u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051851Au); ESP_REC(0x00518515u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051850E(X86Guest *g) { f_0051850E_enter(g, 0x0051850Eu); }

void f_0051851C_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051851Cu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051851Cu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967132 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518522u, g->r[4]);
    g_x86_insn = 0x00518523u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518528u); ESP_REC(0x00518523u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051851C(X86Guest *g) { f_0051851C_enter(g, 0x0051851Cu); }

void f_00518550_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518550u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518550u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00432950u, &&L_00432950 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518550u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_00432950;
L_00432950: x86_call(g, 0x432950u); return;
}

void f_00518550(X86Guest *g) { f_00518550_enter(g, 0x00518550u); }

void f_00518558_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518558u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518558u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004c9090u, &&L_004c9090 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518558u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x8u, 4); g->r[0] = (uint32_t)(_t); }
    goto L_004c9090;
L_004c9090: x86_call(g, 0x4c9090u); return;
}

void f_00518558(X86Guest *g) { f_00518558_enter(g, 0x00518558u); }

void f_00518563_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518563u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518563u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x15Cu, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051856Bu, g->r[4]);
    g_x86_insn = 0x0051856Cu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518571u); ESP_REC(0x0051856Cu, g->r[4]); x86_call(g, 0x0048fc40); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00518563(X86Guest *g) { f_00518563_enter(g, 0x00518563u); }

void f_00518572_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518572u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518572u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x18F4u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051857Au, g->r[4]);
    g_x86_insn = 0x0051857Bu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518580u); ESP_REC(0x0051857Bu, g->r[4]); x86_call(g, 0x004d26f0); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00518572(X86Guest *g) { f_00518572_enter(g, 0x00518572u); }

void f_00518581_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518581u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518581u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x2E9Cu, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518589u, g->r[4]);
    g_x86_insn = 0x0051858Au;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051858Fu); ESP_REC(0x0051858Au, g->r[4]); x86_call(g, 0x004d9f20); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00518581(X86Guest *g) { f_00518581_enter(g, 0x00518581u); }

void f_00518590_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518590u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518590u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x2F88u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518598u, g->r[4]);
    g_x86_insn = 0x00518599u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051859Eu); ESP_REC(0x00518599u, g->r[4]); x86_call(g, 0x004ca990); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00518590(X86Guest *g) { f_00518590_enter(g, 0x00518590u); }

void f_0051859F_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051859Fu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051859Fu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x33C0u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005185A7u, g->r[4]);
    g_x86_insn = 0x005185A8u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005185ADu); ESP_REC(0x005185A8u, g->r[4]); x86_call(g, 0x004c9a90); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_0051859F(X86Guest *g) { f_0051859F_enter(g, 0x0051859Fu); }

void f_005185AE_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005185AEu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005185AEu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x37D4u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005185B6u, g->r[4]);
    g_x86_insn = 0x005185B7u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005185BCu); ESP_REC(0x005185B7u, g->r[4]); x86_call(g, 0x004ca800); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_005185AE(X86Guest *g) { f_005185AE_enter(g, 0x005185AEu); }

void f_005185BD_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005185BDu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005185BDu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x3BFCu, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005185C5u, g->r[4]);
    g_x86_insn = 0x005185C6u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005185CBu); ESP_REC(0x005185C6u, g->r[4]); x86_call(g, 0x004c9fe0); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_005185BD(X86Guest *g) { f_005185BD_enter(g, 0x005185BDu); }

void f_005185CC_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005185CCu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005185CCu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x40E0u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005185D4u, g->r[4]);
    g_x86_insn = 0x005185D5u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005185DAu); ESP_REC(0x005185D5u, g->r[4]); x86_call(g, 0x004ca240); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_005185CC(X86Guest *g) { f_005185CC_enter(g, 0x005185CCu); }

void f_005185DB_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005185DBu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005185DBu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x45C8u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005185E3u, g->r[4]);
    g_x86_insn = 0x005185E4u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005185E9u); ESP_REC(0x005185E4u, g->r[4]); x86_call(g, 0x004c9bf0); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_005185DB(X86Guest *g) { f_005185DB_enter(g, 0x005185DBu); }

void f_005185EA_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005185EAu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005185EAu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x504Cu, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005185F2u, g->r[4]);
    g_x86_insn = 0x005185F3u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005185F8u); ESP_REC(0x005185F3u, g->r[4]); x86_call(g, 0x004ca3f0); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_005185EA(X86Guest *g) { f_005185EA_enter(g, 0x005185EAu); }

void f_005185F9_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005185F9u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005185F9u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x5B70u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518601u, g->r[4]);
    g_x86_insn = 0x00518602u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518607u); ESP_REC(0x00518602u, g->r[4]); x86_call(g, 0x004d6920); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_005185F9(X86Guest *g) { f_005185F9_enter(g, 0x005185F9u); }

void f_00518608_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518608u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518608u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x5ED8u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518610u, g->r[4]);
    g_x86_insn = 0x00518611u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518616u); ESP_REC(0x00518611u, g->r[4]); x86_call(g, 0x004d6a50); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00518608(X86Guest *g) { f_00518608_enter(g, 0x00518608u); }

void f_00518617_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518617u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518617u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004cc550u, &&L_004cc550 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518617u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x63B0u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004cc550;
L_004cc550: x86_call(g, 0x4cc550u); return;
}

void f_00518617(X86Guest *g) { f_00518617_enter(g, 0x00518617u); }

void f_00518625_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518625u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518625u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004cb570u, &&L_004cb570 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518625u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x6460u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004cb570;
L_004cb570: x86_call(g, 0x4cb570u); return;
}

void f_00518625(X86Guest *g) { f_00518625_enter(g, 0x00518625u); }

void f_00518633_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518633u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518633u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004cafb0u, &&L_004cafb0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518633u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x64D8u, 4); g->r[0] = (uint32_t)(_t); }
    goto L_004cafb0;
L_004cafb0: x86_call(g, 0x4cafb0u); return;
}

void f_00518633(X86Guest *g) { f_00518633_enter(g, 0x00518633u); }

void f_00518640_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518640u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518640u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004cada0u, &&L_004cada0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518640u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x6538u, 4); g->r[0] = (uint32_t)(_t); }
    goto L_004cada0;
L_004cada0: x86_call(g, 0x4cada0u); return;
}

void f_00518640(X86Guest *g) { f_00518640_enter(g, 0x00518640u); }

void f_0051864D_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051864Du;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051864Du;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004cb210u, &&L_004cb210 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x0051864Du) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x6570u, 4); g->r[0] = (uint32_t)(_t); }
    goto L_004cb210;
L_004cb210: x86_call(g, 0x4cb210u); return;
}

void f_0051864D(X86Guest *g) { f_0051864D_enter(g, 0x0051864Du); }

void f_0051865A_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051865Au;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051865Au;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d6b70u, &&L_004d6b70 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x0051865Au) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x65B8u, 4); g->r[0] = (uint32_t)(_t); }
    goto L_004d6b70;
L_004d6b70: x86_call(g, 0x4d6b70u); return;
}

void f_0051865A(X86Guest *g) { f_0051865A_enter(g, 0x0051865Au); }

void f_00518667_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518667u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518667u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d5f30u, &&L_004d5f30 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518667u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x6610u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004d5f30;
L_004d5f30: x86_call(g, 0x4d5f30u); return;
}

void f_00518667(X86Guest *g) { f_00518667_enter(g, 0x00518667u); }

void f_00518675_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518675u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518675u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004c8cd0u, &&L_004c8cd0 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518675u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x6650u, 4); g->r[0] = (uint32_t)(_t); }
    goto L_004c8cd0;
L_004c8cd0: x86_call(g, 0x4c8cd0u); return;
}

void f_00518675(X86Guest *g) { f_00518675_enter(g, 0x00518675u); }

void f_00518682_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518682u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518682u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d7400u, &&L_004d7400 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x00518682u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x6664u, 4); g->r[0] = (uint32_t)(_t); }
    goto L_004d7400;
L_004d7400: x86_call(g, 0x4d7400u); return;
}

void f_00518682(X86Guest *g) { f_00518682_enter(g, 0x00518682u); }

void f_005186B0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005186B0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005186B0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005186B3u, g->r[4]);
    g_x86_insn = 0x005186B4u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005186B9u); ESP_REC(0x005186B4u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005186B0(X86Guest *g) { f_005186B0_enter(g, 0x005186B0u); }

void f_005186E0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005186E0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005186E0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x004d7c70u, &&L_004d7c70 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005186E0u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4294967144 + _ebp));
    goto L_004d7c70;
L_004d7c70: x86_call(g, 0x4d7c70u); return;
}

void f_005186E0(X86Guest *g) { f_005186E0_enter(g, 0x005186E0u); }

void f_005186EB_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005186EBu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005186EBu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    {
        static const struct { uint32_t a; void *p; } _t[] = {
    { 0x00407850u, &&L_00407850 },
        };
        int _i; 
        for (_i = 0; _i < (int)(sizeof(_t)/sizeof(_t[0])); _i++)
            if (_t[_i].a == _at) { goto *_t[_i].p; }
        if (_at != 0x005186EBu) return;
    }
    g->r[1] = (uint32_t)(4294967148 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005186EB(X86Guest *g) { f_005186EB_enter(g, 0x005186EBu); }

void f_005186F6_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005186F6u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005186F6u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967136 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005186FCu, g->r[4]);
    g_x86_insn = 0x005186FDu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518702u); ESP_REC(0x005186FDu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005186F6(X86Guest *g) { f_005186F6_enter(g, 0x005186F6u); }

void f_00518704_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518704u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518704u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967136 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051870Au, g->r[4]);
    g_x86_insn = 0x0051870Bu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518710u); ESP_REC(0x0051870Bu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518704(X86Guest *g) { f_00518704_enter(g, 0x00518704u); }

void f_00518712_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518712u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518712u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967136 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518718u, g->r[4]);
    g_x86_insn = 0x00518719u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051871Eu); ESP_REC(0x00518719u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518712(X86Guest *g) { f_00518712_enter(g, 0x00518712u); }

void f_00518720_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518720u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518720u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967136 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518726u, g->r[4]);
    g_x86_insn = 0x00518727u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051872Cu); ESP_REC(0x00518727u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518720(X86Guest *g) { f_00518720_enter(g, 0x00518720u); }

void f_0051872E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051872Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051872Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967136 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518734u, g->r[4]);
    g_x86_insn = 0x00518735u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051873Au); ESP_REC(0x00518735u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051872E(X86Guest *g) { f_0051872E_enter(g, 0x0051872Eu); }

void f_0051873C_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051873Cu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051873Cu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967136 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518742u, g->r[4]);
    g_x86_insn = 0x00518743u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518748u); ESP_REC(0x00518743u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051873C(X86Guest *g) { f_0051873C_enter(g, 0x0051873Cu); }

void f_0051874A_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051874Au;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051874Au;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967136 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518750u, g->r[4]);
    g_x86_insn = 0x00518751u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518756u); ESP_REC(0x00518751u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051874A(X86Guest *g) { f_0051874A_enter(g, 0x0051874Au); }

void f_00518758_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518758u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518758u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967136 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051875Eu, g->r[4]);
    g_x86_insn = 0x0051875Fu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518764u); ESP_REC(0x0051875Fu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518758(X86Guest *g) { f_00518758_enter(g, 0x00518758u); }

void f_00518766_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518766u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518766u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967136 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051876Cu, g->r[4]);
    g_x86_insn = 0x0051876Du;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518772u); ESP_REC(0x0051876Du, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518766(X86Guest *g) { f_00518766_enter(g, 0x00518766u); }

void f_00518774_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518774u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518774u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967136 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x0051877Au, g->r[4]);
    g_x86_insn = 0x0051877Bu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518780u); ESP_REC(0x0051877Bu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518774(X86Guest *g) { f_00518774_enter(g, 0x00518774u); }
