/* P2-B 启动：绕过 CRT，直接调用 WinMain
 *
 * CRT 初始化（堆/TLS/argv/R6016 那套）与游戏本身无关，
 * 我们已用 HLE 提供了等价环境，直接从 WinMain 开始。
 */
extern int d9_frame_count;   /* REALFPS */
#include "x86rt.h"
#include "mb_psvmem.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* VITA_SHIM：Vita 上没有 windows.h，用 vita_win.h 提供最小兼容层。*/
#ifdef __vita__
#include "vita_win.h"
#else
#include <windows.h>
#endif

void hle_init(X86Guest *g);
void hle_dump_stats(void);
int x86_call_ret(X86Guest *g, uint32_t target);
int load_pe(const char *path, unsigned guest_size);
void pe_set_mem(unsigned char *mem, unsigned size);

/* VITA_MEMSIZE：Vita 整机只有 512MB 内存，不可能分配 1.5GB。
 * 实测游戏堆高水位约 228MB（bump=238,906,768），PE 镜像 1.4MB，
 * 加上纹理/帧缓冲，320MB 足够。*/
#ifdef __vita__
#define GUEST_SIZE 0x04000000u   /* 64 MB（唯一能启动的配置）*/
#else
#define GUEST_SIZE 0x60000000u   /* PC：1.5GB 预留 */
#endif
#define WINMAIN    0x0040D240u

unsigned char *g_mem;


#ifndef __vita__  /* NOVITA_ONFAULT：Vita 上没有 SEH */
static LONG WINAPI on_fault(EXCEPTION_POINTERS *ep)
{
    extern uint32_t g_x86_cur;
    extern uint32_t g_x86_insn;
    extern uint32_t g_x86_hist[64];
    extern int g_x86_hist_i;
    extern volatile unsigned long g_calls_total;
extern volatile unsigned long g_main_calls;
extern volatile unsigned long g_res_calls;
extern void hle_heap_stats(int *);
    extern int hle_thread_stat(void);
    int _hs[3];
    extern volatile int g_xc_phase;

extern volatile unsigned long g_calls_total;
extern int g_alloc_n;
extern int g_free_n;
extern int g_q_head;
    int k;
    fprintf(stderr, "\n[fault] guest_func=0x%08X insn=0x%08X host=0x%08X code=0x%08X\n",
            (unsigned)g_x86_cur, (unsigned)g_x86_insn,
            (unsigned)(uintptr_t)ep->ExceptionRecord->ExceptionAddress,
            (unsigned)ep->ExceptionRecord->ExceptionCode);
    fprintf(stderr, "[fault] 调用栈: ");
    for (k = 1; k <= 10; k++)
        fprintf(stderr, "0x%08X ", g_x86_hist[(g_x86_hist_i - k) & 63]);
    fprintf(stderr, "\n");
    /* FAULTREGS：打印宿主寄存器与异常访问地址，用来判定 memcpy 的坏参数 */
    { CONTEXT *c = ep->ContextRecord;
      fprintf(stderr, "[fault] host regs: eax=%08X ebx=%08X ecx=%08X edx=%08X esi=%08X edi=%08X ebp=%08X esp=%08X\n",
              (unsigned)c->Eax, (unsigned)c->Ebx, (unsigned)c->Ecx, (unsigned)c->Edx,
              (unsigned)c->Esi, (unsigned)c->Edi, (unsigned)c->Ebp, (unsigned)c->Esp);
      fprintf(stderr, "[fault] access: %08X %08X\n",
              (unsigned)(uintptr_t)ep->ExceptionRecord->ExceptionInformation[0],
              (unsigned)(uintptr_t)ep->ExceptionRecord->ExceptionInformation[1]); }
    fflush(stderr);
    _Exit(70);
    return EXCEPTION_EXECUTE_HANDLER;
}
#endif  /* NOVITA_ONFAULT */

/* WATCHDOG：客体陷入"纯 guest 代码死循环"时不会调用任何导入，日志完全静止、
 * 无法定位。这个宿主线程每 2 秒打印当前客体指令地址与调用历史。*/
extern volatile int g_xc_phase;
extern void hle_heap_stats(int *);
extern int hle_thread_stat(void);
static void *g_wd_guest = 0;
DWORD g_main_tid = 0;   /* HOSTPROF: 主线程 ID，用于宿主侧采样 */
X86Guest *g_valid_guest = 0;
X86Guest *g_wd_guest_p = 0;

extern uint32_t g_bt[64];
extern int g_bt_n;

#ifndef __vita__  /* NOVITA_ON_WATCHDOG */
static DWORD WINAPI on_watchdog(LPVOID p)
{
    /* LIVEBUF_HOOK 已停用（诊断用，且拖慢启动）*/





    extern volatile unsigned long g_main_calls;
    extern volatile unsigned long g_res_calls;
    extern volatile unsigned long g_c41, g_c4e;
    extern volatile unsigned long g_crt_hits[6];
    extern volatile unsigned long g_cnt_createfile, g_cnt_d3dxeffect;
    extern volatile unsigned long g_file_bytes;
    extern volatile unsigned long g_uniq_n;
    extern volatile unsigned long g_top_cnt[1024];
    extern volatile unsigned long g_top_addr[1024];
    extern volatile uint32_t g_seq_t[32];
    extern volatile int g_seq_i;
    extern volatile unsigned long g_nullc_cnt[512];
    extern volatile unsigned long g_nullc_addr[512];
    extern volatile unsigned long g_nulli_cnt[512];
    extern volatile unsigned long g_nulli_addr[512];
    extern volatile unsigned long g_crt_bkt[64];
    extern volatile unsigned long g_crt_bkt_addr[64];
    extern volatile unsigned long g_mc_cnt[64];
    extern volatile unsigned long g_mc_site[64];
    extern volatile unsigned long g_calls_total;
    int _hs[3];
    extern uint32_t g_x86_cur, g_x86_insn, g_x86_hist[64];
    extern int g_x86_hist_i;
    (void)p;
    for (;;) {
        Sleep(2000);
        /* ALDUMP：堆用到 1.3GB 以上时，打印分配站点排行，看谁在吃内存。*/
        { static int _al_done = 0;
          int _st[3];
          { extern void hle_heap_stats(int *); hle_heap_stats(_st); }
          if (!_al_done && _st[2] > 0x50000000u) {
              _al_done = 1;
              { extern void hle_dump_al_sites(void); hle_dump_al_sites(); }
          } }
        /* HOSTPROF: 每 2 秒挂起主线程一次，取其宿主 EIP 做直方图。*/
        { static uint32_t _pc[512]; static uint32_t _pa[512]; static int _pn = 0;
          static int _samples = 0; int _i4, _q4;
          if (g_main_tid) {
              HANDLE _th = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT, FALSE, g_main_tid);
              if (_th) {
                  CONTEXT _ctx; _ctx.ContextFlags = CONTEXT_CONTROL | CONTEXT_INTEGER;
                  if (SuspendThread(_th) != (DWORD)-1) {
                      if (GetThreadContext(_th, &_ctx)) {
                          uint32_t _eip = (uint32_t)_ctx.Eip;
                          for (int _noprof = 0; _noprof < 0; _noprof++)  if (_pa[_i4] == _eip) { _pc[_i4]++; break; }
                          if (_i4 == _pn && _pn < 512) { _pa[_pn] = _eip; _pc[_pn] = 1; _pn++; }
                          _samples++;
                      }
                      ResumeThread(_th);
                  }
                  CloseHandle(_th);
              }
          }
          if (_samples >= 15) {
              _samples = 0;
              fprintf(stderr, "[hostprof] ");
              for (_q4 = 0; _q4 < 5; _q4++) {
                  int _b4 = -1; uint32_t _bv4 = 0;
                  for (_i4 = 0; _i4 < _pn; _i4++) if (_pc[_i4] > _bv4) { _bv4 = _pc[_i4]; _b4 = _i4; }
                  if (_b4 < 0 || !_bv4) break;
                  fprintf(stderr, "0x%06X=%u ", _pa[_b4], _bv4);
                  _pc[_b4] = 0;
              }
              fprintf(stderr, "\n"); fflush(stderr);
          } }
        /* TOPSAMPLE: g_bt[g_bt_n-1] 是当前真正在执行的目标（x86_call 会出栈）。*/
        { extern uint32_t g_bt[64]; extern int g_bt_n;
          static uint32_t _sc[512]; static uint32_t _sa[512]; static int _sn = 0;
          int _i3, _q3;
          uint32_t _cp = (g_bt_n > 0 && g_bt_n <= 64) ? g_bt[g_bt_n - 1] : 0u;
          for (_i3 = 0; _i3 < _sn; _i3++) if (_sa[_i3] == _cp) { _sc[_i3]++; break; }
          if (_i3 == _sn && _sn < 512) { _sa[_sn] = _cp; _sc[_sn] = 1; _sn++; }
          fprintf(stderr, "[topsample] n=%d ", g_bt_n);
          for (_q3 = 0; _q3 < 5; _q3++) {
              int _b3 = -1; uint32_t _bv3 = 0;
              for (_i3 = 0; _i3 < _sn; _i3++) if (_sc[_i3] > _bv3) { _bv3 = _sc[_i3]; _b3 = _i3; }
              if (_b3 < 0 || !_bv3) break;
              fprintf(stderr, "0x%08X=%u ", _sa[_b3], _bv3);
              _sc[_b3] = 0;
          }
          fprintf(stderr, "\n"); fflush(stderr); }
        uint32_t _rg[5] = {0,0,0,0,0};
        if (g_wd_guest) {
            uint32_t *_r = (uint32_t *)g_wd_guest;   /* X86Guest.r[0..7] 在前 8 个字段 */
            _rg[0] = _r[0]; _rg[1] = _r[1]; _rg[2] = _r[4]; _rg[3] = _r[6]; _rg[4] = _r[7];
        }
        /* RIPSAMPLE: guest is not executing (insn frozen, calls frozen), so the
     * host must be stuck somewhere outside x86_call. Suspend the main thread
     * once per watchdog tick and print its RIP. */
    /* RIPSAMPLE_OFF: suspending the main thread every 2s left it blocked
     * (observed 16s CPU in 900s wall time). Disabled. */
    { static int _rs = 0;
      if (0) { _rs++;
        HANDLE _th = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT, FALSE, g_main_tid);
        if (_th) {
            CONTEXT _ctx;
            if (SuspendThread(_th) != (DWORD)-1) {
                memset(&_ctx, 0, sizeof(_ctx));
                _ctx.ContextFlags = CONTEXT_CONTROL;
                if (GetThreadContext(_th, &_ctx))
                    fprintf(stderr, "[rip] 0x%08X\n", (unsigned)_ctx.Eip);
                ResumeThread(_th);
            }
            CloseHandle(_th);
        } }
    }
    /* SPARSERIP: one sample every 30 watchdog ticks (~60s) is cheap enough
     * not to stall the main thread, but still tells us where it runs. */
    { static unsigned _sr = 0;
      if (0 && (++_sr % 5u) == 0u) {
        HANDLE _th = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT, FALSE, g_main_tid);
        if (_th) {
            CONTEXT _ctx;
            if (SuspendThread(_th) != (DWORD)-1) {
                memset(&_ctx, 0, sizeof(_ctx));
                _ctx.ContextFlags = CONTEXT_CONTROL;
                if (GetThreadContext(_th, &_ctx))
                    fprintf(stderr, "[sparserip] 0x%08X calls=%lu main=%lu res=%lu\n",
                            (unsigned)_ctx.Eip, g_calls_total, g_main_calls, g_res_calls);
                ResumeThread(_th);
            }
            CloseHandle(_th);
        } } }
    /* STACKDUMP: print the live guest call stack (g_bt) so we can see what
     * the frame loop actually calls. */
    { static unsigned _sd = 0;
      if ((++_sd % 20u) == 1u) {
          extern int g_bt_n;
          extern uint32_t g_bt[64];
          int _n = g_bt_n; int _i;
          if (_n > 12) _n = 12;
          fprintf(stderr, "[stack] ");
          for (_i = 0; _i < _n; _i++) fprintf(stderr, "0x%08X ", (unsigned)g_bt[_i]);
          fprintf(stderr, "\n");
      } }
    /* FBDUMP_WD: dump the software framebuffer every 20 ticks so we have an
     * artefact of what the game painted, even if Present never accumulates. */
    { static unsigned _fd = 0;
      if ((++_fd % 20u) == 0u) {
          extern int hle_dump_fb(const char *);
          if (hle_dump_fb("ux0:data/mbaacc/rebuild_gameframe.ppm"))
              fprintf(stderr, "[fbdump] ux0:data/mbaacc/rebuild_gameframe.ppm written (tick %u)\n", _fd);
      } }
    /* STRCHECK2: these strings exist in the exe (.data) but the guest seemed
     * to see them as empty. Dump them once to verify section loading. */
    { static int _sc = 0;
      if (!_sc) { _sc = 1;
          uint32_t addrs[4] = { 0x00534F38u, 0x00535914u, 0x00535920u, 0x0053592Cu };
          int k;
          for (k = 0; k < 4; k++) {
              uint32_t a = addrs[k];
              char buf[48]; int i = 0;
              while (i < 47) { uint8_t c = *(uint8_t *)(g_mem + a + (uint32_t)i); buf[i] = (char)c; if (!c) break; i++; }
              buf[i] = 0;
              fprintf(stderr, "[strcheck] 0x%08X = '%s'\n", a, buf);
          } } }
    /* CANDDUMP: dump the candidate framebuffer (1MB allocation from the
     * renderer at 0x4C200F) as a 512x512 PPM to see whether it holds an image. */
    /* CANDRANK: sample every >=600KB buffer and report which one has actual
     * content (the software renderer's target should stand out). */
    { static unsigned _cr = 0;
      extern uint32_t g_cand_list[64]; extern uint32_t g_cand_size[64]; extern int g_cand_n;
      if (((++_cr % 20u) == 0u) && g_cand_n > 0) {
          int _k, _best = -1; unsigned long _bnz = 0;
          for (_k = 0; _k < g_cand_n; _k++) {
              uint32_t _a = g_cand_list[_k], _sz = g_cand_size[_k];
              unsigned long _nz = 0; uint32_t _q;
              if (_a + _sz > GUEST_SIZE) continue;
              for (_q = 0; _q < _sz && _q < 0x00080000u; _q += 4u)
                  if (g_mem[_a + _q] || g_mem[_a + _q + 1] || g_mem[_a + _q + 2]) _nz++;
              if (_nz > _bnz) { _bnz = _nz; _best = _k; }
          }
          fprintf(stderr, "[candrank] n=%d best=%d(0x%08X) nz=%lu\n",
                  g_cand_n, _best, _best >= 0 ? g_cand_list[_best] : 0, _bnz);
          if (_best >= 0) {
              extern uint32_t g_fb_cand; g_fb_cand = g_cand_list[_best];
          }
      } }
    { static unsigned _cd = 0;
      extern uint32_t g_fb_cand;
      if (g_fb_cand && ((++_cd % 20u) == 0u)) {
          FILE *_f = fopen("ux0:data/mbaacc/rebuild_cand.ppm", "wb");
          if (_f) {
              unsigned _i;
              fprintf(_f, "P6\n512 512\n255\n");
              for (_i = 0; _i < 512u * 512u; _i++) {
                  uint32_t _o = g_fb_cand + _i * 4u;
                  if (_o + 3u >= GUEST_SIZE) break;
                  fputc(g_mem[_o + 2], _f);
                  fputc(g_mem[_o + 1], _f);
                  fputc(g_mem[_o + 0], _f);
              }
              fclose(_f);
              fprintf(stderr, "[canddump] ux0:data/mbaacc/rebuild_cand.ppm written (src=0x%08X)\n", g_fb_cand);
          } } }
    /* SCREEN_DUMP: 0x08000010 is the buffer the software drawing primitive
     * writes into (proved by draw-diff). Dump it as 640x480 BGRA. */
    { static unsigned _sd = 0;
      if (((++_sd % 20u) == 0u)) {
          FILE *_f = fopen("ux0:data/mbaacc/rebuild_screen.ppm", "wb");
          if (_f) {
              unsigned _i;
              uint32_t _src = 0x08000010u;
              fprintf(_f, "P6\n640 480\n255\n");
              for (_i = 0; _i < 640u * 480u; _i++) {
                  uint32_t _o = _src + _i * 4u;
                  if (_o + 3u >= GUEST_SIZE) break;
                  fputc(g_mem[_o + 2], _f);
                  fputc(g_mem[_o + 1], _f);
                  fputc(g_mem[_o + 0], _f);
              }
              fclose(_f);
              fprintf(stderr, "[screendump] ux0:data/mbaacc/rebuild_screen.ppm written\n");
          } } }
    hle_heap_stats(_hs);
        { extern void hle_dump_top(void); hle_dump_top(); }
        fprintf(stderr, "[crthits] malloc=%lu free=%lu memcpy=%lu memmove=%lu fill=%lu strlen=%lu\n",
                g_crt_hits[0], g_crt_hits[1], g_crt_hits[2], g_crt_hits[3], g_crt_hits[4], g_crt_hits[5]);
        { int _i2, _b2, _j2; unsigned long _v2[5] = {0,0,0,0,0}; uint32_t _a2[5] = {0,0,0,0,0};
          for (_j2 = 0; _j2 < 5; _j2++) {
              _b2 = -1;
              for (_i2 = 0; _i2 < 64; _i2++)
                  if (g_mc_cnt[_i2] > _v2[_j2]) { _v2[_j2] = g_mc_cnt[_i2]; _b2 = _i2; }
              if (_b2 < 0) break;
              _a2[_j2] = (uint32_t)g_mc_site[_b2];
              g_mc_cnt[_b2] = 0;
          }
          fprintf(stderr, "[malloccaller] 前5: ");
          for (_j2 = 0; _j2 < 5; _j2++) if (_v2[_j2]) fprintf(stderr, "0x%08X=%lu ", _a2[_j2], _v2[_j2]);
          fprintf(stderr, "\n"); }
        { int _bi, _bk, _j; unsigned long _bv[5] = {0,0,0,0,0}; uint32_t _ba[5] = {0,0,0,0,0};
          for (_j = 0; _j < 5; _j++) {
              _bk = -1;
              for (_bi = 0; _bi < 64; _bi++)
                  if (g_crt_bkt[_bi] > _bv[_j]) { _bv[_j] = g_crt_bkt[_bi]; _bk = _bi; }
              if (_bk < 0) break;
              _ba[_j] = (uint32_t)g_crt_bkt_addr[_bk];
              g_crt_bkt[_bk] = 0;   /* 取出后清零，避免重复 */
          }
          { /* IATWATCH：启动时 IAT 槽已正确打上补丁（0x10000010 等），但运行中
         * 0x4E69E3 的 `CALL [0x51B030]` 跳到了 0 —— 说明有东西把 IAT 清零了。
         * 这里持续监视，首次发现变化时打印。*/
          extern X86Guest *g_wd_guest_p;
          static int _iat_bad = 0;
          if (g_wd_guest_p) { extern void hle_iat_guard(X86Guest *); hle_iat_guard(g_wd_guest_p); }
          if (!_iat_bad && g_wd_guest_p && g_x86_cur != 0u) {
              uint32_t _v = RD32(g_wd_guest_p, 0x0051B030u);
              if (_v != 0x10000010u) {
                  _iat_bad = 1;
                  fprintf(stderr, "[iatwatch] 0x51B030 变成 0x%08X（insn=0x%08X cur=0x%08X）\n",
                          _v, g_x86_insn, g_x86_cur);
              }
          } }
        { static int _sd = 0; int _sk;
          if (_sd < 24 && g_seq_i > 64) { _sd++;
              fprintf(stderr, "[seq] 最近32次: ");
              for (_sk = 0; _sk < 32; _sk++)
                  fprintf(stderr, "%X ", (unsigned)g_seq_t[(g_seq_i - 32 + _sk) & 31]);
              fprintf(stderr, "\n"); } }
        fprintf(stderr, "[fcount] CreateFile=%lu D3DXEffect=%lu uniq=%lu\n",
                g_cnt_createfile, g_cnt_d3dxeffect, g_uniq_n);
        { int _ti, _tb, _tj; unsigned long _tv[16] = {0}; uint32_t _ta[16] = {0};
          for (_tj = 0; _tj < 16; _tj++) {
              _tb = -1;
              for (_ti = 0; _ti < 1024; _ti++)
                  if (g_top_cnt[_ti] > _tv[_tj]) { _tv[_tj] = g_top_cnt[_ti]; _tb = _ti; }
              if (_tb < 0) break;
              _ta[_tj] = (uint32_t)g_top_addr[_tb];
              g_top_cnt[_tb] = 0;
          }
          fprintf(stderr, "[top] 累计最热: ");
          for (_tj = 0; _tj < 16; _tj++) if (_tv[_tj]) fprintf(stderr, "0x%08X=%lu ", _ta[_tj], _tv[_tj]);
          fprintf(stderr, "\n"); }
        /* TITLESTATE：标题子状态与场景号（0x77C240=标题子状态，0x55D1D0=场景） */
        /* INPUT_POKE：0x481110（标题"等按键"）在 0x74D988/98C/9C8/9CC 任一非零时
         * 返回 -1 → 切到主菜单(scene 2)。这里直接置位，验证"标题→菜单"这条链。*/
        if (g_wd_guest_p) {
            static unsigned _pk = 0;
            _pk++;
            /* NO_INPUTPOKE：0x74D988 是 FUN_00481110 的四个"中止"全局之一。
             * 每 3 拍强写 1 会让 logo 序列不断被判结束（dec3=1），
             * 永远走不到自然的标题菜单。改为默认不干预。*/
            if (0 && (_pk % 3u) == 1u) {
                WR32(g_wd_guest_p, 0x0074D988u, 1u);
                fprintf(stderr, "[inputpoke] 0x74D988 := 1（模拟开始键）\n");
            }
        }
        if (g_wd_guest_p) {
            fprintf(stderr, "[title] scene=%u sub=%u dec3=%u 77187C=%u 771880=%u 76E728=%u t23c=%u t800=%u t988=%u c24c=0x%08X menu=0x%X\n",
                    (unsigned)RD32(g_wd_guest_p, 0x0055D1D0u),
                    (unsigned)RD32(g_wd_guest_p, 0x0077C240u),
                    (unsigned)RD8(g_wd_guest_p, 0x0055DEC3u),
                    (unsigned)RD32(g_wd_guest_p, 0x0077187Cu),
                    (unsigned)RD32(g_wd_guest_p, 0x00771880u),
                    (unsigned)RD32(g_wd_guest_p, 0x0076E728u),
                    (unsigned)RD32(g_wd_guest_p, 0x0077C23Cu),
                    (unsigned)RD32(g_wd_guest_p, 0x0074D800u),
                    (unsigned)RD32(g_wd_guest_p, 0x0074D988u),
                    (unsigned)RD32(g_wd_guest_p, 0x0077C24Cu),
                    (unsigned)RD32(g_wd_guest_p, 0x0055D20Au));
            /* 离屏对象 [0x77C24C] 的前 8 个 dword（看里面是不是 D3D 纹理指针） */
            { uint32_t _o = RD32(g_wd_guest_p, 0x0077C24Cu);
              if (_o > 0x1000u && (uint64_t)_o + 0x40u < (uint64_t)g_wd_guest_p->mem_size) {
                  static unsigned _oc = 0;
                  int _q;
                  _oc++;
                  if ((_oc % 3u) == 1u) {
                      fprintf(stderr, "[c24c] obj=0x%08X dwords:", _o);
                      for (_q = 0; _q < 8; _q++)
                          fprintf(stderr, " %08X", RD32(g_wd_guest_p, _o + (uint32_t)_q * 4u));
                      fprintf(stderr, "  +0x30..:"); 
                      for (_q = 12; _q < 16; _q++)
                          fprintf(stderr, " %08X", RD32(g_wd_guest_p, _o + (uint32_t)_q * 4u));
                      fprintf(stderr, "\n");
                      /* 再看下一层：obj[1] 指向的对象（dump 宽一点，找像素指针） */
                      { uint32_t _n = RD32(g_wd_guest_p, _o + 4u);
                        if (_n > 0x1000u && (uint64_t)_n + 0x100u < (uint64_t)g_wd_guest_p->mem_size) {
                            fprintf(stderr, "[c24c]   -> 0x%08X dwords:", _n);
                            for (_q = 0; _q < 32; _q++) {
                                if ((_q % 8) == 0 && _q)
                                    fprintf(stderr, "\n[c24c]      +%02X:", _q * 4);
                                fprintf(stderr, " %08X", RD32(g_wd_guest_p, _n + (uint32_t)_q * 4u));
                            }
                            fprintf(stderr, "\n"); } }
                  } }
        } }
        { int _ni, _nb, _nj; unsigned long _nv[4] = {0,0,0,0}; uint32_t _na[4] = {0,0,0,0};
          for (_nj = 0; _nj < 4; _nj++) {
              _nb = -1;
              for (_ni = 0; _ni < 512; _ni++)
                  if (g_nullc_cnt[_ni] > _nv[_nj]) { _nv[_nj] = g_nullc_cnt[_ni]; _nb = _ni; }
              if (_nb < 0) break;
              _na[_nj] = (uint32_t)g_nullc_addr[_nb];
              g_nullc_cnt[_nb] = 0;
          }
          { int _qi, _qb, _qj; unsigned long _qv[4] = {0,0,0,0}; uint32_t _qa[4] = {0,0,0,0};
          for (_qj = 0; _qj < 4; _qj++) {
              _qb = -1;
              for (_qi = 0; _qi < 512; _qi++)
                  if (g_nulli_cnt[_qi] > _qv[_qj]) { _qv[_qj] = g_nulli_cnt[_qi]; _qb = _qi; }
              if (_qb < 0) break;
              _qa[_qj] = (uint32_t)g_nulli_addr[_qb];
              g_nulli_cnt[_qb] = 0;
          }
          fprintf(stderr, "[nullinsn] ");
          for (_qj = 0; _qj < 4; _qj++) if (_qv[_qj]) fprintf(stderr, "0x%08X=%lu ", _qa[_qj], _qv[_qj]);
          fprintf(stderr, "\n"); }
        fprintf(stderr, "[nullcallers] ");
          for (_nj = 0; _nj < 4; _nj++) if (_nv[_nj]) fprintf(stderr, "0x%08X=%lu ", _na[_nj], _nv[_nj]);
          fprintf(stderr, "\n"); }
        fprintf(stderr, "[crtbk] 前5: ");
          for (_j = 0; _j < 5; _j++) if (_bv[_j]) fprintf(stderr, "0x%08X=%lu ", _ba[_j], _bv[_j]);
          fprintf(stderr, "\n"); }
        /* STALL_BT：主循环计数若与上次相同，说明卡住了，打印最近调用回溯 */
        { static unsigned long _lastmain = 0; static int _stuck = 0;
          extern uint32_t g_bt[64]; extern int g_bt_n;
          unsigned long _cm = g_main_calls;
          if (_cm == _lastmain) { _stuck++; } else { _stuck = 0; _lastmain = _cm; }
          if (_stuck == 2 || _stuck == 4) { int _k, _n2 = g_bt_n < 12 ? g_bt_n : 12;
              fprintf(stderr, "[stall] main=%lu 未推进，回溯:", _cm);
              for (_k = 0; _k < _n2; _k++) fprintf(stderr, " %08X", (unsigned)g_bt[_k]);
              fprintf(stderr, "\n"); } }
        fprintf(stderr, "[wd] phase=%d insn=0x%08X cur=0x%08X frames=%d alloc=%d free=%d bump=%d thr=%d calls=%lu main=%lu res=%lu r41=%lu r4e=%lu regs=%08X/%08X/%08X/%08X/%08X\n",
                (int)g_xc_phase,
                (unsigned)g_x86_insn, (unsigned)g_x86_cur, d9_frame_count,
                _hs[0], _hs[1], _hs[2], hle_thread_stat(), g_calls_total, g_main_calls, g_res_calls, g_c41, g_c4e,
                _rg[0], _rg[1], _rg[2], _rg[3], _rg[4],
                (unsigned)g_x86_hist[(g_x86_hist_i - 1) & 63]);
        (void)0;
        fflush(stderr);
        /* MALLOCCHURN：0x4E15A6 是 CRT malloc 扩容路径里的 CALL 0x4E51C0。
         * 看门狗一半以上采样落在这里，说明程序在持续做分配。
         * 抓一次当时调用栈，找出是谁在反复申请内存。*/
        { static int _mc_done = 0;
          if (!_mc_done && g_x86_insn == 0x004E15A6u) {
              int _k;
              _mc_done = 1;
              fprintf(stderr, "[mallocchurn] 调用栈:");
              for (_k = g_bt_n - 12; _k < g_bt_n; _k++)
                  if (_k >= 0 && _k < 64) fprintf(stderr, " %X", g_bt[_k]);
              fprintf(stderr, "\n");
              fflush(stderr);
          } }
        /* MAINSTALL：main 计数停止增长时，打印当时的调用栈（定位卡住的初始化调用）*/
        { static unsigned long _prev_main = 0; static int _still = 0; static int _dumped = 0;
          if (g_main_calls == _prev_main) {
              if (++_still == 3 && !_dumped) {
                  int _k;
                  _dumped = 1;
                  fprintf(stderr, "[mainstall] 主循环计数停在 %lu，调用栈:", g_main_calls);
                  for (_k = g_bt_n - 10; _k < g_bt_n; _k++)
                      if (_k >= 0 && _k < 64) fprintf(stderr, " %X", g_bt[_k]);
                  fprintf(stderr, "\n");
                  fflush(stderr);
              }
          } else { _prev_main = g_main_calls; _still = 0; }
        }
    }
    return 0;
}
#endif  /* NOVITA_ON_WATCHDOG */
#ifndef __vita__  /* NOVITA_INSTALL */
void on_watchdog_install(void) { CreateThread(NULL, 0, on_watchdog, NULL, 0, NULL); }
#else
void on_watchdog_install(void) { }
#endif   /* 必须保留：关掉它进程会直接死 */

#ifdef __vita__
/* Retail build uses the buffered stderr log only. */
static void mb_clocks46(int set);
void mb_start45(const char *phase){(void)phase;}
#define PROG(x) ((void)0)
#else
#define PROG(x) ((void)0)
#define mb_start45(x) ((void)0)
#endif

/* BIGSTACK: Vita 主线程栈只有 256KB 左右，而翻译后的客体函数每个都吃宿主栈，
 * 深层嵌套几千层就爆 —— 表现为"进入某个函数时立刻段错误"
 * （实测固定崩在 hle_extract_slurp 入口）。
 * 把游戏主逻辑放到 4MB 栈的独立线程里跑。*/
#ifdef __vita__
static int game_main_impl(int argc, char **argv)
#else
int main(int argc, char **argv)
#endif
{
#ifdef __vita__  /* VITA_INIT_MODULES */
    /* 顺序很重要：先加载模块 → 再建目录/重定向日志 → 再写 marker。
     * 这些都必须在 main 里做，不能放构造函数（见 pal_vita.c 的说明）。*/

    mb_start45("main");
    { extern int sceSysmoduleLoadModule(unsigned short);
      sceSysmoduleLoadModule(0x0004);
      sceSysmoduleLoadModule(0x0008);
      sceSysmoduleLoadModule(0x0016);
    }
    mb_start45("modules");
    { extern void vita_log_redirect(void); vita_log_redirect(); }
    mb_start45("log");
#endif
#ifndef __vita__
    static char host_log[1<<20];
    setvbuf(stderr,host_log,_IOFBF,sizeof host_log);
#endif
    static X86Guest g;   /* VITA_STATIC_GUEST：避免占用主线程栈 */

    uint32_t esp;
    char cmdline[] = "mbaa.exe";
    uint32_t p_cmd;

    /* VirtualAlloc：预留 1GB 地址空间，先提交前 320MB，堆增长时再按需提交。
   这样能突破 calloc 的宿主内存限制。*/
    /* VAPROBE: bisect the largest single reservation this process can get. */
#ifndef __vita__  /* VITA_NO_PROBE：Vita 上探测最大块会把堆搞碎，
                   导致随后的 224MB 预留失败（实测 [boot] VirtualAlloc 预留失败）*/
    { uint32_t _lo = 0x10000000u, _hi = 0xE0000000u, _mid; int _i;
      for (_i = 0; _i < 8; _i++) {
          _mid = _lo + (_hi - _lo) / 2u;
          void *_p = VirtualAlloc(NULL, _mid, MEM_RESERVE, PAGE_READWRITE);
          if (_p) { _lo = _mid; VirtualFree(_p, 0, MEM_RELEASE); }
          else _hi = _mid;
      }
      fprintf(stderr, "[vaprobe] largest single reservation = %u MB\n", (unsigned)(_lo >> 20));
      fflush(stderr);   /* LOGFLUSH_ALL */
#endif  /* VITA_NO_PROBE */ }
    /* HI_FIRST: 先分配高端段，再分配主块。
     * 原来主块先占了大块连续区域，导致高端段经常分配失败
     * （[det] mem_hi=0x00000000），于是只剩 64MB，
     * 加载 5MB 的 EFF21/EF21 就崩，且每次运行成败不同。*/
    unsigned char *g_hi_pre = 0;
#ifdef __vita__
    g_hi_pre = (unsigned char *)VirtualAlloc(NULL, 0x04000000u,  /* HI64: 112MB 也被 ko_name 预加载打满 */
                                             MEM_RESERVE, PAGE_READWRITE);
    fprintf(stderr, "[mempt] 预分配高端段 64MB -> %s\n",
            g_hi_pre ? "成功" : "失败");
#endif
    g_mem = (unsigned char *)VirtualAlloc(NULL, GUEST_SIZE,
                                          MEM_RESERVE, PAGE_READWRITE);
    if (!g_mem) { fprintf(stderr, "[boot] VirtualAlloc 预留失败\n"); return 2; }
    if (!VirtualAlloc(g_mem, GUEST_SIZE, MEM_COMMIT, PAGE_READWRITE)) {
        fprintf(stderr, "[boot] 首次提交失败\n"); return 3; }
    /* 首次提交由 hle_heap.c 跟踪 */

    mb_start45("reserve");
    PROG("stage3: guest memory allocated");
    fflush(stderr);   /* LOGFLUSH_ALL */
    if (!g_mem) { fprintf(stderr, "[boot] 内存分配失败\n"); return 2; }

    /* PAGETIME：测量 1.5GB 提交后首次触碰（缺页）需要多久。
     * 若耗时显著，说明 70% 的空闲时间主要由缺页/换页造成。*/
    { unsigned long _t0 = GetTickCount();
      /* ZEROFIX: 原来只每 4096 字节碰一个字节（测缺页），并没有清零！
       * 于是 99.98% 的客体内存是 memalign 返回的复用垃圾 ——
       * 每次运行内容都不同，导致崩溃点随机漂移
       * （实测 31072 / 31189 / 31772 / 32241 / 32610 各不同）。
       * PC 上 VirtualAlloc 给的是保证清零的页，这就是两边行为差异的根源。*/
      memset(g_mem, 0, GUEST_SIZE);   /* 整块清零，与 VirtualAlloc 语义对齐 */
      fprintf(stderr, "[pagetime] 触碰 %u MB 用时 %lu ms\n",
              (unsigned)(GUEST_SIZE >> 20), GetTickCount() - _t0); }
    mb_start45("clear");
    pe_set_mem(g_mem, GUEST_SIZE);
    /* VITA_PE_PATH：Vita 上从记忆卡加载同一个 PE（1,400,832 字节的那个版本，
     * 函数地址表与它匹配；gamedata 里的 Rev140 是 11 MB 的另一个版本，不能用）。*/
#ifdef __vita__
    if (!load_pe("ux0:data/mbaacc/gamedata/MBAACC.exe", GUEST_SIZE))
#else
    if (!load_pe("F:/ghidra_work/MBAACC.exe", GUEST_SIZE))
#endif

        fprintf(stderr, "[boot] 警告：PE 加载失败\n");

    memset(&g, 0, sizeof(g));
    g.mem = g_mem;
    g.mem_base = 0;
    g.mem_size = GUEST_SIZE;
    g.teb = 0x007FF000u;

    #ifndef __vita__  /* NOVITA_SEH */
    SetUnhandledExceptionFilter(on_fault);
#endif
    /* WATCHDOG：详见 on_watchdog 注释 */
    /* MB_NOWD=1 可关闭看门狗：它每 2 秒扫描直方图并打印，
 * 会扰动运行时序，导致同样的输入出现不同执行路径。 */
 { extern void on_watchdog_install(void);
   if (!getenv("MB_NOWD")) on_watchdog_install();  PROG("stage4: PE loaded");}
    /* PRECHECK: verify the .rdata name slots right after mapping and before
     * any guest code runs (loader bug vs. guest zeroing). */
    { uint32_t _a[3] = { 0x00535914u, 0x00535920u, 0x00534F38u }; int _k;
      for (_k = 0; _k < 3; _k++) {
          uint32_t _v = _a[_k];
          char _b[40]; int _i = 0;
          while (_i < 39) { unsigned char _c = g_mem[_v + (uint32_t)_i];
                            _b[_i] = (char)_c; if (!_c) break; _i++; }
          _b[_i] = 0;
          fprintf(stderr, "[precheck] 0x%08X = '%s'\n", _v, _b);
      } }
    g_wd_guest = (void *)&g;
    g_wd_guest_p = &g;
    g_valid_guest = &g;
    g_main_tid = GetCurrentThreadId();   /* HOSTPROF */
    /* APIMAP：打印常见阻塞 API 的宿主地址，便于把 hostprof 的 EIP 对应到函数名。*/
#ifndef __vita__  /* NOVITA_APIMAP：PC 专用诊断 */
    { HMODULE _k = GetModuleHandleA("kernel32.dll");
      HMODULE _n = GetModuleHandleA("ntdll.dll");
      fprintf(stderr, "[apimap] MODBASE exe=0x%08X\n", (unsigned)(uintptr_t)GetModuleHandleA(NULL));
      fprintf(stderr, "[apimap] kernel32=0x%08X ntdll=0x%08X\n",
              (unsigned)(uintptr_t)_k, (unsigned)(uintptr_t)_n);
      if (_k) {
          fprintf(stderr, "[apimap] Sleep=0x%08X WFS=0x%08X WFSE=0x%08X ReadFile=0x%08X WriteFile=0x%08X\n",
                  (unsigned)(uintptr_t)GetProcAddress(_k, "Sleep"),
                  (unsigned)(uintptr_t)GetProcAddress(_k, "WaitForSingleObject"),
                  (unsigned)(uintptr_t)GetProcAddress(_k, "WaitForSingleObjectEx"),
                  (unsigned)(uintptr_t)GetProcAddress(_k, "ReadFile"),
                  (unsigned)(uintptr_t)GetProcAddress(_k, "WriteFile"));
      }
      if (_n) {
          fprintf(stderr, "[apimap] NtWaitForSingleObject=0x%08X NtDelayExecution=0x%08X\n",
                  (unsigned)(uintptr_t)GetProcAddress(_n, "NtWaitForSingleObject"),
                  (unsigned)(uintptr_t)GetProcAddress(_n, "NtDelayExecution"));
      } }
#endif  /* NOVITA_APIMAP */
    /* STRDUMP：打印 0x4BEB50 用到的几个字符串常量 */
    { uint32_t _addrs[6] = {0x00535034u, 0x0053BC4Cu, 0x00513588u, 0x0051B60Cu, 0x00538874u, 0x004D7B30u}; static uint32_t _sa2[1] = {0x00518270u}; (void)_sa2;;
      int _k2, _j2;
      for (_k2 = 0; _k2 < 6; _k2++) {
          uint32_t _a = _addrs[_k2];
          fprintf(stderr, "[strdump] 0x%08X '", _a);
          for (_j2 = 0; _j2 < 48; _j2++) {
              char _c = (char)g_mem[_a + (uint32_t)_j2];
              if (!_c) break;
              fputc((_c >= 32 && _c < 127) ? _c : '.', stderr);
          }
          fprintf(stderr, "'\n");
      } }
    mb_start45("pe");
    hle_init(&g);
    mb_start45("hle");
    /* DETDUMP：打印每次运行可能不同的关键输入，用于判断随机性来源。
     * 连跑两三次对比这几行就能定位是哪个输入在变。*/

#ifdef __vita__  /* VITA_MEMPT：单块上限受预算限制，改用"主块 + 高端段"两块各 64MB。
     * X86PTR 天然支持高端段（va >= mem_hi_base 时走 mem_hi），
     * hle_heap_set_hi 把堆的墙/上限设成主块末尾/高端段末尾，
     * 于是堆超过 64MB 后会继续在第二块里分配。*/
    { extern void hle_heap_set_hi(uint32_t, uint32_t);
      /* HI32: 64+64=128MB 时第二块常常分配失败（[det] mem_hi=0x00000000），
     * 于是只剩 64MB，加载 5MB 的 EFF00/EFF01 就崩。缩到 32MB 提高成功率。*/
      unsigned char *_hi = g_hi_pre;   /* HI_FIRST: 用预分配的那块 */
      if (_hi) {
          g.mem_hi      = _hi;
          g.mem_hi_base = GUEST_SIZE;
          g.mem_hi_size = 0x04000000u;   /* HI64 */
          memset(_hi, 0, 0x04000000u);   /* HI64 */
          hle_heap_set_hi(GUEST_SIZE, GUEST_SIZE + 0x04000000u);   /* HI64 */
          fprintf(stderr, "[mempt] 高端段 64MB 已接入 base=0x%08X 总容量 %u MB\n",
                  (unsigned)GUEST_SIZE, (unsigned)((GUEST_SIZE + g.mem_hi_size) >> 20));
      } else {
    /* DETMOVE: 移到高端段分配之后再打印 */
    fprintf(stderr, "[det] g_mem=0x%08X mem_size=0x%08X mem_hi=0x%08X hi_base=0x%08X\n",
            (unsigned)(uintptr_t)g_mem, (unsigned)g.mem_size,
            (unsigned)(uintptr_t)g.mem_hi, (unsigned)g.mem_hi_base);
          fprintf(stderr, "[mempt] 高端段分配失败（保持单块 %u MB）\n",
                  (unsigned)(GUEST_SIZE >> 20));
      } }
#endif

    /* IATCHECK：0x4E69E3 处 `CALL [0x51B030]`（GetLastError）实测跳到 0，
     * 说明该 IAT 槽没有被正确打补丁。这里检查几个关键槽。*/
    fprintf(stderr, "[meminfo] mem=0x%08X base=0x%08X size=0x%08X\n",
            (unsigned)(uintptr_t)g.mem, g.mem_base, g.mem_size);
    { uint32_t _sa[6] = {0x0051B030u, 0x0051B034u, 0x0051B02Cu, 0x0051B038u, 0x0051B054u, 0x0051B19Cu};
      int _si;
      for (_si = 0; _si < 6; _si++)
          fprintf(stderr, "[iatcheck] 0x%08X = 0x%08X\n", _sa[_si], RD32(&g, _sa[_si])); }

    /* 命令行字符串放进 guest 内存 */
    p_cmd = 0x00FF2000u;
    memcpy(g_mem + p_cmd, cmdline, sizeof(cmdline));

    /* 栈：模拟 call main 之后的布局
     *   [esp]   = 返回地址
     *   [esp+4] = hInstance, [esp+8] = hPrevInstance,
     *   [esp+12]= lpCmdLine, [esp+16]= nCmdShow
     */
    /* Use the same stack for argument setup and entry, outside the guest heap. */
    esp = (GUEST_SIZE == MB_PRIMARY_END ? MB_STACK_TOP : GUEST_SIZE - 0x00800000u) - 20u;
    fprintf(stderr,"[rebuild-r76] stack=0x%08X reserved=[0x%08X,0x%08X)\n",esp,MB_HEAP_FENCE,MB_PRIMARY_END);
    *(uint32_t *)(g_mem + esp + 0)  = 0xDEAD0000u;
    *(uint32_t *)(g_mem + esp + 4)  = 0x00400000u;
    *(uint32_t *)(g_mem + esp + 8)  = 0;
    *(uint32_t *)(g_mem + esp + 12) = p_cmd;
    *(uint32_t *)(g_mem + esp + 16) = 1;
    g.r[4] = esp;

    /* 先初始化栈保护 cookie，否则 __security_check_cookie 会判定被破坏 */
    { extern int x86_call_ret(X86Guest *g, uint32_t t);
      x86_call_ret(&g, 0x004EBB32u);
      fprintf(stderr, "[boot] cookie 已初始化: [0x54B458]=0x%08X [0x54B45C]=0x%08X\n",
              *(uint32_t *)(g_mem + 0x54B458), *(uint32_t *)(g_mem + 0x54B45C)); }
    /* 初始化 CRT 的 TLS 索引（跳过 CRT 后它保持 -1，导致 _getptd 失败）*/
    { extern int x86_call_ret(X86Guest *g, uint32_t t);
      uint32_t idx;
      x86_call_ret(&g, 0x100004E0u);      /* HLE 的 TlsAlloc */
      idx = g.r[0];
      *(uint32_t *)(g_mem + 0x54B470) = idx;
      *(uint32_t *)(g_mem + 0x54B474) = idx;
    /* PTD_FIX2: [0x54B470] = -1 lets CRT skip the "call TLS value as function" path;
       TlsGetValue(slot idx) returns a valid zeroed ptd buffer. */
    *(uint32_t *)(g_mem + 0x54B470) = 0xFFFFFFFFu;
    { extern void hle_tls_set(uint32_t, uint32_t);
      hle_tls_set(idx, GUEST_SIZE - 0x00001000u);   /* ADDR_FIX：顶部-4KB */
      fprintf(stderr, "[boot] ptd=0x%08X via TLS[%u], [0x54B470]=-1\n", (unsigned)(GUEST_SIZE - 0x1000u), idx); }
      fprintf(stderr, "[boot] TLS 索引已初始化 = %u ([0x54B470]/[0x54B474])\n", idx); }
//     /* 预建 ptd（每线程数据）：errno 在 ptd+8。
//        跳过 CRT 后 ptd 从未建立，_getptd 的初始化路径会破坏栈。*/
//     { extern int x86_call_ret(X86Guest *g, uint32_t t);
//       uint32_t ptd = 0x07F00000u;
//       memset(g_mem + ptd, 0, 0x400);
//       /* TlsSetValue(idx=1, ptd) */
//       { extern void hle_tls_set(uint32_t, uint32_t);
//         hle_tls_set(1, ptd);   /* 直接写 HLE 的 TLS 槽，避免调用约定问题 */
//         fprintf(stderr, "[boot] TLS[1] 回读 = 0x%08X\n", ({ extern uint32_t hle_tls_get(uint32_t); hle_tls_get(1); })); }
//       fprintf(stderr, "[boot] ptd = 0x%08X（已写入 TLS 槽 1）\n", ptd); }
    fprintf(stderr, "[boot] 直接调用 WinMain(0x%08X)，跳过 CRT\n", WINMAIN);
    fflush(stderr);

    /* CRT_FULL_STARTUP: 走完整 CRT 启动（PE 入口点 0x4E3D7E）*/
    fprintf(stderr, "[boot] 调用 CRT 入口点 0x004E3D7E\n");
    fflush(stderr);   /* LOGFLUSH_ALL */
    /* FAKEOBJ: game global [0x767448] is never written (empty init list);
       synthesize a minimal object so the D3D device path can proceed. */
    { uint32_t _obj = GUEST_SIZE - 0x00020000u, _sub = GUEST_SIZE - 0x00011000u;   /* ADDR_FIX */
      memset(g_mem + _obj, 0, 0x1000);
      WR32(&g, _obj + 0x00u, 0x0F000000u);
      WR32(&g, _obj + 0x24u, _sub);
      WR32(&g, _sub + 0x00u, 0x0F001000u);
      WR32(&g, _sub + 0x04u, 0x0F000100u);
      WR32(&g, 0x767448u, _obj);
      fprintf(stderr, "[boot] FAKEOBJ 0x%08X -> [0x767448]\n", _obj); }
    /* HEAPINIT: 创建 CRT 的堆（_crtheap），否则 malloc 会抛 std::bad_alloc */
    fprintf(stderr, "[boot] 调用 _heap_init (0x4E6BFA)\n");
    /* x86_call_ret(&g, 0x004E6BFAu);  HEAPINIT disabled for A/B */
    /* CRT_HEAP_GLOBALS: 直接设置 CRT 的堆句柄全局，
       效果等同 _heap_init，但不执行它（无参调用会破坏状态）*/
    WR32(&g, 0x7B1D60u, 0u);            /* CRT 调试堆标志 = 0（release）*/
    WR32(&g, 0x553114u, 0x00000500u);   /* CRT _crtheap */
    WR32(&g, 0x55390Cu, 0x00000500u);
    WR32(&g, 0x553910u, 0x00000500u);
    WR32(&g, 0x553914u, 0x00000500u);
    WR32(&g, 0x553918u, 0x00000500u);
    fprintf(stderr, "[boot] CRT 堆句柄已设置 (0x55390C..0x553918)\n");
    /* OBJCTOR_CALL: 构造游戏主对象 0x7715A8。
     * 之前从未调用 objsym_ctor，导致所有 C++ 全局对象都是零：
     * 链表头 NULL、字符串容量 15/指针 0 —— 进而触发无限递归与 1.6GB 泄漏。 */
    { extern void objsym_ctor(X86Guest *);
      fprintf(stderr, "[boot] 调用 objsym_ctor（构造 0x7715A8）\n");
      mb_start45("runtime");
      objsym_ctor(&g);
      mb_start45("objects");
    extern void mb_local_input_init(X86Guest *);
    mb_local_input_init(&g);
    extern int mb_preview_enabled;
    mb_preview_enabled=1;
    extern unsigned mb_device44;
    mb_device44=1;
    extern void mb_load_language50(void);
    mb_load_language50();
    extern void mb_init_selection(X86Guest *);
    g.r[4]=esp;
    mb_init_selection(&g);
    mb_start45("selection");
    extern void mb_init_local_scenes(X86Guest *);
    mb_init_local_scenes(&g);mb_start45("scenes"); }

#ifdef MB_GXM
    extern void mb_gpu_boot(void);
    mb_gpu_boot();
#endif
    PROG("stage5: calling WinMain");
#ifdef __vita__

#endif
    mb_start45("winmain");
#if defined(__vita__) && defined(__arm__)
    extern void mb_cold_begin53(void),mb_cold_close53(void);
    mb_cold_begin53();
#endif
#ifdef __vita__
    mb_clocks46(0);
#endif
    fprintf(stderr, "[boot] >>> 进入 WinMain 调用（objsym_ctor 已完成）\n");
    fflush(stderr);
    g.r[4] = esp;
    /* REGCLEAR：进入 WinMain 前把所有通用寄存器清零。
     * PC 上寄存器初值恰好是 0，Vita 上是上次调用的残留 ——
     * 翻译代码里若有依赖寄存器初值的路径，会产生随机崩溃点
     * （实测三次运行的停点各不相同：31072 / 31241 / 32241）。*/
    g.r[0] = 0u; g.r[1] = 0u; g.r[2] = 0u; g.r[3] = 0u;
    g.r[5] = 0u; g.r[6] = 0u; g.r[7] = 0u;
    int ran53=x86_call_ret(&g, WINMAIN);
#if defined(__vita__) && defined(__arm__)
    mb_cold_close53();
#endif
    if (!ran53) {
        fprintf(stderr, "[boot] WinMain 不在转译函数表中\n");
        fflush(stderr);   /* LOGFLUSH_ALL */
        return 3;
    }

    fprintf(stderr, "\n[boot] WinMain 返回：EAX=0x%08X\n", g.r[0]);
    fflush(stderr);   /* LOGFLUSH_ALL */
    hle_dump_stats();
    return 0;
}

#ifdef __vita__
#include <psp2/kernel/threadmgr.h>
static int _game_thread(unsigned int args, void *argp)
{
    (void)args; (void)argp;
    return game_main_impl(0, 0);
}
/* Retain ABI for diagnostic calls compiled into older engine modules.
   No polling thread, card probes or extra files in the release. */
void mb_measure40(const char *line,int n){(void)line;(void)n;}
#include <psp2/power.h>
/* Request the four independent Vita domains, then read the effective
   values. Each failure must leave ordinary startup and diagnostics usable. */
static void mb_clocks46(int set)
{
    static int a,b,c,d;
    if(set){
        a=scePowerSetArmClockFrequency(444);
        b=scePowerSetBusClockFrequency(222);
        c=scePowerSetGpuClockFrequency(222);
        d=scePowerSetGpuXbarClockFrequency(166);
    }
    (void)a;(void)b;(void)c;(void)d;
}
int main(void)
{
    mb_clocks46(1);

    SceUID th = sceKernelCreateThread("mbaacc_game", _game_thread,
                                      0x10000100, 0x400000, 0, 0, 0);
    if (th < 0)
        return game_main_impl(0, 0);   /* 线程创建失败就退回原路径 */
    sceKernelStartThread(th, 0, 0);
    sceKernelWaitThreadEnd(th, 0, 0);
    return 0;
}
#endif
