/* r2d.c —— 自建 2D 渲染核心（4 原语：清屏 / 精灵 / 填充 / 文字）
 * 独立于模拟器：只依赖游戏资源文件，输出 640x480 RGB 帧缓冲。
 * 用途：标题画面还原（TYPE-MOON / ECOLE + "PRESS START BUTTON"）
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R2D_W 640
#define R2D_H 480

/* ---------------- 5x7 点阵字体（仅含所需字符） ---------------- */
typedef struct { char c; unsigned char rows[7]; } r2d_glyph;

static const r2d_glyph g_font[] = {
    { 'A', { 0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11 } },
    { 'B', { 0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E } },
    { 'E', { 0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F } },
    { 'N', { 0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11 } },
    { 'O', { 0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E } },
    { 'P', { 0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10 } },
    { 'R', { 0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11 } },
    { 'S', { 0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E } },
    { 'T', { 0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04 } },
    { 'U', { 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E } },
    { ' ', { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
};

static const r2d_glyph *r2d_find(char c)
{
    unsigned i;
    for (i = 0; i < sizeof(g_font) / sizeof(g_font[0]); i++)
        if (g_font[i].c == c) return &g_font[i];
    return 0;
}

/* ---------------- 基础原语 ---------------- */

/* 清屏 */
void r2d_clear(unsigned char *fb, unsigned char r, unsigned char g, unsigned char b)
{
    int i;
    if(r==g && r==b) { memset(fb,r,R2D_W*R2D_H*3);return; }
    for (i = 0; i < R2D_W * R2D_H; i++) {
        fb[i * 3 + 0] = r; fb[i * 3 + 1] = g; fb[i * 3 + 2] = b;
    }
}

/* 填充矩形（带 alpha 混合，a=255 为不透明） */
void r2d_fill(unsigned char *fb, int x, int y, int w, int h,
              unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    int ix, iy;
    for (iy = y; iy < y + h; iy++) {
        if (iy < 0 || iy >= R2D_H) continue;
        for (ix = x; ix < x + w; ix++) {
            int o;
            if (ix < 0 || ix >= R2D_W) continue;
            o = (iy * R2D_W + ix) * 3;
            if (a == 255) { fb[o] = r; fb[o + 1] = g; fb[o + 2] = b; }
            else {
                fb[o]     = (unsigned char)((r * a + fb[o]     * (255 - a)) / 255);
                fb[o + 1] = (unsigned char)((g * a + fb[o + 1] * (255 - a)) / 255);
                fb[o + 2] = (unsigned char)((b * a + fb[o + 2] * (255 - a)) / 255);
            }
        }
    }
}

/* 画精灵：RGBA 源，缩放到目标矩形（最近邻，够用） */
void r2d_sprite(unsigned char *fb, const unsigned char *src, int sw, int sh,
                int dx, int dy, int dw, int dh)
{
    int ix, iy;
    if (!src || sw < 1 || sh < 1 || dw < 1 || dh < 1) return;
    for (iy = 0; iy < dh; iy++) {
        int py = dy + iy, sy;
        if (py < 0 || py >= R2D_H) continue;
        sy = iy * sh / dh; if (sy >= sh) sy = sh - 1;
        for (ix = 0; ix < dw; ix++) {
            int px = dx + ix, sx, so, o;
            unsigned char r, g, b, a;
            if (px < 0 || px >= R2D_W) continue;
            sx = ix * sw / dw; if (sx >= sw) sx = sw - 1;
            so = (sy * sw + sx) * 4;
            r = src[so]; g = src[so + 1]; b = src[so + 2]; a = src[so + 3];
            o = (py * R2D_W + px) * 3;
            if (a == 255) { fb[o] = r; fb[o + 1] = g; fb[o + 2] = b; }
            else if (a) {
                fb[o]     = (unsigned char)((r * a + fb[o]     * (255 - a)) / 255);
                fb[o + 1] = (unsigned char)((g * a + fb[o + 1] * (255 - a)) / 255);
                fb[o + 2] = (unsigned char)((b * a + fb[o + 2] * (255 - a)) / 255);
            }
        }
    }
}

/* 画文字（5x7 点阵，scale 放大） */
void r2d_text(unsigned char *fb, int x, int y, const char *s, int scale,
              unsigned char r, unsigned char g, unsigned char b)
{
    int cx = x;
    for (; *s; s++) {
        const r2d_glyph *gl = r2d_find(*s);
        if (!gl) { cx += 6 * scale; continue; }
        { int row, col;
          for (row = 0; row < 7; row++) {
              unsigned char bits = gl->rows[row];
              for (col = 0; col < 5; col++) {
                  if (bits & (0x10 >> col))
                      r2d_fill(fb, cx + col * scale, y + row * scale, scale, scale, r, g, b, 255);
              }
          } }
        cx += 6 * scale;
    }
}

/* 文字宽度（估算） */
int r2d_text_w(const char *s, int scale) { return (int)strlen(s) * 6 * scale; }

/* ---------------- 资源：BMP 载入 ---------------- */
static unsigned char *g_logo[16];
static int g_logo_w[16], g_logo_h[16];

static unsigned char *r2d_load_bmp(const char *path, int *pw, int *ph)
{
    FILE *f = fopen(path, "rb");
    unsigned char hdr[54];
    unsigned char *buf = 0;
    if (!f) return 0;
    if (fread(hdr, 1, 54, f) != 54 || hdr[0] != 'B' || hdr[1] != 'M') { fclose(f); return 0; }
    {
        int off = hdr[10] | (hdr[11] << 8) | (hdr[12] << 16) | (hdr[13] << 24);
        int w   = hdr[18] | (hdr[19] << 8) | (hdr[20] << 16) | (hdr[21] << 24);
        int h   = hdr[22] | (hdr[23] << 8) | (hdr[24] << 16) | (hdr[25] << 24);
        int bpp = hdr[28] | (hdr[29] << 8);
        if (w > 0 && h > 0 && w <= 2048 && h <= 2048 && (bpp == 24 || bpp == 32)) {
            int row = ((w * bpp / 8) + 3) & ~3;
            unsigned char *line = (unsigned char *)malloc(row);
            if (line) {
                int y, x;
                buf = (unsigned char *)calloc((size_t)w * h, 4);
                fseek(f, off, SEEK_SET);
                for (y = 0; y < h; y++) {
                    int sy = h - 1 - y;
                    if (fread(line, 1, row, f) != (size_t)row) break;
                    for (x = 0; x < w; x++) {
                        int o = (sy * w + x) * 4;
                        unsigned char B = line[x * (bpp / 8) + 0];
                        unsigned char G = line[x * (bpp / 8) + 1];
                        unsigned char R = line[x * (bpp / 8) + 2];
                        buf[o + 0] = R; buf[o + 1] = G; buf[o + 2] = B;
                        /* 白底视为透明，便于叠加到标题背景 */
                        buf[o + 3] = (R > 245 && G > 245 && B > 245) ? 0 : 255;
                    }
                }
                free(line);
                *pw = w; *ph = h;
            }
        }
    }
    fclose(f);
    return buf;
}

/* 取第 idx 张 LOGO（0=TYPE-MOON, 1=ECOLE, 2=...） */
static unsigned char *r2d_logo(int idx, int *pw, int *ph)
{
    char path[300];
    if (idx < 0 || idx > 15) idx = 0;
    if (!g_logo[idx]) {
        sprintf(path, "F:\\MBAACC2\\re-mbaacc\\title_logos\\logo%02d.bmp", idx);
        g_logo[idx] = r2d_load_bmp(path, &g_logo_w[idx], &g_logo_h[idx]);
    }
    if (!g_logo[idx]) return 0;
    *pw = g_logo_w[idx]; *ph = g_logo_h[idx];
    return g_logo[idx];
}

/* ---------------- 标题画面合成 ---------------- */
/* logo_idx: 0=TYPE-MOON, 1=ECOLE ...  show_text: 是否画 "PRESS START BUTTON" */
void r2d_title_frame(unsigned char *fb, int logo_idx, int show_text)
{
    int lw = 0, lh = 0;
    unsigned char *lg;

    r2d_clear(fb, 0xFF, 0xFF, 0xFF);          /* 白底 */

    lg = r2d_logo(logo_idx, &lw, &lh);
    if (lg && lw > 0 && lh > 0) {
        int dw = lw, dh = lh;
        int dx = (R2D_W - dw) / 2, dy = (R2D_H - dh) / 2;
        r2d_sprite(fb, lg, lw, lh, dx, dy, dw, dh);
    }

    if (show_text) {
        /* 顶部左右各一行，与原版截图一致 */
        r2d_text(fb, 72, 38, "PRESS START BUTTON", 2, 0x20, 0x20, 0xC0);
        r2d_text(fb, 392, 38, "PRESS START BUTTON", 2, 0x20, 0x20, 0xC0);
    }
}

/* 落盘 PPM（证据） */
int r2d_save_ppm(const unsigned char *fb, const char *path)
{
    FILE *f = fopen(path, "wb");
    if (!f) return 0;
    size_t bytes=(size_t)R2D_W*R2D_H*3;
    int good=fprintf(f, "P6\n%d %d\n255\n",R2D_W,R2D_H)>0;
    good=good && fwrite(fb,1,bytes,f)==bytes;
    return fclose(f)==0 && good;

}

/* 离线自测：生成两张标题截图 */
#ifdef R2D_SELFTEST
int main(void)
{
    unsigned char *fb = (unsigned char *)malloc(R2D_W * R2D_H * 3);
    if (!fb) return 1;
    r2d_title_frame(fb, 0, 1);
    r2d_save_ppm(fb, "F:\\_tmp\\r2d_title0.ppm");
    r2d_title_frame(fb, 1, 1);
    r2d_save_ppm(fb, "F:\\_tmp\\r2d_title1.ppm");
    free(fb);
    return 0;
}
#endif
