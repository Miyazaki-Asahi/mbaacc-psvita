/* HLECRT2: host replacement for the translated sscanf wrapper. */
#include "x86rt.h"
#include <stdio.h>

/* 0x4E0CC5 = sscanf(buf, fmt, ...) -> 0x4E0C5D (_input engine).
 * Same class of unreliability as vsprintf's engine: the translated
 * formatter can make 0x44A420's parse loop run forever.
 * Host implementation supporting %d, %s and decimal %f. */
void f_004E0CC5_enter(X86Guest *g, uint32_t at)
{
    uint32_t buf = RD32(g, g->r[4] + 4);
    uint32_t fmt = RD32(g, g->r[4] + 8);
    uint32_t ap  = g->r[4] + 12;      /* varargs start */
    uint32_t cp = buf, fp = fmt;
    int n = 0, ai = 0;
    (void)at;
    { static unsigned _n = 0; if (_n < 5) { _n++;
        fprintf(stderr, "[sscanf] buf=0x%08X fmt=", buf);
        if (fmt) { int _k; for (_k = 0; _k < 24; _k++) { char _c = (char)RD8(g, fmt + (uint32_t)_k); if (!_c) break; fputc(_c, stderr); } }
        fputc(10, stderr); } }
    if (!buf || !fmt) { g->r[0] = 0; g->r[4] += 4; return; }
    while (n < 16) {
        char c = (char)RD8(g, fp);
        if (!c) break;
        fp++;
        if (c == ' ' || c == 9) { while (RD8(g, cp) == 32u || RD8(g, cp) == 9u) cp++; continue; }
        if (c != '%') { if ((char)RD8(g, cp) != c) break; cp++; continue; }
        c = (char)RD8(g, fp); if (!c) break; fp++;
        if (c == '%') { if ((char)RD8(g, cp) != '%') break; cp++; continue; }
        /* FW at 004C521B uses %d followed by five %02d fields. A failed
           second conversion makes the guest alternate with ST_FACE00_00
           every tick. Field width includes the sign but not whitespace. */
        uint32_t left = UINT32_MAX;
        if (c >= '0' && c <= '9') {
            left = 0;
            do {
                unsigned digit = (unsigned)(c - '0');
                if (left > (UINT32_MAX - digit) / 10u) goto done;
                left = left * 10u + digit;
                c = (char)RD8(g, fp++);
            } while (c >= '0' && c <= '9');
            if (!left || c != 'd') break;
        }
        if (c == 'd') {
            int neg = 0, got = 0; uint32_t v = 0;
            uint32_t outp = RD32(g, ap + (uint32_t)ai * 4u); ai++;
            while (RD8(g, cp) == 32u || RD8(g, cp) == 9u) cp++;
            if ((char)RD8(g, cp) == '-') { neg = 1; cp++; left--; }
            else if ((char)RD8(g, cp) == '+') { cp++; left--; }
            while (left--) {
                char d = (char)RD8(g, cp);
                if (d < '0' || d > '9') break;
                v = v * 10u + (uint32_t)(d - '0'); cp++; got = 1;
            }
            if (!got) break;
            if (outp) WR32(g, outp, neg ? (0u - v) : v);
            n++;
        } else if (c == 'f') {
            /* XR at 004C6018 supplies seconds for the staff roll (56.0,
               70.0 or 75.0). Do not default all routes to the same time. */
            uint32_t outp = RD32(g, ap + (uint32_t)ai * 4u); ai++;
            while (RD8(g, cp) == 32u || RD8(g, cp) == 9u) cp++;
            int neg = RD8(g,cp) == '-';
            if (neg || RD8(g,cp) == '+') cp++;
            int digits = 0, fraction = 0;
            double value = 0.0, scale = 1.0;
            for (unsigned j = 0; j < 24; j++) {
                unsigned d = RD8(g,cp);
                if (d == '.' && !fraction) { fraction = 1; cp++; continue; }
                if (d < '0' || d > '9') break;
                if (fraction) scale *= 10.0;
                value = value * 10.0 + (d-'0');
                digits++; cp++;
            }
            if (!digits) break;
            union { float f; uint32_t bits; } v;
            v.f = (float)((neg ? -value : value) / scale);
            if (outp) WR32(g, outp, v.bits);
            n++;
        } else if (c == 's') {
            uint32_t outp = RD32(g, ap + (uint32_t)ai * 4u); ai++;
            uint32_t o = outp; int got = 0;
            while (RD8(g, cp) == 32u || RD8(g, cp) == 9u) cp++;
            for (;;) {
                char d = (char)RD8(g, cp);
                if (!d || d == 32 || (d >= 9 && d <= 13)) break; /* %s ends before CRLF in story files. */
                if (outp) { WR8(g, o, (unsigned char)d); o++; }
                cp++; got = 1;
            }
            if (!got) break;
            if (outp) WR8(g, o, 0);
            n++;
        } else break;
    }
done:
    g->r[0] = (uint32_t)n;
    g->r[4] += 4;   /* ret: pop return address only */
}

void f_004E0CC5(X86Guest *g) { f_004E0CC5_enter(g, 0x004E0CC5u); }
