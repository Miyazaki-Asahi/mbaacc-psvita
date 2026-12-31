/* Only a sprite request can choose a visible layer. The actor simulation,
 * command reader, replay and hitboxes always see the original cel ID.
 * 45FEA0 writes the circuit state at player+4+228. 464940 enters HEAT
 * (1). MAX (2) is not a release. BLOOD HEAT (3) also reveals the layer.
 * Each side is resolved by CG owner even for palette-swapped mirrors. */
static inline unsigned wind_index66(const Atlas *a,X86Guest *g,unsigned id){
    if(!a->wind66 || id>=1300 || RD32(g,0x55d1d0)!=1)return id;
    for(unsigned i=0;i<2;i++){
        unsigned actor=0x555130u+i*0xafcu;
        unsigned resource=RD32(g,actor+0x330);
        if(!resource || !mb_span(g,resource,12) || RD32(g,resource+4)!=a->owner)continue;
        unsigned phase=RD8(g,actor+4+228);
        if((phase==1 || phase==3) && RD32(g,a->owner+0x410+4*(1300+id))<a->rows)
            return id+1300;
        break;
    }
    return id;
}
