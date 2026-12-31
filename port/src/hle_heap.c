/* 简单堆：bump 分配 + 头部记录大小 + 空闲链表复用 */
#include "x86rt.h"
#include <stdio.h>
#include "mb_psvmem.h"
#include <string.h>
/* VITA_SHIM */
#ifdef __vita__
#include "vita_win.h"
#else
#include <windows.h>
#endif

extern unsigned char *g_mem;
static unsigned g_committed = 0x60000000u;   /* boot2.c 启动时已把 GUEST_SIZE(1.5GB) 全部提交，
                                              * 原来这里从 256MB 起算，导致 mem_size 被压到 288MB，
                                              * operator new 在 44 万次分配后抛 bad_alloc。*/

static X86Guest *g_heap_g = 0;
unsigned g_commit_roundup(unsigned want)
{
    unsigned need = (want + 0x1FFFFFFu) & ~0x1FFFFFFu;
    if (need <= g_committed) return 1;
    if (need > 0x60000000u) return 0;
    if (!VirtualAlloc(g_mem + g_committed, need - g_committed,
                      MEM_COMMIT, PAGE_READWRITE)) return 0;
    g_committed = need;
    if (g_heap_g) g_heap_g->mem_size = need;   /* 同步边界 */
    fprintf(stderr, "[heap] committed %u MB\n", need >> 20);
    return 1;
}

#define HLE_HEAP_BASE 0x08000000u
#define HLE_HEAP_END  0x5FD00000u   /* MEMEXPAND 回退 */   /* 与 GUEST_SIZE(0x48000000) 匹配，避免落在未提交内存 */   /* 扩容：原 0x2FD00000 只够用到 761MB */   /* COM 假对象从 0x2FE00000 起，这里多要 13MB */
#define HLE_FREE_MAX 262144   /* 自由链表容量：16384 太小，14.7 万次释放后大量块被丢弃，导致堆涨到 1.6GB */
#define HLE_HDR       16u
#define HLE_SCRATCH   0x0F000000u   /* 16MB 共享临时区（大分配共用）*/
#define HLE_SCRATCH_SZ 0x00F00000u
#define HLE_BIG       0x00100000u   /* >=1MB 视为大块 */

uint32_t g_heap_bump_fast = 0;   /* 便宜的可读副本，供热路径用 */
static uint32_t g_bump = HLE_HEAP_BASE;
/* HEAPBASE_ADAPT: 堆基址必须落在实际客体内存内 */
static uint32_t g_heap_base = HLE_HEAP_BASE;
static uint32_t g_heap_limit = 0;   /* HEAP_LIMIT_ADAPT: 0 = 用 mem_size */
static uint32_t g_free_ptr[HLE_FREE_MAX];
static uint32_t g_free_size[HLE_FREE_MAX];
static int g_free_n = 0;
static int g_alloc_n = 0;
static int g_free_ok = 0;
static int g_free_rej = 0;
static int g_big_n = 0;
static int g_high_log = 0;


void hle_heap_set_guest(X86Guest *g)
{
    g_heap_g = g;
    /* HEAPBASE_ADAPT: 客体内存小于 128MB 时把堆起点降到 16MB，
     * 否则所有分配都会越界被拒（Vita 48MB 时就踩了这个坑：
     * D3D 设备对象建不出来 → 游戏弹「Direct3D 初始化失败」）。*/
    if (g && g->mem_size && g->mem_size <= 0x10000000u) {
        g_heap_base = 0x00800000u;   /* 镜像结束在 0x7B3500，8MB 起安全 */
        g_heap_limit = g->mem_size - 0x00400000u;   /* ADDR_FIX：顶部-4MB */
        if (g_bump == HLE_HEAP_BASE) g_bump = g_heap_base;
        fprintf(stderr, "[heap] 堆基址自适应 -> 0x%08X（客体内存 %u MB）\n",
                g_heap_base, (unsigned)(g->mem_size >> 20));
    } else if (g && g->mem_size) {
        /* PC（1.5GB）：原来 g_heap_limit 一直是 0，实测 bump 到 0x12000000（288MB）
         * 就分配失败 → operator new 抛 bad_alloc → 初始化停在 res=17。
         * 这里显式给一个接近内存上限的值。*/
        g_heap_limit = g->mem_size - 0x04000000u;   /* 留 64MB 给栈/对象 */
        fprintf(stderr, "[heap] PC 上限设为 0x%08X（%u MB）\n",
                g_heap_limit, (unsigned)(g_heap_limit >> 20));
    }
}

static void al_record(uint32_t insn, uint32_t n);

/* PRERESERVED_SCRATCH: the fallback block MUST exist before the heap runs dry;
 * allocating it from inside the exhaustion path just recurses and fails. */
uint32_t g_fb_cand = 0;   /* 候选软件帧缓冲地址 */
uint32_t g_cand_list[64];  /* 所有 >=600KB 的分配 */
int g_cand_n = 0;
uint32_t g_cand_size[64];
static uint32_t g_oom_scratch = 0;
uint32_t hle_heap_alloc(uint32_t n);
static uint32_t g_heap_wall = 0;
void hle_heap_set_hi(uint32_t wall, uint32_t limit);
static uint32_t hle_heap_alloc_inner(uint32_t n);
uint32_t hle_heap_reserve_scratch(uint32_t n)
{
    uint32_t save = 0;
    if (g_oom_scratch) return g_oom_scratch;
    g_oom_scratch = hle_heap_alloc(n);
    (void)save;
    fprintf(stderr, "[scratch] 预留 %u 字节应急块 -> 0x%08X\n", n, g_oom_scratch);
    return g_oom_scratch;
}

/* Validate all paths, including the free list and in-place growth. */
static int heap_fits(uint32_t hdr, uint32_t n)
{
    uint64_t end = (uint64_t)hdr + HLE_HDR + n;
    if (hdr < g_heap_base || !g_heap_g || !n || end > g_heap_limit) return 0;
    if (g_heap_g->mem_size == MB_PRIMARY_END &&
        hdr < MB_PRIMARY_END && end > MB_HEAP_FENCE) return 0;
    return mb_span(g_heap_g, hdr, (uint64_t)n + HLE_HDR) != NULL;
}
#define BLOCK_TAG 0x4D42414Cu
static int heap_active(uint32_t p)
{
    if (!g_heap_g || p < g_heap_base + HLE_HDR || p >= g_bump ||
        (p & 15u) || RD32(g_heap_g, p - HLE_HDR + 4u) != (BLOCK_TAG ^ p)) return 0;
    uint32_t size = RD32(g_heap_g, p - HLE_HDR);
    uint32_t capacity = RD32(g_heap_g, p - HLE_HDR + 8u);
    return size && size <= capacity && capacity - size < HLE_HDR + 32u &&
           (uint64_t)p + capacity <= g_bump && heap_fits(p - HLE_HDR, capacity);
}
static void heap_mark(uint32_t p, uint32_t size, uint32_t capacity)
{
    /* Never report an unsplittable tail to _msize or realloc copy. */
    WR32(g_heap_g, p - HLE_HDR, size);
    WR32(g_heap_g, p - HLE_HDR + 8u, capacity);
    WR32(g_heap_g, p - HLE_HDR + 4u, BLOCK_TAG ^ p);
}
uint32_t hle_heap_alloc_inner(uint32_t n)
{
    int i, best = -1;
    uint32_t bestsz = 0xFFFFFFFFu;
    /* SW51M: 5129248 字节分配时栈回溯 */
    if (n >= 0x00400000u) {
        static unsigned _sw = 0;
        if (_sw < 5u) {
            _sw++;
            uint32_t _sp = g_valid_guest ? g_valid_guest->r[4] : 0u;
            int _k, _c = 0;
            fprintf(stderr, "[sw51m] #%u n=%u esp=0x%08X rets:", _sw, n, _sp);
            if (g_valid_guest && _sp > 0x1000u && _sp + 256u < g_valid_guest->mem_size) {
                for (_k = 0; _k < 64; _k++) {
                    uint32_t _v = RD32(g_valid_guest, _sp + (uint32_t)_k * 4u);
                    if (_v >= 0x00400000u && _v < 0x007B3000u) {
                        fprintf(stderr, " 0x%08X", _v);
                        if (++_c >= 10) break;
                    }
                }
            }
            fprintf(stderr, "\n");
        }
    }
    if (n > 0x04000000u) {
        static unsigned _ba = 0;
        if (_ba < 10) { _ba++;
            extern uint32_t g_bt[64]; extern int g_bt_n;
            int _k, _n2 = g_bt_n;
            if (_n2 > 16) _n2 = 16;
            fprintf(stderr, "[bigalloc] n=%u (0x%08X) insn=0x%08X bt:", n, n, g_x86_insn);
            for (_k = 0; _k < _n2; _k++) fprintf(stderr, " 0x%08X", g_bt[_k]);
            fprintf(stderr, "\n"); }
    }
    /* SCRATCH_BIG：荒谬的大分配（实测 0x468BBDB4 / 0x297C818C，都是"指针当长度"）
     * 不再返回 0 —— 返回 0 会让 CRT 抛 "string too long"，异常传播把加载状态卡死。
     * 改为返回一块固定的 32MB 暂存区，让调用方拿到有效指针继续走。*/
    /* BIG_THRESHOLD_FIX: 原来 >64MB 就返回 32MB 假缓冲，
     * 导致 139MB 的包被截断（数据错乱）。改为 192MB 以下走正常分配。 */
    if (n > 0x0C000000u) {
        static unsigned _sb = 0;
        if (_sb < 8) { _sb++;
            fprintf(stderr, "[bigreject2] n=%u (0x%08X) 超出客体内存，拒绝\n", n, n); }
        return 0u;
    }
    /* BIGREJECT：超过 64MB 的请求一律拒绝。
     * 实测客体 CRT 会把堆指针当成长度来申请 1.1GB（块头被写坏），
     * 这类请求必然失败，直接返回 0 比让它把堆挤爆更好。*/
    if (n > 0x0C000000u) { static unsigned _br = 0;
        /* BIGREJECT_BT：把请求 696MB 的调用栈打出来，确认是哪个资源在申请。*/
        if (_br < 8) { _br++;
            extern uint32_t g_bt[64]; extern int g_bt_n; int _k;
            fprintf(stderr, "[bigreject] n=%u (0x%08X) insn=0x%08X bt:", n, n, g_x86_insn);
            for (_k = g_bt_n - 8; _k < g_bt_n; _k++)
                if (_k >= 0 && _k < 64) fprintf(stderr, " %X", g_bt[_k]);
            fprintf(stderr, "\n");
        }
        return 0u; }
    /* MIDALLOC：记录 >=1MB 的分配及其指令地址，定位"反复申请大缓冲"的来源 */
    if (n >= 0x00100000u) {
        static unsigned _ma = 0;
        static unsigned long _tot = 0;
        _tot += n;
        if (_ma < 60) { _ma++;
            { extern uint32_t g_bt[64]; extern int g_bt_n; int _k;
              fprintf(stderr, "[midalloc] #%u allocs=%d n=%u total=%lu insn=0x%08X bt:",
                      _ma, g_alloc_n, n, _tot, g_x86_insn);
              for (_k = g_bt_n - 10; _k < g_bt_n; _k++)
                  if (_k >= 0 && _k < 64) fprintf(stderr, " %X", g_bt[_k]);
              fprintf(stderr, "\n"); } }
    }
    if (n == 0) n = 1;
    n = (n + 15u) & ~15u;
    /* Search released blocks before testing the high-water mark.
     * No internal texture ring: two live surfaces must never alias. */
    g_alloc_n++;
    al_record(g_x86_insn, n);
    if ((g_alloc_n % 5000) == 0)
        fprintf(stderr, "[heap] allocs=%d bump=0x%08X free=%d insn=0x%08X n=%u\n", g_alloc_n, g_bump, g_free_n, g_x86_insn, n);


    /* 最佳适配复用：大块请求扫全表，小块只看前 64 个与末尾 64 个 */
    { int scan = (n >= 0x10000u || g_free_n <= 512) ? g_free_n : 64;
      for (i = 0; i < scan; i++) {
          if (g_free_size[i] >= n && g_free_size[i] < bestsz && heap_fits(g_free_ptr[i] - HLE_HDR, g_free_size[i]) &&
              /* COMSKIP: 不复用 COM 区内的块（游戏 memset 会清我们的对象）*/
              !(g_free_ptr[i] >= 0x03D00000u && g_free_ptr[i] < 0x03F10000u)) {
              best = i; bestsz = g_free_size[i];
              if (bestsz == n) break; } }
      { int tail = g_free_n > 64 ? g_free_n - 64 : 0;
        for (i = tail; i < g_free_n; i++) {
            if (g_free_size[i] >= n && g_free_size[i] < bestsz && heap_fits(g_free_ptr[i] - HLE_HDR, g_free_size[i]) &&
                !(g_free_ptr[i] >= 0x03D00000u && g_free_ptr[i] < 0x03F10000u)) {
                best = i; bestsz = g_free_size[i];
                if (bestsz == n) break; } } } }

    if (best >= 0) {
        uint32_t p = g_free_ptr[best];
        /* CAND_BOTH_PATHS: also record large blocks served from the free list,
         * otherwise g_cand_n stays 0 and the draw-diff test never runs. */
        if (bestsz >= 600000u && g_cand_n < 64) {
            g_cand_list[g_cand_n] = p;
            g_cand_size[g_cand_n] = bestsz;
            g_cand_n++;
        }
        /* A small object must not consume an entire freed atlas. */
        if(bestsz-n>=HLE_HDR+32u){
            g_free_ptr[best]=p+n+HLE_HDR;
            g_free_size[best]=bestsz-n-HLE_HDR;
            WR32(g_heap_g,p+n+4,0u);
            bestsz=n;
        }else{
            g_free_ptr[best]=g_free_ptr[g_free_n-1];
            g_free_size[best]=g_free_size[g_free_n-1];
            --g_free_n;
        }
        heap_mark(p,n,bestsz);
        return p;
    }

    /* Jump over the guest stack, COM and TLS as a single reserved region.
     * A failed allocation must not consume the remaining primary space. */
    { uint32_t need = n + HLE_HDR, hdr = g_bump;
      if (!heap_fits(hdr,n) && g_heap_wall && hdr < g_heap_wall)
          hdr = g_heap_wall;
      if (!heap_fits(hdr,n) || !g_commit_roundup(hdr + need)) {
          static unsigned failures;
          if (++failures <= 12 || !(failures % 1000u))
              fprintf(stderr,"[bound] #%u n=%u bump=0x%08X limit=0x%08X free=%d at=0x%08X\n",
                      failures,n,g_bump,g_heap_limit,g_free_n,g_x86_insn);
          return 0;
      }
      if (hdr != g_bump)
          fprintf(stderr,"[heapjump] 0x%08X -> 0x%08X esp=0x%08X\n",
                  g_bump,hdr,g_heap_g->r[4]);
      g_bump = hdr;
      /* FBALLOC_TRACE: a software framebuffer is ~640x480x2/3/4 bytes.
       * Record the returned address of such allocations so we can inspect
       * whether the game draws into them. */
      if (n >= 600000u && g_cand_n < 64) {
          g_cand_list[g_cand_n] = g_bump + HLE_HDR;
          g_cand_size[g_cand_n] = n;
          g_cand_n++;
      }
      if (n >= 600000u && n <= 1320000u) {
          static unsigned _fa = 0;
          if (n == 0x00100000u) g_fb_cand = g_bump + HLE_HDR;
          if (_fa < 12) { _fa++;
              fprintf(stderr, "[fballoc] n=%u -> 0x%08X insn=0x%08X\n",
                      n, g_bump + HLE_HDR, g_x86_insn); }
      }
      hdr = g_bump;
      g_bump += need;
    g_heap_bump_fast = g_bump;
      heap_mark(hdr + HLE_HDR, n, n);
      return hdr + HLE_HDR; } }

uint32_t hle_heap_size(uint32_t p)
{
    uint32_t sz;
    if (!heap_active(p)) return 0;
    sz = RD32(g_heap_g, p - HLE_HDR);
    if (sz == 0 || sz > 0x10000000u) return 0;
    return sz;
}

/* HSTAT：导出一份堆统计，供宿主看门狗打印（诊断卡在宿主侧循环时使用）。*/
void hle_heap_stats(int *out)
{
    out[0] = g_alloc_n;
    out[1] = g_free_n;
    out[2] = (int)(g_bump & 0x7FFFFFFF);
}

/* ALSITE：按调用点聚合分配次数与总字节，找出"分配多、回收少"的热点。
 * 只在高频路径上做两次整数加法，开销可忽略。*/
#define AL_N 512
static uint32_t g_al_site[AL_N];
static uint32_t g_al_cnt[AL_N];
static uint32_t g_al_bytes[AL_N];

static void al_record(uint32_t insn, uint32_t n)
{
    /* 直接散列到槽位：冲突时累加到同一槽（近似统计，但绝不会因表满而丢样本）*/
    unsigned h = (insn >> 2) & (AL_N - 1u);
    if (g_al_cnt[h] == 0) g_al_site[h] = insn;
    g_al_cnt[h]++;
    g_al_bytes[h] += n;
}

void hle_dump_al_sites(void)
{
    int i, k;
    fprintf(stderr, "[alsite] 分配热点（按次数）:\n");
    for (k = 0; k < 8; k++) {
        int best = -1; uint32_t bc = 0;
        for (i = 0; i < AL_N; i++)
            if (g_al_cnt[i] > bc && g_al_cnt[i] >= 20u) { bc = g_al_cnt[i]; best = i; }
        if (best < 0) break;
        fprintf(stderr, "  insn=0x%08X count=%u bytes=%u\n",
                g_al_site[best], g_al_cnt[best], g_al_bytes[best]);
        (void)best;
    }
}

uint32_t hle_heap_extend(uint32_t p, uint32_t n)
{
    uint32_t sz;
    if (!heap_active(p) || n > 0x0C000000u) return 0;
    sz = RD32(g_heap_g, p - HLE_HDR);
    if (sz == 0 || sz > 0x10000000u) return 0;
    uint32_t capacity = RD32(g_heap_g, p - HLE_HDR + 8u);
    n = (n + 15u) & ~15u;
    if (n <= sz) return p;
    if (n > capacity) {
        if (p + capacity != g_bump || !heap_fits(p - HLE_HDR, n)) return 0;
        g_bump += (n - capacity);
        g_heap_bump_fast = g_bump;
        capacity = n;
    }
    heap_mark(p, n, capacity);
    return p;
}

void hle_heap_free(uint32_t p)
{
    uint32_t sz = 64u;
    static int rr = 0;
    if (!heap_active(p) || p == g_oom_scratch) {
        static unsigned _bf = 0;
        g_free_rej++;
        if (_bf < 8) { _bf++;
            fprintf(stderr, "[badfree] p=0x%08X insn=0x%08X\n", p, g_x86_insn); }
        return;
    }
    sz = RD32(g_heap_g, p - HLE_HDR + 8u);
    WR32(g_heap_g, p - HLE_HDR + 4u, 0u);
    /* TAILRECLAIM */
    /* Coalesce the two neighbors, including blocks immediately
       below the top. Never span the reserved stack or the bank wall. */
    if(g_free_n<=1024 || sz>=65536 || p+sz==g_bump){
        int joins=0;
        for(int i=0;i<g_free_n;){
            uint32_t q=g_free_ptr[i],k=g_free_size[i];
            uint32_t merged=k+HLE_HDR+sz;
            if((p+sz==q-HLE_HDR || q+k==p-HLE_HDR) &&
               heap_fits((q<p?q:p)-HLE_HDR,merged)){
                p=p<q?p:q;sz=merged;
                --g_free_n;
                g_free_ptr[i]=g_free_ptr[g_free_n];
                g_free_size[i]=g_free_size[g_free_n];
                if(++joins>=2)break;
                continue;
            }
            ++i;
        }
    }
    if(p+sz==g_bump){
        g_bump=p-HLE_HDR;
        g_heap_bump_fast=g_bump;
        return;
    }
    if (g_free_n >= HLE_FREE_MAX) {
        g_free_ptr[rr]  = p;
        g_free_size[rr] = sz;
        rr = (rr + 1) % HLE_FREE_MAX;
        return;
    }
    g_free_ptr[g_free_n] = p;
    g_free_size[g_free_n] = sz;
    g_free_n++;
    g_free_ok++;
    if ((g_free_ok % 4096) == 0)
        fprintf(stderr, "[heapfree] ok=%d rej=%d free_n=%d\n", g_free_ok, g_free_rej, g_free_n);
}



/* NORUSE：给"必须独占"的缓冲（纹理像素、渲染目标）用，绕开下面的池化复用。
 * 坑：BIGBUF_REUSE 让所有 1024x512 纹理都拿到同一块 0x09793F00，
 * 于是每张贴图互相覆盖、渲染目标也全糊在一起。*/
uint32_t hle_heap_alloc_noreuse(uint32_t n)
{
    return hle_heap_alloc_inner(n);
}

/* ALLOCFAIL_LOG: 包装分配器，记录失败原因（游戏把 new 返回 0 当作致命错误） */
uint32_t hle_heap_alloc(uint32_t n)
{
    /* Concurrent character files and background sheets must never share
       a live allocation, even if the requests have identical sizes. */
    uint32_t r = hle_heap_alloc_inner(n);

    if (n >= 0x100000u) {
        static unsigned _ba = 0;
        if (_ba < 10u) { _ba++;
            fprintf(stderr, "[bigalloc] n=%u (%.1f MB) insn=0x%08X\n",
                    n, n / 1048576.0, g_x86_insn); }
    }
    /* (BIGBUF_REUSE 已移到函数开头，先于分配判断) */
    /* ALLOC_WATCH: 抓绘制命令对象 0x0B76C650 的分配点 */
    if (r >= 0x0B76C600u && r <= 0x0B76C700u) {
        extern uint32_t g_bt[64]; extern int g_bt_n;
        static unsigned _aw = 0;
        if (_aw < 6u) { _aw++;
            int _k; int _lo = g_bt_n - 10; if (_lo < 0) _lo = 0;
            fprintf(stderr, "[allocw] ALLOC_WATCH r=0x%08X n=%u bt:", r, n);
            for (_k = _lo; _k < g_bt_n && _k < 64; _k++)
                fprintf(stderr, " %X", g_bt[_k]);
            fprintf(stderr, "\n"); }
    }
    /* ZERO_SMALL_ALLOC: 小对象分配后清零。翻译版偶尔漏跑构造函数，
     * 字段会残留旧内存内容（实测 0x15 被当成指针 → 空虚表死循环）。 */
    if (r && n && n <= 8192u) {
        unsigned char *addr = mb_span(g_heap_g,r,n);
        if (addr) memset(addr,0,n);
    }
    if (r == 0u && n > 0u) {
        static unsigned _af = 0;
        _af++;
        if (_af <= 12u)
            fprintf(stderr, "[allocfail] #%u n=%u bump=0x%08X limit=0x%08X mem=%u\n",
                    _af, n, g_bump, g_heap_limit,
                    g_heap_g ? (unsigned)g_heap_g->mem_size : 0u);
    }
    return r;
}


/* CDRAM_HI：高端段（CDRAM）接入后，堆可以跨过主块末尾继续往上分配。
 * 但单次分配不能跨越主块/高端段的边界（两块内存不连续），
 * 所以越过边界时把 bump 对齐到边界再分配。 */
    /* 主块末尾的客体地址（0 表示无高端段） */

void hle_heap_set_hi(uint32_t wall, uint32_t limit)
{
    g_heap_wall = wall;
    g_heap_limit = limit;
    fprintf(stderr, "[heap] 高端段接入：墙=0x%08X 上限=0x%08X（%.1f MB）\n",
            wall, limit, (limit - g_heap_base) / 1048576.0);
}
