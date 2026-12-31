"""Specialize common battle geometry and the two layer walks on the Vita.

The standard entries stay in the lifted object for alternate addresses.
For the primary fast paths, check the R100 lift before binding any code.
"""
from hashlib import sha256
HASHES={
    0x416110:'252f073dedb5a812e9dff885d13fcd8081730b27b50ddccd9af7620fddfca67e',
    0x4c0ab0:'0ec631182bdb114bcc6156f070c67c9468d21ab82df1b29be54c51d4af96a4ae',
    0x406ae0:'02298d2287356e2ecd73aa3c7d77756aa42a6da41965b8b049cddfe290c72065',
    0x4c02b0:'40042986b7fe17da63169cebae128bed5a57f47f568c21981ee2d446daa7d123',
    0x4c0380:'220a743103a49c1fae0dd789f3436126922dc5478420f77b251ef2447f82cdb7',
    0x4162b0:'6877ad62c17d4b0263386639ff8b176900ae657d711a9ac1c8e8fd97d9033086',
}
HEADER=r'''

static inline void put101(uint8_t *p,unsigned value){__builtin_memcpy(p,&value,4);}
static inline unsigned get101(const uint8_t *p){
    unsigned x;__builtin_memcpy(&x,p,4);return x;
}
/* The fast frame cannot intersect the primary vtable watchpoint or
   another operand. Alternate layouts still use the original accessors. */
static inline int frame101(unsigned sp,unsigned end){
    return sp>=0x10000u && sp<0x03d00000u && sp+332u<end;
}
'''
# Read link and type together when the head is word aligned. Ignore the
# unused three bytes after each type and keep the stock fallback for a
# misaligned base, non-linear links and the last incomplete group.
SCAN=r'''
#if defined(__thumb2__) && defined(__vita__)
                    if(!((uintptr_t)r84&3u)){
#if defined(__ARM_NEON)
                        /* 16 consecutive headers. VLD4 also fetches the unused
                         * payload, so require all 256 bytes inside this walk.
                         * Never advance over a live tag or an unexpected link. */
                        static const uint32_t first108[6]={32,48,32,32,255,255};
                        for(;off43+272u<=limit86;off43+=256u,r84+=256u){
                            /* D-register operations keep the same code testable
                             * on the desktop ARM decoder as on Cortex-A9. */
                            const uint8_t *cursor108=r84;
                            unsigned bad108;
                            __asm__(
                                "vld1.32 {d16,d17,d18},[%[first]]\n\t"
                                "vdup.32 d19,%[base]\n\t"
                                "vadd.i32 d16,d16,d19\n\t"
                                "vorr d20,d18,d18\n\t"
                                "veor d18,d18,d18\n\t"
                                "veor d19,d19,d19\n\t"
                                ".rept 4\n\t"
                                "vld4.32 {d0,d1,d2,d3},[%[cur]]!\n\t"
                                "vld4.32 {d4,d5,d6,d7},[%[cur]]!\n\t"
                                "veor d0,d0,d16\n\t"
                                "vadd.i32 d16,d16,d17\n\t"
                                "vorr d19,d19,d1\n\t"
                                "vorr d18,d18,d0\n\t"
                                "veor d4,d4,d16\n\t"
                                "vadd.i32 d16,d16,d17\n\t"
                                "vorr d19,d19,d5\n\t"
                                "vorr d18,d18,d4\n\t"
                                ".endr\n\t"
                                "vand d19,d19,d20\n\t"
                                "vorr d18,d18,d19\n\t"
                                "vpmax.u32 d18,d18,d18\n\t"
                                "vmov.32 %[bad],d18[0]"
                                : [bad] "=r"(bad108), [cur] "+&r"(cursor108)
                                : [base] "r"(p42), [first] "r"(first108),
                                  "m"(*(const uint8_t (*)[256])r84),"m"(first108)
                                : "d0","d1","d2","d3","d4","d5","d6","d7",
                                  "d16","d17","d18","d19","d20");
                            if(bad108)break;
                            p42+=256u;
                        }
#else
                        for(;off43+264u<=limit86;off43+=256u,r84+=256u){
                            /* Thumb-2 LDRD accepts 4-byte aligned pairs.
                             * Compare each link before reducing it. A hole
                             * or a live command stops at the scalar tail. */
                            unsigned mismatch=0,types=0,link,tag;
                            __asm__(
                                ".irp off,0,16,32,48,64,80,96,112,128,144,160,176,192,208,224,240\n\t"
                                "ldrd %[ptr],%[kind],[%[row],#\\off]\n\t"
                                "orr.w %[kinds],%[kinds],%[kind]\n\t"
                                "sub.w %[ptr],%[ptr],%[base]\n\t"
                                "eor.w %[ptr],%[ptr],#(32+\\off)\n\t"
                                "orr.w %[bad],%[bad],%[ptr]\n\t"
                                ".endr\n\t"
                                : [ptr] "=&r"(link),[kind] "=&r"(tag),
                                  [bad] "+&r"(mismatch),[kinds] "+&r"(types)
                                : [row] "r"(r84),[base] "r"(p42),
                                  "m"(*(const uint8_t (*)[248])r84));
                            if(mismatch|(types&255u))break;
                            p42+=256u;
                        }
#endif
                    }else
#endif
'''
# The original x87 pushes and pops keep one Z operand alive throughout.
# The last y-copy remains in the old scratch slot. Integer arithmetic wraps
# at 32 bits before conversion, and the last ADD still provides the flags.
GEOMETRY=r'''
    {
        unsigned sp=g->r[4],rect=g->r[3]+48u;
        /* Stage sheets and actor rows commonly live in the high bank.
         * Resolve the whole row once, with no calls while the span is live. */
        const uint8_t *r=X86PTR(g,rect,16u);
        if(frame101(sp,end86) && r && rect<=0xfffffff0u &&
           (rect+16u<=sp-24u || rect>=sp+104u)){
            uint8_t *p=low86+sp;
            unsigned x=get101(r),y=get101(r+4);
            unsigned w=get101(r+8)-x+1u,h=get101(r+12)-y+1u;
            unsigned left=x-128u,top=y-224u,right=left+w,bottom=h;
            op_add_sz(g,&bottom,top,4);
            put101(p+16,bottom);put101(p+28,w);
            put101(p+36,left);put101(p+52,h);
            float x0=(float)(int32_t)left,x1=(float)(int32_t)right;
            float y0=(float)(int32_t)top,y1=(float)(int32_t)bottom,z=(float)ST(0);
            save90(p+56,x0);save90(p+60,y0);save90(p+64,z);
            save90(p+68,x1);save90(p+72,y0);save90(p+76,z);
            save90(p+80,x0);save90(p+84,y1);save90(p+88,z);
            save90(p+92,x1);save90(p+96,y1);save90(p+100,z);
            ST(7)=(long double)y1;x87_pop(g);
            put101(p-4,4u);put101(p-8,sp+104u);
            put101(p-12,12u);put101(p-16,sp+56u);
            put101(p-20,32u);put101(p-24,sp+200u);
            g->r[0]=sp+104u;g->r[1]=sp+56u;g->r[2]=sp+200u;
            g->r[4]=sp-24u;g->r[6]=left;g->r[7]=top;
            goto transform101;
        }
    }
'''
# Keep the float stores between the two quarter-texel operations. Folding
# them together changes the border of rotated cells on non-power-of-two pages.
UV=r'''
    {
        unsigned sp=g->r[4],wh=g->r[0]+56u;
        const uint8_t *step101=X86PTR(g,wh,8u);
        if(frame101(sp,end86) && step101 && wh<=0xfffffff8u &&
           (wh+8u<=sp+16u || wh>=sp+328u)){
            uint8_t *p=low86+sp;
            float du=load90(step101),dv=load90(step101+4);
            float u0=(float)((long double)du*0.25L),v0=(float)((long double)dv*0.25L);
            float uw=(float)((long double)(int32_t)get101(p+28)*du-u0);
            long double height101=(long double)(int32_t)get101(p+52)*dv-v0;
            float vh=(float)height101;
            float u1=(float)((long double)uw+u0),v1=(float)((long double)v0+vh);
            save90(p+16,v0);save90(p+20,v1);save90(p+28,u1);
            save90(p+32,u0);save90(p+36,du);
            save90(p+224,u0);save90(p+228,v0);save90(p+256,u1);save90(p+260,v0);
            save90(p+288,u0);save90(p+292,v1);save90(p+320,u1);save90(p+324,v1);
            ST(7)=(long double)v1;ST(6)=height101;ST(5)=(long double)u1;
            goto shaded101;
        }
    }
'''
# The hot allocator reuses an existing cell. Both flat and indirect pools
# are valid; preserve growth, malloc failure and alternate guest addresses.
ALLOC=r'''
    {
        unsigned pool=g->r[6],obj=g->r[0],used=g->r[1];
        if(pool<0x03d00000u && pool+24u<end86 && obj<0xfffffff0u &&
           obj+12u<end86 && used<get101(low86+obj+12u)){
            uint8_t *p=low86+pool;
            const uint8_t *list=low86+obj;
            unsigned data=get101(list+4),cell;
            if(get101(list))cell=RD32(g,data+used*4u);
            else cell=data+used*get101(list+8);
            put101(p+16,get101(p+16)+1u);
            op_add_sz(g,&used,1u,4);
            put101(p+24,used);
            g->r[0]=cell;
            g->r[7]=RD32(g,g->r[4]);
            g->r[6]=RD32(g,g->r[4]+4u);
            g->r[4]+=12u;
            return;
        }
    }
'''
# A standard affine transform supplies four exact +1.0 W words. Its
# reciprocal code only changes AX, flags and the four popped x87 slots.
# Retain every divide and zero/NaN rule for any other projective quad.
UNIT104=r'''
    {
        unsigned v104=g->r[1];
        if(v104<0xffffff80u && v104+116u<end86){
            const uint8_t *p=low86+v104;
            if(get101(p+20)==0x3f800000u && get101(p+52)==0x3f800000u &&
               get101(p+84)==0x3f800000u && get101(p+116)==0x3f800000u){
                ST(4)=0.0L;ST(5)=0.0L;ST(6)=1.0L;ST(7)=1.0L;
                x87_cc(g,1.0L,1.0L);x87_fnstsw(g);
                op_test_sz(g,(uint8_t)(g->r[0]>>8),0x44u,1);
                g->r[4]+=4u;
                return;
            }
        }
    }
'''
# The quad header writes use a single range check. Keep the exact order
# (including the two spills), the original REP/MOVS and device dispatch.
HEADER104=r'''
    {
        unsigned v104=g->r[0],sp=g->r[4];
        if(end86>7792582u && v104<=0x03cfff60u && v104+145u<end86 &&
           sp>=0x10008u && sp<0x03d00000u && sp<end86){
            uint8_t *p=low86+v104;
            uint8_t a=low86[5655298],b=low86[5653631];
            put101(p+4,1);put101(p,0);p[140]=a;
            uint16_t x,y;
            __builtin_memcpy(&x,low86+7792580,2);
            p[141]=b;
            __builtin_memcpy(&y,low86+7763088,2);
            __builtin_memcpy(p+142,&x,2);put101(low86+sp-4,g->r[6]);
            __builtin_memcpy(p+144,&y,2);put101(p+136,0);
            put101(low86+sp-8,g->r[7]);
            g->r[4]=sp-8;g->r[2]=(g->r[2]&0xffff0000u)|y;
            goto copy104;
        }
    }
'''
def bind(block,pc):
    if pc not in HASHES:return block
    if sha256(block.encode()).hexdigest()!=HASHES[pc]:
        raise ValueError('Check R101 draw lift at %08X'%pc)
    def insert(at,data):
        nonlocal block
        assert block.count(at)==1,at
        pos=block.index(at)
        block=block[:pos]+data+block[pos:]
    if pc==0x4c0ab0:
        insert('    x87_push(g, 0.0L);',UNIT104)
    elif pc==0x416110:
        insert('    g->r[1] = (g->r[1] & ~0xFFu) | (uint32_t)((uint8_t)(RD8(g, 5655298)));',HEADER104)
        insert('    g->r[7] = (uint32_t)(8 + g->r[0]);','copy104: ;\n')
    elif pc==0x406ae0:
        insert('    g->r[1] = (uint32_t)(RD32(g, 48 + g->r[3]));',GEOMETRY)
        insert('    g_x86_insn = 0x00406CABu;', 'transform101: ;\n')
        insert('    x87_push(g, (long double)rd_f32(g, 56 + g->r[0]));\n    x87_push(g, ((long double)0x1.0000000000000p-2));',UV)
        insert('    op_cmp_sz(g, RD32(g, 44 + g->r[3]), 0x8u, 4);','shaded101: ;\n')
    elif pc==0x4162b0:
        insert('    op_cmp_sz(g, g->r[1], RD32(g, 12 + g->r[0]), 4);',ALLOC)
    else:
        insert('                    for(;off43+264u<=limit86;off43+=256u,r84+=256u){',SCAN)
    return block
