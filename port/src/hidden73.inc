/* Only extend the live 9x7 selector. Do not extend the random list, AI
 * ladder or story. Linked players now share the same option. Indices match
 * the face and name rows packed by tools/hidden73.cs. */
extern int mb_hidden73(void),mb_system73(void);
static const struct {
    unsigned char id,cell,style;
} cast73[]={
    {59,1,9},{58,7,9},{73,37,9},{72,43,9},
    {85,46,9},{32,47,0},{53,50,8},{16,51,9},
    {27,52,0} /* BLACK G666, directly below Boss Aoko (43 + 9) */
};
enum { count73=sizeof cast73/sizeof cast73[0] };
static int local73(X86Guest *g){
    unsigned mode=RD32(g,0x562a74);
    return mode==1 || mode==0x11 || mode==0x1010;
}
static unsigned boss73(unsigned id){
    for(unsigned j=0;j<count73;j++)if(id==cast73[j].id)return j;
    return count73;
}
/* 0048BB80 normally queues the tile, highlight and two cursor passes
 * at 164..167. Extended slots overlap the moon selector (15a and up).
 * Keep their original internal order, just below the first moon sprite. */
static void hidden_layer117(X86Guest *g,unsigned pass){
    unsigned grid=RD32(g,0x77181c),sp=g->r[4],z=pass<2?76:48;
    if(!grid || !mb_span(g,grid,63*24) || !mb_span(g,sp,z+4) ||
       RD32(g,sp+z)!=0x164u+pass)return;
    unsigned cell;
    if(pass==0){
        unsigned offset=g->r[3]; /* EBX indexes the live 24-byte grid records. */
        if(offset>=63*24 || offset%24)return;
        cell=offset/24;
    }else{
        /* EBX is the player record + 16 until reused for cursor tint.
         * The saved copy at local +16 follows one or two 48-byte calls. */
        unsigned player=g->r[3];
        if(pass>=2){
            unsigned saved=4+16+(pass-1)*48;
            if(!mb_span(g,sp,saved+4))return;
            player=RD32(g,sp+saved);
        }
        if(player!=0x74d8fc && player!=0x74d920)return;
        cell=RD32(g,player-4);
        if(cell>=63)return;
    }
    unsigned id=RD32(g,grid+24*cell+8),j=boss73(id);
    if((j<count73 && cast73[j].cell==cell) ||
       (cell==SABER65_GRID && id==SABER65_ID))WR32(g,sp+z,0x156u+pass);
}
static void grid73(X86Guest *g,unsigned grid){
    if(RD32(g,grid+49*24+8)!=99 || RD32(g,grid+13*24+8)!=30)return;
    int show=local73(g) && mb_hidden73();
    for(unsigned j=0;j<count73;j++){
        const unsigned id=cast73[j].id,cell=grid+24*cast73[j].cell+8;
        unsigned old=RD32(g,cell);
        if(old!=~0u && old!=id)continue;
        unsigned rec=show?mb_select_info(g,id):0;
        if(!rec || !mb_span(g,rec,0x84) || RD32(g,rec)!=id || !RD8(g,rec+0x34)){
            if(old==id)WR32(g,cell,~0u);
            continue;
        }
        WR32(g,0x5519f8+id*4,80+j); /* idle y=512, focused y=768 */
        WR32(g,0x551b90+id*4,33+j);
        WR32(g,cell,id);
    }
}
/* 0048CB02 searches a fresh grid using the previous match ID. A boss
 * can be absent after changing mode or turning off hidden fighters. */
static unsigned restore73(X86Guest *g,unsigned i,unsigned p,unsigned id){
    unsigned j=boss73(id);
    if(j==count73)return id;
    unsigned grid=RD32(g,0x77181c),slot=cast73[j].cell;
    if(!grid || !mb_span(g,grid,63*24) || RD32(g,grid+49*24+8)!=99)return id;
    if(RD32(g,grid+slot*24+8)!=id){
        slot=12+2*i;
        if(RD32(g,grid+slot*24+8)!=11*i)return id;
        id=11*i;
        WR32(g,p+16,id);WR32(g,p+24,0);
    }
    WR32(g,p+12,slot);
    WR32(g,p+20,0); /* Never index a three-entry moon widget with 8/9. */
    return id;
}
/* 00427FF0 opens the moon widget before 004282F0 publishes the resolved
 * random ID. At that boundary a fixed-style pick has all it needs to open
 * the original color selector. Leave ownership, input and back handling
 * to 00428180/004281E0. G-Akiha lacks a palette. BLACK G666 uses PAT
 * art and all 64 of its PAL entries are identical. */
static void fixedPick73(X86Guest *g){
    unsigned side=g->r[1],p=0x74d8ec+36*side;
    if(side>1 || RD32(g,p)!=1 || !local73(g))return;
    unsigned id=g->r[2]==~0u?RD32(g,p+16):g->r[2];
    if(id>=99 || boss73(id)==count73)return;
    unsigned ui=RD32(g,0x7717dc);
    if(ui && mb_span(g,ui,112))memset(mb_span(g,ui+56*side,48),0,48);
    WR32(g,0x74d840+44*side,id);
    WR32(g,p+20,0);
    unsigned fixedColor=id==16 || id==27;
    if(fixedColor)WR32(g,p+24,0);
    unsigned ready=fixedColor || RD32(g,p+28);
    if(ready)WR32(g,0x74d850+44*side,1);
    WR32(g,p,ready?4:2);
}
/* 004289B0 is the last cursor-to-match transfer before 00428A60 and
 * both actor descriptors. Only this transfer needs the real Eclipse ID.
 * In particular do not replace an existing non-local ladder loadout. */
static void commit73(X86Guest *g){
    if(!local73(g))return;
    for(unsigned side=0;side<2;side++){
        unsigned p=0x74d8ec+36*side,j=boss73(RD32(g,p+16));
        if(j<count73 && RD32(g,p+12)==cast73[j].cell)
            WR32(g,p+20,cast73[j].style);

    }
}

