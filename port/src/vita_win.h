#include <malloc.h>
#include <stdio.h>
/* vita_win.h —— Vita 上的最小 Windows 兼容层
 *
 * boot2.c 原本只用到极少量 Win32 API（内存预留、计时、线程、异常过滤器）。
 * Vita 上没有这些，但语义上都能映射到 VitaSDK：
 *
 *   VirtualAlloc/VirtualFree  -> posix_memalign / free
 *   GetTickCount              -> sceKernelGetProcessTimeWide / 1000
 *   CreateThread 等           -> 空实现（引擎用协作式队列，不需要真线程）
 *   SetUnhandledExceptionFilter -> 空实现
 */
#ifndef VITA_WIN_H
#define VITA_WIN_H

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef int32_t  LONG;
typedef uint32_t DWORD;
typedef int      BOOL;
typedef void    *HANDLE;
typedef void    *LPVOID;

#ifndef WINAPI
#define WINAPI
#endif
#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

#define MEM_RESERVE  0x00002000u
#define MEM_COMMIT   0x00001000u
#define MEM_RELEASE  0x00008000u
#define PAGE_READWRITE 0x04u
#define INFINITE     0xFFFFFFFFu

/* ---- 内存 ---- */
/* VITA_MEMBLOCK：参考 Touhou123Vita 的做法 —— 客体内存必须用
 * sceKernelAllocMemBlock 从系统内存分配，而不是 C 堆的 memalign。
 * memalign 走的是应用自己的堆（很小且容易碎片化），
 * 实测 224MB 的 memalign 直接失败（[boot] VirtualAlloc 预留失败），
 * 而 memblock 能拿到大块连续内存。*/
#include <psp2/kernel/sysmem.h>

static inline void *vita_alloc_reserve(size_t sz)
{
    static SceUID _blk = -1;
    void *p = NULL;
    _blk = sceKernelAllocMemBlock("mbaacc_guest",
                                  SCE_KERNEL_MEMBLOCK_TYPE_USER_RW,
                                  (int)sz, NULL);
    /* MEMBLOCK_LOG：把真实返回码打出来，才能判断是"预算不够"还是"参数错" */
    fprintf(stderr, "[memblock] size=%u MB blk=0x%08X\n",
            (unsigned)(sz >> 20), (unsigned)_blk);
    if (_blk < 0) {
        void *q = memalign(4096, sz);
        fprintf(stderr, "[memblock] 回退 memalign -> %p\n", q);
        return q;
    }
    { int _r = sceKernelGetMemBlockBase(_blk, &p);
      fprintf(stderr, "[memblock] base=%p r=0x%08X\n", p, (unsigned)_r);
      if (_r < 0) return NULL; }
    return p;
}

/* VITA_COMMIT_FIX：原来的宏把 RESERVE 和 COMMIT 都映射成新分配，
 * 于是 main 里 reserve(64MB)+commit(64MB) 实际申请了 128MB。
 * Vita 用户内存上限约 256MB，加上 vaprobe 的碎片化就失败了
 * （实测日志：[vaprobe] = 256 MB，随后 [boot] 首次提交失败）。
 * COMMIT 语义是"把已预留的区域提交"，memalign 给的本来就是已提交内存，
 * 直接返回原地址即可。*/
#define VirtualAlloc(addr, size, type, prot) \
    (((type) == MEM_COMMIT && (addr) != NULL) ? (void *)(addr) : vita_alloc_reserve((size_t)(size)))
/* memblock 不能 free，这里做成空操作（vaprobe 在 Vita 上已跳过）*/
#define VirtualFree(addr, size, type)        (1)

/* ---- 计时 ---- */
extern unsigned long long sceKernelGetProcessTimeWide(void);
static inline DWORD GetTickCount(void)
{
    return (DWORD)(sceKernelGetProcessTimeWide() / 1000ull);
}

/* ---- 线程（协作式队列，这里给空实现）---- */
static inline HANDLE CreateThread(void *a, size_t b, void *c, void *d, DWORD e, DWORD *f)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f;
    return (HANDLE)0;
}
static inline DWORD WaitForSingleObject(HANDLE h, DWORD ms)
{
    (void)h; (void)ms;
    return 0;
}
static inline void Sleep(DWORD ms) { (void)ms; }

static inline DWORD GetCurrentThreadId(void) { return 0u; }

/* ---- 异常过滤器（Vita 上没有 SEH 路径）---- */
typedef struct { int unused; } EXCEPTION_POINTERS;
static inline void *SetUnhandledExceptionFilter(void *p) { (void)p; return (void *)0; }



/* ---- 目录枚举（EXHASH 目录索引用到）----
 * Vita 上用 sceIoDopen 才能真枚举；这里先给"找不到"的桩，
 * hle_file.c 的 extract_lookup 会自动退回到逐个 fopen 探测（慢但正确）。
 * 接 GXM/文件后端时再换成 sceIo 实现。 */
typedef struct {
    DWORD  dwFileAttributes;
    DWORD  nFileSizeLow;
    char   cFileName[260];
    char   cAlternateFileName[14];
} WIN32_FIND_DATAA;

typedef void *HANDLE_FIND;
#define INVALID_HANDLE_VALUE ((void *)(intptr_t)-1)
#define FILE_ATTRIBUTE_DIRECTORY 0x10u

/* VITA_DIREnum：真实实现放在 platform_vita.c（用 sceIoDopen/Dread） */
void *FindFirstFileA(const char *pat, void *fd);
BOOL  FindNextFileA(void *h, void *fd);
BOOL  FindClose(void *h);

static inline BOOL CopyFileA(const char *a, const char *b, BOOL c) { (void)a; (void)b; (void)c; return 0; }
static inline BOOL DeleteFileA(const char *p) { (void)p; return 0; }
static inline DWORD GetFileAttributesA(const char *p) { (void)p; return 0xFFFFFFFFu; }
#define INVALID_FILE_ATTRIBUTES 0xFFFFFFFFu

/* MSVC 专用函数名 */
#ifndef _snprintf
#define _snprintf snprintf
#endif
#ifndef _stricmp
#define _stricmp strcasecmp
#endif

static inline int _getmaxstdio(void) { return 512; }
static inline int _setmaxstdio(int n) { (void)n; return 512; }

/* __declspec：ARM 上没有，定义成空 */
#ifndef __declspec
#define __declspec(x)
#endif

#endif /* VITA_WIN_H */
