/* hle_png.c —— 最小 PNG 解码器（inflate + 反滤波 + RGBA8 输出）
 *
 * 背景：MBAACC 的贴图在 .p 包里是 **PNG**（实测数据头 89 50 4E 47），
 * 但游戏通过 D3DXCreateTextureFromFileInMemoryEx 交给 D3DX 解码。
 * 我们 HLE 假掉了 D3DX，就必须自己解 —— 否则纹理永远是空的（§29~§33）。
 *
 * 只支持最常见的子集：非隔行、位深 8、颜色类型 0/2/3/4/6。
 * 不校验 CRC/Adler32（性能优先，且解压失败会返回 0）。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef struct { const unsigned char *in; size_t len, pos; unsigned bitbuf; int bitcnt; } bs_t;

static int bs_bit(bs_t *b)
{
    if (b->bitcnt == 0) {
        if (b->pos >= b->len) return -1;
        b->bitbuf = b->in[b->pos++];
        b->bitcnt = 8;
    }
    { int v = b->bitbuf & 1; b->bitbuf >>= 1; b->bitcnt--; return v; }
}
static int bs_bits(bs_t *b, int n)      /* LSB-first，返回值 -1 表示数据耗尽 */
{
    /* n <= 13. Leave at most seven bits unread for stored blocks. */
    while (b->bitcnt < n) {
        if (b->pos == b->len) return -1;
        b->bitbuf |= (unsigned)b->in[b->pos++] << b->bitcnt;
        b->bitcnt += 8;
    }
    unsigned v = b->bitbuf & ((1u << n) - 1u);
    b->bitbuf >>= n;
    b->bitcnt -= n;
    return (int)v;
}

typedef struct { unsigned short count[16]; unsigned short sym[288]; unsigned short fast[256], offset9; } huff_t;

static int huff_build(huff_t *h, const unsigned char *len, int n)
{
    int i, left = 1;
    h->offset9 = 0;
    memset(h->fast, 0, sizeof(h->fast));
    memset(h->count, 0, sizeof(h->count));
    for (i = 0; i < n; i++) h->count[len[i]]++;
    if (h->count[0] == n) return 0;
    for (i = 1; i < 16; i++) {
        left <<= 1;
        left -= h->count[i];
        if (left < 0) return -1;
    }
    { unsigned short offs[16]; int s = 0;
      /* HUFF_OFFS：offs[len] 必须是 count[1..len-1] 的累计和，
       * **不能把 count[0]（未使用的符号数）算进去** —— 之前算进去了，
       * 符号表整体后移 4 个位置，解码出来是垃圾（实测解出 sym=49）。*/
      offs[0] = 0;
      for (i = 1; i < 16; i++) { offs[i] = (unsigned short)s; s += h->count[i]; }
      for (i = 0; i < n; i++) if (len[i]) h->sym[offs[len[i]]++] = (unsigned short)i; }
    /* Cache the short canonical codes in DEFLATE wire order. */
    unsigned code = 0, idx = 0;
    for (unsigned bits = 1; bits <= 8; bits++, code <<= 1) {
        for (unsigned k = 0; k < h->count[bits]; k++, code++, idx++) {
            unsigned rev = 0;
            for (unsigned j=0; j<bits; j++) rev = (rev<<1) | ((code>>j)&1);
            unsigned short entry = (unsigned short)((h->sym[idx]<<4) | bits);
            for (; rev < 256; rev += (1u<<bits)) h->fast[rev] = entry;
        }
    }
    /* Eight bits were already inspected on a miss. Store the prefix
       relative to the first remaining canonical code in the empty cells.
       A zero low nibble distinguishes these cells from a complete code. */
    h->offset9 = (unsigned short)idx;
    for (unsigned p=code>>1; p<256; p++) {
        unsigned rev = p;
        rev = ((rev&85u)<<1) | ((rev>>1)&85u);
        rev = ((rev&51u)<<2) | ((rev>>2)&51u);
        rev = ((rev&15u)<<4) | (rev>>4);
        h->fast[rev]=(unsigned short)((p-(code>>1))<<4);
    }
    return 0;
}
static int huff_dec(bs_t *b, const huff_t *h)
{
    int code = 0, first = 0, index = 0, len = 1;
    /* Peek one byte. Only advance the input after a successful lookup. */
    if (b->pos < b->len) {
        unsigned peek = b->bitbuf | ((unsigned)b->in[b->pos] << b->bitcnt);
        unsigned entry = h->fast[peek & 255];
        if (entry & 15) {
            int n = entry & 15;
            if (n > b->bitcnt) {
                b->pos++;
                b->bitcnt += 8;
                b->bitbuf = peek;
            }
            b->bitbuf >>= n;
            b->bitcnt -= n;
            return (int)(entry >> 4);
        }
        b->pos++;
        b->bitbuf=peek>>8; /* Read and consume 8, preserving bitcnt. */
        code=(int)(entry>>4)<<1;
        index=h->offset9;
        len=9;
    }
    for (; len < 16; len++) {
        int bit = bs_bit(b);
        if (bit < 0) return -1;
        code |= bit;
        { int cnt = h->count[len];
          if (code - first < cnt) return h->sym[index + (code - first)];
          index += cnt; first += cnt; first <<= 1; code <<= 1; }
    }
    return -1;
}

static const unsigned short cplen_base[29] = {3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258};
static const unsigned char  cplen_extra[29] = {0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,0};
static const unsigned short cpdist_base[30] = {1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577};
static const unsigned char  cpdist_extra[30] = {0,0,0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9,9,10,10,11,11,12,12,13,13};

static int inflate_codes(bs_t *b, unsigned char *out, size_t cap, size_t *olen,
                         const huff_t *lit, const huff_t *dist)
{
    for (;;) {
        int sym = huff_dec(b, lit);
        if (sym < 0) return -1;
        if (sym < 256) {
            if (*olen >= cap) return -1;
            out[(*olen)++] = (unsigned char)sym;
        } else if (sym == 256) {
            return 0;
        } else {
            int len, dsym, d;
            sym -= 257;
            if (sym >= 29) return -1;
            len = cplen_base[sym];
            { int e = cplen_extra[sym]; if (e) { int v = bs_bits(b, e); if (v < 0) return -1; len += v; } }
            dsym = huff_dec(b, dist);
            if (dsym < 0 || dsym >= 30) return -1;
            d = cpdist_base[dsym];
            { int e = cpdist_extra[dsym]; if (e) { int v = bs_bits(b, e); if (v < 0) return -1; d += v; } }
            if ((size_t)d > *olen || (size_t)len > cap-*olen) return -1;
            unsigned char *dest = out + *olen;
            *olen += (size_t)len;
            if (d == 1) memset(dest, dest[-1], (size_t)len);
            else if (d >= len) memcpy(dest, dest-d, (size_t)len);
            else for (int i=0; i<len; i++) dest[i] = dest[i-d];
        }
    }
}

static int inflate_raw(const unsigned char *in, size_t inlen, unsigned char *out, size_t cap, size_t *olen)
{
    bs_t b;
    int last = 0;
    /* ZLIB_HDR：PNG 的 IDAT 是 **zlib 流**，前面有 2 字节头（CMF/FLG）。
     * 之前直接从第 0 字节当 deflate 数据读，一上来就失败（got=0）。*/
    if (inlen >= 2u && (in[0] & 0x0Fu) == 8u) {
        unsigned hdr = ((unsigned)in[0] << 8) | in[1];
        if ((hdr % 31u) == 0u) {
            if (in[1] & 0x20u) return -1;   /* 预设字典，不支持 */
            in += 2; inlen -= 2;
        }
    }
    b.in = in; b.len = inlen; b.pos = 0; b.bitbuf = 0; b.bitcnt = 0;
    *olen = 0;
    while (!last) {
        int type;
        last = bs_bit(&b);
        if (last < 0) return -1;
        type = bs_bits(&b, 2);
        if (type < 0) return -1;
        { static unsigned _ib = 0;
          if (_ib < 6u) { _ib++;
              fprintf(stderr, "[infl] last=%d type=%d olen=%u inpos=%u\n",
                      last, type, (unsigned)*olen, (unsigned)b.pos); } }
        if (type == 0) {                       /* stored */
            unsigned n, nn;
            b.bitcnt = 0; b.bitbuf = 0;        /* 对齐到字节 */
            if (b.pos + 4 > b.len) return -1;
            n  = b.in[b.pos] | (b.in[b.pos + 1] << 8);
            nn = b.in[b.pos + 2] | (b.in[b.pos + 3] << 8);
            b.pos += 4;
            if ((n ^ 0xFFFFu) != nn) return -1;
            if (b.pos + n > b.len || *olen + n > cap) return -1;
            memcpy(out + *olen, b.in + b.pos, n);
            b.pos += n; *olen += n;
        } else if (type == 1) {                /* fixed */
            static huff_t lit, dist; static int init = 0;
            if (!init) {
                unsigned char l[288]; int i;
                for (i = 0; i < 144; i++) l[i] = 8;
                for (; i < 256; i++) l[i] = 9;
                for (; i < 280; i++) l[i] = 7;
                for (; i < 288; i++) l[i] = 8;
                huff_build(&lit, l, 288);
                for (i = 0; i < 30; i++) l[i] = 5;
                huff_build(&dist, l, 30);
                init = 1;
            }
            if (inflate_codes(&b, out, cap, olen, &lit, &dist) < 0) return -1;
        } else if (type == 2) {                /* dynamic */
            static const unsigned char ord[19] = {16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15};
            unsigned char lens[320];
            int nlen, ndist, ncode, i;
            huff_t lt, dt, ct;
            nlen  = bs_bits(&b, 5); if (nlen < 0) return -1;
            ndist = bs_bits(&b, 5); if (ndist < 0) return -1;
            ncode = bs_bits(&b, 4); if (ncode < 0) return -1;
            nlen += 257; ndist += 1; ncode += 4;
            if (nlen > 286 || ndist > 30) return -1;
            { static unsigned _dd = 0;
              if (_dd < 6u) { _dd++;
                  fprintf(stderr, "[infl] dyn nlen=%d ndist=%d ncode=%d\n", nlen, ndist, ncode); } }
            memset(lens, 0, sizeof(lens));
            for (i = 0; i < ncode; i++) { int v = bs_bits(&b, 3); if (v < 0) return -1; lens[ord[i]] = (unsigned char)v; }
            if (huff_build(&ct, lens, 19) < 0) return -1;
            { static unsigned _dl = 0;
              if (_dl < 4u) { _dl++;
                  fprintf(stderr, "[infl] 码长表:"); for (i = 0; i < 19; i++) fprintf(stderr, " %d", lens[i]);
                  fprintf(stderr, "\n[infl] count:"); for (i = 0; i < 16; i++) fprintf(stderr, " %d", ct.count[i]);
                  fprintf(stderr, "\n"); } }
            { int n = 0;
              while (n < nlen + ndist) {
                  int sym = huff_dec(&b, &ct);
                  if (sym < 0) { static unsigned _e1 = 0; if (_e1 < 4u) { _e1++;
                                     fprintf(stderr, "[infl] 码长解码失败 n=%d\n", n); } return -1; }
                  if (sym < 16) { lens[n++] = (unsigned char)sym; }
                  else {
                      int rep, val = 0;
                      if (sym == 16) { if (n == 0) return -1; val = lens[n - 1]; rep = 3 + bs_bits(&b, 2); }
                      else if (sym == 17) rep = 3 + bs_bits(&b, 3);
                      else rep = 11 + bs_bits(&b, 7);
                      if (rep < 0 || n + rep > nlen + ndist) {
                          static unsigned _e4 = 0; if (_e4 < 4u) { _e4++;
                              fprintf(stderr, "[infl] rep 越界 sym=%d rep=%d n=%d total=%d\n",
                                      sym, rep, n, nlen + ndist); }
                          return -1; }
                      while (rep--) lens[n++] = (unsigned char)val;
                  } } }
            if (lens[256] == 0) { static unsigned _e2 = 0; if (_e2 < 4u) { _e2++;
                    fprintf(stderr, "[infl] lens[256]==0 n=%d\n", nlen + ndist); } return -1; }
            if (huff_build(&lt, lens, nlen) < 0) { static unsigned _e3 = 0; if (_e3 < 4u) { _e3++;
                    fprintf(stderr, "[infl] 字面树构建失败\n"); } return -1; }
            if (huff_build(&dt, lens + nlen, ndist) < 0) return -1;
            if (inflate_codes(&b, out, cap, olen, &lt, &dt) < 0) return -1;
        } else return -1;
    }
    return 0;
}

static uint32_t be32(const unsigned char *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}
static int paeth(int a, int b, int c)
{
    int p = a + b - c, pa = p > a ? p - a : a - p, pb = p > b ? p - b : b - p, pc = p > c ? p - c : c - p;
    if (pa <= pb && pa <= pc) return a;
    if (pb <= pc) return b;
    return c;
}


/* RGBA8: unpack directly into the beginning of the same buffer. Source
 * starts y+1 bytes ahead of the destination, so read a whole pixel before
 * storing it. memcpy also handles the unaligned starts after filter tags. */
static inline uint32_t rgba_read68(const unsigned char *p)
{
    uint32_t v; memcpy(&v,p,4); return v;
}
static inline uint32_t rgba_add68(uint32_t a,uint32_t b)
{
#if defined(__ARM_FEATURE_SIMD32)
    return __builtin_arm_uadd8(a,b);
#else
    return ((a&0x7f7f7f7fu)+(b&0x7f7f7f7fu)) ^ ((a^b)&0x80808080u);
#endif
}
static inline uint32_t rgba_avg68(uint32_t a,uint32_t b)
{
#if defined(__ARM_FEATURE_SIMD32)
    return __builtin_arm_uhadd8(a,b);
#else
    return (a&b)+(((a^b)>>1)&0x7f7f7f7fu);
#endif
}
static inline uint32_t rgba_paeth68(uint32_t a,uint32_t b,uint32_t c)
{
    /* Flat regions have the same prediction in all four channels. */
    if (a==c) return b;
    if (b==c || a==b) return a;
    return (uint32_t)paeth(a&255,b&255,c&255) |
        ((uint32_t)paeth((a>>8)&255,(b>>8)&255,(c>>8)&255)<<8) |
        ((uint32_t)paeth((a>>16)&255,(b>>16)&255,(c>>16)&255)<<16) |
        ((uint32_t)paeth(a>>24,b>>24,c>>24)<<24);
}
static int rgba_unpack68(unsigned char *raw,int w,int h)
{
    const int stride=w*4;
    for (int y=0;y<h;y++) {
        unsigned char *dst=raw+y*stride;
        const unsigned char *src=dst+y+1;
        const unsigned char *prev=y?dst-stride:NULL;
        uint32_t a=0,c=0;
        int ft=src[-1];
        if (!y && ft==4) ft=1;
        if (!y && ft==2) ft=0;
        if (ft==0) {
            memmove(dst,src,stride);
        } else if (ft==1) {
            for (int x=0;x<stride;x+=4) {
                a=rgba_add68(rgba_read68(src+x),a);
                memcpy(dst+x,&a,4);
            }
        } else if (ft==2) {
            for (int x=0;x<stride;x+=4) {
                a=rgba_add68(rgba_read68(src+x),rgba_read68(prev+x));
                memcpy(dst+x,&a,4);
            }
        } else if (ft==3 || ft==4) {
            for (int x=0;x<stride;x+=4) {
                uint32_t b=prev?rgba_read68(prev+x):0;
                uint32_t pred=ft==3?rgba_avg68(a,b):rgba_paeth68(a,b,c);
                a=rgba_add68(rgba_read68(src+x),pred);
                memcpy(dst+x,&a,4);
                c=b;
            }
        } else return 0;
    }
    return 1;
}


#if defined(__vita__) && defined(MB_VITA)
/* The Chinese patch keeps the stock English captions in CSEL_PART00.
   Render them once at upload; the PC still owns both players' source
   rectangles, animation, fades and colors. The other sheet, CSEL_STYLE00,
   already contains the CN names and all four descriptions in both columns. */
typedef struct {
    unsigned short x,y,width,w,h,offset;
    unsigned int edge;
} Caption81;
#include "selectzh81data.inc"

static unsigned coverage81(const Caption81 *c,int x,int y){
    if((unsigned)x>=c->w || (unsigned)y>=c->h)return 0;
    unsigned i=(unsigned)y*c->w+(unsigned)x;
    unsigned a=strokes81[c->offset+(i>>1)];
    return ((i&1)?(a&15):(a>>4))*17;
}
static void select_text81(const unsigned char *src,size_t len,unsigned char *rgba){
    /* Exact compressed data ID and length of the supplied CN plate.
       A D3DX caller can supply trailing heap padding after IEND. */
    if(len<45110 || be32(src+2747)!=42339 || memcmp(src+2751,"IDAT",4) ||
       be32(src+45094)!=0x658d3b0fu || memcmp(src+45102,"IEND",4))return;
    for(unsigned i=0;i<sizeof(captions81)/sizeof(captions81[0]);i++){
        const Caption81 *c=&captions81[i];
        for(unsigned row=0;row<16;row++)
            memset(rgba+4*((c->y+row)*512+c->x),0,4*c->width);
        int ox=c->x+(c->width-c->w)/2,oy=c->y+(16-c->h)/2;
        for(int y=-1;y<=c->h;y++)for(int x=-1;x<=c->w;x++){
            unsigned ink=coverage81(c,x,y);
            unsigned edge=coverage81(c,x-1,y)+coverage81(c,x+1,y)+
                          coverage81(c,x,y-1)+coverage81(c,x,y+1);
            if(edge>255)edge=255;
            unsigned a=ink+((255-ink)*edge+127)/255;
            if(!a)continue;
            unsigned char *q=rgba+4*((oy+y)*512+ox+x);
            for(unsigned k=0;k<3;k++){
                unsigned color=(c->edge>>(16-8*k))&255;
                q[k]=(unsigned char)((255*ink+color*(a-ink)+a/2)/a);
            }
            q[3]=(unsigned char)a;
        }
    }
}
#endif
/* 返回 1=成功；out 由 malloc 分配（RGBA8，行优先），调用方负责 free */
static int png_decode_impl(const unsigned char *src, size_t len, unsigned char **out, int *ow, int *oh,
                           unsigned char *workspace, size_t available)
{
    static const unsigned char sig[8] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};
    unsigned char *idat = NULL, palette[256 * 3];
    const unsigned char *firstIDAT = NULL;
    size_t idatsz = 0, pos;
    int w = 0, h = 0, depth = 0, ctype = 0, interlace = 0, npal = 0;
    if ((workspace && available<len) || len < 8 || memcmp(src, sig, 8) != 0) return 0;
    pos = 8;
    while (pos + 8 <= len) {
        uint32_t clen = be32(src + pos);
        const unsigned char *type = src + pos + 4;
        const unsigned char *data = src + pos + 8;
        if (len-pos<12 || clen>len-pos-12) break;
        if (!memcmp(type, "IHDR", 4) && clen >= 13) {
            w = (int)be32(data); h = (int)be32(data + 4);
            depth = data[8]; ctype = data[9]; interlace = data[12];
        } else if (!memcmp(type, "PLTE", 4)) {
            npal = (int)(clen / 3); if (npal > 256) npal = 256;
            memcpy(palette, data, (size_t)npal * 3);
        } else if (clen && !memcmp(type, "IDAT", 4)) {
            /* Single-IDAT selector PNGs can inflate from source directly.
               Keep the existing contiguous workspace for split streams. */
            if (!idatsz && !workspace) firstIDAT=data;
            else {
                unsigned char *n = workspace ? workspace+(available-len) : (unsigned char *)realloc(idat, idatsz + clen);
                if (!n) { if(!workspace)free(idat); return 0; }
                if (firstIDAT) { memcpy(n,firstIDAT,idatsz);firstIDAT=NULL; }
                idat = n; memcpy(idat + idatsz, data, clen);
            }
            idatsz += clen;
        } else if (!memcmp(type, "IEND", 4)) break;
        pos += 12 + clen;
    }
    { static unsigned _pc = 0;
      if (_pc < 6u) { _pc++;
          fprintf(stderr, "[pngdbg] w=%d h=%d depth=%d ctype=%d il=%d idat=%u pal=%d\n",
                  w, h, depth, ctype, interlace, (unsigned)idatsz, npal); } }
    if (!idatsz || w <= 0 || h <= 0 || w > 4096 || h > 4096 || depth != 8 || interlace != 0) { if(!workspace)free(idat); return 0; }
    { int ch = (ctype == 0) ? 1 : (ctype == 2) ? 3 : (ctype == 3) ? 1 : (ctype == 4) ? 2 : (ctype == 6) ? 4 : 0;
      size_t rawsz = (size_t)(w * ch + 1) * (size_t)h;
      if(workspace && (ctype!=6 || rawsz>available-len))return 0;
      unsigned char *raw = workspace ? workspace : (unsigned char *)malloc(rawsz);
      /* RGBA rows need only their one-byte filter tags removed. Avoid
         another full image allocation for every portrait and screen. */
      unsigned char *img = ctype==6 ? raw : (unsigned char *)malloc((size_t)w * h * 4u);
      size_t got = 0;
      { static unsigned _st = 0;
        if (_st < 10u) { _st++;
            fprintf(stderr, "[pngstage] ch=%d rawsz=%u raw=%p img=%p\n",
                    ch, (unsigned)rawsz, (void *)raw, (void *)img); } }
      if (!ch || !raw || !img) {
          { static unsigned _mf = 0;
            if (_mf < 6u) { _mf++;
                fprintf(stderr, "[pngdbg] malloc 失败 ch=%d raw=%p img=%p\n", ch, (void *)raw, (void *)img); } }
          if(!workspace)free(idat); if(!workspace)free(raw); if(ctype!=6)free(img); return 0;
      }
      if (inflate_raw(firstIDAT?firstIDAT:idat, idatsz, raw, rawsz, &got) < 0 || got < rawsz) {
          { static unsigned _pf = 0;
            if (_pf < 6u) { _pf++;
                fprintf(stderr, "[pngdbg] inflate 失败 got=%u need=%u\n", (unsigned)got, (unsigned)rawsz); } }
          if(!workspace)free(idat); if(!workspace)free(raw); if(ctype!=6)free(img); return 0;
      }
      if(!workspace)free(idat);
      { static unsigned _d2 = 0;
        if (_d2 < 8u) { _d2++;
            fprintf(stderr, "[pnginfl] got=%u need=%u ch=%d row0ft=%d\n",
                    (unsigned)got, (unsigned)rawsz, ch, (int)raw[0]); } }
      /* 反滤波 */
      if(ctype==6){
          if(!rgba_unpack68(raw,w,h)){if(!workspace)free(raw);return 0;}
#if defined(__vita__) && defined(MB_VITA)
          if(w==512 && h==256)select_text81(src,len,raw);
#endif
          *out=raw;*ow=w;*oh=h;
          return 1;
      }
      { int y, x, bpp = ch;
        size_t stride = (size_t)w * ch;
        for (y = 0; y < h; y++) {
            unsigned char *row = raw + (size_t)y * (stride + 1);
            int ft = row[0];
            unsigned char *cur = row + 1;
            unsigned char *prev = (y > 0) ? raw + (size_t)(y - 1) * (stride + 1) + 1 : NULL;
            if (ft == 0) continue;
            if (ft == 1) {
                for (x = bpp; x < (int)stride; x++) cur[x] += cur[x-bpp];
                continue;
            }
            if (ft == 2) {
                if (prev) for (x = 0; x < (int)stride; x++) cur[x] += prev[x];
                continue;
            }
            for (x = 0; x < (int)stride; x++) {
                int a = (x >= bpp) ? cur[x - bpp] : 0;
                int b = prev ? prev[x] : 0;
                int c = (prev && x >= bpp) ? prev[x - bpp] : 0;
                switch (ft) {
                case 3: cur[x] = (unsigned char)(cur[x] + ((a + b) >> 1)); break;
                case 4: cur[x] = (unsigned char)(cur[x] + paeth(a, b, c)); break;
                default: { static unsigned _bf = 0;
                           if (_bf < 6u) { _bf++;
                               fprintf(stderr, "[pngdbg] 未知滤波类型 %d (row %d)\n", ft, y); } }
                         if(!workspace)free(raw); if(ctype!=6)free(img); return 0;
                }
            }
        }
      }
      /* 转 RGBA */
      { int i, n2 = w * h;
        for (i = 0; i < n2; i++) {
            const unsigned char *p = raw + ((size_t)(i / w) * ((size_t)w * ch + 1)) + 1 + (size_t)(i % w) * ch;
            unsigned char *d = img + (size_t)i * 4u;
            if (ctype == 0)      { d[0] = d[1] = d[2] = p[0]; d[3] = 255; }
            else if (ctype == 2) { d[0] = p[0]; d[1] = p[1]; d[2] = p[2]; d[3] = 255; }
            else if (ctype == 3) { int k = p[0]; if (k >= npal) k = 0;
                                   d[0] = palette[k*3]; d[1] = palette[k*3+1]; d[2] = palette[k*3+2]; d[3] = 255; }
            else if (ctype == 4) { d[0] = d[1] = d[2] = p[0]; d[3] = p[1]; }
            else                 { d[0] = p[0]; d[1] = p[1]; d[2] = p[2]; d[3] = p[3]; }
        }
      }
      free(raw);
      *out = img; *ow = w; *oh = h;
      return 1;
    }
}

/* Low-memory fallback for RGBA8 pictures. The caller owns a page block
 * large enough for all scanlines plus a contiguous IDAT source. */
int mb_png_area52(const unsigned char *src,size_t len,unsigned char *dst,size_t room,int *ow,int *oh){
    unsigned char *pixels=NULL;
    return dst && png_decode_impl(src,len,&pixels,ow,oh,dst,room) && pixels==dst;
}

int png_decode(const unsigned char *src, size_t len, unsigned char **out, int *ow, int *oh)
{
    int r = png_decode_impl(src, len, out, ow, oh,NULL,0);
    { static unsigned _pr = 0;
      if (_pr < 12u) { _pr++;
          fprintf(stderr, "[pngwrap] r=%d src=%p len=%u\n", r, (const void *)src, (unsigned)len); } }
    return r;
}
