#include "vita_win.h"
int g_fd_open = 0;
int g_fd_close = 0;
/* platform_vita.c —— 平台层的 Vita 实现（骨架）
 *
 * 没有 VitaSDK 时用 -DNO_VITA_SDK 编译成"可验证的空实现"，
 * 这样接口本身可以在 PC 上编译、链接、跑通调用序列；
 * 有 SDK 时（定义 VITA 且不定义 NO_VITA_SDK）走真正的 GXM/SceAudio 调用。
 *
 * Vita 侧需要的真实工作（按优先级）：
 *   1. vitasdk 的 GXM 初始化：sceGxmInit / sceGxmCreateContext / sceGxmCreateRenderTarget
 *   2. 每帧 pf_present：把 RGB24 转成 GXM 纹理并 swap（先做最慢的 CPU 上传，能出图即可）
 *   3. pf_audio_submit：SceAudioOut 端口初始化 + sceAudioOutOutput
 *   4. pf_buttons：sceCtrlPeekBufferPositive
 *   5. pf_extract_root："ux0:data/mbaacc/ext"
 */
#include "platform.h"
#include <stdio.h>
#include <string.h>

#if (defined(__vita__) || defined(VITA)) && !defined(NO_VITA_SDK)
#include <psp2/kernel/processmgr.h>
#include <psp2/rtc.h>
#include <psp2/ctrl.h>
#endif

static int      g_inited = 0;
static uint32_t g_frames = 0;
static uint64_t g_audio_frames = 0;

int pf_init(int *backend)
{
#if (defined(__vita__) || defined(VITA)) && !defined(NO_VITA_SDK)
    /* TODO: sceGxmInit / 创建 context / render target / 初始化音频端口 */
    fprintf(stderr, "[pf] vita init (skeleton)\n");
#else
    fprintf(stderr, "[pf] vita stub init (no SDK build)\n");
#endif
    g_inited = 1;
    if (backend) *backend = PF_VITA;
    return 1;
}

void pf_shutdown(void)
{
    if (!g_inited) return;
    fprintf(stderr, "[pf] vita shutdown: frames=%u audio=%llu\n",
            g_frames, (unsigned long long)g_audio_frames);
    g_inited = 0;
}

int pf_present(const unsigned char *rgb, int w, int h)
{
    /* VITA_ENSURE_VIDEO：视频后端首次上屏前确保初始化（引擎不会主动调用
     * pal_video_init，所以在这里懒初始化）。*/
    { static int _vid; extern int pal_video_init(int, int);
      if (!_vid) { _vid = 1; pal_video_init(w, h); } }

    if (!rgb || w != PFB_W || h != PFB_H) return 0;
    g_frames++;
    /* PRESENT_WIRED: 之前这里是 TODO 桩，从不显示画面 —— 用户一直看到黑屏！
     * pal_present（pal_vita.c）早就实现好了（RGB24 → 960x544 居中 → sceDisplaySetFrameBuf），
     * 只是这里从没调用它。补上这一行，画面就上屏了。*/
    { extern void pal_present(const uint8_t *, int, int);
      pal_present(rgb, w, h); }
    return 1;
}

/*
 * Vita 按键位映射（sceCtrl 的 SCE_CTRL_* 与 PF_BTN_* 一一对应）：
 *   SCE_CTRL_CROSS→PF_BTN_CROSS, CIRCLE→CIRCLE, SQUARE→SQUARE, TRIANGLE→TRIANGLE,
 *   START→START, SELECT→SELECT, UP/DOWN/LEFT/RIGHT→同名, LTRIG/RTRIG→同名。
 */
unsigned pf_buttons(void)
{
    /* INPUT_WIRED: 之前永远返回 0（TODO 桩），按键全无效。
     * 游戏卡 logo 的两个出口（按 START 跳过 / 计时器推进）都被桩堵死。*/
#if (defined(__vita__) || defined(VITA)) && !defined(NO_VITA_SDK)
    SceCtrlData _d;
    if (sceCtrlPeekBufferPositive(0, &_d, 1) <= 0) return 0;
    unsigned b = 0;
    if (_d.buttons & SCE_CTRL_CROSS)    b |= PF_BTN_CROSS;
    if (_d.buttons & SCE_CTRL_CIRCLE)   b |= PF_BTN_CIRCLE;
    if (_d.buttons & SCE_CTRL_SQUARE)   b |= PF_BTN_SQUARE;
    if (_d.buttons & SCE_CTRL_TRIANGLE) b |= PF_BTN_TRIANGLE;
    if (_d.buttons & SCE_CTRL_START)    b |= PF_BTN_START;
    if (_d.buttons & SCE_CTRL_SELECT)   b |= PF_BTN_SELECT;
    if (_d.buttons & SCE_CTRL_UP)       b |= PF_BTN_UP;
    if (_d.buttons & SCE_CTRL_DOWN)     b |= PF_BTN_DOWN;
    if (_d.buttons & SCE_CTRL_LEFT)     b |= PF_BTN_LEFT;
    if (_d.buttons & SCE_CTRL_RIGHT)    b |= PF_BTN_RIGHT;
    if (_d.buttons & SCE_CTRL_LTRIGGER) b |= PF_BTN_LTRIG;
    if (_d.buttons & SCE_CTRL_RTRIGGER) b |= PF_BTN_RTRIG;
    return b;
#else
    return 0;
#endif
}

void pf_sticks(int *lx, int *ly, int *rx, int *ry)
{
    /* INPUT_WIRED: 摇杆 0..255（128 中位）→ -32768..32767 */
#if (defined(__vita__) || defined(VITA)) && !defined(NO_VITA_SDK)
    SceCtrlData _d;
    if (sceCtrlPeekBufferPositive(0, &_d, 1) <= 0) return;
    if (lx) *lx = ((int)_d.lx - 128) * 256;
    if (ly) *ly = ((int)_d.ly - 128) * 256;
    if (rx) *rx = ((int)_d.rx - 128) * 256;
    if (ry) *ry = ((int)_d.ry - 128) * 256;
#else
    if (lx) *lx = 0;
    if (ly) *ly = 0;
    if (rx) *rx = 0;
    if (ry) *ry = 0;
#endif
}

uint32_t pf_ticks_ms(void)
{
    /* INPUT_WIRED: 之前永远返回 0 → GetTickCount/timeGetTime 全 0 →
     * 游戏时间不走，logo 自动推进计时器永不触发。*/
#if (defined(__vita__) || defined(VITA)) && !defined(NO_VITA_SDK)
    return (uint32_t)(sceKernelGetProcessTimeWide() / 1000u);
#else
    return 0;
#endif
}

void pf_sleep_ms(uint32_t ms)
{
#if (defined(__vita__) || defined(VITA)) && !defined(NO_VITA_SDK)
    /* TODO: sceKernelDelayThread(ms * 1000) */
    (void)ms;
#else
    (void)ms;
#endif
}

int pf_audio_submit(const short *pcm, int frames)
{
    if (!pcm || frames <= 0) return 0;
    g_audio_frames += (uint64_t)frames;
    /* TODO(Vita): sceAudioOutOutput 分块提交 */
    return 1;
}

const char *pf_extract_root(void) { return "ux0:data/mbaacc/ext"; }


/* ---- VITA_FILE_WRAP ----
 * hle_file.c 里通过 vita_* 包装访问文件；Vita 的 newlib 有 stdio，
 * 所以这里直接用 FILE* 实现，行为和 PC 一致。
 * 后续可换成 sceIo* 以获得更好的性能和中文路径支持。*/
#include <stdio.h>
#include <stdint.h>

/* OPENNORM: 游戏给的是 "ux0:/data/..."（冒号后带斜杠），
 * 而卡上真实路径是 "ux0:data/..."。之前的 SCANNORM 只修了目录扫描，
 * 打开路径没修 -> 日志里反复出现
 *   [file] open FAIL ux0:/data/mbaacc/gamedata/System/_AAPlayData.dat
 * 存档打不开会让游戏卡在等待状态。这里在打开前统一规范化。*/
static const char *open_norm(const char *path, char *buf, size_t bufsz)
{
    size_t n;
    if (!path || !path[0]) return path;
    if (path[3] == ':' && (path[4] == '/' || path[4] == '\\')) {
        n = strlen(path);
        if (n + 1u <= bufsz) {
            memcpy(buf, path, 4);              /* "ux0:" */
            memcpy(buf + 4, path + 5, n - 4);  /* 跳过斜杠 */
            buf[n - 1u] = 0;
            return buf;
        }
    }
    return path;
}

#if defined(__vita__) && !defined(NO_VITA_SDK)
extern FILE *mb_asset_open83(const char *path,const char *mode);
#else
#define mb_asset_open83 fopen
#endif
void *vita_fopen_(const char *path, const char *mode)
{
    char nb[512];
    return (void *)mb_asset_open83(open_norm(path, nb, sizeof(nb)), mode);
}
void *vita_fopen(const char *path, const char *mode)
{
    char nb[512];
    return (void *)mb_asset_open83(open_norm(path, nb, sizeof(nb)), mode);
}
int   vita_fclose(void *f) { return f ? fclose((FILE *)f) : 0; }
size_t vita_fread(void *buf, size_t sz, size_t n, void *f) {
    /* The guest's CRT loader also opens loose files outside PAL. Only
       yield between whole reads on its own registered stack, with no
       stdio locks held. Preserve fread element counts and short reads. */
    extern int mb_loader_io44(void);
    extern void mb_io_yield44(void);
    if(sz!=1 || n<=65536u || !mb_loader_io44())return fread(buf,sz,n,(FILE *)f);
    size_t done=0;
    while(done<n){
        size_t want=n-done>65536u?65536u:n-done;
        size_t got=fread((unsigned char *)buf+done,1,want,(FILE *)f);
        done+=got;
        if(got!=want || done==n)break;
        mb_io_yield44();
    }
    return done;
}
size_t vita_fwrite(const void *buf, size_t sz, size_t n, void *f) { return fwrite(buf, sz, n, (FILE *)f); }
int   vita_fseek(void *f, long off, int whence) { return f ? fseek((FILE *)f, off, whence) : -1; }
long  vita_ftell(void *f) { return f ? ftell((FILE *)f) : -1; }

/* PC 平台导出、Vita 上不需要的符号（给链接器一个定义） */
uint32_t g_host_sp = 0;
void gdb_tick_hook(void) { }
int  pf_is_inited(void) { return 1; }


/* ---- VITA_DIREnum ----
 * hle_file.c 的 EXHASH 用 FindFirstFileA/FindNextFileA 建资源索引。
 * 在 PC 上这是 Win32 目录枚举；Vita 上用 sceIoDopen/Dread 实现。
 * 没有它，索引为空，每次查找都要在 9 个目录里逐个 fopen 试 —— 极慢。*/
#include <psp2/io/dirent.h>
#include <psp2/io/stat.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef struct {
    SceUID dd;
    char   mask[128];
    int    done;
} VitaFind;

static void split_path(const char *pat, char *dir, size_t dirsz, char *mask, size_t masksz)
{
    const char *p = pat;
    const char *last = 0;
    const char *q;
    for (q = pat; *q; q++) if (*q == '\\' || *q == '/') last = q;
    if (last) {
        size_t n = (size_t)(last - pat);
        size_t i;
        if (n >= dirsz) n = dirsz - 1;
        for (i = 0; i < n; i++) dir[i] = (pat[i] == '\\') ? '/' : pat[i];
        dir[n] = 0;
        /* PATHNORM：Vita 路径规范是 "ux0:data/..."，冒号后不能有斜杠。
         * 实测 sceIoDopen("ux0:/data/mbaacc/gamedata") 返回失败，
         * 导致目录枚举全部失败、包列表为空、资源查找全部落空。*/
        /* 'ux0:/data' → 'ux0:data'：冒号在 index 3，斜杠在 index 4 */
        if (n > 5 && dir[3] == ':' && (dir[4] == '/' || dir[4] == '\\')) {
            memmove(dir + 4, dir + 5, n - 4);
        }
        snprintf(mask, masksz, "%s", last + 1);
    } else {
        snprintf(dir, dirsz, ".");
        snprintf(mask, masksz, "%s", pat);
    }
    (void)p;
}

static int mask_match(const char *mask, const char *name)
{
    /* 只支持 '*'（EXHASH 只会传 "*"） */
    if (mask[0] == '*' && mask[1] == 0) return 1;
    if (strcmp(mask, name) == 0) return 1;
    /* 前缀匹配 + '*' */
    if (mask[0] == '*' ) {
        size_t ml = strlen(mask + 1);
        size_t nl = strlen(name);
        if (nl >= ml && strcmp(name + nl - ml, mask + 1) == 0) return 1;
    }
    return 0;
}

void *FindFirstFileA(const char *pat, void *fd)
{
    char dir[256], mask[128];
    VitaFind *vf;
    if (!pat || !fd) return (void *)(intptr_t)-1;
    split_path(pat, dir, sizeof(dir), mask, sizeof(mask));
    vf = (VitaFind *)calloc(1, sizeof(VitaFind));
    if (!vf) return (void *)(intptr_t)-1;
    vf->dd = sceIoDopen(dir);
    /* DIRLOG：记录目录枚举的路径与结果，用来确认游戏有没有在找 .p 包。*/
    { static unsigned _dl = 0;
      if (_dl < 20u) { _dl++;
          fprintf(stderr, "[dirlog] pattern=%s dir=%s dd=0x%08X\n", pat, dir, (unsigned)vf->dd);
          fflush(stderr); } }
    if (vf->dd < 0) { free(vf); return (void *)(intptr_t)-1; }
    snprintf(vf->mask, sizeof(vf->mask), "%s", mask);
    if (!FindNextFileA(vf, fd)) { sceIoDclose(vf->dd); free(vf); return (void *)(intptr_t)-1; }
    return vf;
}

BOOL FindNextFileA(void *h, void *fd)
{
    VitaFind *vf = (VitaFind *)h;
    SceIoDirent de;
    WIN32_FIND_DATAA *out = (WIN32_FIND_DATAA *)fd;
    if (!vf || !out || vf->done) return 0;
    for (;;) {
        int r;
        memset(&de, 0, sizeof(de));
        r = sceIoDread(vf->dd, &de);
        if (r <= 0) { vf->done = 1; return 0; }
        if (SCE_S_ISDIR(de.d_stat.st_mode)) {
            if (!mask_match(vf->mask, de.d_name)) continue;
            out->dwFileAttributes = 0x10u;
        } else {
            if (!mask_match(vf->mask, de.d_name)) continue;
            out->dwFileAttributes = 0;
        }
        snprintf(out->cFileName, sizeof(out->cFileName), "%s", de.d_name);
        out->nFileSizeLow = (DWORD)de.d_stat.st_size;
        return 1;
    }
}

BOOL FindClose(void *h)
{
    VitaFind *vf = (VitaFind *)h;
    if (!vf || vf == (void *)(intptr_t)-1) return 0;
    if (vf->dd >= 0) sceIoDclose(vf->dd);
    free(vf);
    return 1;
}
