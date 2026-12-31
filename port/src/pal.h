/* pal.h —— 平台抽象层（Platform Abstraction Layer）
 *
 * 目的：把「游戏引擎/HLE」与「宿主平台」彻底分开，使同一份引擎代码
 *       能编译到 PC（开发台）和 PS Vita（目标平台）。
 *
 * 规则：
 *   - 引擎侧代码（hle.c / hle_file.c / d3d9_host.c / r2d.c）只允许调用 pal_*
 *   - 平台侧代码（pal_pc.c / pal_vita.c）只允许依赖各自平台的 API
 *   - 不在本头文件里出现任何 Windows / Vita 的类型
 */
#ifndef PAL_H
#define PAL_H

#include <stdint.h>
#include <stddef.h>

/* ---------------- 文件 ---------------- */
typedef struct pal_file pal_file;

pal_file *pal_open(const char *path, const char *mode);   /* mode: "rb" "wb" "ab" */
size_t    pal_read(void *buf, size_t n, pal_file *f);
size_t    pal_write(const void *buf, size_t n, pal_file *f);
int       pal_seek(pal_file *f, int64_t off, int whence); /* 0=SET 1=CUR 2=END */
int64_t   pal_tell(pal_file *f);
int64_t   pal_size(pal_file *f);
int       pal_eof(pal_file *f);
int       pal_close(pal_file *f);
int       pal_exists(const char *path);
int       pal_remove(const char *path);

/* ---------------- 目录 ---------------- */
typedef struct pal_dir pal_dir;

pal_dir *pal_dir_open(const char *path);
int      pal_dir_next(pal_dir *d, char *name, size_t n, int *is_dir); /* 1=有下一项 */
void     pal_dir_close(pal_dir *d);
int      pal_is_dir(const char *path);

/* ---------------- 时间 ---------------- */
uint32_t pal_time_ms(void);      /* 单调毫秒 */
uint64_t pal_ticks_us(void);     /* 单调微秒 */

/* ---------------- 内存 ---------------- */
void  *pal_alloc(size_t n);
void  *pal_alloc_aligned(size_t n, size_t align);
void   pal_free(void *p);
size_t pal_page_size(void);

/* ---------------- 视频 / 输入 ---------------- */
int  pal_video_init(int w, int h);                     /* 0=成功 */
void pal_present(const uint8_t *rgb24, int w, int h);   /* 640x480 RGB24 */
int  pal_poll_quit(void);                               /* 1=用户要求退出 */
void pal_input(uint8_t keys[256]);                      /* 0x80=按下（DInput 语义） */

/* ---------------- 日志 ---------------- */
void pal_log(const char *fmt, ...);

/* ---------------- 平台信息 ---------------- */
int pal_is_vita(void);          /* PC: 0，Vita: 1 */

#endif /* PAL_H */
