#ifndef MBA_PSVMEM_H
#define MBA_PSVMEM_H
/* 64 MiB primary segment.  Reserve its top 12 MiB for guest stack,
 * fake COM objects, vtables and TLS.  The second segment is disjoint. */
#define MB_HEAP_FENCE 0x03400000u
#define MB_PRIMARY_END 0x04000000u
#define MB_STACK_TOP 0x03B00000u
static inline unsigned char *mb_span(X86Guest *g, uint32_t va, uint64_t n)
{
    if (!g || !va || !n) return NULL;
    if (g->mem && n <= g->mem_size && va >= g->mem_base &&
        va - g->mem_base <= g->mem_size - n)
        return g->mem + (va - g->mem_base);
    if (g->mem_hi && n <= g->mem_hi_size && va >= g->mem_hi_base &&
        va - g->mem_hi_base <= g->mem_hi_size - n)
        return g->mem_hi + (va - g->mem_hi_base);
    return NULL;
}
#endif
