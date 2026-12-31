/* Cherry Blossom's 004B60D0..004B62DB. The original guest has already
   selected its shader and computed the shared world-to-screen matrix.
   A translated 16x16 quad with W=1 needs only the diagonal and origin.
   Keep the float rounding after the translation and again at each corner.
   Do not take over a different sheet, camera, game or interior entry. */
int mb_blossom94(X86Guest *g){
    const unsigned count=RD32(g,0x54ce98),sp=g->r[4];
    unsigned scene=RD32(g,0x55d1d0);
    if((scene!=1 && scene!=5) || RD32(g,0x54ce90)!=41 ||
       RD32(g,0x76e7a4)!=2 || RD32(g,0x76e7a8) || count>100 || !count ||
       RD32(g,0x74fd9c)!=16 || RD32(g,0x74fec8)!=16 ||
       sp<0x10000 || !mb_span(g,sp-128,128+0x204))return 0;
    float m[4];
    if(!translation65(g,sp+0xa8,m))return 0;
    unsigned handle=RD32(g,0x766004);
    if(!handle || !mb_span(g,handle,4))return 0;
    unsigned obj=RD32(g,handle);
    if(!obj || !mb_span(g,obj,48) || RD32(g,obj+40)!=256 || RD32(g,obj+44)!=256)return 0;
    unsigned texture=RD32(g,obj+8),layer=RD32(g,sp+28);
    const unsigned char *src=mb_span(g,0x766008,count*44);
    if(!src || !texture)return 0;
    /* Validate the whole run before the first AddRef. Patterns index rows
       and animation frames index columns of SAKURA00. */
    for(unsigned n=0;n<count;n++){
        if((unsigned)s32_stage65(src+n*44+8)>=4 ||
           (unsigned)s32_stage65(src+n*44+12)>=9)return 0;
    }
    const float hx=8.f*m[2],hy=8.f*m[3];
    for(unsigned n=0;n<count;n++,src+=44){
        float xy[2];memcpy(xy,src,8);
        float x=xy[0]*m[2]+m[0],y=xy[1]*m[3]+m[1];
        unsigned pat=s32_stage65(src+8),frame=s32_stage65(src+12);
        unsigned color=((unsigned)src[20]<<24)|0xeaeaeau;
        /* 004163B0 uses the leading half texel only. */
        float u=frame*(1.f/16),v=pat*(1.f/16);
        float u0=u+1.f/512,v0=v+1.f/512,u1=u+1.f/16,v1=v+1.f/16;
        Vertex90 quad[4]={{x-hx,y-hy,0,1,color,0,u0,v0},{x+hx,y-hy,0,1,color,0,u1,v0},
                          {x-hx,y+hy,0,1,color,0,u0,v1},{x+hx,y+hy,0,1,color,0,u1,v1}};
        g->r[3]=0x76601c+n*44;g->r[5]=frame*16;g->r[6]=g->r[7]=16;
        if(!enqueue91(g,sp-24,0,layer,quad,texture)){
            /* Indirect or growing queues still use the original allocator. */
            memcpy(mb_span(g,sp+0x130,128),quad,128);
            WR32(g,sp+0x1b0,texture);
            g->r[0]=0;g->r[4]=sp-28;
            WR32(g,sp-28,0x4b62be);WR32(g,sp-24,sp+0x128);WR32(g,sp-20,layer);
            g_x86_insn=0x4b62b9u;x86_call(g,0x416110u);
        }
    }
    WR32(g,sp+20,count);
    g->r[0]=count;g->r[3]=0x76601c+count*44;g->r[4]=sp;g->r[7]=layer;
    return 1;
}
