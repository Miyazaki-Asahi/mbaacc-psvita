"""Bind repetitive, fixed sprite calls only at audited primary entry sites.
The guest still executes its own call setup, vertex writes and return.
"""
import re

# Grouped by the translated caller, with the expected site and exact target.
sites = {
 0x406ae0: {0x406cb7:0x4c0ab0,0x406cbc:0x4062f0,0x406cff:0x406750,
            0x406f01:0x4be950,0x406f07:0x4bea20},
 0x415580: {0x41564d:0x4164c0},
 0x415a00: {0x415a30:0x4162b0,0x415b28:0x415f50,0x415b56:0x4163b0,0x415b88:0x4c0220},
 0x416110: {0x416123:0x4162b0,0x41619a:0x4c0220},
 0x4164c0: {0x4164cf:0x4162b0,0x416528:0x415ef0,0x416541:0x4163b0,0x41657e:0x4c0220},
 0x4be090: {0x4be0b4:0x4bdf50},
 0x4c0380: {0x4c03d6:0x4c1b30,0x4c03e9:0x4be090,0x4c0480:0x4be090,0x4c04a1:0x4be090},
}
# Device entries are indirect. Never assume the bound target from the caller.
devices={0x4c0220,0x4c02b0,0x4be290,0x4c0690,0x4c0770}

def declarations():
    targets=sorted(set(t for pairs in sites.values() for t in pairs.values()))
    return '\n'.join([f'extern void mb_draw100_{t:x}(X86Guest *);' for t in targets]+
            [f'extern void mb_draw106_{t:x}(X86Guest *);' for t in sorted({v for sites in sites106.values() for v in sites.values()})]+
            ['extern void mb_device100(X86Guest *,uint32_t);'])

def bind(block,pc):
    for site,target in sites.get(pc,{}).items():
        # Require both the instruction tag and the saved call-site marker.
        pattern=(rf'(g_x86_insn = 0x{site:08X}u;\s*\{{[^\n]*?ESP_REC\(0x{site:08X}u, g->r\[4\]\); )'
                 rf'x86_call\(g, 0x{target:08x}\);')
        block,n=re.subn(pattern,rf'\g<1>mb_draw100_{target:x}(g);',block)
        if n!=1:raise ValueError(f'Inspect draw site {site:08x} before binding')
    if pc in devices:
        assert 'x86_call(g, _ct);' in block
        block=block.replace('x86_call(g, _ct);','mb_device100(g, _ct);')
    return block

# Additional fixed call sites. Run after fast101's source checks.
# Alternate entries and all indirect device calls stay untouched.
sites106 = {
    0x406ae0: {0x406cab:0x4de55a,0x406efa:0x416110},
    0x415a00: {0x415b1d:0x4de55a},
    0x4be290: {0x4be2d2:0x4c0690,0x4be2ea:0x4c0770,0x4be375:0x4bead0},
    0x4c0380: {0x4c03df:0x4be290,0x4c0476:0x4be290,0x4c0497:0x4be290,0x4c04ab:0x4be290},
    0x4b88b0: {0x4b899f:0x4b6d10},
    0x4b8df0: {0x4b8f4e:0x4b6d10},
}
def bind106(block,pc):
    for site,target in sites106.get(pc,{}).items():
        pattern=(rf'(g_x86_insn = 0x{site:08X}u;\s*\{{[^\n]*?ESP_REC\(0x{site:08X}u, g->r\[4\]\); )'
                 rf'x86_call\(g, 0x{target:08x}\);')
        block,n=re.subn(pattern,rf'\g<1>mb_draw106_{target:x}(g);',block)
        if n!=1: raise ValueError(f'Verify direct battle site {site:08x}')
    return block
