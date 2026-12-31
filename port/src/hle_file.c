/* VITA_PORT: data root */
/* 真实文件 I/O HLE：把游戏的文件操作映射到宿主文件系统。
 *
 * 游戏是用 Windows 路径（"C:\\..." 或相对路径）打开文件的；
 * 这里把所有请求重定向到 GAME_ROOT（默认 F:\MBAACC移植\gamedata）。
 * 句柄用一个小的表管理：guest 句柄 = 0x00000100 + index。
 */
#include <errno.h>

#include <stdio.h>
/* Keep routine file/cache traces buffered. Flush at boot/scene boundaries and faults. */
#include <string.h>

/* FOPEN_WRAP: 游戏有时传 "ux0:/data/..."（冒号后带斜杠），
 * 卡上真实路径是 "ux0:data/..."，直接 fopen 必然失败。
 * 之前分别在 vita_fopen / hle_resolve_ci / 单点 fopen 前改过，
 * 但打开路径不止一处，仍有漏网（_AAPlayData.dat 反复 FAIL 3 万次）。
 * 这里用一个文件级的 fopen 宏把本文件里所有 fopen 都接到规范化包装上。*/
static FILE *fopen_norm(const char *p, const char *m)
{
    char b[512];
    if (p && p[1] == ':' && (p[2] == '/' || p[2] == '\\')) {
        size_t n = strlen(p);
        if (n + 1u < sizeof(b)) {
            memcpy(b, p, 2);
            memcpy(b + 2, p + 3, n - 2u);
            return fopen(b, m);
        }
    }
    return fopen(p, m);
}
#define fopen(p, m) fopen_norm((p), (m))


/* PROBE9: 8 处"从 0000 试到 0008"的 fopen 探测循环。
 * 实测每次未命中要 9 次 fopen，Vita 上每次约 34ms -> 单次 300ms。
 * EXHASH 索引已覆盖全部 11066 个文件，命中时第 471 行会直接返回，
 * 所以这些探测对"索引里有的文件"完全多余，对"索引里没有的"也找不到。
 * 统一关掉。设为 1 可恢复原始行为。*/
int g_probe9 = 0;   /* PROBE9B: 关掉 9 次失败 fopen 探测（每次 34ms）*/   /* 恢复：ci_scan_dir 的目录扫描依赖它 */
#include "x86rt.h"
#include "mb_psvmem.h"
#include "pal.h"   /* PAL_IO_MIGRATED */
/* VITA_STDIO_SHIM: fopen 在 Vita 上会崩（load_pe 实测），改用 sceIo 实现 */
#if defined(__vita__)
extern FILE *vita_fopen(const char *, const char *);
extern size_t vita_fread(void *, size_t, size_t, FILE *);
extern size_t vita_fwrite(const void *, size_t, size_t, FILE *);
extern int   vita_fseek(FILE *, long, int);
extern long  vita_ftell(FILE *);
extern int   vita_fclose(FILE *);
#define fopen(p, m)        vita_fopen((p), (m))
#define fread(b, s, n, f)  vita_fread((b), (s), (n), (f))
#define fwrite(b, s, n, f) vita_fwrite((b), (s), (n), (f))
#define fseek(f, o, w)     vita_fseek((f), (o), (w))
#define ftell(f)           vita_ftell((f))
#define fclose(f)          vita_fclose((f))
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern const char *g_data_root;
extern const char *g_ext_root;
/* VITA_SHIM */
#ifdef __vita__
#include "vita_win.h"
#else
/* VITA_SHIM */
#ifdef __vita__
#include "vita_win.h"
#else
#include <windows.h>
#endif
#endif

#define HLE_MAX_FILES 4096
#define HLE_FILE_BASE 0x00000100u

static FILE *g_files[HLE_MAX_FILES];
/* REUSEH: 实测存档 _AAPlayData.dat 每帧用 r+b 打开一次，
 * 单次 CreateFileA 整体约 590ms（fopen 64ms + 读取/写入/关闭）。
 * 文件只有 992 字节，完全没必要每帧重开。
 * 这里缓存 (路径, 模式) -> 句柄：重复打开时直接复用并回到开头。*/
#define REUSEH_N 24
static char     g_rh_path[REUSEH_N][256];
static char     g_rh_mode[REUSEH_N][8];
static uint32_t g_rh_h[REUSEH_N];
static int      g_rh_n = 0;
static int g_files_used = 0;

/* 把 guest 里的路径字符串转换成宿主路径 */
static int guest_path(X86Guest *g, uint32_t gp, char *out, size_t outsz)
{
    const char *root = getenv("GAME_ROOT");
    const char *src;
    size_t i = 0, j = 0;
    if (!root) root = g_data_root;
    src = (const char *)mb_span(g,gp,1);
    if (!src) return 0;
    {
        uint32_t room = (gp >= g->mem_base && gp-g->mem_base < g->mem_size)
                      ? g->mem_size - (gp-g->mem_base)
                      : g->mem_hi_size - (gp-g->mem_hi_base);
        if (!memchr(src,0,room < 4096u ? room : 4096u)) return 0;
    }

    /* 复制 root（保证结尾有分隔符） */
    while (root[i] && j + 1 < outsz) out[j++] = root[i++];
    if (j && out[j - 1] != '\\' && out[j - 1] != '/') {
        if (j + 1 < outsz) out[j++] = '\\';
    }
    /* 跳过盘符与开头的分隔符 */
    if (src[0] && src[1] == ':') src += 2;
    while (*src == '\\' || *src == '/') src++;
    /* 统一成反斜杠 */
    while (*src && j + 1 < outsz) {
        char c = *src++;
        out[j++] = (c == '/') ? '\\' : c;
    }
    out[j] = 0;
    return 1;
}

/* 供 hle.c 的 0x4C8B10 宿主替身使用：按游戏内名字把整份文件读进宿主缓冲。
 * 返回 malloc 的缓冲（调用方负责 free），*out_size 得到长度。*/
/* 轻量版：只判断按名能否在 extract 树里找到（含无扩展名的后缀补齐）。
 * 供 GetFileAttributesA 使用——游戏在初始化时会逐个探测文件是否存在，
 * 我们之前一律返回 -1，导致它认为所有文件都缺失。*/
int hle_extract_exists(const char *guest_name)
{
    char base[512], path[600];
    const char *root = getenv("GAME_EXTRACT");
    const char *slash;
    FILE *f;
    int i;
    if (!root || !root[0]) root = g_ext_root;
    if (!guest_name || !guest_name[0]) return 0;
    slash = strrchr(guest_name, '\\');
    if (!slash) slash = strrchr(guest_name, '/');
    snprintf(base, sizeof(base), "%s", slash ? slash + 1 : guest_name);
    for (i = 0; base[i]; i++)
        if (base[i] >= 'a' && base[i] <= 'z') base[i] = (char)(base[i] - 'a' + 'A');
    for (i = 0; i <= 8 && g_probe9; i++) {
        if (snprintf(path, sizeof(path), "%s\\000%d\\%s", root, i, base) >= (int)sizeof(path)) continue;
        f = fopen(path, "rb");
        if (f) { fclose(f); return 1; }
    }
    if (!strchr(base, '.')) {
        static const char *exts[] = { ".DDS", ".BMP", ".PNG", ".TGA", ".WAV", ".OGG", ".TXT", ".DAT", 0 };
        int e;
        for (e = 0; exts[e]; e++) {
            char b2[512];
            if (snprintf(b2, sizeof(b2), "%s%s", base, exts[e]) >= (int)sizeof(b2)) continue;
            for (i = 0; i <= 8 && g_probe9; i++) {
                if (snprintf(path, sizeof(path), "%s\\000%d\\%s", root, i, b2) >= (int)sizeof(path)) continue;
                f = fopen(path, "rb");
                if (f) { fclose(f); return 1; }
            }
        }
    }
    return 0;
}

/* RESCACHE：资源名 → 数据 的全量缓存。
 * 之前只有 miss 缓存，命中路径仍然要重新打开并完整读取文件。
 * 初始化阶段同名资源会被多张表重复加载（system/palette/font 等），
 * 实测 RESLOAD/RESOPEN 被调用约 4,600 次，每次读完整文件。
 * 这里把数据也缓存下来，第二次起直接 memcpy。*/
#define NEGC_N 1024
static char g_neg_name[NEGC_N][64];          /* 名字（空 = 槽未用）*/
static unsigned char *g_res_data[NEGC_N];    /* 缓存的数据（NULL = 已知 miss）*/
static unsigned g_res_size[NEGC_N];
static unsigned g_neg_hit = 0;
#ifdef __vita__
#include "modes37.inc"
#include "picture50.inc"
#endif
static unsigned hle_neg_hash(const char *s)
{
    unsigned h = 2166136261u;
    for(const char *p=s;*p;p++){h ^= (unsigned char)*p;h *= 16777619u;}
    /* Four adjacent choices for the same bounded read-only cache.
       No eviction, so the first unused slot terminates a lookup. */
    unsigned first=h%NEGC_N;
    for(unsigned i=0;i<4;i++){
        unsigned slot=(first+i)%NEGC_N;
        if(!g_neg_name[slot][0] || !strcmp(g_neg_name[slot],s))return slot;
    }
    return first; /* occupied, the insert guard leaves it untouched */
}

#ifdef MB_VITA
#include "sabermap63.inc"
#endif
static int exh_find(const char *nm, char *out, size_t outsz);
unsigned char *hle_extract_slurp(const char *guest_name, unsigned *out_size)
{
    /* STACKBUF: 这两个缓冲共 1.1KB。该函数在深层调用链里频繁进入，
     * 每次都在栈上开 1.1KB 容易把宿主栈压爆（实测崩溃点正好在
     * [preload] 之后、[slurp] 之前，即函数入口）。
     * HLE 是单线程的，改为静态缓冲。*/
    static char base[512];
    static char path[600];
    const char *root = getenv("GAME_EXTRACT");
    const char *slash;
    FILE *f;
    long sz;
    unsigned char *buf;
    int i;
    if (out_size) *out_size = 0;
    if (!root || !root[0]) root = g_ext_root;
    if (!guest_name || !guest_name[0]) return 0;
    /* SLURPLOG：记录前 40 个资源名，用来判断初始化阶段的 414 万次分配
     * 是否来自同一资源的反复请求。*/
    { static unsigned _sl = 0;
      if (_sl < 8u)   /* SLURPCAP: 40 太小，看不见失败那次 */ { _sl++; fprintf(stderr, "[slurp] #%u %s\n", _sl, guest_name); } }
    /* INI_SKIP：FUN_0040DDD0 启动时解析 .\_Debug.ini。若解析器拿到无结尾的
     * 数据会无限 append（实测 410 万次 operator new、吃满 1.5GB）。
     * 我们不需要调试 INI，直接让它"不存在"。*/
    if (strstr(guest_name, "_Debug.ini") || strstr(guest_name, "_debug.ini")) {
        static unsigned _di = 0;
        if (_di < 3u) { _di++; fprintf(stderr, "[ini] 跳过 %s\n", guest_name); }
        return 0;
    }
    slash = strrchr(guest_name, '\\');
    if (!slash) slash = strrchr(guest_name, '/');
    snprintf(base, sizeof(base), "%s", slash ? slash + 1 : guest_name);
    for (i = 0; base[i]; i++)
        if (base[i] >= 'a' && base[i] <= 'z') base[i] = (char)(base[i] - 'a' + 'A');
#ifdef __vita__
#ifdef MB_VITA
#if defined(__arm__)
    if(!strncmp(base,"RD_ST",5)){
        extern unsigned char *mb_round_stage113(const char *,unsigned *);
        unsigned char *label=mb_round_stage113(base,out_size);
        if(label)return label;
    }
#endif
    if(!strncmp(base,"CHR_STSEL_",10)){
        extern unsigned char *mb_hidden_sheet106(const char *,unsigned *);
        unsigned char *sheet=mb_hidden_sheet106(base,out_size);
        if(sheet)return sheet;
    }
    if(base[0]=='W' && !strncmp(base,"WIN_CHARA",9)){
        extern unsigned char *mb_arc_portrait73(const char *,unsigned *);
        unsigned char *image=mb_arc_portrait73(base,out_size);
        if(image)return image;
    }
    if(mb_saber_file63(base,path,sizeof path)){
        /* No basename cache for alternates, even after a prior RIES pick. */
        unsigned len=0;
        unsigned char *v=fast37(path,&len);
        if(v){if(out_size)*out_size=len;return v;}
        FILE *sf=fopen(path,"rb");
        if(!sf)return NULL;
        fseek(sf,0,SEEK_END);long bytes=ftell(sf);rewind(sf);
        v=bytes>0 && bytes<=32*1024*1024 ? malloc((size_t)bytes+16):NULL;
        if(v && fread(v,1,bytes,sf)!=(size_t)bytes){free(v);v=NULL;}
        fclose(sf);
        if(v){memset(v+bytes,0,16);if(out_size)*out_size=bytes;}
        return v;
    }
#endif
    /* CSEL_STYLE00 and CSEL_PART00 are requested through 004C8AA0.
       Resolve the localized sheets before the basename-only cache even
       after a previous JP hit. Keep the Saber roster override above. */
    int language81=mb_language60();
    if(((language81==2 && enUiCandidate60(base)) ||
        (language81==1 && (!strncmp(base,"CSEL_STYLE",10) || !strncmp(base,"CSEL_PART",9) ||
         enUiCandidate60(base) || !strncmp(base,"MAP_BG",6) || !strncmp(base,"MAP_PN",6) ||
         !strncmp(base,"WIN_NAME",8) || !strncmp(base,"CSEL_NAME",9)))) &&
        exh_find(base,path,sizeof(path))){
        unsigned n=0;
        unsigned char *v=picture50(path,&n);
        if(v){if(out_size)*out_size=n;return v;}
    }
#endif
    /* RESCACHE 命中：直接返回数据副本（不再碰磁盘）。
     * 槽已用且数据为 NULL = 已知 miss，立刻返回 0。*/
    { unsigned _h = hle_neg_hash(base);
      if (g_neg_name[_h][0] && !strcmp(g_neg_name[_h], base)) {
          unsigned char *cp;
          g_neg_hit++;
          if (!g_res_data[_h]) return 0;
          cp = (unsigned char *)malloc(g_res_size[_h]+16u);
          if (!cp) return 0;
          memcpy(cp, g_res_data[_h], g_res_size[_h]);
          memset(cp+g_res_size[_h],0,16);
          if (out_size) *out_size = g_res_size[_h];
          return cp;
      } }
    /* FASTPATH_EXH: 原来无条件从 0000 试到 0008，每个资源最多 9 次 fopen。
     * 实测单次加载 2.4 秒 —— 因为 Vita 上"文件不存在"的 fopen 要线性扫目录。
     * EXHASH 索引里已有目录号，先用它直接定位，只开一次文件。
     * 只有索引未命中（新加文件等）才回退到原来的 9 目录探测。*/
    if (exh_find(base, path, sizeof(path))) {
#if defined(__vita__) && defined(__arm__)
        extern void mb_start45(const char *);
        extern int d9_frame_count;
        static unsigned reads45;
        if(!d9_frame_count){
            switch(++reads45){
            case 1:mb_start45("read_1");break;
            case 64:mb_start45("read_64");break;
            case 256:mb_start45("read_256");break;
            case 512:mb_start45("read_512");break;
            case 1024:mb_start45("read_1024");break;
            }
        }
#endif
#ifdef __vita__
        unsigned len37=0;
        buf=fast37(path,&len37);
        if(buf){
            /* Retain hot overlays across visits, even for the fast path. */
            static unsigned held37;
            unsigned slot=hle_neg_hash(base);
            if(len37<=262144u && held37+len37<=2097152u && strlen(base)<sizeof g_neg_name[slot] && !g_neg_name[slot][0]){
                unsigned char *copy=malloc(len37);
                if(copy){
                    memcpy(copy,buf,len37);g_res_data[slot]=copy;
                    g_res_size[slot]=len37;strcpy(g_neg_name[slot],base);held37+=len37;
                }
            }
            if(out_size)*out_size=len37;return buf;
        }
#endif
        f = fopen(path, "rb");
        if (f) {
            fseek(f, 0, SEEK_END); sz = ftell(f); fseek(f, 0, SEEK_SET);
            if (sz > 0 && sz <= (32L * 1024 * 1024)) {
                buf = (unsigned char *)malloc((size_t)sz+16u);
                if (buf) {
                    if (fread(buf, 1, (size_t)sz, f) == (size_t)sz) {
                        fclose(f);
                        memset(buf+sz,0,16);
                        /* Immutable ext resources only. Cache bytes, never guest pointers. */
                        static unsigned used;
                        unsigned slot=hle_neg_hash(base);
                        if((unsigned)sz<=256u*1024u && used+(unsigned)sz<=3u*1024u*1024u &&
                           strlen(base)<sizeof g_neg_name[slot] && !g_neg_name[slot][0]){
                            unsigned char *copy=malloc((size_t)sz);
                            if(copy){
                                memcpy(copy,buf,(size_t)sz);
                                g_res_data[slot]=copy;g_res_size[slot]=(unsigned)sz;
                                strcpy(g_neg_name[slot],base);used+=(unsigned)sz;
                            }
                        }
                        if (out_size) *out_size = (unsigned)sz;
                        { static unsigned _fp = 0;
                          if (_fp < 5u) { _fp++;
                              fprintf(stderr, "[fastpath] %s 命中索引 (%ld 字节)\n",
                                      base, sz);
                               } }
                        return buf;
                    }
                    free(buf);
                }
            }
            fclose(f);
        }
    }

    /* NOFALLBACK: 索引已是完整的 11066 个文件，未命中就说明 ext 里确实没有。
     * 原来还会回退到"从 0000 试到 0008"，Vita 上每次失败 fopen 约 960 ms，
     * 9 次就是 8.6 秒 —— 而游戏要探测 ko_name00..99，其中几十个不存在，
     * 累积几百秒。这里直接返回 miss。*/
    { static unsigned _nf = 0;
      if (_nf < 3u) { _nf++;
          fprintf(stderr, "[nofallback] %s 不在索引中，直接 miss\n", base);
           }
      if (out_size) *out_size = 0;
      return 0; }

    for (i = 0; i <= 8 && g_probe9; i++) {
        if (snprintf(path, sizeof(path), "%s\\000%d\\%s", root, i, base) >= (int)sizeof(path))
            continue;
        f = fopen(path, "rb");
        if (!f) continue;
        fseek(f, 0, SEEK_END); sz = ftell(f); fseek(f, 0, SEEK_SET);
        if (sz <= 0 || sz > (32L * 1024 * 1024)) { fclose(f); continue; }
        buf = (unsigned char *)malloc((size_t)sz);
        if (!buf) { fclose(f); return 0; }
        if (fread(buf, 1, (size_t)sz, f) != (size_t)sz) { free(buf); fclose(f); continue; }
        fclose(f);
        /* 存入缓存（名字 + 数据副本），后续命中直接 memcpy */
        { unsigned _h = hle_neg_hash(base);
          if (!g_neg_name[_h][0]) {
              snprintf(g_neg_name[_h], sizeof(g_neg_name[_h]), "%s", base);
              g_res_data[_h] = (unsigned char *)malloc((size_t)sz);
              if (g_res_data[_h]) { memcpy(g_res_data[_h], buf, (size_t)sz); g_res_size[_h] = (unsigned)sz; }
          } }
        if (out_size) *out_size = (unsigned)sz;
        { /* TXT_PROBE */
          if (strstr(base, ".TXT") || strstr(base, ".INI") || strstr(base, ".CSV")) {
              static unsigned _t = 0;
              if (_t < 40u) { int _q; _t++;
                  fprintf(stderr, "[txt] %-26s:", base);
                  for (_q = 0; _q < 24 && _q < (int)sz; _q++) fprintf(stderr, " %02X", buf[_q]);
                  fprintf(stderr, "\n"); } } }
        return buf;
    }
    /* 游戏给的名字常常没有扩展名（如 ".\grp\_NewFx\EXFADE08"），
     * 包里实际存的是 .DDS/.BMP/...；逐个后缀再试一轮。*/
    if (!strchr(base, '.')) {
        static const char *exts[] = { ".DDS", ".BMP", ".PNG", ".TGA", ".WAV", ".OGG", ".TXT", 0 };
        int e;
        for (e = 0; exts[e]; e++) {
            char b2[512];
            if (snprintf(b2, sizeof(b2), "%s%s", base, exts[e]) >= (int)sizeof(b2)) continue;
            for (i = 0; i <= 8 && g_probe9; i++) {
                if (snprintf(path, sizeof(path), "%s\\000%d\\%s", root, i, b2) >= (int)sizeof(path))
                    continue;
                f = fopen(path, "rb");
                if (!f) continue;
                fseek(f, 0, SEEK_END); sz = ftell(f); fseek(f, 0, SEEK_SET);
                if (sz <= 0 || sz > (32L * 1024 * 1024)) { fclose(f); continue; }
                buf = (unsigned char *)malloc((size_t)sz);
                if (!buf) { fclose(f); return 0; }
                if (fread(buf, 1, (size_t)sz, f) != (size_t)sz) { free(buf); fclose(f); continue; }
                fclose(f);
                if (out_size) *out_size = (unsigned)sz;
                return buf;
            }
        }
    }
    { unsigned _h = hle_neg_hash(base);
      snprintf(g_neg_name[_h], sizeof(g_neg_name[_h]), "%s", base); }
    { static unsigned _ms = 0;
      if (_ms < 20u) { _ms++; fprintf(stderr, "[slurp_miss] %s\n", base); } }
    { unsigned _h = hle_neg_hash(base);
      snprintf(g_neg_name[_h], sizeof(g_neg_name[_h]), "%s", base); }
    return 0;
}

/* EXTRACT: .p 包的索引解析代码位于 0x4DC050 的 0x4DC10E..0x4DC677 区间，
 * 这段 Ghidra 没有反汇编（1399 字节空洞，两份 TSV 里都没有），所以游戏
 * 从来没解析过包索引，包查找 100% miss、全部回退磁盘再失败。
 * 兜底：把已经解包出来的 extract\000N\ 当作大小写不敏感的扁平名字表来查，
 * 让资产仍然能读到（包内名字都是纯 ASCII 大写）。*/
/* EXHASH：哈希表版目录索引（宿主构造函数里构建，避免 HLE 调用路径重入）。
 * 动机：RIP 采样与客体直方图双双指出时间耗在 ZwCreateFile，
 * 而 extract_lookup 每次查找要探测 9 个目录 = 9 次 fopen。*/
/* VITA_SHIM */
#ifdef __vita__
#include "vita_win.h"
#else
#include <windows.h>
#endif
#define EXH_BUCKETS 32768
#define EXH_MAX 16384
static char g_exh_name[EXH_MAX][128];
static unsigned char g_exh_dir[EXH_MAX];
static int  g_exh_next = 0;
static int  g_exh_tab[EXH_BUCKETS];      /* 存 g_exh_next+1，0 表示空 */

static unsigned exh_hash(const char *s2)
{
    unsigned h = 2166136261u;
    while (*s2) {
        char c = *s2++;
        if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
        h ^= (unsigned char)c;
        h *= 16777619u;
    }
    return h;
}

static void exh_insert(const char *nm, int d)
{
    unsigned h;
    int slot;
    if (g_exh_next >= EXH_MAX) return;
    snprintf(g_exh_name[g_exh_next], sizeof(g_exh_name[0]), "%s", nm);
    g_exh_dir[g_exh_next] = (unsigned char)d;
    g_exh_next++;
    h = exh_hash(nm) & (EXH_BUCKETS - 1);
    slot = (int)h;
    while (g_exh_tab[slot]) { slot = (slot + 1) & (EXH_BUCKETS - 1); }
    g_exh_tab[slot] = g_exh_next;
}

static void exh_build(void);
static int exh_find_index58(const char *nm, char *out, size_t outsz)
{
    { static int _built = 0;
      if (!_built) { _built = 1; exh_build(); } }
    unsigned h = exh_hash(nm) & (EXH_BUCKETS - 1);
    int slot = (int)h, guard = 0;
    while (g_exh_tab[slot] && guard < 64) {
        int idx = g_exh_tab[slot] - 1;
        const char *a = g_exh_name[idx];
        const char *b2 = nm;
        int same = 1;
        while (*a && *b2) {
            char ca = *a;
            if (ca >= 'a' && ca <= 'z') ca = (char)(ca - 'a' + 'A');
            char cb = *b2;
            if (cb >= 'a' && cb <= 'z') cb = (char)(cb - 'a' + 'A');
            if (ca != cb) { same = 0; break; }
            a++; b2++;
        }
        if (same && *a == 0 && *b2 == 0) {
            extern const char *hle_ext_root(void);
            (void)0;
            /* EXH_FMTFIX：格式串有 3 个占位符（%s %d %s），原来只传了 2 个参数，
             * 导致第一个 %s 把整数当指针、第三个 %s 读栈上垃圾 —— 未定义行为，
             * 拼出来的路径必然是乱码，extract 查找永远 miss（PC 上靠运气没暴露）。
             * 补上缺失的 ext 根目录参数。*/
            if ((size_t)snprintf(out, outsz, "%s\\000%d\\%s",
                                 g_ext_root, (int)g_exh_dir[idx],
                                 g_exh_name[idx]) >= outsz)
                return 0;
            return 1;
        }
        slot = (slot + 1) & (EXH_BUCKETS - 1);
        guard++;
    }
    return 0;
}

#include "bossvs58.inc"

/* EXTTRY：游戏请求的资源名常常不带扩展名（如 "ko_name16"），
 * 而 ext 里的实际文件名是 "KO_NAME16.BMP"。
 * 精确查不到时依次补上常见扩展名再查一次。
 * 不这么做 slurp 会一直 miss，游戏拿空缓冲去解析就崩（实测 0x4C8AA0）。*/
static int mb_is_ex3(const char *nm)
{
    size_t n=strlen(nm);
    return n>=4 && nm[n-4]=='.' && (nm[n-3]=='E'||nm[n-3]=='e') &&
        (nm[n-2]=='X'||nm[n-2]=='x') && nm[n-1]=='3';
}
static int mb_is_cpf(const char *nm){
    size_t n=strlen(nm);
    return n>=4 && nm[n-4]=='.' && (nm[n-3]|32)=='c' && (nm[n-2]|32)=='p' && (nm[n-1]|32)=='f';
}
static int exh_find(const char *nm, char *out, size_t outsz)
{
    static const char *_exts[] = { ".BMP", ".TXT", ".PNG", ".DDS", ".DAT",
                                   ".CFX", ".WAV", ".P", ".SPR", 0 };
    int i;
    if (exh_find_raw(nm, out, outsz)) return 1;
    /* Binary PC probes may have the same stem as unrelated Sys text. */
    if (mb_is_ex3(nm) || mb_is_cpf(nm)) return 0;
    /* EXREPLACE：游戏请求的音效是 "SE007.ogg"，而卡上是 "SE007.WAV" ——
     * 只追加扩展名永远匹配不上。这里把原有的扩展名去掉，
     * 再用候选扩展名逐个替换尝试。*/
    { const char *_dot = strrchr(nm, '.');
      const char *_sl = strrchr(nm, '\\'); if (!_sl) _sl = strrchr(nm, '/');
      if (_dot && (!_sl || _dot > _sl)) {
          char _b[300];
          size_t _bl = (size_t)(_dot - nm);
          if (_bl < sizeof(_b)) {
              memcpy(_b, nm, _bl); _b[_bl] = 0;
              for (i = 0; _exts[i]; i++) {
                  char _t[320];
                  snprintf(_t, sizeof(_t), "%s%s", _b, _exts[i]);
                  if (exh_find_raw(_t, out, outsz)) {
                      static unsigned _er = 0;
                      if (_er < 8u) { _er++;
                          fprintf(stderr, "[exreplace] \"%s\" -> \"%s\"\n", nm, _exts[i]);
                           }
                      return 1;
                  }
              }
          }
      } }
    for (i = 0; _exts[i]; i++) {
        char _t[320];
        snprintf(_t, sizeof(_t), "%s%s", nm, _exts[i]);
        if (exh_find_raw(_t, out, outsz)) {
            static unsigned _et = 0;
            if (_et < 8u) { _et++;
                fprintf(stderr, "[exttry] \"%s\" -> \"%s\"\n", nm, _exts[i]);
                 }
            return 1;
        }
    }
    return 0;
}
/* LAZY_EXH：原来是 __attribute__((constructor))，会在 main 之前扫描 9 个目录
 * （Vita 上 1.1 万个文件）。启动阶段文件系统可能还没就绪，实测导致
 * 应用在进 main 之前就崩溃（C1-2609-7）。改为首次查找时懒初始化。*/
/* Load the user's directory manifest in one read instead of 11k USB/SD
 * metadata operations. It has no paths outside ext/0000 .. ext/0008.
 * Validate the entire stream before installing any entry. */
#ifdef __vita__
static int mb_names_decode(const unsigned char *p,unsigned size) {
    unsigned n=0;
    if(size<8 || memcmp(p,"MBI1",4))return 0;
    memcpy(&n,p+4,4);
    if(!n || n>EXH_MAX)return 0;
    for(unsigned pass=0;pass<2;pass++){
        unsigned pos=8;
        for(unsigned i=0;i<n;i++){
            if(size-pos<2)return 0;
            unsigned dir=p[pos++],len=p[pos++];
            if(dir>8 || !len || len>=sizeof(g_exh_name[0]) || size-pos<len)return 0;
            if(!pass){
                for(unsigned j=0;j<len;j++){
                    unsigned ch=p[pos+j];
                    if(ch<32 || ch>=127 || ch=='/' || ch=='\\' || ch==':')return 0;
                }
                if(p[pos]=='.' && (len==1 || (len==2 && p[pos+1]=='.')))return 0;
            }else{
                char key[128];
                memcpy(key,p+pos,len);key[len]=0;
                exh_insert(key,dir);
            }
            pos+=len;
        }
        if(pos!=size)return 0;
    }
    return 1;
}
static int mb_names_load(void) {
    pal_file *fp=pal_open("app0:psv_names.bin","rb");
    if(!fp)return 0;
    int64_t n=pal_size(fp);
    unsigned char *buf=n>8 && n<=1024*1024 ? malloc((size_t)n):NULL;
    int ok=buf && pal_read(buf,(size_t)n,fp)==(size_t)n && mb_names_decode(buf,(unsigned)n);
    free(buf);pal_close(fp);
    return ok;
}
#endif
static void exh_build(void)
{
    int d;
    memset(g_exh_tab, 0, sizeof(g_exh_tab));
#ifdef __vita__
    uint32_t began=pal_time_ms();
    if(mb_names_load()){
        fprintf(stderr,"[r65-index] entries=%d ms=%u\n",g_exh_next,(unsigned)(pal_time_ms()-began));
        return;
    }
#endif
    for (d = 0; d <= 8; d++) {   /* PROBE9B: 目录扫描必须保留 */
        char pat[160];
        WIN32_FIND_DATAA fd;
        HANDLE h;
        sprintf(pat, "%s\\000%d\\*", g_ext_root, d);
        h = FindFirstFileA(pat, &fd);
        if (h == INVALID_HANDLE_VALUE) continue;
        do {
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
            exh_insert(fd.cFileName, d);
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
    fprintf(stderr, "[exhash] 索引 %d 个文件\n", g_exh_next);

    fprintf(stderr, "[exhcount] 索引条目 = %d（上限 %d）\n", g_exh_next, EXH_MAX);
    fflush(stderr);
}

static int extract_lookup(const char *any_path, char *out, size_t outsz)
{
    /* EXHLOG：确认 extract 回退是否被调用、命中与否。
     * PC 上这里会打出 [file] EXTRACT ...，Vita 上没有 → 先确认是否被调用。*/
    { static unsigned _el = 0;
      if (_el < 12u) { _el++;
          fprintf(stderr, "[exh] 查询\"%s\"\n", any_path);  } }

    const char *root = getenv("GAME_EXTRACT");
    const char *b, *s;
    char base[160];
    int i, n;

    if (!root) root = "F:\\vita_build\\ext";

    b = any_path;
    for (s = any_path; *s; s++)
        if (*s == '\\' || *s == '/') b = s + 1;
    for (i = 0; b[i] && i < (int)sizeof(base) - 1; i++) {
        char c = b[i];
        if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
        base[i] = c;
    }
    base[i] = 0;
    if (!base[0]) return 0;

    /* EXHASH：先查哈希索引；未命中再退回原 fopen 探测 */
    if (exh_find(base, out, outsz)) return 1;
    for (i = 0; i <= 8 && g_probe9; i++) {
        FILE *f;
        if ((size_t)snprintf(out, outsz, "%s\\000%d\\%s", root, i, base) >= outsz)
            continue;
        f = fopen(out, "rb");
        if (f) { fclose(f); return 1; }
    }
    /* EXT2: 包里经常用另一种扩展名存同一份素材（.dds → .BMP、.ogg → .WAV、
     * .txt → .TXT…）。逐个换后缀再找一轮，避免“文件明明在包里却打不开”。*/
    { static const char *alts[] = {".BMP", ".PNG", ".DDS", ".TGA", ".JPG", ".WAV", ".OGG", 0};
      const char *dot = strrchr(base, '.');
      /* EXT_APPEND：名字里根本没有扩展名时（游戏请求 ".\\grp\\logo\\logo00"，
       * 而包里是 LOGO00.BMP），必须逐个"追加"扩展名再找。
       * 原来只在已有 '.' 的情况下做替换，导致这类资源永远找不到 ——
       * 标题 logo 就是因此加载失败、画面全黑。*/
      if (!dot) {
          size_t blen = strlen(base);
          int a;
          for (a = 0; alts[a]; a++) {
              if (blen + strlen(alts[a]) >= sizeof(base)) continue;
              strcpy(base + blen, alts[a]);
              for (i = 0; i <= 8 && g_probe9; i++) {
                  FILE *f2;
                  if ((size_t)snprintf(out, outsz, "%s\\000%d\\%s", root, i, base) >= outsz)
                      continue;
                  f2 = fopen(out, "rb");
                  if (f2) { fclose(f2);
                      { static unsigned _ea = 0;
                        if (_ea < 6u) { _ea++;
                            fprintf(stderr, "[extadd] %s -> %s\\000%d\\%s\n",
                                    any_path, root, i, base); } }
                      return 1; }
              }
              base[blen] = 0;
          }
          return 0;
      }
      if (dot) {
          size_t stem = (size_t)(dot - base);
          int a;
          char saved[8];
          snprintf(saved, sizeof(saved), "%s", dot);
          for (a = 0; alts[a]; a++) {
              if (!strcmp(dot, alts[a])) continue;
              if (stem + strlen(alts[a]) >= sizeof(base)) continue;
              strcpy(base + stem, alts[a]);
              for (i = 0; i <= 8 && g_probe9; i++) {
                  FILE *f;
                  if ((size_t)snprintf(out, outsz, "%s\\000%d\\%s", root, i, base) >= outsz)
                      continue;
                  f = fopen(out, "rb");
                  if (f) { fclose(f);
                      { static unsigned _na = 0;
                        if (_na < 8) { _na++;
                            fprintf(stderr, "[file] ALT-EXT %s\n", out); } }
                      return 1; }
              }
          }
          strcpy(base + stem, saved);
      } }
    /* OGGFIX: 游戏先要 ".ogg"。包里的音效很多只有 .WAV（内容格式不符 → 解析
     * 失败 → 无限重试同一个名字，实测 1,900 次/25 秒），有的干脆没有。
     * 这里退回一个真实存在的小 .ogg 作占位：加载器能解析通过，流程继续。
     * （音效会是错的声音，但先把主流程放行；后续可换成静音 ogg。）*/
    { size_t L = strlen(base);
      while (L > 0 && base[L - 1] == ' ') base[--L] = 0;
      { static unsigned _np2 = 0;
        if (_np2 < 10) { _np2++;
            fprintf(stderr, "[oggtry] base='%s' L=%u tail='%s'\n", base, (unsigned)L,
                    L >= 4 ? base + L - 4 : "?"); } }
      if (L > 4 && !strcmp(base + L - 4, ".OGG")) {
          FILE *f;
          /* WAVFIRST: 优先给真实存在的同名 .WAV。游戏自己就能识别
           * "RIFF"/"WAVE"/"fmt" 头（常量在 0x535294），比拿别的 BGM 当占位更可能
           * 解码通过。（之前这条路失败是因为内存句柄的数据没送到 guest，
           * 现在 hle_file_read 已修好。）*/
          base[L - 4] = '.'; base[L - 3] = 'W'; base[L - 2] = 'A'; base[L - 1] = 'V';
          for (i = 0; i <= 8 && g_probe9; i++) {
              if ((size_t)snprintf(out, outsz, "%s\\000%d\\%s", root, i, base) >= outsz)
                  continue;
              f = fopen(out, "rb");
              if (f) { fclose(f);
                  { static unsigned _nw = 0;
                    if (_nw < 8) { _nw++;
                        fprintf(stderr, "[file] OGG->WAV '%s' -> %s\n", base, out); } }
                  return 1; }
          }
          base[L - 4] = '.'; base[L - 3] = 'O'; base[L - 2] = 'G'; base[L - 1] = 'G';
#ifndef __vita__
          { int rc = snprintf(out, outsz, "%s\\0005\\HISXKOH_S0AA010.OGG", root);
            f = (rc > 0 && (size_t)rc < outsz) ? fopen(out, "rb") : NULL;
            if (f) { fclose(f);
                { static unsigned _np = 0;
                  if (_np < 8) { _np++;
                      fprintf(stderr, "[file] OGGPLACEHOLDER '%s' -> %s\n", base, out); } }
                return 1; } }
#endif
      } }
    { static unsigned _nm = 0;
      if (_nm < 200) {
          _nm++; fprintf(stderr, "[extract] miss '%s' root=%s (#%u)\n", base, root, _nm); } }
    return 0;
}

/* MEMFILE: 小文件（<=256KB）读进内存，用内存句柄代替 stdio 流。
 * 原因：游戏会反复打开同一个占位 .ogg 且从不关闭，很快把 CRT 的 stdio 上限
 * 撑爆（实测 errno=24 EMFILE，2048 上限也会被 2000 次循环打满）。*/
#define HLE_MEMFILE_BASE 0x00002000u
#define HLE_MAX_MEMF 2048
/* MFREUSE：加 path 字段，用于"同一路径复用同一句柄"——
 * 游戏反复打开同一个文件且从不关闭，句柄表必然耗尽（errno=24）。*/
typedef struct { int used; int owns; uint32_t pos, size; unsigned char *data;
                 char path[256]; uint32_t ghandle; } memfile_t;   /* MFREALPTR */
static memfile_t g_mf[HLE_MAX_MEMF];

/* 路径缓存：同一个文件被反复打开时复用同一份内存，避免每次都读盘/占 stdio 流 */
typedef struct { char path[192]; uint32_t size; unsigned char *data; } mfcache_t;
static mfcache_t g_mfc[512];   /* MFC512: 64 太小，超出后每次打开都重新读盘 */
static int g_mfc_n = 0;
static unsigned g_mfc_bytes52;

static memfile_t *get_memf(uint32_t h);   /* MFREALPTR: 前向声明 */
static uint32_t memfile_new(unsigned char *data, uint32_t size, int owns)
{
    int i;
    for (i = 0; i < HLE_MAX_MEMF; i++) if (!g_mf[i].used) break;
    if (i >= HLE_MAX_MEMF) return 0;
    g_mf[i].used = 1; g_mf[i].owns = owns; g_mf[i].pos = 0;
    g_mf[i].path[0] = 0;
    g_mf[i].size = size; g_mf[i].data = data;
    /* MFREALPTR: 句柄改为真实客体内存指针（堆分配会清零 <=8KB 块）。
     * 游戏把 fopen 的返回当指针存进脚本对象再解引用（§12.44）：
     * [句柄+0x5C]=0 → 命令表空 → 二分查找立即退出，不再死循环。*/
    { extern uint32_t hle_heap_alloc_noreuse(uint32_t);
      /* Keep one inert guest object per slot. Scripts may inspect
         handle+0x5c after CloseHandle. A fresh 256 B object per open
         used to consume guest space even after closing the native file. */
      if (!g_mf[i].ghandle) g_mf[i].ghandle = hle_heap_alloc_noreuse(256u);
      if (!g_mf[i].ghandle) g_mf[i].ghandle = HLE_MEMFILE_BASE + (uint32_t)i;
      return g_mf[i].ghandle; }
}

/* DDS256: 缺失的 .dds 返回一个 256x256 的合法 DDS（像素全 0）。
   动机：游戏第一张纹理就是 256x256，1x1 可能让它的图集/尺寸计算失败并重试。
   内存只在首次使用时分配一次。 */
#define DDS_STUB_W 256u
#define DDS_STUB_H 256u
#define DDS_STUB_HEADER 128u
#define DDS_STUB_SIZE (DDS_STUB_HEADER + DDS_STUB_W * DDS_STUB_H * 4u)
static unsigned char *g_dds_buf = 0;

static void dds_stub_init(void)
{
    unsigned char *p;
    unsigned i;
    if (g_dds_buf) return;
    p = (unsigned char *)malloc(DDS_STUB_SIZE);
    if (!p) return;
    for (i = 0; i < DDS_STUB_SIZE; i++) p[i] = 0;
    p[0] = 'D'; p[1] = 'D'; p[2] = 'S'; p[3] = ' ';
#define W32_(o, v) do { unsigned _v = (unsigned)(v); \
        p[o] = (unsigned char)(_v); p[(o)+1] = (unsigned char)(_v >> 8); \
        p[(o)+2] = (unsigned char)(_v >> 16); p[(o)+3] = (unsigned char)(_v >> 24); } while (0)
    W32_(4,   124);                     /* dwSize */
    W32_(8,   0x00081007u);             /* CAPS|HEIGHT|WIDTH|PIXELFORMAT|LINEARSIZE */
    W32_(12,  DDS_STUB_H);              /* dwHeight */
    W32_(16,  DDS_STUB_W);              /* dwWidth */
    W32_(20,  DDS_STUB_W * 4u);         /* dwPitchOrLinearSize */
    W32_(76,  32);                      /* ddspf.dwSize */
    W32_(80,  0x41u);                   /* RGB | ALPHAPIXELS */
    W32_(88,  32);                      /* dwRGBBitCount */
    W32_(92,  0x00FF0000u);             /* R */
    W32_(96,  0x0000FF00u);             /* G */
    W32_(100, 0x000000FFu);             /* B */
    W32_(104, 0xFF000000u);             /* A */
    W32_(108, 0x00001000u);             /* dwCaps = TEXTURE */
#undef W32_
    g_dds_buf = p;
}
static int path_is_dds(const char *q)
{
    size_t n = strlen(q);
    if (n < 5) return 0;
    return (q[n-4] == '.') &&
           ((q[n-3] | 0x20) == 'd') &&
           ((q[n-2] | 0x20) == 'd') &&
           ((q[n-1] | 0x20) == 's');
}

static uint32_t memfile_open_path(const char *path)
{
#ifdef __vita__
    if(path && strncmp(path,"app0:/saber63/",14) && mb_language60()!=0){
        unsigned bytes50=0;
        unsigned char *image=picture50(path,&bytes50);
        if(image){
            uint32_t handle=memfile_new(image,bytes50,1);
            if(handle)return handle;
            free(image);
        }
    }
#endif
    int i;
    pal_file *pf;
    /* MFREUSE: 同一路径已经有打开的内存文件时，直接复用句柄并重置读位置。
     * 这一步是修复 errno=24(EMFILE) 的关键：游戏每帧重写存档、
     * 反复打开同一个文件却从不关闭，句柄表 2048 个几秒就耗光，
     * 之后所有打开失败、游戏无限重试、卡在 logo 不动。*/
    for (i = 0; i < HLE_MAX_MEMF; i++) {
        if (g_mf[i].used && g_mf[i].path[0] && strcmp(g_mf[i].path, path) == 0) {
            g_mf[i].pos = 0;
            { static unsigned _mr = 0;
              if (_mr < 5u) { _mr++;
                  fprintf(stderr, "[mfreuse] %s -> h=0x%X\n", path,
                          HLE_MEMFILE_BASE + (unsigned)i);
                   } }
            /* MFREALPTR */
            return g_mf[i].ghandle ? g_mf[i].ghandle : (HLE_MEMFILE_BASE + (uint32_t)i);
        }
    }
    int64_t sz;
    unsigned char *buf;
    for (i = 0; i < g_mfc_n; i++)
        if (!strcmp(g_mfc[i].path, path)) {
            { static unsigned _mc = 0;
              if (_mc < 20u) { _mc++; fprintf(stderr, "[mfcache] %s size=%u\n",
                                          path, g_mfc[i].size); } }
            return memfile_new(g_mfc[i].data, g_mfc[i].size, 0); }
#ifdef __vita__
    extern int sceKernelGetProcessTimeLow(void);
#ifdef MB_SE
    extern unsigned char *mb_se_lookup(const char*,unsigned*);
    unsigned cached=0;
    unsigned char *sound=mb_se_lookup(path,&cached);
    if(sound){
        uint32_t h=memfile_new(sound,cached,0);
        memfile_t *mf=get_memf(h);
        if(mf)snprintf(mf->path,sizeof mf->path,"%s",path);
        return h;
    }
#endif
    unsigned bytes37=0;
    unsigned char *read37=fast37(path,&bytes37);
    if(read37){
        uint32_t h=memfile_new(read37,bytes37,1);
        if(!h)free(read37);
        return h;
    }
    unsigned io0=sceKernelGetProcessTimeLow();
#endif
    pf = pal_open(path, "rb");
#ifdef __vita__
    unsigned io1=sceKernelGetProcessTimeLow();
#endif
    if (!pf) return 0;
    sz = pal_size(pf);
#ifdef __vita__
    unsigned io2=sceKernelGetProcessTimeLow();
#endif
    if (sz <= 0 || sz > (int64_t)(16 * 1024 * 1024)) { pal_close(pf); return 0; }
    buf = (unsigned char *)malloc((size_t)sz);
    if (!buf) { pal_close(pf); return 0; }
    if (pal_read(buf, (size_t)sz, pf) != (size_t)sz) { free(buf); pal_close(pf); return 0; }
#ifdef __vita__
    unsigned io3=sceKernelGetProcessTimeLow();
#endif
    pal_close(pf);
#ifdef __vita__
    unsigned io4=sceKernelGetProcessTimeLow();
    if(io4-io0>=50000u){
        static unsigned reports;
        if(reports++<8)fprintf(stderr,"[r65-io] open_us=%u size_us=%u read_alloc_us=%u close_us=%u bytes=%u path=%s\n",
            io1-io0,io2-io1,io3-io2,io4-io3,(unsigned)sz,path);
    }
#endif
    int owns52=1;
#ifdef MB_SE
    extern void mb_se_register(const char*,const unsigned char*,unsigned);
    mb_se_register(path,buf,(unsigned)sz);
    /* PCM entries retain the actual buffer for the mixer. */
    extern unsigned char *mb_se_lookup(const char*,unsigned*);
    unsigned clip_len52=0;
    if(mb_se_lookup(path,&clip_len52)==buf)owns52=0;
#endif
    /* Cache small files only. A large DAT must not outlive its reader.
       Files beyond either budget are owned and freed on close. */
    if (owns52 && g_mfc_n<512 && sz<=262144 && g_mfc_bytes52+sz<=(8u<<20) &&
        strlen(path)<sizeof g_mfc[0].path) {
        snprintf(g_mfc[g_mfc_n].path, sizeof(g_mfc[0].path), "%s", path);
        g_mfc[g_mfc_n].size = (uint32_t)sz;
        g_mfc[g_mfc_n].data = buf;
        g_mfc_n++;g_mfc_bytes52+=(unsigned)sz;owns52=0;
    }
    uint32_t handle52=memfile_new(buf,(uint32_t)sz,owns52);
    memfile_t *mf52=handle52?get_memf(handle52):NULL;
    if(mf52 && !owns52)snprintf(mf52->path,sizeof mf52->path,"%s",path);
    if(!handle52 && owns52)free(buf);
    return handle52;
}

#include "story37.inc"
/* Only 004C285A (the in-battle story loader). The original 004C2850
   retains ownership of the returned guest allocation and frees it at
   004C2953. Keep missing entries on the PC's optional-file path. */
#ifdef __vita__
uint32_t mb_arc_read38(X86Guest *g,uint32_t name){
    char key[80],path[100];
    const char *p=(const char *)mb_span(g,name,128);
    if(!name || !p || !memchr(p,0,128) || story_key37(p,key,sizeof key)!=2)return 0;
    snprintf(path,sizeof path,"ext/0007/%s",key);
    unsigned n=0;
    unsigned char *v=mb_cn_script50(key,&n);
    if(!v)v=fast37(path,&n);
    if(!v || !n || n>0xffffu){free(v);return 0;}
    extern uint32_t hle_heap_alloc(uint32_t);
    extern void hle_heap_free(uint32_t);
    uint32_t at=hle_heap_alloc(n+16);
    unsigned char *dest=at?mb_span(g,at,n+16):NULL;
    if(dest){memcpy(dest,v,n);memset(dest+n,0,16);}
    else if(at){hle_heap_free(at);at=0;}
    free(v);
    fprintf(stderr,"[r65-arc-load] file=%s size=%u addr=%08X\n",key,n,at);
    return at;
}
#endif

static uint32_t memfile_open(FILE *src)
{
    int i;
    long sz;
    unsigned char *buf;
    for (i = 0; i < HLE_MAX_MEMF; i++) if (!g_mf[i].used) break;
    if (i >= HLE_MAX_MEMF) return 0;
    fseek(src, 0, SEEK_END); sz = ftell(src); fseek(src, 0, SEEK_SET);
    if (sz <= 0 || sz > 262144) return 0;
    buf = (unsigned char *)malloc((size_t)sz);
    if (!buf) return 0;
    if (fread(buf, 1, (size_t)sz, src) != (size_t)sz) { free(buf); return 0; }
    uint32_t h=memfile_new(buf,(uint32_t)sz,1);
    if(!h)free(buf);
    return h;
}

static memfile_t *get_memf(uint32_t h)
{
    uint32_t i;
    /* MFREALPTR: 先按真实指针扫描（新句柄），再兼容旧 0x2000+i 索引。*/
    for (i = 0; i < HLE_MAX_MEMF; i++)
        if (g_mf[i].used && g_mf[i].ghandle == h) return &g_mf[i];
    if (h >= HLE_MEMFILE_BASE && h < HLE_MEMFILE_BASE + HLE_MAX_MEMF) {
        i = h - HLE_MEMFILE_BASE;
        return g_mf[i].used ? &g_mf[i] : NULL;
    }
    return NULL;
}
#ifdef __vita__
/* Keep the two fixed-size System files separate from the read-only asset
 * cache. The PC files seed the Vita copies and are never write targets. */
enum { SAVE_MAX=992, SAVE_HEAD=16 };
typedef struct {
    const char *name;
    unsigned len;
    uint32_t seq,handle;
    int loaded,dirty,fresh;
    unsigned char data[SAVE_MAX],stored[SAVE_MAX];
} LocalSave;
static LocalSave mb_saves[]={
    {"_AAPlayData.dat",992}, {"_AAGameData.dat",380}
};
static unsigned save_wait;
static uint32_t save_check(const unsigned char *b,unsigned n){
    uint32_t result=2166136261u;
    while(n--)result=(result^*b++)*16777619u;
    return result;
}
static int save_path(char *p,LocalSave *s,unsigned side){
    int n=snprintf(p,512,"%s/System/%s.psv%u",g_data_root,s->name,side);
    return n>0 && n<512;
}
static int save_read(const char *p,unsigned char *buf,unsigned n){
    pal_file *fp=pal_open(p,"rb");
    if(!fp)return 0;
    int ok=pal_size(fp)==n && pal_read(buf,n,fp)==n;
    pal_close(fp);
    return ok;
}
static int save_load(LocalSave *s){
    unsigned char buf[SAVE_HEAD+SAVE_MAX];
    char p[512];
    for(unsigned i=0;i<2;i++){
        uint32_t h[4];
        if(!save_path(p,s,i) || !save_read(p,buf,SAVE_HEAD+s->len))continue;
        memcpy(h,buf,SAVE_HEAD);
        if(h[0]!=0x3156424d || !h[1] || (h[1]&1)!=i || h[2]!=s->len ||
           h[3]!=save_check(buf+SAVE_HEAD,s->len) || h[1]<=s->seq)continue;
        s->seq=h[1];memcpy(s->data,buf+SAVE_HEAD,s->len);
    }
    if(!s->seq){
        int n=snprintf(p,sizeof p,"%s/System/%s",g_data_root,s->name);
        if(n<=0 || n>=(int)sizeof p || !save_read(p,s->data,s->len))return 0;
    }
    memcpy(s->stored,s->data,s->len);
    s->loaded=1;
    fprintf(stderr,"[r65-save] loaded %s revision=%u\n",s->name,s->seq);
    return 1;
}
static int save_store(LocalSave *s){
    char p[512];
    unsigned char buf[SAVE_HEAD+SAVE_MAX];
    uint32_t h[]={0x3156424d,s->seq+1,s->len,save_check(s->data,s->len)};
    if(!s->fresh && !memcmp(s->stored,s->data,s->len))return 1;
    if(!h[1] || !save_path(p,s,h[1]&1))return 0;
    memcpy(buf,h,SAVE_HEAD);memcpy(buf+SAVE_HEAD,s->data,s->len);
    pal_file *f=pal_open(p,"wb");
    if(!f)return 0;
    size_t n=pal_write(buf,SAVE_HEAD+s->len,f);
    if(pal_close(f)!=0 || n!=SAVE_HEAD+s->len)return 0;
    s->seq=h[1];s->fresh=0;memcpy(s->stored,s->data,s->len);
    return 1;
}
/* Coalesce repeated writes until a scene boundary or 30 presents. */
void mb_save_tick(int changed){
    if(!changed && save_wait){--save_wait;return;}
    for(unsigned i=0;i<2;i++){
        LocalSave *s=&mb_saves[i];
        if(!s->dirty)continue;
        int ok=save_store(s);
        if(ok)s->dirty=0;
        save_wait=ok?29:149;
        static unsigned printed;
        if(!ok || printed++<12)
            fprintf(stderr,"[r65-save] flush %s revision=%u ok=%d\n",s->name,s->seq,ok);
    }
}
static int save_match(const char *path,const char *name){
    size_t n=strlen(g_data_root);
    if(strncmp(path,g_data_root,n) || (path[n]!='/' && path[n]!='\\'))return 0;
    const char *p=path+n;
    while(*p=='/' || *p=='\\'){
        ++p;
        if(*p=='.' && (p[1]=='/' || p[1]=='\\'))p++;
    }
    if(strncmp(p,"System",6) || (p[6]!='/' && p[6]!='\\'))return 0;
    return !strcmp(p+7,name);
}
static int save_open_mode(const char *path,uint32_t *result,unsigned disp){
    for(unsigned i=0;i<2;i++){
        LocalSave *s=&mb_saves[i];
        if(!save_match(path,s->name))continue;
        *result=0xffffffffu;
        if(!s->loaded && !save_load(s)){
            /* Preserve OPEN_EXISTING failure. The game generates the real
             * defaults on its missing-file branch, then calls CREATE_ALWAYS
             * for a complete 992/380-byte record. Never ship a seed save. */
            if(disp!=2 && disp!=4)return 1;
            memset(s->data,0,s->len);
            s->fresh=1;
            s->loaded=1;
        }
        memfile_t *m=s->handle?get_memf(s->handle):NULL;
        if(!m || m->data!=s->data){
            s->handle=memfile_new(s->data,s->len,0);
            m=s->handle?get_memf(s->handle):NULL;
        }
        if(m){m->pos=0;m->path[0]=0;*result=s->handle;}
        return 1;
    }
    return 0;
}
static int save_open(const char *path,uint32_t *result){
    return save_open_mode(path,result,3);
}
static int save_write(memfile_t *m,const unsigned char *src,uint32_t n){
    if(!m || m->pos>m->size || n>m->size-m->pos)return 0;
    for(unsigned i=0;i<2;i++){
        LocalSave *s=&mb_saves[i];
        if(!s->loaded || m->data!=s->data || m->size!=s->len)continue;
        /* Do not store a partial fresh record. Both PC save calls issue
         * a single full write, including for an all-zero play history. */
        if(s->fresh && (m->pos || n!=s->len))return 0;
        if(s->fresh || memcmp(m->data+m->pos,src,n)){
            memmove(m->data+m->pos,src,n);s->dirty=1;
        }
        m->pos+=n;
        return 1;
    }
    return 0;
}
#endif


/* 启动时把 NetConnect.dat 还原成首次写入前的版本，消除跨运行状态漂移 */
void hle_file_restore_cfg(void)
{
    /* CFG_RESET: 实测 NetConnect.dat 的内容决定游戏走"快路径"还是"慢路径"。
     * 文件不存在时稳定进主循环（实测 45,700 帧）；
     * 存在我们备份的那份内容时 100% 卡在资源循环（56,000 行、0 帧）。
     * 因此每次启动都删掉它，写入也改落 NUL，保证运行结果可复现。*/
    const char *p = "F:\\vita_build\\gamedata\\.\\System\\NetConnect.dat";
    char bak[600];
    DeleteFileA(p);
    snprintf(bak, sizeof(bak), "%s.bak", p);
    DeleteFileA(bak);
    fprintf(stderr, "[file] NetConnect.dat reset (deterministic fast path)\n");
}

static int alloc_handle(FILE *f)
{
    { extern int g_fd_open, g_fd_close;   /* FDCOUNT */
      g_fd_open++;
      if ((g_fd_open % 50) == 0) {
          fprintf(stderr, "[fd] open=%d close=%d live=%d\n",
                  g_fd_open, g_fd_close, g_fd_open - g_fd_close);
           } }

    int i;
    for (i = 0; i < HLE_MAX_FILES; i++) {
        if (!g_files[i]) { g_files[i] = f; if (i + 1 > g_files_used) g_files_used = i + 1; return i; }
    }
    fclose(f);
    return -1;
}

static FILE *get_file(uint32_t h)
{
    uint32_t i;
    if (h < HLE_FILE_BASE) return NULL;
    i = h - HLE_FILE_BASE;
    if (i >= HLE_MAX_FILES) return NULL;
    return g_files[i];
}

/* 供 hle.c 的 ASYNCREAD 使用：按 guest 句柄取宿主 FILE*
 * （0x414180 未被 Ghidra 识别成函数 → 未翻译 → 异步读线程从不执行，
 *   文件缓冲区永远是空的；HLE 里直接按对象布局同步完成读取。）*/
FILE *hle_file_lookup(uint32_t h) { return get_file(h); }

/* The early CloseHandle dispatch in hle.c also owns memory files.
   Guest pointers are above HLE_FILE_BASE, outside its stdio interval.
   Release private reads once. Saves, clips and cache data are borrowed. */
int hle_file_close(uint32_t h)
{
    uint32_t i=h-HLE_FILE_BASE;
    if(i<HLE_MAX_FILES){
        if(!g_files[i])return 0;
        fclose(g_files[i]);g_files[i]=NULL;
        return 1;
    }
    if(h<HLE_MEMFILE_BASE)return 0;
    memfile_t *m=get_memf(h);
    if(!m || m->ghandle!=h)return 0;
    if(m->owns)free(m->data);
    m->used=m->owns=0;
    m->pos=m->size=0;
    m->data=NULL;m->path[0]=0;
    return 1;
}

/* 统一的顺序读取：同时支持 stdio 句柄和 MEMFILE 内存句柄。
 * 之前 ASYNCREAD 只认 stdio 句柄，导致内存句柄的文件读出来是空的 ——
 * 音频加载器拿不到 "OggS"/"RIFF" 头，判定失败后每帧重开同一个文件。*/
volatile unsigned long g_file_bytes = 0;   /* 累计从包/文件读出的字节数 */

/* CASE_INSENSITIVE_RESOLVE: Vita 的 sceIo 对大小写敏感，而从包里解出来的
 * 素材是全大写（GRP\CHALLENGER_AA\EMBLEM\CHA_EMB00.DDS），游戏请求的是
 * 混合大小写（grp/challenger_AA/Emblem/cha_Emb00.dds）→ 打不开。
 * 这里做组件级的大小写无关解析：先精确尝试，失败后列目录逐项比较。 */
#if defined(__vita__)
#include <psp2/io/dirent.h>
#include <psp2/io/stat.h>

static int ci_eq(const char *a, const char *b)
{
    while (*a && *b) {
        char ca = (*a >= 'A' && *a <= 'Z') ? (char)(*a + 32) : *a;
        char cb = (*b >= 'A' && *b <= 'Z') ? (char)(*b + 32) : *b;
        if (ca != cb) return 0;
        a++; b++;
    }
    return (*a == 0 && *b == 0);
}


/* DIRCACHE: ci_scan_dir 每次都用 sceIoDopen/sceIoDread 遍历整个目录，
 * Vita 上一次 300~600ms。实测一次资源查找要扫十几次目录
 * （路径每一层一次 + 每个扩展名一次），一个不存在的资源就 5 秒以上，
 * 80 次这样的查找直接把主循环拖死 54 秒。
 * 这里把目录条目名缓存到内存：同一目录只读一次，之后全是字符串比较。
 * 条目数超过上限的目录不缓存（避免漏判导致资源找不到）。*/
#define DIRCACHE_N  16
#define DIRCACHE_E  512
#define DIRCACHE_L  48
static char g_dc_dir[DIRCACHE_N][256];
static char g_dc_name[DIRCACHE_N][DIRCACHE_E][DIRCACHE_L];
static int  g_dc_cnt[DIRCACHE_N];
static int  g_dc_used = 0;

static int dir_cache_lookup(const char *dir, const char *want, char *out, size_t outsz)
{
    int i, j;
    for (i = 0; i < g_dc_used; i++) {
        if (strcmp(g_dc_dir[i], dir) != 0) continue;
        if (g_dc_cnt[i] < 0) return -1;          /* 太大，未缓存 */
        for (j = 0; j < g_dc_cnt[i]; j++) {
            if (ci_eq(g_dc_name[i][j], want)) {
                snprintf(out, outsz, "%s/%s", dir, g_dc_name[i][j]);
                return 1;
            }
        }
        return 0;                                 /* 已缓存，确实没有 */
    }
    return -1;                                    /* 未缓存 */
}

static void dir_cache_fill(const char *dir)
{
    SceUID d; SceIoDirent ent;
    int i, n = 0;
    if (g_dc_used >= DIRCACHE_N) return;
    i = g_dc_used;
    snprintf(g_dc_dir[i], sizeof(g_dc_dir[0]), "%s", dir);
    g_dc_cnt[i] = 0;
    d = sceIoDopen(dir);
    if (d < 0) { g_dc_used++; return; }
    while (sceIoDread(d, &ent) > 0) {
        if (!ent.d_name[0]) continue;
        if (ent.d_name[0] == '.') continue;
        if (n >= DIRCACHE_E) { n = -1; break; }   /* 太大，标记为不缓存 */
        snprintf(g_dc_name[i][n], DIRCACHE_L, "%s", ent.d_name);
        n++;
    }
    sceIoDclose(d);
    g_dc_cnt[i] = n;
    g_dc_used++;
    { static unsigned _dc = 0;
      if (_dc < 12u) { _dc++;
          fprintf(stderr, "[dircache] %s -> %d entries\n", dir, n);
           } }
}

static int ci_scan_dir(const char *dir, const char *want, char *out, size_t outsz)
{
    /* SCANLOG: 每次目录扫描在 Vita 上要 300~600ms，是当前最大性能问题。
     * 记录是哪些 (目录, 目标文件) 组合在触发扫描。*/
    { static unsigned _sc = 0;
      if (_sc < 30u) { _sc++;
          fprintf(stderr, "[scanlog] dir=%s want=%s\n", dir, want);
           } }
    /* SCANNORM："ux0:/data/..." → "ux0:data/..."。
     * ci_resolve 逐级拼路径时会在盘符后多出一个斜杠，
     * 导致 sceIoDopen 失败（实测 [scandbg] fail dir=ux0:/data/...），
     * 进而组件扫描全部落空。这里统一归一化后再用。*/
    { static char _nd[512];   /* SCANNORM2：Vita 上 __thread 可能未初始化，改普通 static */
      size_t _l = strlen(dir);
      if (_l >= sizeof(_nd)) _l = sizeof(_nd) - 1u;
      memcpy(_nd, dir, _l); _nd[_l] = 0;
      if (_l > 5u && _nd[3] == ':' && (_nd[4] == '/' || _nd[4] == '\\'))
          memmove(_nd + 4, _nd + 5, _l - 4u);
      dir = _nd; }

    /* DIRCACHE：先查缓存；没有就先填一次再查。*/
    { int _r = dir_cache_lookup(dir, want, out, outsz);
      if (_r >= 0) return _r;
      dir_cache_fill(dir);
      _r = dir_cache_lookup(dir, want, out, outsz);
      if (_r >= 0) return _r; }

    SceUID d = sceIoDopen(dir);
    SceIoDirent ent;
    int ok = 0;
    if (d < 0) return 0;
    while (sceIoDread(d, &ent) > 0) {
        if (!ent.d_name[0]) continue;
        if (ent.d_name[0] == '.' &&
            (ent.d_name[1] == 0 || (ent.d_name[1] == '.' && ent.d_name[2] == 0))) continue;
        if (ci_eq(ent.d_name, want)) {
            /* CI_ALIAS_FIX: dir 与 out 可能是同一块内存，先写临时缓冲 */
            char _tmp[512];
            snprintf(_tmp, sizeof(_tmp), "%s/%s", dir, ent.d_name);
            snprintf(out, outsz, "%s", _tmp);
            ok = 1;
            break;
        }
    }
    sceIoDclose(d);
    return ok;
}

/* CI_CACHE_V1: 解析结果缓存。素材目录里有几千个文件，每次 miss 都要
 * 列目录扫描，加载因此非常慢。这里按输入路径缓存结果（含未命中）。 */
#define CI_CACHE_N 512
static struct { char in[176]; char out[176]; signed char st; } g_cic[CI_CACHE_N];
static int g_cic_n = 0;

static int ci_cache_get(const char *in, char *out, size_t outsz)
{
    int i;
    for (i = 0; i < g_cic_n; i++)
        if (strcmp(g_cic[i].in, in) == 0) {
            if (g_cic[i].st == 0) return -1;              /* 已知失败 */
            snprintf(out, outsz, "%s", g_cic[i].out);
            return 1;
        }
    return 0;
}
static void ci_cache_put(const char *in, const char *out, int ok)
{
    static unsigned _ring = 0;
    if (strlen(in) >= sizeof(g_cic[0].in)) return;
    /* CACHEKEY_FIX: 原来是满了直接丢弃，长时间运行后缓存彻底失效。
     * 改成环形覆盖最旧条目。*/
    if (g_cic_n >= CI_CACHE_N) {
        g_cic_n = _ring;
        _ring = (_ring + 1u) % CI_CACHE_N;
    }
    snprintf(g_cic[g_cic_n].in, sizeof(g_cic[0].in), "%s", in);
    if (ok && out) snprintf(g_cic[g_cic_n].out, sizeof(g_cic[0].out), "%s", out);
    g_cic[g_cic_n].st = ok ? 1 : 0;
    g_cic_n++;
}

/* 返回 1 表示解析成功（out 为真实路径） */
int hle_resolve_ci(const char *in, char *out, size_t outsz)
{
    /* CACHEKEY_FIX: ci_cache_get 在函数开头用的是「原始输入」做 key，
     * 而 ci_cache_put 用的是归一化后的字符串 -> key 永远不一致，
     * 缓存形同虚设，每次打开都重扫目录（实测 88~587ms/次）。
     * 这里保存原始输入，所有 put 统一用它做 key。*/
    const char *_orig_in = in;
    char norm[512];
    char cur[512];
    char comp[256];
    const char *p;
    size_t cl, ni = 0;
    size_t k;

    if (!in || !in[0]) return 0;
    /* REJECTBAD: 实测游戏会传来两类垃圾路径：
     *   ux0:data/mbaacc/gamedata\            （文件名部分为空）
     *   ux0:data/mbaacc/gamedata\<乱码>      （非字符串数据，指针错位）
     * 它们 100% 不可能成功，却触发 ci_scan_dir 扫描整个目录：
     * 空名 25~30ms、乱码 3857ms。直接拒绝，不扫描。*/
    { const char *_b = in;
      const char *_q;
      for (_q = in; *_q; _q++) if (*_q == '\\' || *_q == '/') _b = _q + 1;
      if (!_b[0]) return 0;
      for (_q = _b; *_q; _q++) {
          unsigned char _c = (unsigned char)*_q;
          if (_c < 0x20u || _c == 0x7Fu || _c >= 0x80u) return 0;
      } }
    { static unsigned _si = 0; if (_si < 12u) { _si++;
        fprintf(stderr, "[scanin] %s\n", in); } }
    { int _c = ci_cache_get(in, out, outsz);
      if (_c < 0) return 0;
      if (_c > 0) return 1; }

    /* RESOLVE_FAST: 原来只能靠 ci_scan_dir 扫描整个目录做大小写不敏感匹配，
     * 实测单次 CreateFileA 要 300ms（9 次失败 fopen / 目录扫描）。
     * EXHASH 索引已经包含全部 11066 个文件的准确路径，
     * 先用它直接命中；命中不了再回退到原来的扫描逻辑。*/
    { extern int exh_find(const char *nm, char *o, size_t osz);
      const char *_b = in;
      const char *_q;
      for (_q = in; *_q; _q++) if (*_q == '\\' || *_q == '/') _b = _q + 1;
      if (_b[0] && exh_find(_b, out, outsz)) {
          static unsigned _rf = 0;
          if (_rf < 5u) { _rf++;
              fprintf(stderr, "[resolve_fast] %s -> %s\n", in, out);
               }
          ci_cache_put(_orig_in, out, 1);
          return 1;
      } }

    /* CI_NORMALIZE_V2: 反斜杠 -> 斜杠，丢弃 "." 组件，压缩重复斜杠 */
    for (k = 0; in[k] && ni + 1 < sizeof(norm); k++) {
        char c = in[k];
        if (c == '\\') c = '/';
        if (c == '/' && ni > 0 && norm[ni - 1] == '/') continue;
        norm[ni++] = c;
    }
    norm[ni] = 0;
    /* COLONSLASH: 游戏给的路径是 "ux0:/data/..."（冒号后带斜杠），
     * 卡上真实路径是 "ux0:data/..."。之前 SCANNORM 只修了目录扫描，
     * 这里的解析器仍保留斜杠 -> 打开与扫描全部失败。
     * 实测 _AAPlayData.dat 因此被重试 11,929 次，游戏卡在等待状态：
     * 帧函数跑了 971 次，D3D Present 却只有 6 次。
     * 把 "x:" 后面紧跟的那个斜杠去掉。*/
    if (ni > 4u && norm[1] == ':' &&
        (norm[2] == '/' || norm[2] == '\\')) {
        memmove(norm + 2, norm + 3, ni - 2u);
        ni--;
    }
    /* 去掉 "/./" 与结尾 "/." */
    {
        char tmp[512]; size_t ti = 0, j = 0;
        while (norm[j]) {
            if (norm[j] == '/' && norm[j + 1] == '.' &&
                (norm[j + 2] == '/' || norm[j + 2] == 0)) {
                j += 2;
                if (norm[j] == 0 && ti > 0) { /* 结尾的 /. 直接丢弃 */ }
                continue;
            }
            if (ti + 1 < sizeof(tmp)) tmp[ti++] = norm[j];
            j++;
        }
        tmp[ti] = 0;
        snprintf(norm, sizeof(norm), "%s", tmp);
    }
    in = norm;
    /* RESOLVE_DIRECT: 归一化后的路径如果能在真机上直接打开，就立即返回，
     * 不必走后面的 ci_scan_dir（扫描整个目录约 100ms）。
     * 实测 _AAPlayData.dat 这类存档不在 EXHASH 索引里（索引只覆盖 ext），
     * 每次都扫目录；被打开 33,468 次 -> 累积约 55 分钟，主循环被拖死。*/
    { FILE *_df = fopen(norm, "rb");
      if (_df) {
          size_t _ol;
          fclose(_df);
          _ol = strlen(norm);
          if (_ol + 1u < outsz) {
              memcpy(out, norm, _ol + 1u);
              ci_cache_put(_orig_in, out, 1);
              { static unsigned _rd = 0;
                if (_rd < 5u) { _rd++;
                    fprintf(stderr, "[resolve_direct] %s\n", out);
                     } }
              return 1;
          } } }
    /* 复制设备前缀（如 "ux0:"）*/
    p = strchr(in, ':');
    if (p) {
        cl = (size_t)(p - in) + 1;
        if (cl >= sizeof(cur)) return 0;
        memcpy(cur, in, cl);
        cur[cl] = 0;
        p = p + 1;
        if (*p == '/') { strncat(cur, "/", sizeof(cur) - strlen(cur) - 1); p++; }
    } else {
        cur[0] = '.'; cur[1] = 0;
    }

    while (*p) {
        const char *slash = strchr(p, '/');
        size_t n = slash ? (size_t)(slash - p) : strlen(p);
        char cand[512];
        if (n == 0 || n >= sizeof(comp)) { if (slash) { p = slash + 1; continue; } else break; }
        memcpy(comp, p, n); comp[n] = 0;

        snprintf(cand, sizeof(cand), "%s%s%s", cur,
                 (cur[strlen(cur) - 1] == '/') ? "" : "/", comp);
        { SceIoStat st;
          int _found = 0;
          if (sceIoGetstat(cand, &st) >= 0) {
              snprintf(cur, sizeof(cur), "%s", cand);
              _found = 1;
          } else if (ci_scan_dir(cur, comp, cur, sizeof(cur))) {
              _found = 1;
          }
          if (!_found) {
              /* EXT_FALLBACK: 包里有的贴图存成了 .png/.bmp，而游戏按 .dds 请求 */
              /* ALTS_EXPAND: 包里实际扩展名常与游戏请求的不一致 */
            static const char *alts[8] = { ".wav", ".ogg", ".png", ".bmp",
                                           ".dds", ".txt", ".dat", ".cpf" };
              size_t ln = strlen(comp);
              int a;
              if (ln > 4) {
                  for (a = 0; a < 3 && !_found; a++) {
                      char alt[256];
                      size_t el = strlen(alts[a]);
                      if (ln - 4 >= sizeof(alt) - el - 1) continue;
                      memcpy(alt, comp, ln - 4);
                      alt[ln - 4] = 0;
                      strncat(alt, alts[a], sizeof(alt) - strlen(alt) - 1);
                      if (ci_eq(alt, comp)) continue;
                      snprintf(cand, sizeof(cand), "%s/%s", cur, alt);
                      if (sceIoGetstat(cand, &st) >= 0) {
                          snprintf(cur, sizeof(cur), "%s", cand);
                          _found = 1;
                      } else if (ci_scan_dir(cur, alt, cur, sizeof(cur))) {
                          _found = 1;
                      }
                  }
              }
          }
          if (!_found) {
              /* CI_DEBUG_FAIL: 打印失败的组件，定位解析在哪一级断掉 */
              static unsigned _dbg = 0;
              if (_dbg < 10u) { _dbg++;
                  fprintf(stderr, "[cidbg] 失败: dir=\"%s\" 组件=\"%s\"\n", cur, comp); }
              return 0; } }

        if (slash) p = slash + 1; else break;
    }

    if (strlen(cur) >= outsz) { ci_cache_put(in, 0, 0); return 0; }
    strcpy(out, cur);
    ci_cache_put(_orig_in, out, 1);
    return 1;
}
/* CFATIME: 用一个包装函数计时，避免在每个调用点展开大括号导致结构错乱。*/
static int cfatime_resolve(const char *p, char *o, size_t osz)
{
    extern int hle_resolve_ci(const char *, char *, size_t);
    extern int sceKernelGetProcessTimeLow(void);
    int t0 = sceKernelGetProcessTimeLow();
    int r = hle_resolve_ci(p, o, osz);
    int t1 = sceKernelGetProcessTimeLow();
    if (t1 - t0 > 20000) {
        static unsigned _ct = 0;
        if (_ct < 20u) { _ct++;
            fprintf(stderr, "[cfatime] resolve took %d ms  %s\n", (t1 - t0) / 1000, p);
             } }
    return r;
}


/* hle_resolve_ci_scan：只用目录枚举逐级拿磁盘真实名字（不看 getstat）。
 * 原因：Vita 的 sceIoGetstat 不区分大小写、sceIoOpen 区分，
 * 只靠 getstat 判断"存在"会让路径永远不会被修正成真实大小写。 */
int hle_resolve_ci_scan(const char *in, char *out, size_t outsz)
{
    char norm[512];
    char cur[512];
    char comp[256];
    const char *p;
    size_t cl, k, ni = 0;

    if (!in || !in[0]) return 0;
    /* REJECTBAD: 实测游戏会传来两类垃圾路径：
     *   ux0:data/mbaacc/gamedata\            （文件名部分为空）
     *   ux0:data/mbaacc/gamedata\<乱码>      （非字符串数据，指针错位）
     * 它们 100% 不可能成功，却触发 ci_scan_dir 扫描整个目录：
     * 空名 25~30ms、乱码 3857ms。直接拒绝，不扫描。*/
    { const char *_b = in;
      const char *_q;
      for (_q = in; *_q; _q++) if (*_q == '\\' || *_q == '/') _b = _q + 1;
      if (!_b[0]) return 0;
      for (_q = _b; *_q; _q++) {
          unsigned char _c = (unsigned char)*_q;
          if (_c < 0x20u || _c == 0x7Fu || _c >= 0x80u) return 0;
      } }
    for (k = 0; in[k] && ni + 1 < sizeof(norm); k++) {
        char c = in[k];
        if (c == '\\') c = '/';
        if (c == '/' && ni > 0 && norm[ni - 1] == '/') continue;
        norm[ni++] = c;
    }
    norm[ni] = 0;
    /* COLONSLASH: 游戏给的路径是 "ux0:/data/..."（冒号后带斜杠），
     * 卡上真实路径是 "ux0:data/..."。之前 SCANNORM 只修了目录扫描，
     * 这里的解析器仍保留斜杠 -> 打开与扫描全部失败。
     * 实测 _AAPlayData.dat 因此被重试 11,929 次，游戏卡在等待状态：
     * 帧函数跑了 971 次，D3D Present 却只有 6 次。
     * 把 "x:" 后面紧跟的那个斜杠去掉。*/
    if (ni > 4u && norm[1] == ':' &&
        (norm[2] == '/' || norm[2] == '\\')) {
        memmove(norm + 2, norm + 3, ni - 2u);
        ni--;
    }
    {
        char tmp[512]; size_t ti = 0, j = 0;
        while (norm[j]) {
            if (norm[j] == '/' && norm[j + 1] == '.' &&
                (norm[j + 2] == '/' || norm[j + 2] == 0)) { j += 2; continue; }
            if (ti + 1 < sizeof(tmp)) tmp[ti++] = norm[j];
            j++;
        }
        tmp[ti] = 0;
        snprintf(norm, sizeof(norm), "%s", tmp);
    }

    p = strchr(norm, ':');
    if (p) {
        cl = (size_t)(p - norm) + 1;
        if (cl >= sizeof(cur)) return 0;
        memcpy(cur, norm, cl); cur[cl] = 0;
        p = p + 1;
        if (*p == '/') { strncat(cur, "/", sizeof(cur) - strlen(cur) - 1); p++; }
    } else { cur[0] = '.'; cur[1] = 0; }

    while (*p) {
        const char *slash = strchr(p, '/');
        size_t n2 = slash ? (size_t)(slash - p) : strlen(p);
        char real[512];
        if (n2 == 0) { if (slash) { p = slash + 1; continue; } else break; }
        if (n2 >= sizeof(comp)) return 0;
        memcpy(comp, p, n2); comp[n2] = 0;

        if (ci_scan_dir(cur, comp, real, sizeof(real))) {
            snprintf(cur, sizeof(cur), "%s", real);          /* 枚举到的真实名字 */
        } else {
            /* ALTS_EXPAND: 包里实际扩展名常与游戏请求的不一致 */
            static const char *alts[8] = { ".wav", ".ogg", ".png", ".bmp",
                                           ".dds", ".txt", ".dat", ".cpf" };
            size_t ln = strlen(comp);
            int a, found = 0;
            if (ln > 4) {
                for (a = 0; a < 8 && !found; a++) {
                    char alt[256];
                    memcpy(alt, comp, ln - 4); alt[ln - 4] = 0;
                    strncat(alt, alts[a], sizeof(alt) - strlen(alt) - 1);
                    if (ci_eq(alt, comp)) continue;
                    if (ci_scan_dir(cur, alt, real, sizeof(real))) {
                        snprintf(cur, sizeof(cur), "%s", real); found = 1;
                    }
                }
            }
            if (!found) {
                static unsigned _sd = 0;
                if (_sd < 20u) { _sd++;
                    fprintf(stderr, "[scandbg] fail dir=%s comp=%s\n", cur, comp); }
                return 0; }
        }
        if (slash) p = slash + 1; else break;
    }
    if (strlen(cur) >= outsz) return 0;
    strcpy(out, cur);
    return 1;
}

#else
int hle_resolve_ci(const char *in, char *out, size_t outsz) { (void)in; (void)out; (void)outsz; return 0; }
int hle_resolve_ci_scan(const char *in, char *out, size_t outsz) { (void)in; (void)out; (void)outsz; return 0; }
#endif

uint32_t hle_file_read(uint32_t h, unsigned char *dst, uint32_t len)
{
    { extern volatile unsigned long g_file_bytes; g_file_bytes += len; }
    /* SHORTREAD_ZERO：短读时把剩余部分清零。
     * 动机：缺失/过短的文件读不满时，缓冲区尾部是堆里的旧数据，
     * 解析器会把它们当成有效内容继续解析（实测 0x409840 的
     * malloc(8)+push_back 循环因此永远不退出，每秒 2,500 次）。*/
    /* READTIME：统计大块读取的耗时（异步读线程一次可能读几十 MB）。*/
    unsigned long _rt0 = GetTickCount();
    /* MEMSCAN_TRIGGER: 读到 0004.p 的索引（532 字节）后，安排一次内存扫描 */
    { extern int g_memscan_pending; extern uint32_t g_memscan_hint;
      static int _sdone = 0;   /* MEMSCAN_TRIG3: 只触发一次，且不依赖 memfile */
      (void)get_memf(h);
      if (!_sdone && len >= 500u && len < 8000u) {
          _sdone = 1;
          g_memscan_pending = 400;
          g_memscan_hint = 0x0047E850u;
          fprintf(stderr, "[memscan] 已安排（len=%u）\n", len);
      } }
    memfile_t *mf = get_memf(h);
    /* DDS_TRACK */
    if (mf && mf->size == 132u) {
        static unsigned _rt = 0;
        if (++_rt <= 30u)
            fprintf(stderr, "[ddstrack] Read h=0x%X len=%u pos=%u\n", h, len, mf->pos);
    }
    /* OFF_LOG: 记录每次读取的当前位置与长度，验证索引读的是对的位置 */
    { static unsigned _ol = 0; if (_ol < 12u) { _ol++;
        long _pos = -1;
        if (mf) _pos = (long)mf->pos;
        else { FILE *_f = get_file(h); if (_f) _pos = ftell(_f); }
        fprintf(stderr, "[offlog] h=0x%X pos=%ld len=%u\n", h, _pos, len); } }
    if (mf) {
        uint32_t left = (mf->pos < mf->size) ? (mf->size - mf->pos) : 0u;
        uint32_t take = (len < left) ? len : left;
        if (take) memcpy(dst, mf->data + mf->pos, take);
        if (take < len) memset(dst + take, 0, len - take);
        mf->pos += take;
        { unsigned long _dt = GetTickCount() - _rt0;
          if (_dt >= 50 || take >= (1u << 20)) {
              static unsigned _n = 0;
              if (_n < 40) { _n++; fprintf(stderr, "[readtime] %u bytes in %lu ms\n", take, _dt); } } }
        return take;
    }
    { FILE *f = get_file(h);
      if (f) {
          size_t got = fread(dst, 1, (size_t)len, f);
          if (got < len) memset(dst + got, 0, (size_t)len - got);
          return (uint32_t)got;
      } }
    memset(dst, 0, len);
    return 0;
}

/* FILEMAP：CreateFileMappingA + MapViewOfFile。
 * 游戏用内存映射读取 .p 资源包（ReadFile 几乎不用），这两个 API 缺失会
 * 导致整个内容管线读不到数据。这里用"读入 guest 堆"的方式模拟映射。*/
#define HLE_MAX_MAPS 64
typedef struct {
    int used;
    FILE *f;
    uint32_t base;      /* guest 映射基址（0 = 未映射） */
    uint32_t size;      /* 映射字节数 */
    uint32_t cap;       /* 实际分配（用于 Unmap 释放） */
} filemap_t;
static filemap_t g_maps[HLE_MAX_MAPS];

static int map_alloc(FILE *f)
{
    int i;
    for (i = 0; i < HLE_MAX_MAPS; i++) {
        if (!g_maps[i].used) {
            g_maps[i].used = 1; g_maps[i].f = f;
            g_maps[i].base = 0; g_maps[i].size = 0; g_maps[i].cap = 0;
            return i;
        }
    }
    return -1;
}

static filemap_t *map_get(uint32_t h)
{
    uint32_t i;
    if (h < 0x00000700u) return NULL;
    i = h - 0x00000700u;
    if (i >= HLE_MAX_MAPS) return NULL;
    return g_maps[i].used ? &g_maps[i] : NULL;
}

/* 返回 1 表示已处理 */

/* CFAPHASE: CreateFileA 整体 580ms，已知 resolve 25ms、fopen 64ms，
 * 剩下约 490ms 不知去向。全局计时变量在这里，各阶段打点。*/
static int g_cfa_t0 = 0;
static int g_cfa_t1 = 0;
static void cfa_mark(int which, const char *path)
{
    extern int sceKernelGetProcessTimeLow(void);
    int now = sceKernelGetProcessTimeLow();
    int base = g_cfa_t0;
    static unsigned _cp[4];
    int d;
    if (which == 0) { g_cfa_t0 = now; return; }
    if (which == 1) { g_cfa_t1 = now; }
    if (!base) return;
    d = now - base;
    if (d > 50000 && _cp[which] < 12u) {
        _cp[which]++;
        fprintf(stderr, "[cfaphase] stage%d total=%d ms %s\n",
                which, d / 1000, path ? path : "");
    }
}
/* NEGCACHE: 打开失败会走 hle_resolve_ci_scan（扫描目录找正确大小写），
 * 单次约 500ms。实测 CreateFileA 整体 584ms，解析只占 50ms，
 * 剩下 530ms 全耗在这个重试扫描上。
 * 记住"已经失败过的路径"，下次直接失败，不再扫描。*/
#define NEGCACHE_N 128
static char g_nc[NEGCACHE_N][256];
static int  g_nc_n = 0;
static int negcache_hit(const char *p)
{
    int i;
    for (i = 0; i < g_nc_n; i++)
        if (strcmp(g_nc[i], p) == 0) return 1;
    return 0;
}
static void negcache_put(const char *p)
{
    if (g_nc_n >= NEGCACHE_N) return;
    if (strlen(p) >= sizeof(g_nc[0])) return;
    snprintf(g_nc[g_nc_n], sizeof(g_nc[0]), "%s", p);
    g_nc_n++;
}

int hle_file_dispatch(X86Guest *g, const char *name,
                      uint32_t a1, uint32_t a2, uint32_t a3,
                      uint32_t a4, uint32_t a5, uint32_t a6)
{
    char path[512];
    /* STDIO_MAX: msvcrt 默认只允许 512 个 stdio 流。游戏同时持有几百个
     * 文件，一旦超过上限 fopen 就静默失败 —— 表现是同一个文件一半成功
     * 一半失败（实测 SE001.ogg: ok 472 / fail 905，正好卡在 512 附近）。*/
    { extern int _setmaxstdio(int);
      extern int _getmaxstdio(void);
      static int _init = 0;
      /* 这个 CRT 的上限就是 2048（实测 8192 返回 -1，2048 成功）。
       * 默认 512 远不够：游戏会同时持有几百个文件，第 495 个左右开始 fopen
       * 全部失败，表现成同一个文件被无限重试。 */
      if (!_init) { _init = 1;
          fprintf(stderr, "[stdio] max %d -> %d\n", _getmaxstdio(), _setmaxstdio(2048)); } }
    { static unsigned _ne = 0;
      if (_ne < 12) { _ne++; fprintf(stderr, "[fdisp] name=%s a1=0x%08X a5=0x%08X\n", name, a1, a5);
    { /* PATHLOG：打印解析后的真实路径与打开结果 */
      static unsigned _pl = 0;
      if (_pl < 60u && (!strcmp(name, "CreateFileA") || !strcmp(name, "CreateFileW"))) {
          char _tmp[512];
          if (guest_path(g, a1, _tmp, sizeof(_tmp)))
              fprintf(stderr, "[pathlog] name=%s -> '%s'\n", name, _tmp);
          else
              fprintf(stderr, "[pathlog] name=%s -> 解析失败 a1=0x%08X\n", name, a1);
          _pl++; } } } }

    if (!strcmp(name, "CreateFileA") || !strcmp(name, "CreateFileW")) {
        /* PATHGUARD: 崩溃实测发生在桩 0x100000A0 (=CreateFileA)，
         * 且日志里连 REQ_ESC 都没出现 -> 一进来就解引用了无效指针。
         * 先做边界检查，非法就当打开失败返回。*/
        { uint32_t _pv = RD32(g, g->r[4] + 4u);
          if (!mb_span(g,_pv,1)) {
              static unsigned _pg = 0;
              if (_pg < 10u) { _pg++;
                  fprintf(stderr, "[pathguard] 非法路径指针 0x%08X esp=0x%08X insn=0x%08X -> 返回失败\n",
                          _pv, (unsigned)g->r[4], (unsigned)g_x86_insn);
                  fflush(stderr); }
              g->r[0] = 0xFFFFFFFFu;
              return 1;
          } }
        /* EMPTYNAME：游戏会用**空文件名**反复请求（日志 `REQ ...gamedata\` 后面为空），
         * 导致 open 失败、上层重试。抓一次调用栈找人。*/
        { uint32_t _np2 = a1;
          if (_np2 > 0x1000u && mb_span(g,_np2,1) && !RD8(g,_np2)) {
              static int _en_done = 0;
              if (!_en_done) {
                  int _k; extern uint32_t g_bt[64]; extern int g_bt_n;
                  _en_done = 1;
                  fprintf(stderr, "[emptyname] bt:");
                  for (_k = g_bt_n - 10; _k < g_bt_n; _k++)
                      if (_k >= 0 && _k < 64) fprintf(stderr, " %X", g_bt[_k]);
                  fprintf(stderr, "\n");
              }
          } }
        uint32_t disp = a5;      /* dwCreationDisposition */
        const char *mode = "rb";
        FILE *f;
        int idx;
        cfa_mark(0, path);   /* CFAPHASE: 起点 */
    if (!guest_path(g, a1, path, sizeof(path))) {
            static unsigned _pf = 0;   /* PATHFAIL_CNT */
            _pf++;
            if (_pf <= 12u || (_pf % 200u) == 0u) {
                int _k;
                fprintf(stderr, "[pathfail] #%u a1=0x%08X bytes:", _pf, a1);
                if (a1 > 0x1000u && a1 + 16u < g->mem_size) {
                    for (_k = 0; _k < 16; _k++) fprintf(stderr, " %02X", (unsigned)RD8(g, a1 + (uint32_t)_k));
                } else fprintf(stderr, " (ptr invalid)");
                fprintf(stderr, "\n");
            }
            g->r[0] = 0xFFFFFFFFu; return 1; }
        { /* HPATH_LOG：句柄 <-> 路径 <-> 大小 */
          static unsigned _hp = 0;
          if (0 && _hp < 40u) { FILE *_probe = fopen(path, "rb");   /* HPATH_OFF: 怀疑这段每次都在真开文件 */
              long _sz = -1;
              if (_probe) { fseek(_probe, 0, SEEK_END); _sz = ftell(_probe); fclose(_probe); }
              _hp++;
              fprintf(stderr, "[hpath] %s 存在=%d 大小=%ld\n", path, _probe != 0, _sz); } }
            
#ifdef __vita__
        if(disp==3){
#ifdef MB_VITA
            char alt63[192];
            if(mb_saber_file63(path,alt63,sizeof alt63)){
                uint32_t h=memfile_open_path(alt63);
                g->r[0]=h?h:0xffffffffu;
                return 1;
            }
#endif
            extern const char *mb_rare_file50(const char *);
            const char *rare50=mb_rare_file50(path);
            if(rare50){
                uint32_t h=memfile_open_path(rare50);
                if(h){g->r[0]=h;return 1;}
            }
            extern const char *mb_stage_info50(const char *);
            const char *sidecar50=mb_stage_info50(path);
            if(sidecar50){
                uint32_t light=memfile_open_path(sidecar50);
                if(light){g->r[0]=light;return 1;}
            }
            uint32_t h37=story_open37(path);
            if(h37){g->r[0]=h37;return 1;}
        }
        /* The first open in 0041F880 is a packed-data probe. On a miss
         * let the PC code try its original .TXT path. Do this before
         * filename substitution and the optional-file dummy response. */
        if(disp==3 && (mb_is_ex3(path) || mb_is_cpf(path))){
            const char *base=path;
            for(const char *q=path;*q;++q)if(*q=='/'||*q=='\\')base=q+1;
            char exact[512];
            if(!exh_find_raw(base,exact,sizeof exact)){
                FILE *real=fopen(path,"rb");
                if(real)fclose(real);
                else{
                    static unsigned misses;
                    if(misses++<10)fprintf(stderr,"[r65-probe] missing %s, retry PC fallback\n",base);
                    g->r[0]=0xffffffffu;return 1;
                }
            }
        }
        if (disp==3 && save_open(path,&g->r[0]))return 1;
        if ((disp==2 || disp==4) && save_open_mode(path,&g->r[0],disp))return 1;
#endif
        if (path[0] == 0) {
            static unsigned _epx = 0;
            if (_epx < 4u) { _epx++;
                extern uint32_t g_bt[64]; extern int g_bt_n;
                int _k, _n = g_bt_n < 10 ? g_bt_n : 10;
                fprintf(stderr, "[emptypath] EMPTYPATH_BT a1=0x%08X bt:", a1);
                for (_k = 0; _k < _n; _k++) fprintf(stderr, " 0x%08X", g_bt[_k]);
                fprintf(stderr, "\n"); }
        }
        /* CI_RESOLVE_WIRE: 大小写无关解析（Vita sceIo 大小写敏感） */
        { extern int hle_resolve_ci(const char *, char *, size_t);
          char _ci[512];
          /* CFATIME: 拆开测量 —— CreateFileA 整体 98~585ms，
       * 需要知道耗时在 ci_scan_dir 扫目录还是 fopen 打开文件。*/
      cfa_mark(1, path); int _cfatime_state = cfatime_resolve(path, _ci, sizeof(_ci)); cfa_mark(2, path);
      if (_cfatime_state) {
              static unsigned _cn = 0;
              if (strcmp(_ci, path) != 0) {
                  if (_cn < 20u) { _cn++; fprintf(stderr, "[cires] %s\n        -> %s\n", path, _ci); }
                  snprintf(path, sizeof(path), "%s", _ci);
              }
          } }
        /* NAMEPROBE: 0x4A1A60 用 sprintf("%s.%s", [EBP+8], [EBP+0xC]) 拼名字。
         * 名字是乱码时，把这两个源指针及其内容打出来，定位它到底来自哪里。*/
        { extern uint32_t g_x86_insn;
          int _bad = 0; const char *_s = path;
          while (*_s) { unsigned char _c = (unsigned char)*_s++; if (_c < 0x20 || _c > 0x7E) { _bad = 1; break; } }
          if (_bad && g_x86_insn == 0x004A1AE3u) { static unsigned _n = 0;
            if (_n < 6) { uint32_t _ebp = g->r[5], _pn = 0, _pe = 0; int _k;
              _n++;
              if (_ebp > 0x1000 && _ebp < g->mem_size - 0x40) {
                  _pn = RD32(g, _ebp + 8); _pe = RD32(g, _ebp + 0xC); }
              fprintf(stderr, "[nameprobe] ebp=0x%08X name=0x%08X ext=0x%08X\n", _ebp, _pn, _pe);
              if (_pn > 0x1000 && _pn < g->mem_size - 0x40) {
                  fprintf(stderr, "[nameprobe]  name bytes:");
                  for (_k = 0; _k < 16; _k++) fprintf(stderr, " %02X", RD8(g, _pn + (uint32_t)_k));
                  fprintf(stderr, "\n"); }
              if (_pe > 0x1000 && _pe < g->mem_size - 0x40) {
                  fprintf(stderr, "[nameprobe]  ext bytes:");
                  for (_k = 0; _k < 12; _k++) fprintf(stderr, " %02X", RD8(g, _pe + (uint32_t)_k));
                  fprintf(stderr, "\n"); } } } }
        /* NETSKIP removed: NetConnect.dat 实际存在，跳过会导致后续资源加载中断 */
        /* GARBAGE_GUARD：写模式下拒绝落到"乱码文件名"上。
         * 之前每跑一次 gamedata 目录里就多几个 0 字节的乱码文件（如 "岇"、"lU"），
         * 是错误名字 + CREATE_ALWAYS 的结果。这类写入对游戏毫无意义，直接转 NUL。*/
        if ((disp == 2 || disp == 4 || (disp == 3 && 0)) ) {
            const char *bs = strrchr(path, '\\');
            const unsigned char *bn = (const unsigned char *)(bs ? bs + 1 : path);
            int bad = 0;
            while (*bn) {
                if (*bn < 0x20u || *bn >= 0x80u) { bad = 1; break; }
                bn++;
            }
            if (bad) {
                static unsigned _gn = 0;
                if (_gn < 8) { _gn++; fprintf(stderr, "[file] WRITE-BADNAME -> NUL: %s\n", path); }
                f = fopen("NUL", "wb");
                if (f) { g->r[0] = alloc_handle(f); return 1; }
                g->r[0] = 0xFFFFFFFFu;
                return 1;
            }
        }
        /* NETCFG_GUARD：NetConnect.dat 会被游戏以 CREATE_ALWAYS 重写，
         * 内容每次不同 → 下一次运行读到不同配置 → 快/慢路径随机漂移。
         * 首次写入前备份一份，hle_file_restore_cfg() 在启动时还原。*/
        if (disp == 2 && strstr(path, "NetConnect.dat")) {
            char bak[600];
            snprintf(bak, sizeof(bak), "%s.bak", path);
            if (GetFileAttributesA(bak) == INVALID_FILE_ATTRIBUTES &&
                GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES)
                CopyFileA(path, bak, FALSE);
        }
        /* GARBAGE_NAME_GUARD: 名字里出现非 ASCII/控制字符说明缓冲区已损坏
         * （实测 '0\xFD\x9F'）。这种名字绝对不能走 extract 兜底，否则会
         * "成功打开"一个假的包，解压时读到垃圾尺寸申请 1.19GB。 */
        { const char *_bb = strrchr(path, '\\');
          if (!_bb) _bb = strrchr(path, '/');
          _bb = _bb ? _bb + 1 : path;
          if (_bb[0]) {
              int _bad = 0, _q;
              for (_q = 0; _bb[_q]; _q++) {
                  unsigned char _c = (unsigned char)_bb[_q];
                  if (_c < 0x20 || _c >= 0x7F) { _bad = 1; break; }
              }
              if (_bad) {
                  static unsigned _gb = 0;
                  if (_gb < 10) { _gb++;
                      fprintf(stderr, "[file] GARBAGE_NAME -> fail: "); 
                      for (_q = 0; _bb[_q] && _q < 40; _q++)
                          fprintf(stderr, "\\x%02X", (unsigned char)_bb[_q]);
                      fprintf(stderr, "\n"); }   /* GBPROBE */
                  { /* GBPROBE：打印调用点与栈回溯，定位是谁传了垃圾指针 */
                    extern uint32_t g_x86_insn;
                    extern uint32_t g_bt[64]; extern int g_bt_n;
                    int _k; fprintf(stderr, "[gbprobe] insn=0x%08X path=0x%08X bt:",
                                    (unsigned)g_x86_insn, (unsigned)(uintptr_t)path);
                    for (_k = 0; _k < g_bt_n && _k < 10; _k++)
                        fprintf(stderr, " 0x%08X", (unsigned)g_bt[_k]);
                    fprintf(stderr, "\n"); fflush(stderr); }
                  g->r[0] = 0xFFFFFFFFu; return 1;
              }
          } }
        /* DIR_FASTFAIL: 游戏会用 CreateFileA 探测目录（实测 ux0:data/mbaacc/gamedata）。
         * 把目录交给 fopen 会卡住，这里先判定并快速失败。 */
        {
            const char *_base = strrchr(path, '/');
            if (!_base) _base = strrchr(path, '\\');
            _base = _base ? _base + 1 : path;
            if (_base[0] && !strchr(_base, '.')) {
                extern int hle_path_is_dir(const char *p);
                if (hle_path_is_dir(path)) {
                    static unsigned _df = 0;
                    if (_df < 6u) { _df++;
                        fprintf(stderr, "[file] 目录 -> 快速失败: %s\n", path); }
                    g->r[0] = 0xFFFFFFFFu;
                    return 1;
                }
            }
        }
        /* NO_TRUNCATE：CREATE_ALWAYS 原来直接 "wb"，会立刻把文件截成 0 字节。
         * 而游戏随后的 WriteFile 若没落到真实句柄上（走 memfile 分支），
         * 磁盘上就永久留下一个 0 字节文件，下一帧读失败 → 无限重试。
         * 实测 _AAPlayData.dat 因此被重开 7000+ 次。
         * 这里：文件已存在且非空时改用 "r+b"（保留内容、从 0 开始写）。*/
        if (disp == 2) {
            FILE *_ex = fopen(path, "rb");
            long _exsz = -1;
            if (_ex) { fseek(_ex, 0, SEEK_END); _exsz = ftell(_ex); fclose(_ex); }
            if (_exsz > 0) {
                mode = "r+b";
                { static unsigned _nt = 0;
                  if (_nt < 6u) { _nt++;
                      fprintf(stderr, "[notrunc] %s 已存在(%ld 字节)，用 r+b 不截断\n",
                              path, _exsz); } }
            } else {
                mode = "wb";
            }
        }
        else if (disp == 4) mode = "ab";       /* OPEN_ALWAYS  */
        /* STRICT_OPEN: OPEN_EXISTING 绝不回退成创建。原来的 "wb" 回退会把一个
         * 不存在的垃圾名（实测 '0\xFD\x9F'）当成功打开，返回空文件句柄，
         * 随后解压读到垃圾头部 → 申请 1.19GB → 卡死整个加载。 */
        else if (disp == 3) { mode = "rb"; }  /* OPEN_RO: Vita 上 rb+ 可能失败，改只读 */
        /* PATH_NORMALIZE: Windows 风格路径在 Vita 上打不开。
         * 实测游戏传 gamedata\.\0008.p —— 反斜杠 + "./" 段都要转换。 */
        {
            char _nz[512];
            int _si = 0, _di = 0;
            while (path[_si] && _di < 500) {
                char _c = path[_si];
                if (_c == '\\') _c = '/';
                if (_c == '.' && path[_si + 1] == '/') { _si += 2; continue; }
                if (_c == '.' && path[_si + 1] == '\\') { _si += 2; continue; }
                _nz[_di++] = _c;
                _si++;
            }
            _nz[_di] = 0;
            strncpy(path, _nz, 511);
            path[511] = 0;
        }
        { static unsigned _nr = 0;
          if (_nr < 40) { _nr++; int _q; 
              fprintf(stderr, "[file] REQ_ESC ");
              for (_q = 0; path[_q] && _q < 120; _q++) {
                  unsigned char _c = (unsigned char)path[_q];
                  if (_c >= 0x20 && _c < 0x7F) fputc(_c, stderr);
                  else fprintf(stderr, "\\x%02X", _c);
              }
              fprintf(stderr, " (disp=%u)\n", disp); } }
        {
            char alt[600];
            int from_extract = 0;
            alt[0] = 0;
            /* MEMFILE_FIRST: 只读打开优先走内存文件（带路径缓存）。
             * 游戏会反复打开同一批小纹理且不关闭，sceIo 描述符很快耗尽，
             * 之后所有打开都失败 → 无限重试。 */
            /* SAVEMEM: 存档 _AAPlayData.dat 每帧用 r+b 打开一次，
             * 单次 CreateFileA 整体约 590ms（fopen 64ms + 读写 + 关闭），
             * 直接把帧率压到 0.15fps。
             * 它是 992 字节的存档，读写都走内存即可：
             * 这里对存档路径强制使用内存文件，重复打开由 MFREUSE 复用同一句柄，
             * 整个流程零 IO。写入留在内存缓冲里（退出前不落盘，
             * 但对游戏而言语义一致：它读到的就是自己刚写的内容）。*/
            { const char *_bn = path; const char *_q;
              int _is_save = 0;
              for (_q = path; *_q; _q++) if (*_q == '/' || *_q == '\\') _bn = _q + 1;
              if (!strncmp(_bn, "_AAPlayData", 11) || !strncmp(_bn, "_APLAY", 6))
                  _is_save = 1;
              if (_is_save) {
                  uint32_t _mh2 = memfile_open_path(path);
                  if (_mh2) {
                      { static unsigned _sm = 0;
                        if (_sm < 5u) { _sm++;
                            fprintf(stderr, "[savemem] %s -> h=0x%X (\u96f6 IO)\n",
                                    _bn, _mh2);
                             } }
                      g->r[0] = _mh2;
                      return 1;
                  }
              } }

            if (disp == 3) {
                uint32_t _mh = memfile_open_path(path);
                if (_mh) {
                    static unsigned _mf = 0;
                    if (_mf < 10u) { _mf++;
                        fprintf(stderr, "[file] open OK(mem) %s h=0x%X\n", path, _mh); }
                    g->r[0] = _mh;
                    return 1;
                }
            }
            /* OPENPATH_FIX: CreateFileA 最终用这个 path 去 fopen，
             * 而它仍是 "ux0:/data/..." 形式（冒号后带斜杠），
             * 卡上真实路径是 "ux0:data/..." -> 打开失败。
             * 实测 _AAPlayData.dat 因此被重试 3 万多次，游戏主循环被饿死，
             * 表现就是帧数长期停在 60。
             * 在 fopen 之前就地规范化。*/
            if (path[1] == ':' && (path[2] == '/' || path[2] == '\\')) {
                size_t _pn = strlen(path);
                memmove(path + 2, path + 3, _pn - 2u);
            }
            /* OPENTIME: CreateFileA 整体 590ms，而路径解析只占 25ms。
             * 这里单独测真正 fopen 的耗时，确认是不是 Vita 的打开本身慢。*/
            /* REUSEH: 同路径同模式已经有打开的句柄 -> 直接复用，回到开头。*/
            { int _ri;
              for (_ri = 0; _ri < g_rh_n; _ri++) {
                  if (g_rh_h[_ri] && strcmp(g_rh_path[_ri], path) == 0 &&
                      strcmp(g_rh_mode[_ri], mode) == 0) {
                      FILE *_rf = get_file(g_rh_h[_ri]);
                      if (_rf) {
                          fseek(_rf, 0, SEEK_SET);
                          { static unsigned _rn = 0;
                            if (_rn < 5u) { _rn++;
                                fprintf(stderr, "[reuseh] %s -> h=0x%X\n",
                                        path, g_rh_h[_ri]);
                                 } }
                          g->r[0] = g_rh_h[_ri];
                          return 1;
                      }
                  }
              } }
            { extern int sceKernelGetProcessTimeLow(void);
              int _to0 = sceKernelGetProcessTimeLow();
              f = fopen(path, mode);
              { int _to1 = sceKernelGetProcessTimeLow();
                if (_to1 - _to0 > 30000) {
                    static unsigned _ot = 0;
                    if (_ot < 25u) { _ot++;
                        fprintf(stderr, "[opentime] fopen %d ms mode=%s %s\n",
                                (_to1 - _to0) / 1000, mode, path);
                         } } } }
            if (!f) {
                /* NEGCACHE: 失败过的路径直接返回，不再扫描目录。*/
                if (negcache_hit(path)) {
                    g->r[0] = 0xFFFFFFFFu;
                    return 1;
                }
                /* FORCE_SCAN_RETRY：Vita 上 getstat 不区分大小写、open 区分，
                 * 所以打开失败时用目录枚举拿到磁盘真实名字再试一次。 */
                extern int hle_resolve_ci_scan(const char *, char *, size_t);
                char _rs[512];
                if (hle_resolve_ci_scan(path, _rs, sizeof(_rs)) && strcmp(_rs, path) != 0) {
                    static unsigned _fr = 0;
                    if (_fr < 10u) { _fr++;
                        fprintf(stderr, "[forceres] %s\n           -> %s\n", path, _rs); }
                    snprintf(path, sizeof(path), "%s", _rs);
                    f = fopen(path, mode);
                }
            }
            if (!f) {
                negcache_put(path);   /* NEGCACHE: 记下这个失败路径 */
                if (extract_lookup(path, alt, sizeof(alt))) {
                    f = fopen(alt, "rb");
                    if (f) { from_extract = 1; static unsigned _nx = 0;
                        if (_nx < 30) { _nx++; fprintf(stderr, "[file] EXTRACT %s\n", alt); } }
                }
            }
            /* MEMFILE：extract 兜底来的文件走内存句柄（带路径缓存），不占 stdio 流。
             * 游戏会反复打开同一个资源且不关闭，否则 2048 条流也会被撑爆。*/
            if (f && from_extract) {
                uint32_t mh;
                fclose(f);
                mh = memfile_open_path(alt);
                if (mh) {
                    static unsigned _nm = 0;
                    if (_nm < 12) { _nm++; fprintf(stderr, "[file] open OK  %s (mem h=0x%X)\n", path, mh); }
                    g->r[0] = mh;
                    return 1;
                }
                f = fopen(alt, "rb");
            }
        }
        /* 注意：曾经试过"乱码名字 → 返回空文件(NUL)"来打断重试风暴，
         * 但游戏不会关闭这些句柄，64 个槽位很快耗尽（实测 9,856 次 open 全
         * 变成 h=0xFFFFFFFF），反而把后面真正的打开也堵死，因此撤回。
         * 真正的修法是让包索引能被解析（0x4DC10E..0x4DC677 那段未反汇编）。*/
        if (!f) {
            { extern uint32_t g_x86_insn; extern int errno;
              static unsigned _nf = 0;
    /* EMPTYOPEN_TRACE: the game retries empty filenames thousands of times.
     * Print the call stack of the first few so we can see which subsystem is
     * retrying and what it expected. */
    { if (strlen(path) && (path[strlen(path) - 1] == '\\')) {
          static unsigned _eo = 0;
          if (_eo < 5) { _eo++;
              extern int g_bt_n; extern uint32_t g_bt[64];
              int _n = g_bt_n, _i;
              if (_n > 10) _n = 10;
              fprintf(stderr, "[emptyopen] stack:");
              for (_i = 0; _i < _n; _i++) fprintf(stderr, " 0x%08X", g_bt[_i]);
              fprintf(stderr, "\n"); } } }
    /* NAMEPTR_LOG: print the raw guest path pointer for the first failures so
     * we can tell whether bogus names come from a heap buffer (constructed)
     * or from a data table. */
    { static unsigned _np = 0;
      if (_np < 8) { _np++;
          uint32_t _q = a1, _i2;
          char _raw[40];
          for (_i2 = 0; _i2 < 32u; _i2++) { unsigned char _c = RD8(g, _q + _i2); if (!_c) { _raw[_i2] = 0; break; } _raw[_i2] = (char)_c; }
          _raw[32] = 0;
          fprintf(stderr, "[nameptr] a1=0x%08X raw='%s'\n", _q, _raw); } }
              { extern uint32_t g_bt[64]; extern int g_bt_n;
                static unsigned _lb = 0;
                if (++_lb <= 30u) {
                    int _k, _n = g_bt_n < 8 ? g_bt_n : 8;
                    fprintf(stderr, "[lookupbt] #%u %s bt:", _lb, path);
                    for (_k = 0; _k < _n; _k++) fprintf(stderr, " 0x%08X", g_bt[_k]);
                    fprintf(stderr, "\n"); } }
              if (_nf < 2000) { _nf++;
                  /* PATH_HEX: 盯住 cha_Emb，打印长度与末尾字节 */
                  { const char *_q = path; int _hit = 0;
                    while (*_q) {
                        if ((_q[0]|0x20) == 'c' && (_q[1]|0x20) == 'h' && (_q[2]|0x20) == 'a' && _q[3] == '_') { _hit = 1; break; }
                        _q++;
                    }
                    if (_hit) {
                        static unsigned _ph = 0;
                        if (_ph < 3u) { _ph++;
                            size_t _ln = strlen(path);
                            const unsigned char *_b = (const unsigned char *)path + (_ln > 8 ? _ln - 8 : 0);
                            fprintf(stderr, "[pathhex] len=%u tail=%02X %02X %02X %02X %02X %02X %02X %02X errno=%d\n",
                                    (unsigned)_ln, _b[0], _b[1], _b[2], _b[3], _b[4], _b[5], _b[6], _b[7], errno); } } }
                  fprintf(stderr, "[file] open FAIL %s (disp=%u site=0x%08X errno=%d)\n", path, disp, g_x86_insn, errno); }
              else fprintf(stderr, "[file] open FAIL %s\n", path); }
            /* EMPTYSTUB：对读模式返回一个"内容只有一个 NUL"的内存文件。
             * 动机：SH_CHARA.TXT 等文本资源确实不在包里，返回 INVALID 后
             * 游戏的文本扫描器会在空缓冲上反复调用空白跳过函数（实测
             * 0x4E0706/0x41E730 这对函数占 13,329/13,335 次热点采样）。
             * 给一个合法空文件，扫描器读到 NUL 就能正常收尾。*/
            /* EMPTYSTUB 开关：实测给空文件会让某些解析器在 EOF 上无限循环
             * （0x409840 那个 malloc+push_back 循环永不退出）。
             * 默认关闭，需要时设 MB_EMPTYSTUB=1 打开。*/
            /* DDS_STUB 分支：优先给最小的合法 DDS */
            if (path_is_dds(path)) {
                uint32_t _mh;
                dds_stub_init();
                _mh = g_dds_buf ? memfile_new(g_dds_buf, DDS_STUB_SIZE, 0) : 0u;
                if (_mh) {
                    static unsigned _ds = 0;
                    _ds++;
                    if (_ds <= 40u) fprintf(stderr, "[ddsstub] #%u %s\n", _ds, path);
                    g->r[0] = _mh;
                    return 1;
                }
            }
            if (disp == 3) {   /* EMPTYSTUB_REENABLED: 恢复 1 字节空流桩（工作版依赖它推进）*/
                static unsigned char _zero[2] = { 0, 0 };
                uint32_t _mh = memfile_new(_zero, 1u, 0);
                if (_mh) {
                    static unsigned _es = 0;
                    if (_es < 8) { _es++; fprintf(stderr, "[file] EMPTYSTUB %s\n", path); }
                    g->r[0] = _mh;
                    return 1;
                }
            }
            g->r[0] = 0xFFFFFFFFu;
            { extern uint32_t g_last_error; g_last_error = 2u; }   /* ERROR_FILE_NOT_FOUND */
            return 1;
        }
        /* CFAMARK3: 量"进入 CreateFileA 到成功返回"的总时间，
         * 之前只测到解析（50ms），但整体 580ms，需要确定剩余部分在返回前的哪一段。*/
        { extern int sceKernelGetProcessTimeLow(void);
          static int _cm3 = 0, _cm3n = 0;
          _cm3 = sceKernelGetProcessTimeLow();
          if (g_cfa_t0 && _cm3 - g_cfa_t0 > 100000 && _cm3n < 15) {
              _cm3n++;
              fprintf(stderr, "[cfamark3] total=%d ms  %s\n",
                      (_cm3 - g_cfa_t0) / 1000, path);
               } }
        idx = alloc_handle(f);
        fprintf(stderr, "[file] open OK  %s (h=0x%X)\n", path, idx < 0 ? 0xFFFFFFFFu : (HLE_FILE_BASE + (uint32_t)idx));
        g->r[0] = (idx < 0) ? 0xFFFFFFFFu : (HLE_FILE_BASE + (uint32_t)idx);
        return 1;
    }

    if (!strcmp(name, "CreateFileMappingA") || !strcmp(name, "CreateFileMappingW")) {
        FILE *f = get_file(a1);
        int mi = map_alloc(f);
        if (!f || mi < 0) { g->r[0] = 0; return 1; }
        g->r[0] = 0x00000700u + (uint32_t)mi;
        return 1; }
    if (!strcmp(name, "MapViewOfFile")) {
        filemap_t *m = map_get(a1);
        if (!m || !m->f) { g->r[0] = 0; return 1; }
        if (m->base) { g->r[0] = m->base; return 1; }
        {
            /* MAPVIEW_ARGFIX: 正确签名是
             * MapViewOfFile(hMap, access, offHigh, offLow, bytesToMap)
             * 即 a3=offsetHigh, a4=offsetLow, a5=字节数。
             * 原来错把 a5 当偏移、a6 当长度，导致映射内容错位（读到垃圾）。 */
            uint32_t off = (uint32_t)a4;
            uint32_t want;
            uint32_t p;
            long sz, cur;
            extern uint32_t hle_heap_alloc(uint32_t);
            cur = ftell(m->f);
            fseek(m->f, 0, SEEK_END); sz = ftell(m->f); fseek(m->f, cur, SEEK_SET);
            if (sz <= 0 || (long)off >= sz) { g->r[0] = 0; return 1; }
            want = (uint32_t)(sz - (long)off);
            if (a5 && a5 != 0xFFFFFFFFu && a5 < want) want = a5;
            /* MAPCAP: 64MB 太小 —— 包有 495~943MB，截断后游戏读到视图外，
             * 头部字段变成垃圾，进而 malloc(1.1GB)。提高到 320MB。 */
            if (want > 0x07000000u) want = 0x07000000u;   /* MAPCAP_FIT: 客体内存 216MB，映射封顶 112MB */
            p = hle_heap_alloc(want + 16u);
            if (!p) { g->r[0] = 0; return 1; }
            fseek(m->f, (long)off, SEEK_SET);
            /* MAPTIMING：内存映射是一次性把整包读进客体内存（最大 495MB），
             * 单次调用可能阻塞很久。这里记录字节数与耗时。*/
            { unsigned long _t0 = GetTickCount(); size_t _got = fread(X86PTR2(g, p), 1, want, m->f);
              unsigned long _dt = GetTickCount() - _t0;
              fprintf(stderr, "[maptime] read %u bytes in %lu ms\n", (unsigned)_got, _dt);
              if (_got != want) { 
              { static unsigned _md = 0; if (_md < 10u) { _md++;
                  uint32_t _q; fprintf(stderr, "[mapdump] off=0x%X want=0x%X got=%u ptr=0x%08X head:",
                                       off, want, (unsigned)_got, p);
                  for (_q = 0; _q < 8u; _q++) fprintf(stderr, " %08X", RD32(g, p + _q * 4u));
                  fprintf(stderr, "\n"); } }} }
            m->base = p; m->size = want; m->cap = want + 16u;
            g->r[0] = p;
            { static unsigned _nm = 0; if (_nm < 8) { _nm++;
                fprintf(stderr, "[map] MapViewOfFile h=0x%X off=%u size=%u -> 0x%08X\n", a1, off, want, p); } }
        }
        return 1; }
    if (!strcmp(name, "UnmapViewOfFile")) {
        int i;
        for (i = 0; i < HLE_MAX_MAPS; i++)
            if (g_maps[i].used && g_maps[i].base == a1) {
                /* UNMAP_FREE: 原来只清记录不释放内存 → 每次"映射-解除"
                 * 泄漏整个包（约 5MB），60 次后堆耗尽、分配全失败、游戏卡死。 */
                { extern void hle_heap_free(uint32_t);
                  uint32_t _b = g_maps[i].base;
                  g_maps[i].base = 0; g_maps[i].size = 0;
                  if (_b) hle_heap_free(_b); }
                break;
            }
        g->r[0] = 1; return 1; }
    if (!strcmp(name, "ReadFile")) {
        unsigned char *dst = mb_span(g,a2,a3);
        int valid = (get_memf(a1) != NULL || get_file(a1) != NULL);
        uint32_t n = 0;
        if (valid && dst) n = hle_file_read(a1,dst,a3);
        if (mb_span(g,a4,4u)) WR32(g,a4,n);
        g->r[0] = valid && (dst || !a3);
        return 1;
    }

    if (!strcmp(name, "WriteFile")) {
        FILE *f = get_file(a1);
        uint32_t n = 0;
        const unsigned char *bytes=mb_span(g,a2,a3);
        if(!a3 || bytes){
            if(f && a3)n=(uint32_t)fwrite(bytes,1,a3,f);
            else if(!f && a3){
                memfile_t *mf=get_memf(a1);
#if defined(__vita__) || defined(MB_TEST_SAVE)
                if(save_write(mf,bytes,a3))n=a3;
                else
#endif
                if(mf && mf->owns && mf->data && mf->pos<=mf->size && a3<=mf->size-mf->pos){
                    memmove(mf->data+mf->pos,bytes,a3);
                    mf->pos+=a3;n=a3;
                }
            }
        }
        if(a4)WR32(g,a4,n);
        g->r[0]=(a3==n);
        return 1;
    }

    if (!strcmp(name, "SetFilePointer")) {
        FILE *f = get_file(a1);
        memfile_t *mf = get_memf(a1);
        int whence = (a4 == 1) ? SEEK_CUR : (a4 == 2) ? SEEK_END : SEEK_SET;
        if (mf) {
            int32_t d = (int32_t)a2;
            int32_t base = (whence == SEEK_CUR) ? (int32_t)mf->pos
                         : (whence == SEEK_END) ? (int32_t)mf->size : 0;
            int32_t np = base + d;
            if (np < 0) np = 0;
            mf->pos = (uint32_t)np;
            g->r[0] = mf->pos;
            return 1;
        }
        if (f) {
            fseek(f, (long)(int32_t)a2, whence);
            g->r[0] = (uint32_t)ftell(f);
        } else {
            g->r[0] = 0xFFFFFFFFu;
        }
        return 1;
    }

    if (!strcmp(name, "GetFileSize")) {
        FILE *f = get_file(a1);
        memfile_t *mf = get_memf(a1);
        long cur, sz = 0xFFFFFFFFu;
        if (mf) {
            { static unsigned _ms = 0;   /* MFSIZE_LOG：memfile 句柄的真实大小 */
              if (_ms < 30u) { _ms++;
                  fprintf(stderr, "[mfsize] h=0x%08X size=%u pos=%u insn=0x%08X\n",
                          a1, mf->size, mf->pos, g_x86_insn); } }
            /* DDS_TRACK */
            if (mf->size == 132u) {
                static unsigned _gt = 0;
                if (++_gt <= 30u) fprintf(stderr, "[ddstrack] GetFileSize h=0x%X ->132\n", a1);
            }
            if (a2) WR32(g, a2, 0);
            g->r[0] = mf->size;
            return 1;
        }
        if (f) {
            cur = ftell(f);
            fseek(f, 0, SEEK_END);
            sz = ftell(f);
            fseek(f, cur, SEEK_SET);
        }
        if (a2) WR32(g, a2, 0);
        { static unsigned _ns = 0;
          if (_ns < 12) { _ns++; fprintf(stderr, "[gsize] h=0x%08X size=%lu\n", a1, sz); } }
        g->r[0] = (uint32_t)sz;
        return 1;
    }

    if (!strcmp(name, "CloseHandle")) {
        { extern int g_fd_close; g_fd_close++; }   /* FDCOUNT */

        hle_file_close(a1);
        g->r[0]=1;return 1;
    }

    if (!strcmp(name, "DeleteFileA")) {
        if (guest_path(g, a1, path, sizeof(path))) remove(path);
        g->r[0] = 1;
        return 1;
    }

    if (!strcmp(name, "GetFileAttributesA")) {
        FILE *f;
        if (!guest_path(g, a1, path, sizeof(path))) {
            static unsigned _pf = 0;   /* PATHFAIL_CNT */
            _pf++;
            if (_pf <= 12u || (_pf % 200u) == 0u) {
                int _k;
                fprintf(stderr, "[pathfail] #%u a1=0x%08X bytes:", _pf, a1);
                if (a1 > 0x1000u && a1 + 16u < g->mem_size) {
                    for (_k = 0; _k < 16; _k++) fprintf(stderr, " %02X", (unsigned)RD8(g, a1 + (uint32_t)_k));
                } else fprintf(stderr, " (ptr invalid)");
                fprintf(stderr, "\n");
            }
            g->r[0] = 0xFFFFFFFFu; return 1; }
        if (path[0] == 0) {
            static unsigned _epx = 0;
            if (_epx < 4u) { _epx++;
                extern uint32_t g_bt[64]; extern int g_bt_n;
                int _k, _n = g_bt_n < 10 ? g_bt_n : 10;
                fprintf(stderr, "[emptypath] EMPTYPATH_BT a1=0x%08X bt:", a1);
                for (_k = 0; _k < _n; _k++) fprintf(stderr, " 0x%08X", g_bt[_k]);
                fprintf(stderr, "\n"); }
        }
        /* CI_RESOLVE_WIRE: 大小写无关解析（Vita sceIo 大小写敏感） */
        { extern int hle_resolve_ci(const char *, char *, size_t);
          char _ci[512];
          /* CFATIME: 拆开测量 —— CreateFileA 整体 98~585ms，
       * 需要知道耗时在 ci_scan_dir 扫目录还是 fopen 打开文件。*/
      cfa_mark(1, path); int _cfatime_state = cfatime_resolve(path, _ci, sizeof(_ci)); cfa_mark(2, path);
      if (_cfatime_state) {
              static unsigned _cn = 0;
              if (strcmp(_ci, path) != 0) {
                  if (_cn < 20u) { _cn++; fprintf(stderr, "[cires] %s\n        -> %s\n", path, _ci); }
                  snprintf(path, sizeof(path), "%s", _ci);
              }
          } }
        /* NETSKIP removed: NetConnect.dat 实际存在，跳过会导致后续资源加载中断 */
        f = fopen(path, "rb");
        if (f) { fclose(f); g->r[0] = 0x20u; }   /* FILE_ATTRIBUTE_ARCHIVE */
        else {
            char alt[600];
            if (extract_lookup(path, alt, sizeof(alt)) &&
                (f = fopen(alt, "rb")) != NULL) { fclose(f); g->r[0] = 0x20u; }
            else {
                /* GFA_CONSISTENT: 与 EMPTYSTUB 保持一致 ——
                 * 打开会返回空文件，属性也应报"存在"，否则游戏在
                 * "属性说不存在 / 打开却成功"之间反复试探（实测上千次）。*/
                g->r[0] = 0x20u;
            }
        }
        return 1;
    }

    return 0;
}


/* hle_path_is_dir：判断路径是否为目录（Vita 用 sceIoGetstat） */
int hle_path_is_dir(const char *p)
{
#if defined(__vita__)
    SceIoStat st;
    SceIoStat *ps = &st;
    memset(&st, 0, sizeof(st));
    if (sceIoGetstat(p, ps) < 0) return 0;
    return (st.st_mode & SCE_S_IFDIR) ? 1 : 0;
#else
    (void)p;
    return 0;
#endif
}


/* ================= A3：包切片读取器 =================
 * 目的：把"整包读入内存"改成"按偏移读一小段"。
 * 用法：
 *   int id = hle_pkg_register(path);          // 打开并登记路径
 *   hle_pkg_read(id, off, dst, len);          // 读需要的区间
 *   hle_pkg_close(id);
 * 这些函数目前只被后面的虚拟缓冲层调用，不影响现有流程。 */
#define HLE_PKG_MAX 16
static struct {
    int      used;
    char     path[256];
    uint32_t size;
    void    *fp;
} g_pkg[HLE_PKG_MAX];

int hle_pkg_register(const char *path)
{
    int i;
    FILE *f;
    if (!path) return -1;
    for (i = 0; i < HLE_PKG_MAX; i++)
        if (g_pkg[i].used && !strcmp(g_pkg[i].path, path)) return i;
    f = fopen(path, "rb");
    if (!f) return -1;
    for (i = 0; i < HLE_PKG_MAX; i++) {
        if (!g_pkg[i].used) {
            long sz;
            fseek(f, 0, SEEK_END);
            sz = ftell(f);
            fseek(f, 0, SEEK_SET);
            g_pkg[i].used = 1;
            strncpy(g_pkg[i].path, path, sizeof(g_pkg[i].path) - 1);
            g_pkg[i].size = (uint32_t)sz;
            g_pkg[i].fp = (void *)f;
            fprintf(stderr, "[pkg] 登记 %s size=%u id=%d\n", path, g_pkg[i].size, i);
            return i;
        }
    }
    fclose(f);
    return -1;
}

int hle_pkg_read(int id, uint32_t off, void *dst, uint32_t len)
{
    FILE *f;
    if (id < 0 || id >= HLE_PKG_MAX || !g_pkg[id].used) return 0;
    f = (FILE *)g_pkg[id].fp;
    if (!f || !dst || !len) return 0;
    if (off >= g_pkg[id].size) return 0;
    if (off + len > g_pkg[id].size) len = g_pkg[id].size - off;
    if (fseek(f, (long)off, SEEK_SET) != 0) return 0;
    return (int)fread(dst, 1, (size_t)len, f);
}

uint32_t hle_pkg_size(int id)
{
    if (id < 0 || id >= HLE_PKG_MAX || !g_pkg[id].used) return 0;
    return g_pkg[id].size;
}

void hle_pkg_close(int id)
{
    if (id < 0 || id >= HLE_PKG_MAX || !g_pkg[id].used) return;
    if (g_pkg[id].fp) fclose((FILE *)g_pkg[id].fp);
    g_pkg[id].used = 0;
    g_pkg[id].fp = NULL;
}


/* HLE_FILE_SEEK: 真正的文件定位（供 SetFilePointer 使用）。
   原来 SetFilePointer 是空桩，seek 无效，导致读索引读到错位数据。 */
int hle_file_seek(uint32_t h, int64_t offset, int whence)
{
    memfile_t *mf = get_memf(h);
    if (mf) {
        int64_t np = (whence == 0) ? offset
                   : (whence == 1) ? (int64_t)mf->pos + offset
                                   : (int64_t)mf->size + offset;
        if (np < 0) np = 0;
        if (np > (int64_t)mf->size) np = mf->size;
        mf->pos = (uint32_t)np;
        return (int)np;
    }
    { FILE *f = get_file(h);
      if (f) {
          int r = fseek(f, (long)offset, whence);
          long np = ftell(f);
          return (r == 0) ? (int)np : -1;
      } }
    return -1;
}

/* Indexed files can take the extracted route without walking every PC archive.
   Preserve ordinary archive lookup on a miss and for writable data. */
int mb_indexed_asset(X86Guest *g,uint32_t address){
    char tag[128],path[600];
    unsigned n=0;
    for(unsigned i=0;i<512;i++){
        if(!mb_span(g,address+i,1))return 0;
        unsigned c=RD8(g,address+i);
        if(!c){
            tag[n]=0;
            if(!n || !strchr(tag,'.') || tag[0]=='_' || mb_is_ex3(tag))return 0;
            if(!exh_find_raw(tag,path,sizeof path))return 0;
            static unsigned hits;
            if(++hits<=3 || !(hits%100))fprintf(stderr,"[r65-indexed] count=%u file=%s\n",hits,tag);
            return 1;
        }
        if(c=='/' || c=='\\')n=0;
        else if(n==sizeof(tag)-1 || c<32)return 0;
        else tag[n++]=(char)c;
    }
    return 0;
}

/* Called only by the PC's battle voice list. Resolve using the VPK index,
   with no directory scan or WAV open on the scene thread. */
int mb_voice_path(X86Guest *g,uint32_t address,char *out,unsigned cap){
    char tag[100];unsigned n=0;
    for(unsigned i=0;i<260;i++){
        if(!mb_span(g,address+i,1))return 0;
        unsigned c=RD8(g,address+i);
        if(!c){
            if(n>4 && tag[n-4]=='.' && (tag[n-3]|32)=='w' && (tag[n-2]|32)=='a' && (tag[n-1]|32)=='v')n-=4;
            if(!n)return 0;
            memcpy(tag+n,".WAV",5);
#ifdef __vita__
            extern const char *mb_rare_file50(const char *);
            const char *encounter50=mb_rare_file50(tag);
            if(encounter50){
                unsigned bytes=strlen(encounter50)+1;
                if(bytes>cap)return 0;
                memcpy(out,encounter50,bytes);return 1;
            }
#endif
            if(!exh_find_raw(tag,out,cap))return 0;
            for(char *p=out;*p;p++)if(*p=='\\')*p='/';
            return strstr(out,"/0005/")!=NULL;
        }
        if(c=='/' || c=='\\')n=0;
        else if(n>=sizeof(tag)-5 || c<32)return 0;
        else tag[n++]=(char)c;
    }
    return 0;
}
