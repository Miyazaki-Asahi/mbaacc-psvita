/* PC 0041D57F -> 004194B0 -> 00415580 -> 004C0220, type 1.
 * 41D340 still computes the glyph, position, advance, tint and alpha.
 * The PC caller immediately replaces ESP and the volatile registers.
 * Validate all inputs first so unusual cases execute the original chain. */
/* HP, guard, timer and meter HUD calls bypass 4194B0 and supply the
 * same type-1 record in the 415580 convention. Accept solid bars only on
 * that path. Let the guest handle pool growth and unrecognized textures. */
static inline int mb_quad53(X86Guest *g,int glyph){
    const uint32_t sp=g->r[4],root=0x5550a8u;
    if(sp<0x10000u || !mb_span(g,sp,glyph?48:52))return 0;
    if(glyph ? RD32(g,sp)!=0x41d584u : (RD32(g,sp+4)!=0 || RD32(g,sp)!=g_x86_insn+5))return 0;
    uint32_t handle=RD32(g,sp+(glyph?4:8)),layer=glyph?RD32(g,sp+44)+0x100u:RD32(g,sp+48);
    if(layer>=1024 || (glyph && !handle) || RD32(g,0x4c0290u)!=0x4c024au)return 0;
    uint32_t tex=0;
    d9_tex *t=NULL;
    float u[2]={0,1},v[2]={0,1};
    if(handle){
        if(!mb_span(g,handle,4))return 0;
        uint32_t item=RD32(g,handle);
        if(!item || !mb_span(g,item,48))return 0;
        uint32_t w=RD32(g,item+40),h=RD32(g,item+44);
        tex=RD32(g,item+8);
        if(!tex || !w || !h || w>4096 || h>4096 || (w&(w-1)) || (h&(h-1)))return 0;
        t=tex_find(tex);
        if(!t || t->va!=tex || !t->refs || t->refs==UINT32_MAX || !tex_vt ||
           RD32(g,tex)!=tex_vt || RD32(g,tex_vt+4)!=RD32(g,tex_vt)+16u)return 0;
        uint32_t left=RD32(g,sp+24),top=RD32(g,sp+28),dw=RD32(g,sp+32),dh=RD32(g,sp+36);
        if(left>w || top>h || !dw || !dh || dw>w-left || dh>h-top)return 0;
        u[0]=(left+.5f)/w;u[1]=(float)(left+dw)/w;
        v[0]=(top+.5f)/h;v[1]=(float)(top+dh)/h;
    }
    uint32_t list=RD32(g,root),slots=RD32(g,root+8),index=RD32(g,root+24);
    if(!list || !slots || !mb_span(g,slots,16) || !mb_span(g,list,16*(layer+1)) ||
       index>=RD32(g,slots+12) || index>=65536)return 0;
    uint32_t base=RD32(g,slots+4),slot,head=list+16*layer;
    if(!base)return 0;
    if(RD32(g,slots)){
        if(!mb_span(g,base,(index+1)*4))return 0;
        slot=RD32(g,base+index*4);
    }else{
        if(RD32(g,slots+8)!=148 || !mb_span(g,base,148*(index+1)))return 0;
        slot=base+148*index;
    }
    if(!slot || (slot&3) || !mb_span(g,slot,148))return 0;
    uint32_t x=RD32(g,sp+(glyph?8:12)),y=RD32(g,sp+(glyph?12:16));
    uint32_t color=glyph?g->r[2]:RD32(g,sp+40),spec=RD32(g,sp+(glyph?40:44));
    uint32_t dx=glyph?RD32(g,sp+16):g->r[2];
    float px[2]={(float)(int32_t)x,(float)(int32_t)(x+dx)};
    float py[2]={(float)(int32_t)y,(float)(int32_t)(y+RD32(g,sp+20))};
    typedef struct {float x,y,z,rhw;uint32_t c,s;float u,v;} GlyphVertex51;
    _Static_assert(sizeof(GlyphVertex51)==32,"PC glyph stride");
    GlyphVertex51 *dst=(GlyphVertex51 *)mb_span(g,slot+8,128);
    WR32(g,root+16,RD32(g,root+16)+1);WR32(g,root+24,index+1);
    WR32(g,slot,RD32(g,head));WR8(g,slot+4,1);
    WR8(g,slot+140,RD8(g,0x564b02));WR8(g,slot+141,RD8(g,0x56447f));
    WR16(g,slot+142,RD16(g,0x76e7c4));WR16(g,slot+144,RD16(g,0x767490));
    for(unsigned i=0;i<4;i++)
        dst[i]=(GlyphVertex51){px[i&1],py[i>>1],0,1,color,spec,u[i&1],v[i>>1]};
    WR32(g,slot+136,tex);
    if(t)++t->refs;
    WR32(g,head,slot);
    g->r[0]=1;g->r[1]=t?tex_vt:list;g->r[2]=t?RD32(g,tex_vt+4):spec;g->r[4]=sp+4;
    return 1;
}
int mb_glyph51(X86Guest *g){return mb_quad53(g,1);}
int mb_hud53(X86Guest *g){return mb_quad53(g,0);}
