/* platform.h —— 移植层中间接口
 *
 * 目标：把所有"平台相关"的动作收敛到这一个头文件，PC 端与 Vita 端各提供一份实现。
 * 目前 PC 端仍是原来的 HLE 运行时（窗口/输入/音频都是桩），Vita 端只有骨架。
 *
 * 设计原则：
 *   1. 只暴露值语义与 POD，不暴露任何 D3D/GXM 类型；
 *   2. 帧缓冲统一为 640x480 RGB24（与 HLE 的 g_fb 一致）；
 *   3. 所有函数失败返回 0 而不是抛异常，方便薄封装。*/
#ifndef PLATFORM_H
#define PLATFORM_H

#include <stdint.h>

#define PFB_W 640
#define PFB_H 480
#define PFB_BYTES (PFB_W * PFB_H * 3)

/* 平台标识 */
enum {
    PF_PC = 1,
    PF_VITA = 2
};

/* 初始化：返回 0 失败。backs stores 返回后端标识。*/
int  pf_init(int *backend);
void pf_shutdown(void);

/* 帧提交：把一帧 RGB24 数据交给平台（PC: 记录/回落盘；Vita: 上传到 GXM 纹理并 swap）*/
int  pf_present(const unsigned char *rgb, int w, int h);

/* 输入：返回按下的按钮位图（见 PF_BTN_*），以及左右摇杆（-32768..32767）*/
enum {
    PF_BTN_CROSS    = 1u << 0,
    PF_BTN_CIRCLE   = 1u << 1,
    PF_BTN_SQUARE   = 1u << 2,
    PF_BTN_TRIANGLE = 1u << 3,
    PF_BTN_START    = 1u << 4,
    PF_BTN_SELECT   = 1u << 5,
    PF_BTN_UP       = 1u << 6,
    PF_BTN_DOWN     = 1u << 7,
    PF_BTN_LEFT     = 1u << 8,
    PF_BTN_RIGHT    = 1u << 9,
    PF_BTN_LTRIG    = 1u << 10,
    PF_BTN_RTRIG    = 1u << 11
};
unsigned pf_buttons(void);
void     pf_sticks(int *lx, int *ly, int *rx, int *ry);

/* 时间 */
uint32_t pf_ticks_ms(void);
void     pf_sleep_ms(uint32_t ms);

/* 音频：提交 PCM（16 位小端、立体声），frames 为采样帧数 */
int pf_audio_submit(const short *pcm, int frames);

/* 资源根目录（PC: F:\vita_build\ext；Vita: ux0:data/mbaacc/ext）*/
const char *pf_extract_root(void);

#endif /* PLATFORM_H */
