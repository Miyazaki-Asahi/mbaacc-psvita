#include "x86rt.h"
uint32_t g_seh_fp;
uint32_t g_free_entry;
int g_in_free;
uint32_t g_esi_save;
uint32_t g_rnd_obj;
uint32_t g_free_stack[16];
int g_free_sp;
uint32_t g_seh_stack[64];
int g_seh_sp;
/* PE 加载器：按节表把 MBAACC.exe 映射到 guest 内存
 *
 * 之前用的是 mbaa_image.bin，但它的两个 chunk 覆盖不全
 * （0x54B470 这类 .data 尾部全局落在范围外 → 读成 0 → 走错误分支）
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static unsigned char *g_mem;
static uint32_t g_mem_size;

static uint32_t rd32(const unsigned char *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
static uint16_t rd16(const unsigned char *p) {
    return (uint16_t)(p[0] | (p[1] << 8));
}

int load_pe(const char *path, uint32_t guest_size)
{
    FILE *fp = fopen(path, "rb");
    long fsize;
    unsigned char *d;
    uint32_t pe, opt, nsec, optsz, image_base, i;
    int loaded = 0;

    if (!fp) return 0;
    fseek(fp, 0, SEEK_END);
    fsize = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    d = (unsigned char *)malloc((size_t)fsize);
    if (!d) { fclose(fp); return 0; }
    if (fread(d, 1, (size_t)fsize, fp) != (size_t)fsize) { fclose(fp); free(d); return 0; }
    fclose(fp);

    pe = rd32(d + 0x3C);
    if (memcmp(d + pe, "PE\0\0", 4) != 0) { free(d); return 0; }
    nsec = rd16(d + pe + 6);
    optsz = rd16(d + pe + 20);
    opt = pe + 24;
    image_base = rd32(d + opt + 28);

    /* CRT 会校验镜像头（MZ 在 0x400000、PE 在 0x40003C）：必须把头也拷进去 */
    {
        uint32_t hdr_size = rd32(d + opt + 60);   /* SizeOfHeaders */
        uint32_t n = hdr_size ? hdr_size : 0x400;
        if (image_base + n <= guest_size) memcpy(g_mem + image_base, d, n);
        fprintf(stderr, "[pe] 头已拷贝 %u 字节 (MZ=%02X%02X)\n", n,
                g_mem[image_base + 1], g_mem[image_base]);
    }
    fprintf(stderr, "[pe] ImageBase=0x%08X sections=%u\n", image_base, nsec);

    for (i = 0; i < nsec; i++) {
        uint32_t so = opt + optsz + i * 40;
        uint32_t vsize = rd32(d + so + 8);
        uint32_t vaddr = rd32(d + so + 12);
        uint32_t rawsize = rd32(d + so + 16);
        uint32_t rawptr = rd32(d + so + 20);
        uint32_t va = image_base + vaddr;
        uint32_t n = rawsize ? rawsize : vsize;

        if (n == 0 || rawptr == 0) continue;
        if (va + n > guest_size) {
            fprintf(stderr, "[pe] 跳过越界节: va=0x%08X size=0x%X\n", va, n);
            continue;
        }
        memcpy(g_mem + va, d + rawptr, n);
        fprintf(stderr, "[pe]   节 %u: va=0x%08X vsize=0x%X raw=0x%X\n", i, va, vsize, rawsize);
        loaded++;
    }
    free(d);
    return loaded;
}

void pe_set_mem(unsigned char *mem, uint32_t size) { g_mem = mem; g_mem_size = size; }
