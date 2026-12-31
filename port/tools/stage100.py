"""Shorten the stage's busy track loops, retaining the PC transition handlers."""
from hashlib import sha256

def change(block,start,end,digest,repl):
    i=block.index(start)
    j=block.index(end,i)
    if sha256(block[i:j].encode()).hexdigest()!=digest:
        raise ValueError('Unexpected stage lift near '+start)
    return block[:i]+repl+block[j:]

def update100(block,pc):
    if pc==0x4b7d80:
        head="L_004b7da0: ;"
        # 64 signed maxima over five simultaneous effects. Preserve the
        # first winner of a tie, and -1 if none is positive. Process the
        # final column in the lift for its register and flag side effects.
        tail="    g->r[0] = (uint32_t)(RD32(g, 7667388));"
        part=block[block.index(head):block.index(tail,block.index(head))]
        return change(block,head,tail,
            "226b13cd6a381eec9b20b9c98f5c0ab38279d4168f0dd6dfec9d588e93ee6bed",r"""
    for(unsigned col100=0;col100<252;col100+=4){
        int32_t best100=(int32_t)RD32(g,5604872u+col100);
        unsigned win100=best100>0?0u:~0u;
        if(best100<0)best100=0;
        WR32(g,g->r[4]+128u+col100,win100);
        #pragma GCC unroll 4
        for(unsigned j100=1;j100<5;j100++){
            int32_t score100=(int32_t)RD32(g,5604872u+780u*j100+col100);
            if(score100>best100){
                best100=score100;
                WR32(g,g->r[4]+128u+col100,j100);
            }
        }
    }
    g->r[1]=252u;
"""+part)
    if pc==0x4b88b0:
        # The tick update wraps at 32 bits. The guest compares the
        # unsigned 16-bit duration to the signed value of the tick.
        # The next comparison (or the loop increment) replaces flags.
        return change(block,'L_004b891f: ;','    g->r[7] = (uint32_t)(RD8(g, 11 + g->r[2]));',
            '7b0d748024515d4ae228f2821b436a7d7fd34ea974f88ad1571f6249cbecb417',r"""L_004b891f: ;
    {
        unsigned p100=g->r[6],map100=g->r[7];
        unsigned off100=RD32(g,map100+84u+4u*RD8(g,p100-3u));
        g->r[1]=off100;
        if(off100==0xffffffffu)goto L_004b89b0;
        unsigned ticks100=RD32(g,p100+36u)+1u;
        WR32(g,p100+36u,ticks100);
        unsigned frame100=RD8(g,p100-2u);
        unsigned start100=map100+off100;
        unsigned at100=start100+60u+132u*frame100;
        unsigned duration100=RD16(g,at100+6u);
        g->r[5]=start100;g->r[1]=(off100&0xffffff00u)|frame100;
        g->r[7]=ticks100;g->r[3]=duration100;g->r[2]=at100;
        if((int32_t)ticks100<(int32_t)duration100)goto L_004b89b0;
    }
""")
    if pc==0x4b8cd0:
        # A track which has already fired its commands takes the same
        # branch as an empty record. Both checks precede all callbacks.
        check='    op_cmp_sz(g, RD8(g, -1 + g->r[6]), 0x2u, 1);'
        end='    g->r[0] = (uint32_t)(RD8(g, 0 + g->r[6]));'
        b=block[block.index(check):block.index(end,block.index(check))]
        if sha256(b.encode()).hexdigest()!='4a4fbadd85006d760d72a749f218db9dbc52a915b8a8a4de225cdb26182f86ad':
            raise ValueError("Check initialized track branch")
        guard="p42[slot42-first42]<2u"
        assert block.count(guard)==2
        return block.replace(guard,'('+guard+' || p42[slot42-first42+5u]!=0)')
    if pc==0x4b8df0:
        # The existing R91 guard checks the original event body. A
        # negative empty slot is ignored. Skip axis tests *only* if
        # false. Let the PC perform every deletion or frame change and
        # look up the new frame on re-entry. Keep the last occupied slot
        # in the original code for its output registers.
        a=block.index('    if(g->r[6]<7u){',block.index('L_004b8e65: ;'))
        b=block.index('    g->r[1] = (uint32_t)(RD8(g, 2 + g->r[0]));',a)
        return block[:a]+r"""    {
        unsigned frame100=RD8(g,g->r[0]+2u);
        const uint8_t *slots100=X86PTR(g,g->r[7]+160u+132u*frame100,16u);
        if(slots100){
            unsigned i100=g->r[6];
            for(;i100<8;i100++){
                int16_t event100;
                __builtin_memcpy(&event100,slots100+i100*2u,2u);
                if(event100==-1)continue;
                if(i100==7 || event100<0)break;
                unsigned at100=g->r[3]+52u*(unsigned)event100;
                const uint8_t *test100=X86PTR(g,at100,20u);
                uint16_t type100;
                if(!test100)break;
                __builtin_memcpy(&type100,test100,2);
                if(type100!=1)continue;
                unsigned axis100,dir100;
                int32_t limit100;
                __builtin_memcpy(&axis100,test100+12,4);
                __builtin_memcpy(&dir100,test100+16,4);
                if(axis100>1 || dir100>1)continue;
                __builtin_memcpy(&limit100,test100+8,4);
                int32_t pos100=(int32_t)RD32(g,g->r[0]+16u+4u*axis100);
                if(dir100?pos100<limit100:pos100>limit100)break;
            }
            g->r[6]=i100;
            if(i100==8){
                /* Slot 7 was empty. Restore its final MOVSX and IMUL. */
                g->r[1]=0xffffffffu;g->r[2]=frame100*33u;
                goto L_004b8f5f;
            }
        }
    }
"""+block[b:]
    return block

def sweep108(block,pc):
    """Use only 004B88B0's proven empty suffix in this 004B9540 call."""
    def once(a,b):
        nonlocal block
        if block.count(a)!=1:
            raise ValueError("Review stage sweep in %08X: %s"%(pc,a))
        block=block.replace(a,b)
    if pc==0x4b9540:
        # Register after the PC's pause/static checks, before its first
        # update. Tear down before any subsequent tick or direct draw.
        once("    g_x86_insn = 0x004B9566u;", """    { extern void mb_stage_open108(X86Guest *); mb_stage_open108(g); }
    g_x86_insn = 0x004B9566u;""")
        end='x86_call(g, 0x004b8f80); }'
        once(end,end+'\n    { extern void mb_stage_close108(void); mb_stage_close108(); }')
    if pc==0x4b88b0:
        # The existing sparse walk leaves the last record to the lifted
        # instruction, so explicitly check that one too.
        start='if(p42 && p42[slot42-first42]<1u){'
        once(start,start+'\n                unsigned empty108=slot42;')
        end='g->r[6]=slot42+4u;g->r[7]=RD32(g,0x750830u);'
        once(end,"""if(slot42==end42-44u && !p42[slot42-first42]){
                    extern void mb_stage_tail108(X86Guest *,unsigned,unsigned);
                    mb_stage_tail108(g,_sp0,empty108);
                }
                """+end)
    if pc in (0x4b8cd0,0x4b8df0):
        # Preserve the very last iteration's writes even in the empty
        # suffix. Keep the normal slow path if the caller was not 4B9540.
        start='uint32_t _sp0 = g->r[4]; (void)_sp0;'
        once(start,start+"""
    extern unsigned mb_stage_end108(X86Guest *,unsigned);
    unsigned until108=mb_stage_end108(g,_sp0);
    if(until108>0x766000u-44u)until108=0x766000u-44u;""")
        once('while(slot42<=end42-9u*44u){','while(slot42+8u*44u<=until108){')
        once('while(slot42<end42-44u &&','while(slot42<until108 &&')
        once('slot42+=44u;','slot42+=44u;\n                if(slot42>=until108)slot42=end42-44u;')
        if pc==0x4b8cd0:
            # Commands are eight signed indexes. The next real event
            # reloads EAX/EDX and CMP, and every loop back edge reloads
            # ECX from the stack. Preserve the last iteration, and check
            # the current frame again after any event callback.
            mark='L_004b8d64: ;\n    g->r[0] = (uint32_t)(RD8(g, 1 + g->r[6]));'
            once(mark,mark+"""
    if(g->r[5]<7u){
        const uint8_t *events108=X86PTR(g,g->r[3]+176u+132u*g->r[0],16u);
        if(events108){
            unsigned i108=g->r[5];
            for(;i108<7u;i108++){
                uint16_t event108;
                __builtin_memcpy(&event108,events108+2u*i108,2u);
                if(event108!=0xffffu)break;
            }
            g->r[5]=i108;
        }
    }""")
            for site in (0x4b8db0,0x4b8dbb):
                insn='g_x86_insn = 0x%08Xu;'%site
                once(insn,"""{ extern void mb_stage_close108(void); mb_stage_close108(); }
    until108=0x766000u-44u;
    """+insn)
    return block
