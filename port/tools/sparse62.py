"""Accelerate empty runs in the 1000-slot battle effects pool.

Operate on a build copy. Each probe follows a real zero-byte test and stops
*before* the next live slot. A callback may insert or delete any slot, so
nothing is retained between runs. The original tail executes for the final
empty element, including its flag calculations, spills and back edge.
"""
from hashlib import sha256

# Head, empty branch target, index register, byte displacement, loop form.
# Form 0 has a single pointer, 3 and 7 have r[3] or r[7] counting down.
# Negative forms maintain the parallel character cursor and any spills.
LOOPS = (
    (0x453964, 0x453998, 6, 0x108, 3),
    (0x4539c6, 0x4539e5, 6, 0x026, 7),
    (0x453a16, 0x453a49, 6, 0x026, 7),
    (0x453b46, 0x453b69, 6, 0x026, 0),
    (0x453b92, 0x453d45, 5, 0x009, 0),
    (0x453d60, 0x453f10, 5, 0x2f5, 0),
    (0x453f40, 0x453f51, 6, 0x004, 0),
    (0x453f80, 0x453fcb, 5, 0x17a, 0),
    (0x453fe0, 0x454028, 7, 0x2cc, 0),
    (0x454058, 0x454079, 6, 0x004, 0),
    (0x454096, 0x4540aa, 6, 0x004, 0),
    (0x462b6e, 0x462be7, 3, 0x000,-1),
    (0x46d120, 0x46d1cf, 6, 0x2cc, 0),
    (0x46d2c0, 0x46d391, 6, 0x2cc,-2),
    (0x46e882, 0x46e9c0, 7, 0x000,-3),
    (0x46f1e9, 0x46f281, 6, 0x004,-4),
    (0x46f3b0, 0x46f448, 6, 0x004,-4),
)

def _span(data, head, tail):
    # Fingerprint both sides of each empty branch, including any prefix
    # repeated before the head by the back edge. The active path is unchanged.
    key = ('L_%08x: ;' % head).encode()
    start = data.index(key)
    end = data.index(('    if (cc_e(g)) goto L_%08x;' % tail).encode(), start)
    right = data.index(b'\n', end)
    loop = data.index(('L_%08x: ;' % tail).encode(), right)
    stop = data.index(b'\n', data.index(b'    if (cc_', loop))
    back = data[loop:stop].rsplit(b'goto ', 1)[1][:-1] + b': ;'
    initial = data.rindex(back, 0, end)
    if not (initial <= start and end - initial < 480 and stop - loop < 1500):
        raise ValueError('Unknown loop shape at %08X' % head)
    return end, right, data[initial:right] + data[loop:stop]


_HELPER = b"""
/* R62. Skip only subsequent zero status bytes. Prefetch inside the live
   low-memory allocation, never across one of the guest memory boundaries. */
static __attribute__((noinline)) uint32_t mb_empty_fx62(X86Guest *g, uint32_t d)
{
    const uint32_t off=0x67bde8u-g->mem_base, bytes=1000u*828u;
    if (d>=bytes-828u || d%828u || g->mem_size<bytes ||
        off>g->mem_size-bytes) return 0;
    const uint8_t *fx=g->mem+off;
    uint32_t pos=d+828u;
    while (pos<bytes-6u*828u && !fx[pos]) {
        __builtin_prefetch(fx+pos+6u*828u,0,1);
        pos+=828u;
    }
    while (pos<bytes && !fx[pos]) pos+=828u;
    return pos-d-828u;
}

/* The stack counters updated during a collision traversal must not touch
   the pool, a watchpoint, or a split/unmapped part of the guest stack. */
static inline int mb_fx_stack62(X86Guest *g)
{
    uint32_t sp=g->r[4];
    return g->mem_size>=240u && sp-g->mem_base<=g->mem_size-240u &&
           (sp<0x67bde8u-240u || sp>=0x746048u) &&
           (sp<0x03D00200u-240u || sp>0x03D00200u);
}
"""


def _empty_branch(tail, reg, disp, form):
    cursor = 'g->r[%d]' % reg
    guard = '1'
    advance = f'{cursor}+=skip62;'
    if form > 0:
        count = 'g->r[%d]' % form
        guard = f'{count}<=1000u && {count}*828u+d62==1000u*828u'
        advance += f' {count}-=skip62/828u;'
    elif form == -1:
        guard = 'g->r[1]==1000u && g->r[7]<1000u && g->r[7]*828u==d62'
        advance += ' g->r[7]+=skip62/828u; g->r[5]+=0xafcu*(skip62/828u);'
    elif form == -2:
        # Tail overwrites [esp+56] with the next pointer before branching.
        guard = 'mb_fx_stack62(g)'
    elif form == -3:
        guard = ('mb_fx_stack62(g) && RD32(g,g->r[4]+20)==1000u && '
                 'RD32(g,g->r[4]+36)==g->r[7] && RD32(g,g->r[4]+28)==d62/828u')
        advance = ('WR32(g,g->r[4]+28,(d62+skip62)/828u); '
                   'WR32(g,g->r[4]+36,g->r[7]+skip62); '
                   'g->r[5]+=0xafcu*(skip62/828u);')
    elif form == -4:
        guard = 'mb_fx_stack62(g) && RD32(g,g->r[4]+20)==d62/828u'
        advance += ' WR32(g,g->r[4]+20,(d62+skip62)/828u); g->r[5]+=0xafcu*(skip62/828u);'
    elif form != 0:
        raise ValueError(form)
    return f"""    if (cc_e(g)) {{
        uint32_t d62={cursor}-0x{0x67bde8+disp:x}u;
        if ({guard}) {{
            uint32_t skip62=mb_empty_fx62(g,d62);
            if (skip62) {{ {advance} }}
        }}
        goto L_{tail:08x};
    }}""".encode()


def _tick108(data):
    # 46DFD0 ends in a five-slot unrolled update. Empty groups only advance
    # EAX. The next CMP overwrites flags and the last group always runs.
    head = b'L_0046e130: ;'
    back = b'    if (cc_l(g)) goto L_0046e130;'
    start = data.index(b'L_0046e12a: ;')
    stop = data.index(back, start) + len(back)
    if sha256(data[start:stop]).hexdigest() != '66649e4cf599d4e6df5311a6e0afd32afca8aa9a0cbee7a44266c84064f03243':
        raise ValueError('FX tick loop changed: recheck the R108 empty-group skip')
    return data.replace(head, head + b"""
#if defined(__vita__) && defined(__arm__)
    {
        const uint32_t off108=0x67bde8u-g->mem_base, bytes108=1000u*828u;
        uint32_t d108=g->r[0]-0x67bf8cu;
        if (!(uint8_t)g->r[3] && d108<bytes108-4140u && d108%4140u==0 &&
            g->mem && g->mem_size>=bytes108 && off108<=g->mem_size-bytes108) {
            const uint8_t *fx108=g->mem+off108;
            while (d108<bytes108-4140u &&
                   !(fx108[d108] | fx108[d108+828u] | fx108[d108+1656u] |
                     fx108[d108+2484u] | fx108[d108+3312u]))
                d108+=4140u;
            g->r[0]=0x67bf8cu+d108;
        }
    }
#endif""", 1)


def accelerate(data):
    if b'void f_00453940_enter(' not in data or b'mb_empty_fx62(' in data:
        return data
    spans = [_span(data, a, b) for a, b, *_ in LOOPS]
    tag = sha256(b''.join(span[2] for span in spans)).hexdigest()
    if tag != '76983c20c495aaa1232b93e9ea35ce529807f255a642266944e63df0fee174f6':
        raise ValueError('FX scanner changed: check the port before applying R62')
    parts, previous = [], 0
    for (start, end, _), (_, *spec) in zip(spans, LOOPS):
        parts.extend((data[previous:start], _empty_branch(*spec)))
        previous = end
    parts.append(data[previous:])
    return _tick108(b''.join(parts)).replace(b'#include "x86rt.h"', b'#include "x86rt.h"\n'+_HELPER, 1)
