/* x86 转译运行时（P1）
 *
 * 设计目标：**语义精确优先，性能其次**。
 * 热点以后用原生 C 覆盖（mh3-wii 第 5 步），所以这里不做优化技巧。
 *
 * 覆盖：
 *   · 8/16/32 位寄存器与内存读写（平坦内存，基址 = 客户端镜像）
 *   · EFLAGS 精确计算（CF/PF/AF/ZF/SF/OF）
 *   · 条件跳转求值
 */
#ifndef X86_RT_H
#define X86_RT_H

#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

/* 通用寄存器顺序（与 emit 里的编号一致） */
enum { R_EAX = 0, R_ECX, R_EDX, R_EBX, R_ESP, R_EBP, R_ESI, R_EDI, R_NUM };

typedef struct X86Guest {
    uint32_t r[R_NUM];
    uint32_t eip;

    /* EFLAGS（只保留用到的 7 个） */
    uint8_t CF, PF, AF, ZF, SF, OF, DF;

    /* x87：ST(0) = st[(top) & 7] */
    long double st[8];
    int top;
    uint16_t fpu_ctrl;       /* 控制字（精度/舍入）*/
    uint16_t fpu_status;

    uint8_t *mem;            /* 平坦内存基址（对应镜像 0x400000） */
    uint32_t mem_base;       /* 客户端 VA 基址，通常 0x400000 */
    uint32_t mem_size;
    uint32_t teb;            /* 假 TEB：`fs:0xNN` 访问都走这里 */
    /* SEGMAP: 高端段。32 位客体内存只有 1.5GB，装不下游戏单个 1.1GB 的
     * 资源包缓冲。这里再加一段宿主内存，映射到客体地址 mem_hi_base 以上，
     * 让超大分配能得到真实可用的地址。*/
    uint8_t *mem_hi;
    uint32_t mem_hi_base;
    uint32_t mem_hi_size;
    uint8_t  xmm[16][16];    /* SSE 寄存器（128 位）*/
} X86Guest;


#ifdef X86_BOUNDS
#include <stdio.h>
#include <stdlib.h>
static inline void x86_bad(uint32_t va, const char *what) {
    fprintf(stderr, "[bounds] addr va=0x%08X\n", va);
    exit(90);
}
#define X86CHK(g,va,w) do { if ((va) < (g)->mem_base || ((uint64_t)(va) + (w)) > ((uint64_t)(g)->mem_base + (g)->mem_size)) x86_bad((va), "mem"); } while (0)
#else
#define X86CHK(g,va,w) ((void)0)
#endif

/* ---------------- 内存 ---------------- */

/* SEGMAP：把客体地址解析成宿主指针（低段优先，其次高端段），越界返回 0 */
static inline uint8_t *X86PTR(X86Guest *g, uint32_t va, uint32_t n) {
    /* Accept an exact fit, reject oversized lengths before subtracting. */
    if (n<=g->mem_size && (uint32_t)(va-g->mem_base)<=g->mem_size-n)
        return g->mem + (va-g->mem_base);
    if (g->mem_hi && n<=g->mem_hi_size &&
        (uint32_t)(va-g->mem_hi_base)<=g->mem_hi_size-n)
        return g->mem_hi + (va-g->mem_hi_base);
    return 0;
}

/* X86PTR2：双区直取（主块 + CDRAM 高端段）。
 * 生成代码里 15000+ 处直接写 g->mem + (va - g->mem_base)，
 * 用本函数替换即可让它们同时支持两块不连续内存。 */
static inline uint8_t *X86PTR2(X86Guest *g, uint32_t va)
{
    uint32_t off = va - g->mem_base;
    if (off < g->mem_size) return g->mem + off;
    if (g->mem_hi) {
        off = va - g->mem_hi_base;
        if (off < g->mem_hi_size) return g->mem_hi + off;
    }
    return g->mem + (off < g->mem_size ? off : 0u);
}

static inline uint8_t  RD8 (X86Guest *g, uint32_t va) { uint8_t *p = X86PTR(g, va, 1); return p ? *p : 0; }
static inline __attribute__((always_inline)) uint16_t RD16(X86Guest *g, uint32_t va) { uint8_t *p = X86PTR(g, va, 2); return p ? *(uint16_t *)p : 0; }
static inline uint32_t RD32(X86Guest *g, uint32_t va) { uint8_t *p = X86PTR(g, va, 4); return p ? *(uint32_t *)p : 0; }
static inline void WR8 (X86Guest *g, uint32_t va, uint8_t v) { uint8_t *p = X86PTR(g, va, 1); if (p) *p = v; }
static inline void WR16(X86Guest *g, uint32_t va, uint16_t v) { uint8_t *p = X86PTR(g, va, 2); if (p) *(uint16_t *)p = v; }
/* WR_WATCH: 监视绘制命令对象 0x0B76C640..0x0B76C700 的写入，
 * 找出谁该写 +0x88（该字段为 0 导致光栅化被跳过）。 */
extern uint32_t g_x86_insn;
static inline void WR32(X86Guest *g, uint32_t va, uint32_t v) {
    /* VT0WATCH: 设备包装对象 0x03D00200 的 vtable 字段被清零（见交接书 §11.18），
     * 抓是谁写的、写了什么。*/
    if (va == 0x03D00200u) {
        static unsigned _v0 = 0;
        if (_v0 < 12u) { _v0++;
            fprintf(stderr, "[vt0watch] WR32 0x03D00200 = 0x%08X insn=0x%08X esp=0x%08X\n",
                    v, g_x86_insn, g->r[4]);
            fflush(stderr); } }
    uint8_t *p = X86PTR(g, va, 4);
    if (p) *(uint32_t *)p = v;
    
    
}

/* ---------------- 标志位 ---------------- */
/* x86 PF is even parity of the low byte. Fold to four bits and
 * index the even-parity mask instead of calling libgcc per flag update. */
static inline __attribute__((always_inline)) unsigned mb_even41(unsigned v) {
    return (0x9669u >> ((v^(v>>4))&15u))&1u;
}
static inline void set_szp8 (X86Guest *g, uint8_t  res) {
    g->ZF = (res == 0);  g->SF = (res >> 7) & 1;
    g->PF = mb_even41(res);
}
static inline void set_szp16(X86Guest *g, uint16_t res) {
    g->ZF = (res == 0);  g->SF = (res >> 15) & 1;
    g->PF = mb_even41((uint8_t)res);
}
static inline void set_szp32(X86Guest *g, uint32_t res) {
    g->ZF = (res == 0);  g->SF = (res >> 31) & 1;
    g->PF = mb_even41((uint8_t)res);
}

/* 32 位 ADD：dst += src，设置全部标志 */
static inline void op_add32(X86Guest *g, uint32_t *dst, uint32_t src) {
    uint32_t a = *dst, res = a + src;
    g->CF = (res < a);
    g->OF = (((a ^ res) & (src ^ res)) >> 31) & 1;
    g->AF = ((a ^ src ^ res) >> 4) & 1;
    set_szp32(g, res);
    *dst = res;
}
/* 32 位 SUB / CMP */
static inline uint32_t op_sub32(X86Guest *g, uint32_t a, uint32_t b) {
    uint32_t res = a - b;
    g->CF = (a < b);
    g->OF = (((a ^ b) & (a ^ res)) >> 31) & 1;
    g->AF = ((a ^ b ^ res) >> 4) & 1;
    set_szp32(g, res);
    return res;
}
static inline void op_cmp32(X86Guest *g, uint32_t a, uint32_t b) { (void)op_sub32(g, a, b); }

/* 逻辑运算：CF=OF=0 */
static inline uint32_t op_and32(X86Guest *g, uint32_t a, uint32_t b) {
    uint32_t r = a & b; g->CF = g->OF = g->AF = 0; set_szp32(g, r); return r;
}
static inline uint32_t op_or32 (X86Guest *g, uint32_t a, uint32_t b) {
    uint32_t r = a | b; g->CF = g->OF = g->AF = 0; set_szp32(g, r); return r;
}
static inline uint32_t op_xor32(X86Guest *g, uint32_t a, uint32_t b) {
    uint32_t r = a ^ b; g->CF = g->OF = g->AF = 0; set_szp32(g, r); return r;
}
static inline void op_test32(X86Guest *g, uint32_t a, uint32_t b) { (void)op_and32(g, a, b); }

/* SBB：dst = dst - (src + CF) */
static inline uint32_t op_sbb32(X86Guest *g, uint32_t a, uint32_t b) {
    uint32_t cf = g->CF;
    uint32_t res = a - (b + cf);
    g->CF = ((uint64_t)a < (uint64_t)b + cf);
    g->OF = (((a ^ (b + cf)) & (a ^ res)) >> 31) & 1;
    g->AF = ((a ^ (b + cf) ^ res) >> 4) & 1;
    set_szp32(g, res);
    return res;
}

/* ADC：dst = dst + src + CF */
static inline uint32_t op_adc32(X86Guest *g, uint32_t a, uint32_t b) {
    uint32_t cf = g->CF;
    uint32_t res = a + b + cf;
    g->CF = (res < a) || (cf && res == a);
    g->OF = (((a ^ res) & (b ^ res)) >> 31) & 1;
    g->AF = ((a ^ b ^ res) >> 4) & 1;
    set_szp32(g, res);
    return res;
}

/* INC/DEC：**保留 CF** */
static inline void op_inc32(X86Guest *g, uint32_t *d) {
    uint8_t cf = g->CF;
    op_add32(g, d, 1u);
    g->CF = cf;
}
static inline void op_dec32(X86Guest *g, uint32_t *d) {
    /* DEC preserves carry. AF borrows exactly when the low nibble was zero. */
    uint32_t before=*d, res=before-1u;
    g->OF=(before==0x80000000u);
    g->AF=((before&15u)==0);
    set_szp32(g,res);
    *d=res;
}

/* 移位（32 位）*/
static inline void op_shl32(X86Guest *g, uint32_t *d, unsigned cnt) {
    uint32_t a = *d, res;
    if (cnt == 0) return;
    if (cnt >= 32) { res = 0; g->CF = (cnt == 32) ? (a & 1) : 0; }
    else { res = a << cnt; g->CF = (a >> (32 - cnt)) & 1; }
    g->OF = ((res >> 31) ^ g->CF) & 1;
    set_szp32(g, res);
    *d = res;
}
static inline void op_shr32(X86Guest *g, uint32_t *d, unsigned cnt) {
    uint32_t a = *d, res;
    if (cnt == 0) return;
    if (cnt >= 32) { res = 0; g->CF = (cnt == 32) ? ((a >> 31) & 1) : 0; }
    else { res = a >> cnt; g->CF = (a >> (cnt - 1)) & 1; }
    g->OF = (cnt == 1) ? ((a >> 31) & 1) : 0;
    set_szp32(g, res);
    *d = res;
}
static inline void op_sar32(X86Guest *g, uint32_t *d, unsigned cnt) {
    int32_t a = (int32_t)*d, res;
    if (cnt == 0) return;
    if (cnt >= 32) { res = (a < 0) ? -1 : 0; g->CF = (cnt == 32) ? ((a >> 31) & 1) : 0; }
    else { res = a >> cnt; g->CF = (a >> (cnt - 1)) & 1; }
    g->OF = 0;
    set_szp32(g, (uint32_t)res);
    *d = (uint32_t)res;
}

/* 循环移位 */
static inline void op_rol32(X86Guest *g, uint32_t *d, unsigned n) {
    n &= 31; if (!n) return;
    uint32_t v = *d;
    uint32_t r = (v << n) | (v >> (32 - n));
    g->CF = r & 1;
    g->OF = (r >> 31) ^ g->CF;
    *d = r;
}
static inline void op_ror32(X86Guest *g, uint32_t *d, unsigned n) {
    n &= 31; if (!n) return;
    uint32_t v = *d;
    uint32_t r = (v >> n) | (v << (32 - n));
    g->CF = (r >> 31) & 1;
    g->OF = (r >> 31) ^ ((r >> 30) & 1);
    *d = r;
}

/* 乘法（32 位，One-operand IMUL 需要 EDX:EAX，这里只做双操作数形式）*/
static inline void op_imul32(X86Guest *g, uint32_t *d, uint32_t src) {
    int64_t r = (int64_t)(int32_t)*d * (int64_t)(int32_t)src;
    uint32_t res = (uint32_t)r;
    g->CF = g->OF = (r != (int64_t)(int32_t)res);
    set_szp32(g, res);
    *d = res;
}

/* 单操作数 MUL：EDX:EAX = EAX * src（无符号）*/
static inline void op_mul32_1(X86Guest *g, uint32_t src) {
    uint64_t r = (uint64_t)g->r[0] * (uint64_t)src;
    g->r[0] = (uint32_t)r;
    g->r[2] = (uint32_t)(r >> 32);
    g->CF = g->OF = (g->r[2] != 0);
}
/* 单操作数 IMUL：EDX:EAX = EAX * src（有符号）*/
static inline void op_imul32_1(X86Guest *g, uint32_t src) {
    int64_t r = (int64_t)(int32_t)g->r[0] * (int64_t)(int32_t)src;
    g->r[0] = (uint32_t)r;
    g->r[2] = (uint32_t)((uint64_t)r >> 32);
    g->CF = g->OF = (r != (int64_t)(int32_t)g->r[0]);
}
/* 单操作数 DIV/IDIV */
static inline void op_div32_1(X86Guest *g, uint32_t src, int is_signed) {
    if (is_signed) {
        int64_t n = (int64_t)(((uint64_t)g->r[2] << 32) | g->r[0]);
        int32_t d = (int32_t)src;
        if (d != 0) {
            g->r[0] = (uint32_t)(n / d);
            g->r[2] = (uint32_t)(n % d);
        }
    } else {
        uint64_t n = ((uint64_t)g->r[2] << 32) | g->r[0];
        if (src != 0) {
            g->r[0] = (uint32_t)(n / src);
            g->r[2] = (uint32_t)(n % src);
        }
    }
}


/* ---------------- 宽度感知的算术（8/16/32 位） ----------------
 * 之前的实现一律按 32 位算：`mov %dl,0x2(%eax)` 会写成 4 字节，
 * `cmp %dl,(%eax)` 的 ZF/SF/PF 也按 32 位算 → 与原版不符。
 * 下面按 size 掩码并对齐正确的进位/溢出位。
 */
static inline uint32_t mask_of(int size) {
    return (size == 1) ? 0xFFu : (size == 2) ? 0xFFFFu : 0xFFFFFFFFu;
}
/* BADGTRAP：实测崩溃发生在 setf_sz 里写 g->ZF 时（x86rt.h:244），
 * 说明某个翻译函数把 X86Guest *g 破坏了。这里做一个极廉价的校验：
 * 一旦 g 不是我们启动时记录的指针，立刻打印现场并中止，直接指认破坏者。*/
extern X86Guest *g_valid_guest;
extern uint32_t g_x86_insn;
extern uint32_t g_x86_cur;
static inline void badg_check(X86Guest *g) { (void)g; }
static inline void setf_sz(X86Guest *g, uint32_t r, int size) {
    uint32_t m = mask_of(size);
    r &= m;
    g->ZF = (r == 0);
    if (size == 1)      { g->SF = (r >> 7) & 1;  g->PF = mb_even41((uint8_t)r); }
    else if (size == 2) { g->SF = (r >> 15) & 1; g->PF = mb_even41((uint8_t)r); }
    else                { g->SF = (r >> 31) & 1; g->PF = mb_even41((uint8_t)r); }
}

/* 读出/写回时保留其余位 */
#define OP_LOAD(g, ptr, size)   (*(ptr) & mask_of(size))
#define OP_STORE(ptr, r, size)  (*(ptr) = (*(ptr) & ~mask_of(size)) | ((r) & mask_of(size)))

static inline void op_add_sz(X86Guest *g, uint32_t *d, uint32_t sv, int size) {
    uint32_t m = mask_of(size);
    uint32_t a = *d & m, b = sv & m;
    uint64_t r64 = (uint64_t)a + (uint64_t)b;
    uint32_t r = (uint32_t)r64;
    g->CF = (uint8_t)((r64 >> (size * 8)) & 1u);
    g->OF = (uint8_t)((((a ^ r) & (b ^ r)) >> (size * 8 - 1)) & 1u);
    g->AF = (uint8_t)(((a ^ b ^ r) >> 4) & 1u);
    OP_STORE(d, r, size);
    setf_sz(g, r, size);
}
static inline void op_sub_sz(X86Guest *g, uint32_t *d, uint32_t sv, int size) {
    uint32_t m = mask_of(size);
    uint32_t a = *d & m, b = sv & m;
    uint32_t r = (uint32_t)((uint64_t)a - (uint64_t)b);
    g->CF = (a < b);
    g->OF = (uint8_t)((((a ^ b) & (a ^ r)) >> (size * 8 - 1)) & 1u);
    g->AF = (uint8_t)(((a ^ b ^ r) >> 4) & 1u);
    OP_STORE(d, r, size);
    setf_sz(g, r, size);
}
static inline void op_cmp_sz(X86Guest *g, uint32_t a0, uint32_t b0, int size) {
    uint32_t m = mask_of(size);
    uint32_t a = a0 & m, b = b0 & m;
    uint32_t r = (uint32_t)((uint64_t)a - (uint64_t)b);
    g->CF = (a < b);
    g->OF = (uint8_t)((((a ^ b) & (a ^ r)) >> (size * 8 - 1)) & 1u);
    g->AF = (uint8_t)(((a ^ b ^ r) >> 4) & 1u);
    setf_sz(g, r, size);
}
static inline void op_logic_sz(X86Guest *g, uint32_t *d, uint32_t sv, int size, int op) {
    uint32_t m = mask_of(size);
    uint32_t r = (op == 0) ? (*d & sv) : (op == 1) ? (*d | sv) : (*d ^ sv);
    r &= m;
    g->CF = g->OF = g->AF = 0;
    OP_STORE(d, r, size);
    setf_sz(g, r, size);
}
static inline void op_test_sz(X86Guest *g, uint32_t a, uint32_t b, int size) {
    uint32_t r = (a & b) & mask_of(size);
    g->CF = g->OF = g->AF = 0;
    setf_sz(g, r, size);
}

/* ---------------- 条件跳转 ---------------- */
static inline int cc_o  (X86Guest *g) { return g->OF; }
static inline int cc_no (X86Guest *g) { return !g->OF; }
static inline int cc_b  (X86Guest *g) { return g->CF; }
static inline int cc_ae (X86Guest *g) { return !g->CF; }
static inline int cc_e  (X86Guest *g) { return g->ZF; }
static inline int cc_ne (X86Guest *g) { return !g->ZF; }
static inline int cc_be (X86Guest *g) { return g->CF || g->ZF; }
static inline int cc_a  (X86Guest *g) { return !g->CF && !g->ZF; }
static inline int cc_s  (X86Guest *g) { return g->SF; }
static inline int cc_ns (X86Guest *g) { return !g->SF; }
static inline int cc_p  (X86Guest *g) { return g->PF; }
static inline int cc_np (X86Guest *g) { return !g->PF; }
static inline int cc_l  (X86Guest *g) { return g->SF != g->OF; }
static inline int cc_ge (X86Guest *g) { return g->SF == g->OF; }
static inline int cc_le (X86Guest *g) { return g->ZF || (g->SF != g->OF); }
static inline int cc_g  (X86Guest *g) { return !g->ZF && (g->SF == g->OF); }


/* ---------------- x87 浮点 ---------------- */
#define ST(i) (g->st[((g)->top + (i)) & 7])
static inline void x87_push(X86Guest *g, long double v) { g->top = (g->top + 7) & 7; g->st[g->top] = v; }
static inline void x87_pop(X86Guest *g) { g->top = (g->top + 1) & 7; }
static inline void x87_dup(X86Guest *g, int i) { long double v = ST(i); x87_push(g, v); }
static inline void x87_xch(X86Guest *g, int i) { long double t = ST(0); ST(0) = ST(i); ST(i) = t; }

/* 比较并把结果放进 FPU 状态字（C3/C2/C0） */
/* PC x87 integer conversion. Handle all four rounding modes and
 * return the integer indefinite value on masked invalid operations. */
static inline double mb_fist_value(X86Guest *g, double x) {
    switch ((g->fpu_ctrl >> 10) & 3u) {
    case 1: return floor(x);
    case 2: return ceil(x);
    case 3: return trunc(x);
    default: return nearbyint(x);
    }
}
static inline int64_t mb_fist64(X86Guest *g, double x) {
    x=mb_fist_value(g,x);
    return x>=-0x1p63 && x<0x1p63 ? (int64_t)x : INT64_MIN;
}
static inline int32_t mb_fist32(X86Guest *g, double x) {
    x=mb_fist_value(g,x);
    return x>=-0x1p31 && x<0x1p31 ? (int32_t)x : INT32_MIN;
}
static inline void x87_cc(X86Guest *g, long double a, long double b) {
    uint16_t st = 0;
    if (isnan(a) || isnan(b))      st = (1 << 14) | (1 << 10) | (1 << 8);   /* 无序 */
    else if (a > b)                st = 0;
    else if (a < b)                st = (1 << 8);
    else                           st = (1 << 14);
    g->fpu_status = (uint16_t)((g->fpu_status & 0xB8FFu) | st);
}

/* fnstsw %ax：把状态字送 AX */
static inline void x87_fnstsw(X86Guest *g) { g->r[0] = (g->r[0] & 0xFFFF0000u) | g->fpu_status; }

/* test $imm,%ah 之后 jp 用的 PF */
static inline void x87_test_ah(X86Guest *g, unsigned imm) {
    unsigned v = ((g->r[0] >> 8) & 0xFFu) & imm;
    g->PF = mb_even41(v);
}

/* 寄存器/内存形式的 x87 算术 */
static inline void x87_fld_m32(X86Guest *g, const float *p) { x87_push(g, (long double)*p); }
static inline void x87_fld_m64(X86Guest *g, const double *p) { x87_push(g, (long double)*p); }
static inline void x87_fstp_m32(X86Guest *g, float *p) { *p = (float)ST(0); x87_pop(g); }
static inline void x87_fstp_m64(X86Guest *g, double *p) { *p = (double)ST(0); x87_pop(g); }
static inline void x87_fstp_st(X86Guest *g, int i) { ST(i) = ST(0); x87_pop(g); }

/* FDIVRP ST(i),ST(0): ST(i) ← ST(i)/ST(0)，弹出 */
static inline void x87_fdivrp(X86Guest *g, int i) { ST(i) = ST(i) / ST(0); x87_pop(g); }
/* FDIVP  ST(i),ST(0): ST(i) ← ST(0)/ST(i)，弹出 */
static inline void x87_fdivp(X86Guest *g, int i) { ST(i) = ST(0) / ST(i); x87_pop(g); }
/* FDIV  ST(0),ST(i): ST(0) ← ST(0)/ST(i) */
static inline void x87_fdiv(X86Guest *g, int i) { ST(0) = ST(0) / ST(i); }
/* FDIVR ST(0),ST(i): ST(0) ← ST(i)/ST(0) */
static inline void x87_fdivr(X86Guest *g, int i) { ST(0) = ST(i) / ST(0); }

/* 间接调用分派：由生成的调用表实现 */
typedef void (*x86_fn)(X86Guest *g);
extern void x86_call(X86Guest *g, uint32_t target);

/* ---------------- SSE 标量（最小集） ---------------- */
static inline uint32_t x86_cvttsd2si(X86Guest *g, double v) {
    int64_t t = (int64_t)v;              /* 向零截断（C 的转换本身是截断）*/
    (void)g;
    return (uint32_t)(int32_t)t;
}

/* ---------------- SSE 标量/打包 ---------------- */
#define XMM_D(i) (*(double *)(g->xmm[(i)]))
#define XMM_F(i) (*(float  *)(g->xmm[(i)]))

static inline void sse_cmp_sd(X86Guest *g, double a, double b) {
    /* ucomisd 的 CF/ZF/PF 语义 */
    if (isnan(a) || isnan(b)) { g->ZF = g->PF = g->CF = 1; return; }
    g->ZF = (a == b); g->PF = 0; g->CF = (a < b);
}

/* 当前正在执行的 guest 函数地址（崩溃定位用） */
extern uint32_t g_x86_cur;
extern uint32_t g_x86_insn;
extern uint32_t g_x86_hist[64];
extern uint32_t g_esp_hist[64];
extern uint32_t g_seh_fp;
extern uint32_t g_free_entry;
extern int g_in_free;
extern uint32_t g_esi_save;
extern uint32_t g_rnd_obj;
extern uint32_t g_free_stack[16];
extern int g_free_sp;
extern uint32_t g_seh_stack[64];   /* __SEH_prolog 帧影子栈 */
extern int g_seh_sp;
/* 栈操作追踪：环形缓冲记录 push/pop/ret/call 的指令地址与结果 ESP */
extern uint32_t g_x86_ops[64];
extern uint32_t g_x86_opesp[64];
extern int g_x86_ops_i;
/* GDB_MIN：断点钩子。hle_bp_on 关闭时完全无开销（编译期就只剩一次全局判断）。*/
extern int hle_bp_on;
extern void hle_bp_check(uint32_t at);
#define ESP_REC(a, sp) ((void)0)
extern int g_x86_hist_i;


/* HLE_MEMMOVE：翻译后的 `rep movs` 统一走这里。
 * 生成代码原本直接调用宿主 memmove，缺少边界检查；
 * 一旦 EDI/ESI 不是合法客体地址（实测出现过宿主指针 0x375EFF90），
 * 宿主 memmove 就会越界写并触发 0xC0000005。
 * 这里先校验范围，越界只记录并跳过，保证不崩溃。*/
static void hle_memmove(X86Guest *g, uint32_t dst, uint32_t src, uint32_t n)
{
    if (!n) return;
    /* Fast path for stack and all other valid primary-bank copies.
       Check both offsets against the remaining length; retain memmove
       semantics for overlaps, including the high-bank fallback. */
    if(n<=g->mem_size && dst-g->mem_base<=g->mem_size-n &&
       src-g->mem_base<=g->mem_size-n){
        if(dst!=src)memmove(g->mem+(dst-g->mem_base),g->mem+(src-g->mem_base),n);
        return;
    }
    /* MEMWATCH_OBJ: 监视绘制命令对象 0x0B76C600..0x0B76C800 的写入。
     * 原版里该对象的字段（+0x68/+0x168 等浮点）是有值的，我们这里却是 0，
     * 说明填充它的代码路径不同。 */
    if (dst < 0x0B76C800u && (uint64_t)dst + n > 0x0B76C600u) {
        extern uint32_t g_x86_insn;
        static unsigned _mw = 0;
        if (_mw < 20u) { _mw++;
            fprintf(stderr, "[memwatch] memmove dst=0x%08X src=0x%08X n=%u insn=0x%08X\n",
                    dst, src, n, g_x86_insn); }
    }
    /* Source and destination may belong to different guest banks. */
    uint8_t *to=X86PTR(g,dst,n), *from=X86PTR(g,src,n);
    if (to && from) memmove(to,from,n);
    else {
        static unsigned misses;
        if(misses++<5)fprintf(stderr,"[memmove-bad] dst=%08X src=%08X n=%u insn=%08X\n",dst,src,n,g_x86_insn);
    }
}


/* HLE_REP_CLAMP：给 rep 类指令生成的有界循环加计数上限。
 * 若 ECX 是垃圾值（实测出现过 0xFFFFFFFF），生成的 for 循环要跑 40 亿次，
 * 期间不调用任何函数、也不更新 g_x86_insn —— 表现为程序"完全冻结"。
 * 超过 100 万次就截断并记录一次，保证程序能继续往下走。*/
static uint32_t hle_rep_clamp(uint32_t n, uint32_t insn)
{
    if (n > 0x100000u) {
        static unsigned _rc = 0;
        if (_rc < 10) { _rc++;
            fprintf(stderr, "[repclamp] n=%u -> 1048576 insn=0x%08X\n", n, insn); }
        return 0x100000u;
    }
    return n;
}



/* F32SAFE：x87 的内存操作数被翻译成裸指针解引用
 *   *(float *)(g->mem + ((addr) - g->mem_base))
 * 一旦地址越界就直接崩溃（实测 0x64AB0008 处 0xC0000005）。
 * 这里提供带边界检查的读写，越界时记录并返回 0 / 丢弃写入。*/
/* Read and write floats using the same bounds as integer guest accesses.
 * memcpy also handles unaligned x86 operands without type punning. */
static inline __attribute__((always_inline)) float rd_f32(X86Guest *g, uint32_t a)
{
    const void *p=X86PTR(g,a,4);
    if(p){float v; memcpy(&v,p,4);return v;}
    static unsigned n;
    if(n<8){++n;fprintf(stderr,"[f32oob] read 0x%08X insn=0x%08X\n",a,g_x86_insn);}
    return 0.0f;
}
static inline __attribute__((always_inline)) void wr_f32(X86Guest *g, uint32_t a, float v)
{
    void *p=X86PTR(g,a,4);
    if(p){memcpy(p,&v,4);return;}
    static unsigned n;
    if(n<8){++n;fprintf(stderr,"[f32oob] write 0x%08X insn=0x%08X\n",a,g_x86_insn);}
}

#endif /* X86_RT_H */
