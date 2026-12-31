/* R73 REPLAY COMPATIBILITY ONLY. All new matches use the loaded AACC
 * tables. Neither an alternate presentation nor story branch changes
 * attack, guard, life, or meter. For a tagged old recording keep the
 * single-chain type 0 data. Do not retag actors or boss types 8/9.
 * 004496C0 reads the type records at startup. 00426590 reads the life
 * cap at 00426705 before 0041C870 spawns each fighter. The same entry
 * runs on a rematch and on playback. */
extern int mb_replay_rules74(void);
static struct {
    unsigned mode,seed,life,exguard,hold,cost,ratios[4];
} rules73;

static void reset_rules73(X86Guest *g){
    if(!rules73.mode)return;
    WR32(g,0x55ded8,rules73.life);
    WR32(g,0x56449c,rules73.exguard);
    WR32(g,0x5644b4,rules73.hold);
    WR32(g,0x5644b8,rules73.cost);
    for(unsigned i=0;i<4;i++)WR32(g,0x5644c4+4*i,rules73.ratios[i]);
    rules73.mode=0;
}

static void set_rules73(X86Guest *g){
    unsigned mode=mb_replay_rules74();
    reset_rules73(g);
    if((mode!=1 && mode!=2) || RD32(g,0x56448c)!=30000u)return;
    rules73.mode=mode;
    /* A replay restores the same two fighter IDs. Keep the combat roll
     * separate from cosmetics, timing and AACC's own random state. */
    rules73.seed=1u+RD32(g,0x74d840)+257u*RD32(g,0x74d86c);
    rules73.life=RD32(g,0x55ded8);
    rules73.exguard=RD32(g,0x56449c);
    rules73.hold=RD32(g,0x5644b4);
    rules73.cost=RD32(g,0x5644b8);
    /* Re.ACT 00442C12 option 2, MBAC 0044C929. Both use the normal
     * 300% circuit cap, +12/+20 recovery and Reverse Beat. */
    WR32(g,0x55ded8,mode==1?11000u:11400u);
    WR32(g,0x56449c,0); /* EX Guard is separate from EX Shield. */
    /* 00468290 expires after the instant window plus ShieldKeepTime.
     * Re.ACT 00436086 has timed parry. AC 0043C344 checks D and
     * 0043C378 subtracts 40 from circuit for a sustained shield. */
    if(mode==1)WR32(g,0x5644b4,0);
    else WR32(g,0x5644b8,40);
    /* Neither mbr 0044FA50 nor mbacPC 00452C00 applies the two pairs
     * of type-dependent Heat/Blood Heat multipliers in 004772B0.
     * Keep the common life-band, position and chain scaling intact. */
    for(unsigned i=0;i<4;i++){
        rules73.ratios[i]=RD32(g,0x5644c4+4*i);
        WR32(g,0x5644c4+4*i,0x3f800000u);
    }
}

static inline void combat_rules73(X86Guest *g,unsigned target){
    switch(target){
    case 0x426590:set_rules73(g);break;
    case 0x4496c0:reset_rules73(g);break;
    case 0x4672d0: /* Guard meter, including direct action commands. */
    case 0x4674f0: /* Guard quality. */
    case 0x467700: /* Guard crush and the caller's optional delta. */
        /* Let the normal zero-change branch set EAX, the output pointer,
         * x87 state and ESP. HP, chip and circuit use separate events. */
        if(rules73.mode && mb_span(g,g->r[4],8))
            WR32(g,g->r[4]+4,0);
        break;
    }
}

/* 00471570 is the unblocked HP calculation. Exclude guard chip, the
 * separate recoverable-life pass and non-damaging actions. mbr.exe
 * 0044D00F checks rand()%32 then scales the resulting damage by 1150
 * per mille. The roll uses its 00468841 generator with a replay-safe
 * seed, not global rand(). Never perturb AC, AACC or peer RNG. */
static void damage_rules73(X86Guest *g){
    unsigned hit=rules73.mode==1 && g_x86_insn==0x471570u &&
        mb_span(g,g->r[4],16) && RD32(g,g->r[4])==0x471575u &&
        (int32_t)RD32(g,g->r[4]+8)>0 && !RD8(g,0x562a6f);
    f_004772B0(g);
    if(hit){
        rules73.seed=rules73.seed*0x343fdu+0x269ec3u;
        unsigned damage=g->r[0];
        if(!((rules73.seed>>16)&31u) && damage && damage<=0x7fffffffu/23u)
            g->r[0]=damage*23u/20u;
    }
}
