#include "x86rt.h"
#include <stdio.h>
#include <stdlib.h>

void f_00518782_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518782u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518782u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967136 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518788u, g->r[4]);
    g_x86_insn = 0x00518789u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051878Eu); ESP_REC(0x00518789u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518782(X86Guest *g) { f_00518782_enter(g, 0x00518782u); }

void f_00518790_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518790u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518790u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967136 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518796u, g->r[4]);
    g_x86_insn = 0x00518797u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051879Cu); ESP_REC(0x00518797u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518790(X86Guest *g) { f_00518790_enter(g, 0x00518790u); }

void f_0051879E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051879Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051879Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967136 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005187A4u, g->r[4]);
    g_x86_insn = 0x005187A5u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005187AAu); ESP_REC(0x005187A5u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_0051879E(X86Guest *g) { f_0051879E_enter(g, 0x0051879Eu); }

void f_005187AC_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005187ACu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005187ACu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967136 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005187B2u, g->r[4]);
    g_x86_insn = 0x005187B3u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005187B8u); ESP_REC(0x005187B3u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005187AC(X86Guest *g) { f_005187AC_enter(g, 0x005187ACu); }

void f_005187BA_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005187BAu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005187BAu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967136 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005187C0u, g->r[4]);
    g_x86_insn = 0x005187C1u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005187C6u); ESP_REC(0x005187C1u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005187BA(X86Guest *g) { f_005187BA_enter(g, 0x005187BAu); }

void f_005187C8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005187C8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005187C8u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967136 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005187CEu, g->r[4]);
    g_x86_insn = 0x005187CFu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005187D4u); ESP_REC(0x005187CFu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005187C8(X86Guest *g) { f_005187C8_enter(g, 0x005187C8u); }

void f_005187D6_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005187D6u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005187D6u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967136 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005187DCu, g->r[4]);
    g_x86_insn = 0x005187DDu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005187E2u); ESP_REC(0x005187DDu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005187D6(X86Guest *g) { f_005187D6_enter(g, 0x005187D6u); }

void f_005187E4_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005187E4u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005187E4u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967136 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005187EAu, g->r[4]);
    g_x86_insn = 0x005187EBu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005187F0u); ESP_REC(0x005187EBu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_005187E4(X86Guest *g) { f_005187E4_enter(g, 0x005187E4u); }

void f_00518820_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518820u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518820u;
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
        if (_at != 0x00518820u) return;
    }
    g->r[1] = (uint32_t)(4294966224 + _ebp);
    goto L_0049b610;
L_0049b610: x86_call(g, 0x49b610u); return;
}

void f_00518820(X86Guest *g) { f_00518820_enter(g, 0x00518820u); }

void f_00518860_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518860u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518860u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294966892 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518866u, g->r[4]);
    g_x86_insn = 0x00518867u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051886Cu); ESP_REC(0x00518867u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518860(X86Guest *g) { f_00518860_enter(g, 0x00518860u); }

void f_005188A0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005188A0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005188A0u;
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
        if (_at != 0x005188A0u) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_005188A0(X86Guest *g) { f_005188A0_enter(g, 0x005188A0u); }

void f_005188D0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005188D0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005188D0u;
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
        if (_at != 0x005188D0u) return;
    }
    g->r[6] = (uint32_t)(4 + _ebp);
    goto L_00440b70;
L_00440b70: x86_call(g, 0x440b70u); return;
}

void f_005188D0(X86Guest *g) { f_005188D0_enter(g, 0x005188D0u); }

void f_00518900_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518900u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518900u;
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
        if (_at != 0x00518900u) return;
    }
    g->r[1] = (uint32_t)(4294967152 + _ebp);
    goto L_00413cd0;
L_00413cd0: x86_call(g, 0x413cd0u); return;
}

void f_00518900(X86Guest *g) { f_00518900_enter(g, 0x00518900u); }

void f_0051890B_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x0051890Bu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x0051890Bu;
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
        if (_at != 0x0051890Bu) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_0051890B(X86Guest *g) { f_0051890B_enter(g, 0x0051890Bu); }

void f_00518940_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518940u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518940u;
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
        if (_at != 0x00518940u) return;
    }
    g->r[6] = (uint32_t)(4294966960 + _ebp);
    goto L_00440b70;
L_00440b70: x86_call(g, 0x440b70u); return;
}

void f_00518940(X86Guest *g) { f_00518940_enter(g, 0x00518940u); }

void f_00518970_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518970u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518970u;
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
        if (_at != 0x00518970u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, -92 + _ebp));
    goto L_00401d90;
L_00401d90: x86_call(g, 0x401d90u); return;
}

void f_00518970(X86Guest *g) { f_00518970_enter(g, 0x00518970u); }

void f_005189A0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005189A0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005189A0u;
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
        if (_at != 0x005189A0u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    goto L_00432950;
L_00432950: x86_call(g, 0x432950u); return;
}

void f_005189A0(X86Guest *g) { f_005189A0_enter(g, 0x005189A0u); }

void f_005189A8_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005189A8u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005189A8u;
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
        if (_at != 0x005189A8u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x8u, 4); g->r[0] = (uint32_t)(_t); }
    goto L_004c9090;
L_004c9090: x86_call(g, 0x4c9090u); return;
}

void f_005189A8(X86Guest *g) { f_005189A8_enter(g, 0x005189A8u); }

void f_005189B3_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005189B3u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005189B3u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x15Cu, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005189BBu, g->r[4]);
    g_x86_insn = 0x005189BCu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005189C1u); ESP_REC(0x005189BCu, g->r[4]); x86_call(g, 0x0048fc40); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_005189B3(X86Guest *g) { f_005189B3_enter(g, 0x005189B3u); }

void f_005189C2_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005189C2u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005189C2u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x18F4u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005189CAu, g->r[4]);
    g_x86_insn = 0x005189CBu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005189D0u); ESP_REC(0x005189CBu, g->r[4]); x86_call(g, 0x004d26f0); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_005189C2(X86Guest *g) { f_005189C2_enter(g, 0x005189C2u); }

void f_005189D1_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005189D1u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005189D1u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x2E9Cu, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005189D9u, g->r[4]);
    g_x86_insn = 0x005189DAu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005189DFu); ESP_REC(0x005189DAu, g->r[4]); x86_call(g, 0x004d9f20); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_005189D1(X86Guest *g) { f_005189D1_enter(g, 0x005189D1u); }

void f_005189E0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005189E0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005189E0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x2F88u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005189E8u, g->r[4]);
    g_x86_insn = 0x005189E9u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005189EEu); ESP_REC(0x005189E9u, g->r[4]); x86_call(g, 0x004ca990); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_005189E0(X86Guest *g) { f_005189E0_enter(g, 0x005189E0u); }

void f_005189EF_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005189EFu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005189EFu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x33C0u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x005189F7u, g->r[4]);
    g_x86_insn = 0x005189F8u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x005189FDu); ESP_REC(0x005189F8u, g->r[4]); x86_call(g, 0x004c9a90); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_005189EF(X86Guest *g) { f_005189EF_enter(g, 0x005189EFu); }

void f_005189FE_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x005189FEu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x005189FEu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x37D4u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518A06u, g->r[4]);
    g_x86_insn = 0x00518A07u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518A0Cu); ESP_REC(0x00518A07u, g->r[4]); x86_call(g, 0x004ca800); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_005189FE(X86Guest *g) { f_005189FE_enter(g, 0x005189FEu); }

void f_00518A0D_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518A0Du;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518A0Du;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x3BFCu, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518A15u, g->r[4]);
    g_x86_insn = 0x00518A16u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518A1Bu); ESP_REC(0x00518A16u, g->r[4]); x86_call(g, 0x004c9fe0); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00518A0D(X86Guest *g) { f_00518A0D_enter(g, 0x00518A0Du); }

void f_00518A1C_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518A1Cu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518A1Cu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x40E0u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518A24u, g->r[4]);
    g_x86_insn = 0x00518A25u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518A2Au); ESP_REC(0x00518A25u, g->r[4]); x86_call(g, 0x004ca240); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00518A1C(X86Guest *g) { f_00518A1C_enter(g, 0x00518A1Cu); }

void f_00518A2B_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518A2Bu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518A2Bu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x45C8u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518A33u, g->r[4]);
    g_x86_insn = 0x00518A34u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518A39u); ESP_REC(0x00518A34u, g->r[4]); x86_call(g, 0x004c9bf0); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00518A2B(X86Guest *g) { f_00518A2B_enter(g, 0x00518A2Bu); }

void f_00518A3A_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518A3Au;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518A3Au;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x504Cu, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518A42u, g->r[4]);
    g_x86_insn = 0x00518A43u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518A48u); ESP_REC(0x00518A43u, g->r[4]); x86_call(g, 0x004ca3f0); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00518A3A(X86Guest *g) { f_00518A3A_enter(g, 0x00518A3Au); }

void f_00518A49_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518A49u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518A49u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x5B70u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518A51u, g->r[4]);
    g_x86_insn = 0x00518A52u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518A57u); ESP_REC(0x00518A52u, g->r[4]); x86_call(g, 0x004d6920); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00518A49(X86Guest *g) { f_00518A49_enter(g, 0x00518A49u); }

void f_00518A58_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518A58u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518A58u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x5ED8u, 4); g->r[0] = (uint32_t)(_t); }
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518A60u, g->r[4]);
    g_x86_insn = 0x00518A61u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518A66u); ESP_REC(0x00518A61u, g->r[4]); x86_call(g, 0x004d6a50); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00518A58(X86Guest *g) { f_00518A58_enter(g, 0x00518A58u); }

void f_00518A67_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518A67u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518A67u;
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
        if (_at != 0x00518A67u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x63B0u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004cc550;
L_004cc550: x86_call(g, 0x4cc550u); return;
}

void f_00518A67(X86Guest *g) { f_00518A67_enter(g, 0x00518A67u); }

void f_00518A75_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518A75u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518A75u;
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
        if (_at != 0x00518A75u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[1]; op_add_sz(g, &_t, 0x6460u, 4); g->r[1] = (uint32_t)(_t); }
    goto L_004cb570;
L_004cb570: x86_call(g, 0x4cb570u); return;
}

void f_00518A75(X86Guest *g) { f_00518A75_enter(g, 0x00518A75u); }

void f_00518A83_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518A83u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518A83u;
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
        if (_at != 0x00518A83u) return;
    }
    g->r[0] = (uint32_t)(RD32(g, 4 + _ebp));
    { uint32_t _t = g->r[0]; op_add_sz(g, &_t, 0x64D8u, 4); g->r[0] = (uint32_t)(_t); }
    goto L_004cafb0;
L_004cafb0: x86_call(g, 0x4cafb0u); return;
}

void f_00518A83(X86Guest *g) { f_00518A83_enter(g, 0x00518A83u); }

void f_00518AB0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518AB0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518AB0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518AB3u, g->r[4]);
    g_x86_insn = 0x00518AB4u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518AB9u); ESP_REC(0x00518AB4u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518AB0(X86Guest *g) { f_00518AB0_enter(g, 0x00518AB0u); }

void f_00518AE0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518AE0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518AE0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294966252 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518AE6u, g->r[4]);
    g_x86_insn = 0x00518AE7u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518AECu); ESP_REC(0x00518AE7u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518AE0(X86Guest *g) { f_00518AE0_enter(g, 0x00518AE0u); }

void f_00518B20_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518B20u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518B20u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967160 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518B26u, g->r[4]);
    g_x86_insn = 0x00518B27u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518B2Cu); ESP_REC(0x00518B27u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518B20(X86Guest *g) { f_00518B20_enter(g, 0x00518B20u); }

void f_00518B2E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518B2Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518B2Eu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967160 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518B34u, g->r[4]);
    g_x86_insn = 0x00518B35u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518B3Au); ESP_REC(0x00518B35u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518B2E(X86Guest *g) { f_00518B2E_enter(g, 0x00518B2Eu); }

void f_00518B3C_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518B3Cu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518B3Cu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967160 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518B42u, g->r[4]);
    g_x86_insn = 0x00518B43u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518B48u); ESP_REC(0x00518B43u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518B3C(X86Guest *g) { f_00518B3C_enter(g, 0x00518B3Cu); }

void f_00518B4A_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518B4Au;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518B4Au;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967160 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518B50u, g->r[4]);
    g_x86_insn = 0x00518B51u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518B56u); ESP_REC(0x00518B51u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518B4A(X86Guest *g) { f_00518B4A_enter(g, 0x00518B4Au); }

void f_00518B58_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518B58u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518B58u;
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
        if (_at != 0x00518B58u) return;
    }
    g->r[1] = (uint32_t)(-72 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518B58(X86Guest *g) { f_00518B58_enter(g, 0x00518B58u); }

void f_00518B60_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518B60u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518B60u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967164 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518B66u, g->r[4]);
    g_x86_insn = 0x00518B67u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518B6Cu); ESP_REC(0x00518B67u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518B60(X86Guest *g) { f_00518B60_enter(g, 0x00518B60u); }

void f_00518B6E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518B6Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518B6Eu;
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
        if (_at != 0x00518B6Eu) return;
    }
    g->r[1] = (uint32_t)(-100 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518B6E(X86Guest *g) { f_00518B6E_enter(g, 0x00518B6Eu); }

void f_00518B76_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518B76u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518B76u;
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
        if (_at != 0x00518B76u) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518B76(X86Guest *g) { f_00518B76_enter(g, 0x00518B76u); }

void f_00518B7E_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518B7Eu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518B7Eu;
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
        if (_at != 0x00518B7Eu) return;
    }
    g->r[1] = (uint32_t)(-72 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518B7E(X86Guest *g) { f_00518B7E_enter(g, 0x00518B7Eu); }

void f_00518B86_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518B86u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518B86u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967164 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518B8Cu, g->r[4]);
    g_x86_insn = 0x00518B8Du;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518B92u); ESP_REC(0x00518B8Du, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518B86(X86Guest *g) { f_00518B86_enter(g, 0x00518B86u); }

void f_00518B94_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518B94u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518B94u;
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
        if (_at != 0x00518B94u) return;
    }
    g->r[1] = (uint32_t)(-128 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518B94(X86Guest *g) { f_00518B94_enter(g, 0x00518B94u); }

void f_00518B9C_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518B9Cu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518B9Cu;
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
        if (_at != 0x00518B9Cu) return;
    }
    g->r[1] = (uint32_t)(-72 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518B9C(X86Guest *g) { f_00518B9C_enter(g, 0x00518B9Cu); }

void f_00518BA4_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518BA4u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518BA4u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967164 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518BAAu, g->r[4]);
    g_x86_insn = 0x00518BABu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518BB0u); ESP_REC(0x00518BABu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518BA4(X86Guest *g) { f_00518BA4_enter(g, 0x00518BA4u); }

void f_00518BE0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518BE0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518BE0u;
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
        if (_at != 0x00518BE0u) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518BE0(X86Guest *g) { f_00518BE0_enter(g, 0x00518BE0u); }

void f_00518C10_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518C10u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518C10u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518C13u, g->r[4]);
    g_x86_insn = 0x00518C14u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518C19u); ESP_REC(0x00518C14u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518C10(X86Guest *g) { f_00518C10_enter(g, 0x00518C10u); }

void f_00518C1B_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518C1Bu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518C1Bu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -16 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518C1Eu, g->r[4]);
    g_x86_insn = 0x00518C1Fu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518C24u); ESP_REC(0x00518C1Fu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518C1B(X86Guest *g) { f_00518C1B_enter(g, 0x00518C1Bu); }

void f_00518C50_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518C50u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518C50u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, 4294967020 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518C56u, g->r[4]);
    g_x86_insn = 0x00518C57u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518C5Cu); ESP_REC(0x00518C57u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518C50(X86Guest *g) { f_00518C50_enter(g, 0x00518C50u); }

void f_00518C90_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518C90u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518C90u;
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
        if (_at != 0x00518C90u) return;
    }
    g->r[1] = (uint32_t)(RD32(g, -16 + _ebp));
    goto L_004d7c70;
L_004d7c70: x86_call(g, 0x4d7c70u); return;
}

void f_00518C90(X86Guest *g) { f_00518C90_enter(g, 0x00518C90u); }

void f_00518CC0_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518CC0u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518CC0u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -48 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518CC3u, g->r[4]);
    g_x86_insn = 0x00518CC4u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518CC9u); ESP_REC(0x00518CC4u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518CC0(X86Guest *g) { f_00518CC0_enter(g, 0x00518CC0u); }

void f_00518CCB_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518CCBu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518CCBu;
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
        if (_at != 0x00518CCBu) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518CCB(X86Guest *g) { f_00518CCB_enter(g, 0x00518CCBu); }

void f_00518D00_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518D00u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518D00u;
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
        if (_at != 0x00518D00u) return;
    }
    g->r[1] = (uint32_t)(-44 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518D00(X86Guest *g) { f_00518D00_enter(g, 0x00518D00u); }

void f_00518D08_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518D08u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518D08u;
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
        if (_at != 0x00518D08u) return;
    }
    g->r[1] = (uint32_t)(-72 + _ebp);
    goto L_00407850;
L_00407850: x86_call(g, 0x407850u); return;
}

void f_00518D08(X86Guest *g) { f_00518D08_enter(g, 0x00518D08u); }

void f_00518D10_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518D10u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518D10u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -76 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518D13u, g->r[4]);
    g_x86_insn = 0x00518D14u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518D19u); ESP_REC(0x00518D14u, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518D10(X86Guest *g) { f_00518D10_enter(g, 0x00518D10u); }

void f_00518D1B_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518D1Bu;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518D1Bu;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(RD32(g, -76 + _ebp));
    g->r[4] -= 4; WR32(g, g->r[4], g->r[0]); ESP_REC(0x00518D1Eu, g->r[4]);
    g_x86_insn = 0x00518D1Fu;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518D24u); ESP_REC(0x00518D1Fu, g->r[4]); x86_call(g, 0x004e02f3); }
    g->r[1]=RD32(g,g->r[4]);g->r[4]+=8u;return;
}

void f_00518D1B(X86Guest *g) { f_00518D1B_enter(g, 0x00518D1Bu); }

void f_00518D50_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00518D50u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00518D50u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[4] -= 4; WR32(g, g->r[4], 0x519840u); ESP_REC(0x00518D50u, g->r[4]);
    g_x86_insn = 0x00518D55u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x00518D5Au); ESP_REC(0x00518D55u, g->r[4]); x86_call(g, 0x004e0ab6); }
    { uint32_t _v = RD32(g, g->r[4]); g->r[4] += 4; g->r[1] = (uint32_t)(_v); ESP_REC(0x00518D5Au, g->r[4]); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00518D50(X86Guest *g) { f_00518D50_enter(g, 0x00518D50u); }

void f_00519370_enter(X86Guest *g, uint32_t _at)
{
    uint32_t _ebx = g->r[3], _ebp = g->r[5], _esi = g->r[6], _edi = g->r[7];   /* REGRO: 只读寄存器缓存（安全子集）*/
    g_x86_cur = 0x00519370u;
    g_x86_hist[g_x86_hist_i = (g_x86_hist_i + 1) & 63] = 0x00519370u;
    g_esp_hist[g_x86_hist_i] = g->r[4];
    uint32_t _sp0 = g->r[4]; (void)_sp0;
    uint32_t _fp = 0; (void)_fp;   /* 影子帧指针：leave 兜底 */
    g->r[0] = (uint32_t)(0x77C29Cu);
    g_x86_insn = 0x00519375u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051937Au); ESP_REC(0x00519375u, g->r[4]); x86_call(g, 0x0048e990); }
    g->r[4] -= 4; WR32(g, g->r[4], 0x519DF0u); ESP_REC(0x0051937Au, g->r[4]);
    WR32(g, 7848600, (uint32_t)(0x0u));
    g_x86_insn = 0x00519389u;
    { g->r[4] -= 4; WR32(g, g->r[4], 0x0051938Eu); ESP_REC(0x00519389u, g->r[4]); x86_call(g, 0x004e0ab6); }
    { uint32_t _v = RD32(g, g->r[4]); g->r[4] += 4; g->r[1] = (uint32_t)(_v); ESP_REC(0x0051938Eu, g->r[4]); }
    g->r[4] += 4; 
    if (g->r[4] < _sp0 + 4u) { g->r[4] = _sp0 + 4u; }   /* ESP_LEAK_FIX */
    return;
}

void f_00519370(X86Guest *g) { f_00519370_enter(g, 0x00519370u); }
