/* HLECRT: 替换有问题的翻译版 CRT 函数（宿主实现）*/
#include "x86rt.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "mb_psvmem.h"

/* 0x4E6340 = memset(dst, val, n)，cdecl。
 * 翻译版的"大块清零快速路径"会跳到 0x4ED7A3（疑似损坏的 SSE 版本），导致跑不完。
 * 这里直接调用宿主 memset。 */
void f_004E6340_enter(X86Guest *g, uint32_t at)
{
    uint32_t dst = RD32(g, g->r[4] + 4);
    uint32_t val = RD32(g, g->r[4] + 8);
    uint32_t n   = RD32(g, g->r[4] + 12);
    (void)at;
    { static unsigned _n = 0; if ((++_n % 50000u) == 1u) fprintf(stderr, "[memset] n=%u dst=0x%08X val=%u cnt=%u\n", n, dst, val, _n); }
    if (mb_span(g,dst,n)) memset(mb_span(g,dst,n),(int)(val&0xFFu),n);
    g->r[0] = dst;
    g->r[4] += 4;   /* 只弹返回地址；3 个参数由调用方清理 */
}

void f_004E6340(X86Guest *g) { f_004E6340_enter(g, 0x004E6340u); }

/* 0x4371D0 = vector::size()：(end - begin) / 4，参数在 EAX，ret 弹 4。
 * vector 未初始化时 begin/end 是垃圾值，size 会变成天文数字，
 * 导致 0x4DB8E0 的遍历循环几乎永不结束。这里做合理性钳制。*/
void f_004371D0_enter(X86Guest *g, uint32_t at)
{
    uint32_t self  = g->r[0];
    uint32_t begin = self ? RD32(g, self + 4u) : 0u;
    uint32_t end   = self ? RD32(g, self + 8u) : 0u;
    /* VSIZELOG：确认 this 到底在 EAX 还是 ECX。
     * MSVC 成员函数用 ECX 传 this，这里却从 EAX 取 —— 若取错，
     * begin/end 是垃圾，size 返回错误值，调用方按错误长度处理就会崩。*/
    { static unsigned long _vs = 0;
      _vs++;
      if (_vs <= 6ul || (_vs % 200ul) == 0ul) {
          uint32_t _c = g->r[1];
          uint32_t _cb = (_c > 0x1000u && _c + 16u < g->mem_size) ? RD32(g, _c + 4u) : 0u;
          uint32_t _ce = (_c > 0x1000u && _c + 16u < g->mem_size) ? RD32(g, _c + 8u) : 0u;
          fprintf(stderr, "[vsize] #%lu eax=0x%08X (b=0x%08X e=0x%08X n=%u) | ecx=0x%08X (b=0x%08X e=0x%08X)\n",
                  _vs, (unsigned)self, (unsigned)begin, (unsigned)end,
                  (unsigned)((begin && end && end > begin) ? ((end - begin) >> 2) : 0u),
                  (unsigned)_c, (unsigned)_cb, (unsigned)_ce);
          fflush(stderr); } }
    uint32_t n = 0;
    (void)at;
    if (begin && end && end > begin && (end - begin) <= 0x00400000u)
        n = (end - begin) >> 2;
    g->r[0] = n;
    g->r[4] += 4;   /* ret */
}

void f_004371D0(X86Guest *g) { f_004371D0_enter(g, 0x004371D0u); }

/* 0x4E63C0 = memcpy(dst, src, n)，cdecl。
 * 和 memset 一样，翻译版的 SSE 快速路径（0x7B1D2C 特性标志分支）在
 * 本环境下不可靠。改用宿主 memcpy。 */
void f_004E63C0_enter(X86Guest *g, uint32_t at)
{
    uint32_t dst = RD32(g, g->r[4] + 4);
    uint32_t src = RD32(g, g->r[4] + 8);
    uint32_t n   = RD32(g, g->r[4] + 12);
    (void)at;
    if (mb_span(g,dst,n) && mb_span(g,src,n))
        memmove(mb_span(g,dst,n),mb_span(g,src,n),n);
    g->r[0] = dst;
    g->r[4] += 4;   /* ret：只弹返回地址，3 个参数由调用方清理 */
}

void f_004E63C0(X86Guest *g) { f_004E63C0_enter(g, 0x004E63C0u); }

/* 0x4E3333 = vsprintf 包装，3 个参数（调用方 add $0xC 清理，内部 ret 只弹返回地址）。
 * 原实现会卡在 768 条指令的格式化引擎里。这里用宿主实现替代，
 * 支持 %s/%d/%u/%x/%X/%c/%% 等常见格式符。 */
/* Guest addresses are contiguous, their two host allocations are not.
   A format operation must terminate before the end of its own bank. */
static unsigned mb_format_room(X86Guest *g,uint32_t dst){
    uint32_t n=0;
    if(mb_span(g,dst,1)){
        if(g->mem_hi && dst>=g->mem_hi_base)n=g->mem_hi_size-(dst-g->mem_hi_base);
        else n=g->mem_size-(dst-g->mem_base);
    }
    return n>=4096 ? 4096 : n+1;
}
void f_004E3333_enter(X86Guest *g, uint32_t at)
{
    uint32_t dst = RD32(g, g->r[4] + 4);
    uint32_t a2  = RD32(g, g->r[4] + 8);
    uint32_t a3  = RD32(g, g->r[4] + 12);
    uint32_t out = dst, left = mb_format_room(g,dst);
    int ai = 0;
    (void)at;
    { static unsigned _n = 0; if (_n < 6) { _n++;
        fprintf(stderr, "[vsp] dst=0x%08X a2=0x%08X a3=0x%08X | a2str=", dst, a2, a3);
        if (a2 && a2 < g->mem_size) { int _k; for (_k = 0; _k < 30; _k++) { char _c = (char)RD8(g, a2 + (uint32_t)_k); if (!_c) break; fputc(_c, stderr); } }
        fputc(10, stderr); } }

    if (dst && mb_span(g,dst,1) && mb_span(g,a2,1) && mb_span(g,a3,4)) {
        uint32_t fmt = a2, ap = a3;
        while (left > 2) {
            char c = (char)RD8(g, fmt);
            if (!c) break;
            fmt++;
            if (c != '%') { WR8(g, out, (unsigned char)c); out++; left--; continue; }
            c = (char)RD8(g, fmt);
            if (!c) break;
            fmt++;
            if (c == '%') { WR8(g, out, '%'); out++; left--; continue; }
            if (c == 's') {
                uint32_t s = ai < 16 ? RD32(g, ap + (uint32_t)ai * 4u) : 0; ai++;
                if (mb_span(g,s,1)) {
                    while (left > 2) { char ch = (char)RD8(g, s++); if (!ch) break;
                        WR8(g, out, (unsigned char)ch); out++; left--; }
                }
            } else if (c=='d'||c=='i'||c=='u'||c=='x'||c=='X'||c=='c') {
                char tmp[40];
                uint32_t v = ai < 16 ? RD32(g, ap + (uint32_t)ai * 4u) : 0; ai++;
                if (c=='c') snprintf(tmp, sizeof tmp, "%c", (char)v);
                else if (c=='x') snprintf(tmp, sizeof tmp, "%x", v);
                else if (c=='X') snprintf(tmp, sizeof tmp, "%X", v);
                else if (c=='u') snprintf(tmp, sizeof tmp, "%u", v);
                else snprintf(tmp, sizeof tmp, "%d", (int)v);
                { const char *p2 = tmp; while (*p2 && left > 2) { WR8(g, out, (unsigned char)*p2); out++; left--; p2++; } }
            } else {
                if (left > 3) { WR8(g, out, '%'); out++; WR8(g, out, (unsigned char)c); out++; left -= 2; }
            }
        }
        WR8(g, out, 0);
        g->r[0] = out - dst;
    } else {
        if (mb_span(g,dst,1)) WR8(g, dst, 0);
        g->r[0] = 0;
    }
    g->r[4] += 4;   /* ret：只弹返回地址 */
}

void f_004E3333(X86Guest *g) { f_004E3333_enter(g, 0x004E3333u); }

/* RESLOAD: 0x4C8AA0(name) —— 资源装载函数，只有一个栈参数（名字指针），
 * 返回资源对象放进全局表 [0x74E890+i]。
 *
 * 原始翻译版在这里有一个致命问题：它把 [ESP+0xC] 当作"资源对象"，
 * 但按真实帧布局那是**保存的 EBX 槽**（调用方的 EBX = 1），于是
 * [ESI+0x30] 从地址 0x31 读出一个字符串碎片（0x5F6C6C61 之类），
 * 解析器永远拿不到数据 → 无限重载。
 *
 * 这里直接按调用方的真实需求实现：按名读文件 → 造对象 → EAX 返回。*/
/* OBJCACHE: same resource reopened hundreds of thousands of times, each call
 * allocated buffer+object and free never reclaimed it (1.5GB heap filled). */
/* CACHE2：槽数 512 -> 4096（实测大量资源碰撞到槽 3），
 * 并增加 size 字段：命中时必须 size 也一致，否则会把大小完全不同的
 * 资源对象交出去（日志里 hash=3 出现 6 次、obj 相同但 size 从 4 万到 1MB）。*/
static char g_oc_name[4096][64];
static unsigned g_oc_obj[4096];
static unsigned g_oc_size[4096];
/* HOTCACHE: 哈希槽会被 264 个资源互相覆盖，导致 DBGFNT01 这类
 * 高频资源反复重载（实测 24~57 次），字体表被反复解析几十万次。
 * 加一个 32 项直查缓存做兜底，保证最近用过的资源一定命中。*/
static char g_hot_name[32][192];
static unsigned g_hot_obj[32];
static unsigned g_hot_next = 0;
/* SLOWLOAD: 实测每个资源加载约 240ms，100 个 ko_name 就是 24 秒。
 * 这里对单次超过 80ms 的加载打印耗时和名字，定位是"打开/读取慢"
 * 还是"某个资源特别慢"。*/
extern int sceKernelGetProcessTimeLow(void);
extern unsigned char *hle_extract_slurp(const char *,unsigned *);
extern uint32_t hle_heap_alloc_noreuse(uint32_t);
extern uint32_t hle_heap_alloc(uint32_t);
extern uint32_t hle_heap_size(uint32_t);
extern void hle_heap_free(uint32_t);
extern void mb_intro_finish(X86Guest *,const char *);
static uint32_t mb_read_resource(X86Guest *g, const char *name,
                                 uint32_t *outbuf, uint32_t *outsz)
{
    static unsigned misses, hits, errors;
    unsigned size=0;
    unsigned char *bytes, *dst;
    uint32_t obj=0, buf=0;
    int title = strstr(name,"title_mainlogo") != NULL || strstr(name,"TITLE_MAINLOGO") != NULL;
    if (title) mb_intro_finish(g,"title request");
    bytes=hle_extract_slurp(name,&size);
    if (!bytes || !size || size > 32u*1024u*1024u) {
        if (++misses <= 5 || !(misses % 32) || title)
            fprintf(stderr,"[resmiss] #%u %s\n",misses,name);
        free(bytes);
        return 0;
    }
    buf=hle_heap_alloc_noreuse(size+16u);
    dst=mb_span(g,buf,size+16u);
    if (!dst) goto fail;
    obj=hle_heap_alloc(0x60u);
    if (!mb_span(g,obj,0x60u)) goto fail;
    memcpy(dst,bytes,size);
    memset(dst+size,0,16);
    if (size>=128u && !memcmp(bytes,"DDS ",4)) {
        extern void hle_note_resource_dims(unsigned,unsigned);
        unsigned w=RD32(g,buf+16),h=RD32(g,buf+12);
        if (w && h && w<=4096 && h<=4096) hle_note_resource_dims(w,h);
    }
    free(bytes);
    memset(mb_span(g,obj,0x60u),0,0x60u);
    WR32(g,obj+0x04u,buf);
    WR32(g,obj+0x1Cu,2u);
    WR32(g,obj+0x24u,size);
    WR32(g,obj+0x28u,size);
    WR32(g,obj+0x30u,buf);
    WR32(g,obj+0x48u,1u);
    *outbuf=buf;
    *outsz=size;
    if (++hits<=4u || title || !(hits%64) || strstr(name,"\\logo\\"))
        fprintf(stderr,"[resok] #%u %s size=%u obj=%08X buf=%08X esp=%08X\n",
                hits,name,size,obj,buf,g->r[4]);
    return obj;
fail:
    if (++errors <= 12 || title)
        fprintf(stderr,"[resfail] %s size=%u obj=%08X buf=%08X\n",name,size,obj,buf);
    if (obj) hle_heap_free(obj);
    if (buf) hle_heap_free(buf);
    free(bytes);
    return 0;
}

static int mb_res_live(X86Guest *g,uint32_t obj) {
    if (!obj || hle_heap_size(obj)<0x60u || RD32(g,obj+0x1C)!=2u) return 0;
    uint32_t p=RD32(g,obj+4u), n=RD32(g,obj+0x28u);
    return n && p && hle_heap_size(p)>=n && mb_span(g,p,n)!=NULL;
}
static int mb_res_name(X86Guest *g,uint32_t p,char *name) {
    if (p<0x1000u) return 0;
    for (unsigned i=0;i<512;i++) {
        unsigned char *s=mb_span(g,p+i,1u);
        if (!s) break;
        name[i]=(char)*s;
        if (!name[i]) return i>0;
    }
    name[0]=0;
    return 0;
}
/* MBAACC 1.4, 004C8AA0 is a texture factory. 004C8B10 only opens
 * the input resource. A file object is not a texture handle.
 * Use the translated 004BD2D0 decoder and release its temporary input.
 * Callers own and release the resulting texture, so do not cache it here. */
/* The same pair is loaded by all WinnerDemo callers at 00483D10.
 * Resolve malformed/absent names only within the current winner. A
 * missing alternate is allowed to fall back to this fighter's pose 00. */
static uint32_t mb_win_read46(X86Guest *g,char *name,uint32_t *buf,uint32_t *n,uint32_t caller){
    uint32_t id=RD32(g,0x774acc),pose=RD32(g,0x774ad0);
    if(id>99)return 0;
    unsigned red=caller==0x483d72u;
    uint32_t obj=0;
    unsigned choice=pose;
    for(unsigned i=0;i<2 && !obj;i++){
        if(i && !pose)break;
        choice=i?0:pose;
        if(choice>99)continue;
        snprintf(name,512,red?"WIN_CHARAR_%02u%02u.PNG":"WIN_CHARA_%02u%02u.PNG",id,choice);
        obj=mb_read_resource(g,name,buf,n);
    }
    char msg[128];
    int len=snprintf(msg,sizeof msg,"[r65-winner-retry] id=%u red=%u requested=%u choice=%u ok=%u\n",id,red,pose,choice,!!obj);
#ifdef __vita__
    extern void mb_measure40(const char *,int);
    extern X86Guest *g_valid_guest;
    if(g==g_valid_guest && len>0 && len<(int)sizeof msg)mb_measure40(msg,len);
#else
    if(len>0)fprintf(stderr,"%s",msg);
#endif
    return obj;
}
void f_004C8AA0_TEXTURE_HLE(X86Guest *g)
{
    uint32_t sp=g->r[4],obj=0,buf=0,n=0,handle=0;
    char name[512]={0};
    static unsigned count;
    uint32_t caller=sp>=0x100u?RD32(g,sp):0;
    int win46=caller==0x483d47u || caller==0x483d72u;
    if(sp>=0x100u && mb_res_name(g,RD32(g,sp+4),name))
        obj=mb_read_resource(g,name,&buf,&n);
    if(!obj && win46)obj=mb_win_read46(g,name,&buf,&n,caller);
    if(obj && buf && n){
        const uint32_t local=sp-0x20u;
        WR32(g,local,0x004C8AE7u);
        WR32(g,local+4u,n);
        WR32(g,local+8u,0);
        WR32(g,local+12u,0);
        WR32(g,local+16u,0);
        g->r[4]=local;g->r[0]=buf;
        g_x86_insn=0x004C8AE2u;
        x86_call(g,0x004BD2D0u);
        handle=g->r[0];
#ifdef MB_VITA
        extern void mb_ui_capture(X86Guest *,uint32_t,const char *);
        if(handle)mb_ui_capture(g,handle,name);
#endif
        if (++count<=4 || !handle || n==921656u || !(count%64)) {
            uint32_t wrapper=handle ? RD32(g,handle) : 0;
            fprintf(stderr,"[r65-texture] n=%u size=%u file=%08X handle=%08X tex=%08X delta=%d\n",
                    count,n,obj,handle,wrapper?RD32(g,wrapper+8):0,(int)(g->r[4]-local));
        }
        hle_heap_free(buf);
        hle_heap_free(obj);
    }
#ifdef MB_VITA
    if(win46){
        extern void mb_win_hold46(X86Guest *,uint32_t,unsigned);
        mb_win_hold46(g,handle,caller==0x483d72u);
    }
#endif
    g->r[0]=handle;g->r[4]=sp+4u;
}


void f_004C8AA0_HLE(X86Guest *g)
{
    int _t0 = sceKernelGetProcessTimeLow();
    extern unsigned char *hle_extract_slurp(const char *, unsigned *);
    extern uint32_t hle_heap_alloc(uint32_t);
    uint32_t name_p = RD32(g, g->r[4] + 4u);
    uint32_t obj = 0, buf = 0, size = 0;
    /* SLOTLOCAL3: 局部变量遮蔽文件作用域的 _cslot。
     * 关键修复：原来槽号存在全局里，嵌套加载（加载 A 触发加载 B）
     * 会让 B 覆盖 A 的槽号，导致存储写错位置 ——
     * 实测 EFF00/EFF01/EF21 三个资源全写进 slot=1539、拿到同一个 obj。
     * 改成局部后每次调用独立。*/
    unsigned _cslot = 0u;
    char name[512];
    name[0] = 0;
    if (mb_res_name(g,name_p,name)) {
        { unsigned hh = 0; int q;
          for (q = 0; name[q]; q++) hh = hh * 131u + (unsigned char)name[q];
          hh &= 4095u; _cslot = hh;
          /* CACHEDBG: 无条件打印查找，确认名字与槽号 */
          { static unsigned _cd = 0;
            if (_cd < 20u) { _cd++;
                fprintf(stderr, "[cachedbg] LOOKUP %s slot=%u  hot_obj0=0x%08X oc_obj=0x%08X\n",
                        name, hh, g_hot_obj[0], g_oc_obj[hh]);
                fflush(stderr); } }
          /* CACHEFIX: 命中条件不再要求 g_oc_size 非零 ——
           * 实测 DBGFNT01 成功加载 57 次却从不命中，
           * 导致字体表被反复解析 453 万次、主线程卡死。*/
          /* HOTCACHE: 先查 32 项直查缓存（最近的资源一定在里面）*/
          { int _h; for (_h = 0; _h < 32; _h++) {
                if (g_hot_obj[_h] && !strcmp(g_hot_name[_h], name) && mb_res_live(g,g_hot_obj[_h])) {
                    static unsigned _hc = 0;
                    if (_hc < 5u) { _hc++;
                        fprintf(stderr, "[hotcache] reuse %s\n", name);
                        fflush(stderr); }
                    g->r[0] = g_hot_obj[_h];
                    g->r[4] += 4u;
                    return;
                } } }
          if (!strcmp(g_oc_name[hh], name) && mb_res_live(g,g_oc_obj[hh])) {
              static unsigned _oc = 0;
              if (_oc < 3u) { _oc++; fprintf(stderr, "[objcache] reuse %s\n", name); }
              g->r[0] = g_oc_obj[hh];
              g->r[4] += 4u;   /* CDECL_FIX: caller does ADD ESP,0x20; popping args here drifted ESP by 12 per call */
              return;
          }
        }

        {
            { static unsigned _rp = 0;   /* PRELOAD3 */
              if (_rp < 2000u) { _rp++;
                  fprintf(stderr, "[preload] #%u sp=0x%08X name=%s\n", _rp, (unsigned)(uintptr_t)&_rp, name);
                  fflush(stderr); } }
            obj=mb_read_resource(g,name,&buf,&size);
        }
        if (obj && strlen(name)<sizeof(g_oc_name[0])) {
            strcpy(g_oc_name[_cslot], name);
            g_oc_obj[_cslot]=obj;
        }
    }
    { static unsigned _n = 0;
      if (_n < 12) { _n++;
          fprintf(stderr, "[resload] '%s' size=%u obj=0x%08X buf=0x%08X\n",
                  name, size, obj, buf); } }
    /* RESRET：记录每次返回的资源对象、缓冲、大小与哈希槽，
     * 用于判断 512 槽缓存是否冲突（实测加载到第 12 个资源附近崩溃）。*/
    { static unsigned _rr = 0;
      if (_rr < 24u) { _rr++;
          fprintf(stderr, "[resret] hash=%u obj=0x%08X buf=0x%08X size=%u\n",
                  _cslot, (unsigned)obj, (unsigned)buf, (unsigned)size);
          fflush(stderr); } }
    if (g_oc_name[_cslot][0] && !strcmp(g_oc_name[_cslot], name))
        g_oc_size[_cslot] = size;   /* CACHE2：记录实际大小 */
    { int _dt = sceKernelGetProcessTimeLow() - _t0;
      if (_dt > 80000) {
          fprintf(stderr, "[slowload] %s took %d ms\n", name, _dt / 1000);
          fflush(stderr); } }
    g->r[0] = obj;
    g->r[4] += 4u;   /* 只弹返回地址：参数由调用方的 ADD ESP,0x14 清理 */
}

/* RESOPEN: 0x4C8B10 是资源打开助手（cdecl，三个栈参数：name, out, 0）。
 * 原实现会把文件对象写进 *out，但对象里的 [+0x30]（数据指针）在磁盘路径下
 * 一直是 0，于是后续图片解析拿到空指针 → 建 2x2 占位 → 资源无限重载。
 * 这里直接返回一个"已带数据"的对象：缓冲预先读进 guest 内存。*/
/* OBJCACHE_V3: same resource reopened hundreds of thousands of times;
 * each call allocated a fresh guest buffer, free never reclaimed it. */
static char g_ocn[512][64];
static unsigned g_oco[512];
void f_004C8B10_HLE(X86Guest *g)
{
    extern unsigned char *hle_extract_slurp(const char *, unsigned *);
    extern uint32_t hle_heap_alloc(uint32_t);
    extern void f_004C8B10(X86Guest *g);
    static int _enabled = -1;
    if (_enabled < 0) {
        const char *e = getenv("MB_RESOPEN");
        /* 2026-11-16：默认启用。翻译版会把对象 [+0x30] 留成 0 →
         * 图片解析拿到空指针 → 建 2x2 占位 → 资源无限重载（实测 78 万次循环）。
         * 设 MB_RESOPEN=0 可退回翻译版。*/
        _enabled = (e && e[0] == '0') ? 0 : 1;
    }
    /* 默认走原始翻译版（这一版能跑到主循环）；只有显式设置 MB_RESOPEN=1
     * 才启用宿主实现（它会预先加载数据，但会让流程停在资源循环里）。*/
    if (!_enabled) { f_004C8B10(g); return; }
    /* S10LOCAL: 原来用全局 g_ocs 记槽号，嵌套调用会互相覆盖，
     * 原作者为此把整个缓存禁用（if (0 && ...)）。
     * 改成局部变量后缓存可以安全启用 —— 这是资源被反复
     * 重载（DBGFNT01 150 次、字体表解析 260 万次）的真正原因。*/
    unsigned _s10 = 0u;
    uint32_t name_p = RD32(g, g->r[4] + 4);
    uint32_t out_p  = RD32(g, g->r[4] + 8);
    uint32_t ret59=RD32(g,g->r[4]);
    /* All ten 4C8B10 callers here own the input, release the underlying
     * buffer and destroy the file immediately after texture creation.
     * Never cache their guest pointers: a recycled object can still be
     * a live file for a different texture. The byte cache remains shared. */
    int vs59=ret59>=0x4b2824u && ret59<=0x4b3e95u;
    uint32_t obj = 0, buf = 0, size = 0;
    char name[512];
    name[0] = 0;
    if (mb_res_name(g,name_p,name)) {
        if(vs59){
            const char *resource=name;
#ifdef __vita__
            /* Both sides use this call for the first VS full-body portrait.
             * #16 lacks CSEL_C16. Use Tohno's full-size sheet only here;
             * the flash, later cut-in and guest fighter IDs remain #16. */
            if(ret59==0x4b322cu && !strcmp(name,".\\grp\\c_sel_AA\\Chara\\csel_c16"))
                resource="CSEL_C03.PNG";
#endif
            obj=mb_read_resource(g,resource,&buf,&size);
        } else {
            unsigned hh=0;
            for (unsigned q=0;name[q];q++) hh=hh*131u+(unsigned char)name[q];
            _s10=hh&511u;
            if (!strcmp(g_ocn[_s10],name) && mb_res_live(g,g_oco[_s10])) {
                obj=g_oco[_s10];
                size=RD32(g,obj+0x28u);
                buf=RD32(g,obj+4u);
            } else {
                obj=mb_read_resource(g,name,&buf,&size);
                if (obj && strlen(name)<sizeof(g_ocn[0])) {
                    strcpy(g_ocn[_s10],name);
                    g_oco[_s10]=obj;
                }
            }
        }
    }
    if (out_p>0x1000u && mb_span(g,out_p,4u)) {
        uint32_t old=RD32(g,out_p);
        /* 4B3CFE passes an uninitialised stack slot. Its prior contents
         * may be a code address, but the destination is valid. */
        int local59=vs59 && out_p>=g->r[4] && out_p-g->r[4]<0x180;
        if (local59 || !(old>=0x00401000u && old<0x007B3000u)) WR32(g,out_p,obj);
    }
    { static unsigned _n = 0;
      if (_n < 12) { _n++;
          fprintf(stderr, "[resopen] '%s' size=%u obj=0x%08X buf=0x%08X\n",
                  name, size, obj, buf); } }
    g->r[0] = obj;
    g->r[4] += 4u;   /* CDECL_FIX: caller does ADD ESP,0x20; popping args here drifted ESP by 12 per call */   /* ret + 三个参数（cdecl）*/
}

/* The Vita PCM mixer owns the samples. Keep the PC wrapper valid for
 * status, play and stop calls. It is shared and lives until process exit. */
uint32_t mb_pcm_proxy;
uint32_t mb_sound_proxy(X86Guest *g){
    extern uint32_t hle_heap_alloc(uint32_t),mb_pcm_buffer(X86Guest*);
    if(!mb_pcm_proxy){
        uint32_t p=hle_heap_alloc(0x340u);
        unsigned char *mem=mb_span(g,p,0x340u);if(!mem)return 0;
        memset(mem,0,0x340u);
        WR32(g,p,0x5352a8u);WR32(g,p+4,p+0x38u);
        WR32(g,p+0x38u,mb_pcm_buffer(g));WR32(g,p+0x10u,1);
        mb_pcm_proxy=p;
    }
    return mb_pcm_proxy;
}
void f_0040EA20_HLE(X86Guest *g){
    g->r[0]=mb_sound_proxy(g);g->r[4]+=8;
}

/* 0x4E068B = sprintf(dst, fmt, ...)，cdecl（调用方 ADD ESP,0x10 清参数）。
 * 翻译版把 ".ogg" 这种短结果写成了乱码：实测 name="" + ext="ogg" 时，
 * 目标缓冲区里出现的是不可打印字节而不是 ".ogg"，于是所有用 "%s.%s"
 * 拼出来的资源名（effect / 音效 / 贴图）全部无效、加载器无限重试。
 * 这里换成宿主实现。*/
void f_004E068B_HLE(X86Guest *g)
{
    uint32_t dst = RD32(g, g->r[4] + 4);
    uint32_t fmt = RD32(g, g->r[4] + 8);
    uint32_t fmt0 = fmt;
    uint32_t ap  = g->r[4] + 12;
    uint32_t out = dst;
    uint32_t left = mb_format_room(g,dst);
    /* SPRINTF_TRACE：卡死循环是 0x4C8AA0 ↔ sprintf，先看它在格式化什么 */
    if (g_x86_insn >= 0x004C8A00u && g_x86_insn <= 0x004C8B00u) {
        static unsigned _st = 0;
        if (_st < 6u) { _st++; int _q;
            fprintf(stderr, "[sprintf] site=0x%08X dst=0x%08X fmt='", g_x86_insn, dst);
            for (_q = 0; _q < 40; _q++) { unsigned char _c = RD8(g, fmt + (uint32_t)_q);
                if (!_c) break; fputc((_c >= 0x20 && _c < 0x7F) ? _c : '.', stderr); }
            fprintf(stderr, "' a1=0x%08X a2=0x%08X\n",
                    RD32(g, g->r[4] + 12u), RD32(g, g->r[4] + 16u)); }
    }

    if (mb_span(g,dst,1) && mb_span(g,fmt,1)) {
        while (left > 2) {
            char c = (char)RD8(g, fmt++);
            if (!c) break;
            if (c != '%') { WR8(g, out++, (unsigned char)c); left--; continue; }
            c = (char)RD8(g, fmt++);
            if (!c) break;
            if (c == '%') { WR8(g, out++, '%'); left--; continue; }
            {   /* 支持 flags/width/precision：游戏大量使用 "%08X"、"%.2f" 之类 */
                char spec[16];
                int si = 0;
                spec[si++] = '%';
                while (c == '-' || c == '+' || c == ' ' || c == '#' || c == '0' ||
                       (c >= '0' && c <= '9') || c == '.') {
                    if (si < 12) spec[si++] = c;
                    c = (char)RD8(g, fmt++);
                    if (!c) break;
                }
                if (!c) break;
                spec[si++] = c; spec[si] = 0;
                if (c == 's') {
                    uint32_t s = RD32(g, ap); ap += 4;
                    char sbuf[256]; int sn2 = 0;
                    if (mb_span(g,s,1)) {
                        while (sn2 < (int)sizeof(sbuf) - 1) {
                            char ch = (char)RD8(g, s++);
                            if (!ch) break;
                            sbuf[sn2++] = ch;
                        }
                    }
                    sbuf[sn2] = 0;
                    { char tmp[320];
                      snprintf(tmp, sizeof tmp, spec, sbuf);
                      { const char *p2 = tmp;
                        while (*p2 && left > 2) { WR8(g, out++, (unsigned char)*p2++); left--; } } }
                } else if (c=='d'||c=='i'||c=='u'||c=='x'||c=='X'||c=='c') {
                    char tmp[64];
                    uint32_t v = RD32(g, ap); ap += 4;
#ifdef __vita__
                    /* Boss Rush uses its own cut-in for #16. Keep it separate
                     * from the original VS_CUT16 in all path/texture caches.
                     * #66 is a private filename only, never an actor ID. */
                    if (fmt0==0x53b330u && ap==g->r[4]+20 && v==16) {
                        extern int mb_boss_rush58(void);
                        if (mb_boss_rush58()) v=66;
                    }
#endif
                    if (c=='c') snprintf(tmp, sizeof tmp, spec, (int)v);
                    else if (c=='u'||c=='x'||c=='X') snprintf(tmp, sizeof tmp, spec, (unsigned)v);
                    else snprintf(tmp, sizeof tmp, spec, (int)v);
                    { const char *p2 = tmp;
                      while (*p2 && left > 2) { WR8(g, out++, (unsigned char)*p2++); left--; } }
                } else {
                    /* 不支持的转换（%f/%p 等）：原样输出，别打乱后续字节 */
                    const char *p2 = spec;
                    while (*p2 && left > 2) { WR8(g, out++, (unsigned char)*p2++); left--; }
                }
            }
        }
        WR8(g, out, 0);
        g->r[0] = out - dst;
    } else {
        if (mb_span(g,dst,1)) WR8(g, dst, 0);
        g->r[0] = 0;
    }
    if(fmt0==0x538e04u || fmt0==0x538df8u) {
        static unsigned log_count;
        if(log_count<20 && mb_span(g,dst,80)){
            ++log_count;
            fprintf(stderr,"[r65-roster] file=%.79s arg=%08X\n",(char*)mb_span(g,dst,80),RD32(g,g->r[4]+16u));
        }
    }
    { static unsigned _n = 0;
      if (dst >= 0x009F0000u && dst < 0x00A00000u && _n < 24) { _n++;
          fprintf(stderr, "[sprintf] dst=0x%08X fmt=0x%08X '%.31s'\n", dst, fmt0,
                  mb_span(g,dst,32) ? (char*)mb_span(g,dst,32) : "?"); } }
    g->r[4] += 4;   /* ret：3 个参数由调用方清理 */
}

/* FREE_THUNK：CRT 的 free 跳板 0x4E02F3。
 * 本体 0x4E00D0 依赖 SEH 序言建立 EBP，我们的翻译让 EBP 失去帧指针语义，
 * 导致 [EBP+8] 读到垃圾、leave 把 ESP 写成堆指针。
 * 这里直接当空操作：不真正释放（我们的堆是 bump + free-list，泄漏可接受），
 * 但保证栈平衡——该处是 stdcall 语义，弹出返回地址 + 1 个参数。*/
/* WAIT_DONE：0x414000 是 WaitForSingleObjectEx 包装器（167 个调用点）。
 * 实测初始化停在它上面以 1200 次/秒重试，main 恒 74。
 * 这里直接标记"已完成"并返回，绕过异步 IO 完成语义。*/
void f_00414000_HLE(X86Guest *g)
{
    uint32_t self = g->r[1];                 /* ECX = this */
    if (self > 0x1000u && mb_span(g,self,0x50u))
        WR32(g, self + 0x4Cu, 1u);
    { static unsigned _wd = 0;
      if (_wd < 8u) { _wd++; fprintf(stderr, "[waitdone] self=0x%08X\n", self); } }
    g->r[0] = 0;
    g->r[4] += 4u;                           /* cdecl：只弹返回地址 */
}

/* PACK_MISS：0x4DB8E0 是包内查找（FUN_004db8e0）。
 * 我们从未解析过 .p 索引（0x4DC10E..0x4DC677 那段 Ghidra 没反汇编），
 * 所以它 100% miss，然后每次都要走 9 目录 × 8 后缀的磁盘回退，
 * 实测卡在 cur=0x4DB8E0、main 恒 74。
 * 直接返回 0 = "包里没有"，让调用方立刻走 CreateFileA 分支。*/
void f_004DB8E0_HLE(X86Guest *g)
{
    static unsigned _pm = 0;
    if (_pm < 6u) { _pm++; fprintf(stderr, "[packmiss] 直接返回 0\n"); }
    g->r[0] = 0;
    g->r[4] += 4u;                    /* cdecl：只弹返回地址 */
}

/* FREE_MAIN：0x4E00D0 = CRT 的 free(ptr)（cdecl，1 参数）。
 * 只接管落在我们堆区间 [0x00800000, 0x5FD00000) 的指针，
 * 其余原样交回翻译版 —— 上次全接管导致游戏自己堆的释放被吞掉（main=0）。*/
void f_004E00D0_HLE(X86Guest *g)
{
    extern void f_004E00D0(X86Guest *g);
    extern void hle_heap_free(uint32_t);
    uint32_t p = RD32(g, g->r[4] + 4u);
    if (p >= 0x00800000u && p < 0x5FD00000u) {
        static unsigned _fh = 0;
        g->r[4] += 4u;
        hle_heap_free(p);
        g->r[0] = 0;
        if (_fh < 4u) { _fh++; fprintf(stderr, "[free_main] 回收 0x%08X\n", p); }
        return;
    }
    f_004E00D0(g);                   /* 游戏自己的指针 → 原路径 */
}

/* MALLOC_REAL：0x4E0230 是 CRT 的 malloc(size)（cdecl，1 参数）。
 * [call] 日志显示它根本不在翻译表里 —— 每次调用都落到"未知目标"返回 0，
 * 实测 48 万次 malloc 全部返回 0，导致游戏的分配全部失败。这里接到我们的堆。*/

/* CLOSE_FREE：0x414000 是 CFile::Close（this 在 ECX）。
 * 实测 free 入口（0x4E00D0 / 0x4E51C0）在真实调用链里从不命中，
 * 导致 RESOPEN 反复分配 32KB 缓冲而不回收，把堆打满。
 * 这里在关闭时按 CFile 布局主动回收 +0x04（内存数据）和 +0x30（目标缓冲）。*/
void f_00414000_CLOSE_HLE(X86Guest *g)
{
    extern void f_00414000(X86Guest *g);
    extern void hle_heap_free(uint32_t);
    uint32_t self = g->r[1];                 /* ECX = this */
    if (self > 0x1000u && mb_span(g,self,0x50u)) {
        uint32_t a = RD32(g, self + 0x04u);
        uint32_t b = RD32(g, self + 0x30u);
        static unsigned _cf = 0;
        if (a >= 0x00800000u && a < 0x5FD00000u) {
            hle_heap_free(a);
            WR32(g, self + 0x04u, 0u);
            if (_cf < 3u) { _cf++; fprintf(stderr, "[closefree] data 0x%08X\n", a); }
        }
        if (b >= 0x00800000u && b < 0x5FD00000u) {
            hle_heap_free(b);
            WR32(g, self + 0x30u, 0u);
            if (_cf < 6u) { _cf++; fprintf(stderr, "[closefree] buf 0x%08X\n", b); }
        }
    }
    f_00414000(g);
}


/* MEMCPY_HLE_REAL：0x4E0310 是 CRT 的 memcpy(dst, src, n)（cdecl，3 参数）。
 * [call] 日志显示它不在翻译表里 —— 每次调用都走"未知目标"返回 0，
 * 数据从未被真正复制。这里用宿主 memcpy 实现。*/
void f_004E0310_HLE(X86Guest *g)
{
    uint32_t d = RD32(g, g->r[4] + 4u);
    uint32_t s2 = RD32(g, g->r[4] + 8u);
    uint32_t n = RD32(g, g->r[4] + 12u);
    static unsigned _mc = 0;
    if (mb_span(g,d,n) && mb_span(g,s2,n)) {
        memmove(mb_span(g,d,n),mb_span(g,s2,n),n);
        if (_mc < 3u) { _mc++; fprintf(stderr, "[memcpy2] 0x%08X <- 0x%08X n=%u\n", d, s2, n); }
    }
    g->r[0] = d;
    g->r[4] += 4u;   /* cdecl：调用方清参数 */
}

void f_004E0230_HLE(X86Guest *g)
{
    extern uint32_t hle_heap_alloc(uint32_t);
    uint32_t n = RD32(g, g->r[4] + 4u);
    uint32_t p = (n == 0u) ? 0u : hle_heap_alloc(n);
    { static unsigned _mh = 0;
      if (_mh < 4u) { _mh++; fprintf(stderr, "[malloc_real] n=%u -> 0x%08X\n", n, p); } }
    g->r[0] = p;
    g->r[4] += 4u;
}

/* FREE_REAL：0x4E51C0 才是真正的 free（cdecl，1 参数）。
 * 形态：push ptr → call _getptd() → 调用每线程堆的释放函数。
 * [top] 显示它与 malloc(0x4E0230) 交替 35 万次 —— 而我们的 free 拦截器
 * 挂在 0x4E02F3/0x4E00D0（从未命中），所以这些指针全被 CRT 丢掉 → 内存泄漏。*/
void f_004E51C0_HLE(X86Guest *g)
{
    extern void f_004E51C0(X86Guest *g);
    extern void hle_heap_free(uint32_t);
    uint32_t p = RD32(g, g->r[4] + 4u);
    if (p >= 0x00800000u && p < 0x5FD00000u) {
        static unsigned _fr = 0;
        g->r[4] += 4u;
        hle_heap_free(p);
        g->r[0] = 0;
        if (_fr < 4u) { _fr++; fprintf(stderr, "[free_real] 回收 0x%08X\n", p); }
        return;
    }
    f_004E51C0(g);
}

void f_004E02F3_HLE(X86Guest *g)
{
    /* 修正（2026-11-15）：0x4E02F3 只是 `jmp 0x4E00D0`，而 MSVC 的 free 是
     * **cdecl** —— 参数由调用方清理，被调用者只弹返回地址（4 字节）。
     * 原实现按 stdcall 弹了 8 字节，多弹 4 字节破坏调用方栈，所以当年被回滚。
     * 另外这里顺便把指针记一下（真正释放留到 hle_heap 有 free API 时再接）。*/
    uint32_t p = RD32(g, g->r[4] + 4u);
    g->r[4] += 4u;                       /* cdecl：只弹返回地址 */
    /* 真正回收：hle_heap.c 里早就有 hle_heap_free + 空闲链表（HLE_FREE_MAX=262144），
     * 但这里一直是空操作 → 实测 44.5 万次分配后 bump 撞到 288MB 上限。*/
    if (p >= 0x00800000u && p < 0x5FD00000u) {
        extern void hle_heap_free(uint32_t);
        static unsigned _fc = 0;
        hle_heap_free(p);
        if (_fc < 3u) { _fc++; fprintf(stderr, "[free] 回收 ptr=0x%08X\n", p); }
    }
    g->r[0] = 0;
}

/* 004E1660 is strrchr, not strlen: the second parameter is the
 * byte searched for, and callers expect a guest pointer. 004E1906
 * is the single-byte strstr tail, entered with the byte in AL. */
static uint32_t mb_find_char(X86Guest *g,uint32_t p,uint8_t c,int reverse)
{
    const uint8_t *src=mb_span(g,p,1);
    if(!src)return 0;
    uint32_t left=g->mem_hi && p>=g->mem_hi_base ?
        g->mem_hi_size-(p-g->mem_hi_base):g->mem_size-(p-g->mem_base);
    uint32_t last=0;
    for(uint32_t i=0;i<left;++i){
        uint8_t b=src[i];
        if(b==c){last=p+i;if(!reverse)return last;}
        if(!b)return last;
    }
    return 0;
}
void f_004E1660_HLE(X86Guest *g)
{
    uint32_t sp=g->r[4];
    g->r[0]=mb_find_char(g,RD32(g,sp+4u),(uint8_t)RD32(g,sp+8u),1);
    g->DF=0;
    g->r[4]=sp+4;
}
void mb_char_tail(X86Guest *g)
{
    uint32_t sp=g->r[4];
    g->r[0]=mb_find_char(g,RD32(g,sp+4u),(uint8_t)g->r[0],0);
    g->r[4]=sp+4;
}
/* Command parser uses strncpy, with EBP live across the call. A valid
 * high-bank pointer must survive. Never expand a bad length to 8192. */
void mb_command_copy(X86Guest *g)
{
    uint32_t sp=g->r[4],d=RD32(g,sp+4),src=RD32(g,sp+8),n=RD32(g,sp+12);
    if(n && n<=65536 && d>=0x1000 && src>=0x1000 && mb_span(g,d,n)){
        uint8_t *dst=mb_span(g,d,n);
        uint32_t i=0;
        for(;i<n;++i){
            const uint8_t *s=mb_span(g,src+i,1);
            if(!s||!*s)break;
            dst[i]=*s;
        }
        if(i<n)memset(dst+i,0,n-i);
    }
    g->r[0]=d;g->r[4]=sp+4;
}

/* MEMCPY_SSE_HLE：MSVC 的 SSE2 版 memcpy（0x4E54BF），每轮 8 条 MOVDQA 搬 128 字节。
 * 翻译器对 MOVDQA 处理不完整，导致拷贝错乱并写出边界（实测写 0x07540000 越界违例）。
 * 这里用宿主 memmove 替换。cdecl：调用方随后 ADD ESP,0xC，本函数只弹返回地址。*/
void f_004E54BF_HLE(X86Guest *g)
{
    uint32_t dst = RD32(g, g->r[4] + 4u);
    uint32_t src = RD32(g, g->r[4] + 8u);
    uint32_t n   = RD32(g, g->r[4] + 12u);
    if (mb_span(g,dst,n) && mb_span(g,src,n)) {
        memmove(mb_span(g,dst,n),mb_span(g,src,n),n);
    } else if (n) {
        static unsigned _mc = 0;
        if (_mc < 10) { _mc++;
            fprintf(stderr, "[memcpy-sse] skip dst=0x%08X src=0x%08X n=%u insn=0x%08X\n",
                    dst, src, n, g_x86_insn); }
    }
    g->r[4] += 4u;      /* cdecl：只弹返回地址 */
}

/* MSVC memcpy_s at 004E0917. The second argument is the capacity.
 * 004E0954 loads the source from [EBP+16], i.e. [entry ESP+12].
 * Reject spans outside either guest segment. The caller removes the args. */
void f_004E0917_HLE(X86Guest *g)
{
    uint32_t sp=g->r[4], dst=RD32(g,sp+4u), cap=RD32(g,sp+8u);
    uint32_t src=RD32(g,sp+12u), n=RD32(g,sp+16u);
    uint32_t result=0;
    if (n) {
        unsigned char *out=dst ? mb_span(g,dst,n) : NULL;
        const unsigned char *in=src ? mb_span(g,src,n) : NULL;
        if (!dst) result=22u;
        else if (!src || n>cap) {
            unsigned char *clear=cap ? mb_span(g,dst,cap) : NULL;
            if (clear) memset(clear,0,cap);
            result=!src ? 22u : 34u;
        } else if (!out || !in) result=22u;
        else memmove(out,in,n);
    }
    g->r[0]=result;
    g->r[4]=sp+4u;
}

/* SKIP_A4070: FUN_004A4070 is init step 10 (challenger/entrance). It never
 * returns - its text/table parser spins on a zero buffer. Return immediately so
 * the remaining init steps (11..16) and scene=3 can be reached. */
void f_004A4070_HLE(X86Guest *g)
{
    static unsigned _n = 0;
    if (_n < 3u) { _n++; fprintf(stderr, "[skip_a4070] #%u\n", _n); }
    g->r[0] = 0;
    g->r[4] += 4u;
}

/* MEMMOVE_DUAL: 0x4E0310..0x4E068B is one big memmove with unrolled variants.
 * Entry 0x4E0310 takes args on the stack (cdecl); calls that land inside
 * (0x4E0438 / 0x4E0494) have EDI=dst, ESI=src, ECX=word-count in registers.
 * Previously this whole range was untranslated -> every copy was a silent no-op,
 * which is why parsers kept reading zero-filled buffers. */
void f_004E0310_RNG(X86Guest *g, uint32_t at)
{
    uint32_t dst, src, n;
    if (at == 0x004E0310u) {
        dst = RD32(g, g->r[4] + 4u);
        src = RD32(g, g->r[4] + 8u);
        n   = RD32(g, g->r[4] + 12u);
        g->r[4] += 4u;                 /* cdecl: caller pops */
    } else {
        dst = g->r[7];                 /* EDI */
        src = g->r[6];                 /* ESI */
        n   = g->r[1] * 4u;            /* ECX: word count */
        g->r[4] += 4u;                 /* interior entry: only the return address */
    }
    if (n && n < 0x04000000u &&
        dst >= 0x1000u && src >= 0x1000u &&
        mb_span(g,dst,n) && mb_span(g,src,n)) {
        memmove(mb_span(g,dst,n),mb_span(g,src,n),n);
        static unsigned _mv = 0;
        if (_mv < 4u) { _mv++; fprintf(stderr, "[memmove2] 0x%08X <- 0x%08X n=%u\n", dst, src, n); }
    }
    g->r[0] = dst;
}

/* EAX in/out. Bound both whitespace and comment scans to the same segment. */
static void mb_skip_ws(X86Guest *g, int mode)
{
    uint32_t p = g->r[0], i = 0;
    const unsigned char *s = mb_span(g,p,1u);
    if (s && p > 0x1000u) {
        uint32_t room = (p >= g->mem_base && p-g->mem_base < g->mem_size)
                      ? g->mem_size - (p-g->mem_base)
                      : g->mem_hi_size - (p-g->mem_hi_base);
        uint32_t cap = room > 0x100000u ? 0x100000u : room;
        while (i < cap && s[i]) {
            unsigned char c = s[i];
            if (c == ' ' || c == '\t' || (mode==1 && (c == '\r' || c == '\n'))) { i++; continue; }
            if (mode==3 || c != '/' || i+1u >= cap || s[i+1u] != '/') break;
            i += 2;
            while (i < cap && s[i] && s[i] != '\r' && s[i] != '\n') i++;
            if (mode==2 && i<cap && s[i]=='\r') i++;
            if (mode==2 && i<cap && s[i]=='\n') i++;
        }
        /* 0x41e800 advances by a whole field, including following padding.
         * Leave newlines for the caller's line scanner. */
        if (mode==3) {
            while (i<cap && s[i]>0x20u &&
                   !(s[i]=='/' && i+1u<cap && s[i+1u]=='/')) i++;
            while (i<cap && (s[i]==' ' || s[i]=='\t')) i++;
        }
        g->r[0] = i == room ? 0u : p+i;
    } else if (!s) g->r[0] = 0;
    g->r[4] += 4u;
}
void f_0041E730_HLE(X86Guest *g) { mb_skip_ws(g,1); }
void f_0041E7A0_HLE(X86Guest *g) { mb_skip_ws(g,2); }
void f_0041E800_HLE(X86Guest *g) { mb_skip_ws(g,3); }

/* MEMCPY_E63C0：0x4E63C0 是 MSVC 的 memcpy(dst, src, n)（cdecl 3 参数；
 * 序言 `mov esi,[ebp+0xC]; mov ecx,[ebp+0x10]`，内部 rep movs + 重叠检测，
 * 重叠时尾跳 memmove 主体 0x4E6584）。
 * 这个地址既没有翻译、也不在任何分派表里 → 之前每次调用都是**静默空操作**。
 * 后果：渲染器的顶点写入（0x4BDF50 里 `memcpy(vb + idx*stride, src, stride*4)`）
 * 从未真正发生，顶点缓冲里一直是旧数据 → 光栅化全是退化三角形。*/
void f_004E63C0_HLE(X86Guest *g)
{
    uint32_t d = RD32(g, g->r[4] + 4u);
    uint32_t s2 = RD32(g, g->r[4] + 8u);
    uint32_t n = RD32(g, g->r[4] + 12u);
    static unsigned long _cnt = 0;
    _cnt++;
    /* VBWRITE_WATCH：谁往顶点缓冲那一页（0x0916Exxx）写东西？ */
    if (n && d >= 0x0916E000u && d < 0x0916F000u) {
        static unsigned _vw = 0;
        if (_vw < 12u) { _vw++;
            fprintf(stderr, "[vbwrite] memcpy dst=0x%08X src=0x%08X n=%u insn=0x%08X\n",
                    d, s2, n, g_x86_insn); }
    }
    if (n && d >= 0x1000u && s2 >= 0x1000u &&
        mb_span(g,d,n) && mb_span(g,s2,n)) {
        memmove(mb_span(g,d,n),mb_span(g,s2,n),n);
        if (_cnt <= 6u)
            fprintf(stderr, "[memcpy63] #%lu 0x%08X <- 0x%08X n=%u\n", _cnt, d, s2, n);
        if (_cnt <= 3u && s2 + 64u < g->mem_size) {
            int _q;
            fprintf(stderr, "[memcpy63] src raw:");
            for (_q = 0; _q < 16; _q++) fprintf(stderr, " %08X", RD32(g, s2 + (uint32_t)_q * 4u));
            fprintf(stderr, "\n[memcpy63] src flt:");
            for (_q = 0; _q < 16; _q++) {
                union { uint32_t u; float f; } _cv;
                _cv.u = RD32(g, s2 + (uint32_t)_q * 4u);
                fprintf(stderr, " %.2f", (double)_cv.f); }
            fprintf(stderr, "\n");
        }
    } else if (_cnt <= 6u) {
        fprintf(stderr, "[memcpy63] #%lu SKIP d=0x%08X s=0x%08X n=%u\n", _cnt, d, s2, n);
    }
    g->r[0] = d;
    g->r[4] += 4u;      /* cdecl：只弹返回地址 */
}

/* MEMCPY_CF0: 0x4E0CF0 is memcpy(dst, src, n) (cdecl, 3 args). Execution froze
 * here with calls flat, i.e. a huge length. Bounded host version. */
void f_004E0CF0_HLE(X86Guest *g)
{
    uint32_t d = RD32(g, g->r[4] + 4u);
    uint32_t s2 = RD32(g, g->r[4] + 8u);
    uint32_t n = RD32(g, g->r[4] + 12u);
    static unsigned _mc = 0;
    if (n > 0x04000000u) {
        if (_mc < 5u) { _mc++; fprintf(stderr, "[memcpy_cf0] CLAMP n=%u\n", n); }
        n = 0;
    }
    if (n && d >= 0x1000u && s2 >= 0x1000u &&
        mb_span(g,d,n) && mb_span(g,s2,n)) {
        memmove(mb_span(g,d,n),mb_span(g,s2,n),n);
        if (_mc < 8u) { _mc++; fprintf(stderr, "[memcpy_cf0] 0x%08X <- 0x%08X n=%u\n", d, s2, n); }
    }
    g->r[0] = d;
    g->r[4] += 4u;
}

/* INIT_SKIP: 0x004AF4E0 is an optional init step (KO / map UI).
 * Skipping it lets the remaining steps run and set scene=3. */
void f_004AF4E0_HLE(X86Guest *g)
{
    static unsigned _n = 0;
    if (_n < 3u) { _n++; fprintf(stderr, "[skip_af4e0] #%u\n", _n); }
    g->r[0] = 0;
    g->r[4] += 4u;
}

/* INIT_SKIP: 0x004A8280 is an optional init step (KO / map UI).
 * Skipping it lets the remaining steps run and set scene=3. */
void f_004A8280_HLE(X86Guest *g)
{
    static unsigned _n = 0;
    if (_n < 3u) { _n++; fprintf(stderr, "[skip_a8280] #%u\n", _n); }
    g->r[0] = 0;
    g->r[4] += 4u;
}


/* PC 1.4, 004DB690..004DB6E2: construct a non-owning stream over caller data.
 * Its real entry was missing from the function map. Keep both initializers
 * and leave the two arguments on the cdecl caller's stack. */
void f_004DB690_HLE(X86Guest *g)
{
    uint32_t sp=g->r[4], saved=g->r[6], ptr=RD32(g,sp+4), length=RD32(g,sp+8);
    uint32_t self=hle_heap_alloc(0x5cu);
    if (self) {
        WR32(g,sp-4,saved); g->r[6]=self;
        WR32(g,sp-8,0x004DB6A6u); g->r[4]=sp-8;
        x86_call(g,0x00413C60u);
        g->r[1]=g->r[6]=self;
        WR32(g,sp-8,0x004DB6B3u); g->r[4]=sp-8;
        x86_call(g,0x00414000u);
        WR32(g,self,0); WR32(g,self+4,ptr);
        for (unsigned k=8;k<=0x18;k+=4) WR32(g,self+k,0);
        WR32(g,self+0x1c,2); WR32(g,self+0x28,length);
        g->r[1]=length;
    }
    g->r[0]=self; g->r[6]=saved; g->r[4]=sp+4;
}

