/* OBJ_CTOR：补上被 FORCE_SKIP 跳过的游戏对象构造 */
#include "x86rt.h"
#include <stdio.h>

void x86_call(X86Guest *g, uint32_t target);

void objsym_ctor(X86Guest *g)
{
    static int done = 0;
    if (done) return;
    done = 1;
    fprintf(stderr, "[ctor] 构造游戏对象 0x7715A8\n");
    /* MODESCAN: 客体内存里搜 0x439750 的函数指针（§12.34）。
     * exe 磁盘文件搜不到（可能压缩壳），运行时镜像里才有。
     * 找到表地址 = 找到模式派发表的入口。*/
    { uint32_t _a, _hits = 0;
      for (_a = 0x00401000u; _a < 0x00560000u && _hits < 16u; _a += 4u) {
          if (RD32(g, _a) == 0x00439750u) {
              fprintf(stderr, "[modescan] 表项 0x%08X -> 0x439750\n", _a);
              fflush(stderr);
              _hits++;
          }
      }
      if (_hits == 0u) fprintf(stderr, "[modescan] 未找到 0x439750 的表项\n");
      fflush(stderr); }
    /* MGRCLEAR：管理器表首项是垃圾值 1，0x4DE160 会把它当管理器，
     * 读 [1+0x10] 得到异常计数 → 帧更新循环空转。这里清成 0。*/
    { uint32_t _m = RD32(g, 0x0076C6F8u);
      if (_m == 1u) { WR32(g, 0x0076C6F8u, 0u);
          fprintf(stderr, "[ctor] MGRCLEAR: [0x76C6F8] 1 -> 0\n"); } }
    WR32(g, 0x76E6B0u, 0x7715A8u);
    WR32(g, 0x76E650u, 1u);
    WR32(g, 0x767448u, 0x7715A8u);   /* 主对象指针 = 真实对象 */
    g->r[1] = 0x7715A8u;             /* fastcall: ECX = this */
    x86_call(g, 0x0049FEF0u);        /* 调用构造函数（写虚表 0x53A018） */
    /* RM_MANUAL_EH: 0x4E1C97 其实已经翻译并进了派发表（funcs_6.c 行 5283、
     * dispatch_all.c 行 9317/19922），0x49FEF0 的真实构造路径能走。
     * 之前的手工构造循环是"没翻译"时代的补丁，现在成了重复构造，
     * 疑为模式管理器状态损坏（槽 4 永不返回 1 → logo 计时器不启动）的元凶。
     * 移除手工循环，只保留真实构造，并记录真实构造的结果。*/
    fprintf(stderr, "[ctor] 真实构造后 [0x7715AC]=0x%08X [0x7715DC]=0x%08X [0x771648]=0x%08X\n",
            RD32(g, 0x007715ACu), RD32(g, 0x007715DCu), RD32(g, 0x00771648u));
    fprintf(stderr, "[ctor] 完成, [0x7715A8]=0x%08X\n", RD32(g, 0x7715A8u));
    /* INPUTINIT: 直接调 0x40FF50（输入子系统本体），EAX = hInstance。
     * 游戏自己的初始化链没走到这里，否则 DirectInput 永不初始化。*/
    g->r[0] = 0x00400000u;           /* EAX = hInstance */
    x86_call(g, 0x0040FF50u);
    fprintf(stderr, "[ctor] 输入初始化返回 0x%08X\n", g->r[0]);
}
