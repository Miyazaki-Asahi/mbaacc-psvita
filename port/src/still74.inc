/* Four full-size sheets drawn by the original PC. The menu loads a DDS
 * directly, while the icon grid takes a different draw path from the other
 * picker sprites. Keep one texture reference per active layer, never an
 * address-keyed lookup of a potentially reused guest wrapper. */
typedef struct { unsigned tex,proxy,tried; } Still74;
static Still74 still74[4];
static void still_end74(unsigned scene){
    for(unsigned i=0;i<4;i++)if(scene!=(i==3?25:20)){
        Still74 *s=still74+i;
        if(s->tex)tex_bind(&s->tex,0);
        s->tried=0;
    }
}
static void menu_load74(X86Guest *g,Still74 *s){
    extern unsigned char *hle_extract_slurp(const char *,unsigned *);
    extern int mb_option_dds44(const unsigned char *,unsigned,unsigned char *);
    unsigned n=0;
    unsigned char *src=hle_extract_slurp("MENU_BG.DDS",&n);
    if(!src)return;
    unsigned char *bg=malloc(640*480*4);
    if(bg && mb_option_dds44(src,n,bg)){
        unsigned va=d9_tex_create(g,640,480);
        d9_tex *t=va?tex_find(va):NULL;
        if(t){
            s->tex=va;
            map_native46[t-g_tex]=bg;
            portrait_blocks52[t-g_tex]=0;
            mb_gpu_dirty(t-g_tex);
            bg=NULL;
        }
    }
    free(src);free(bg);
}
unsigned mb_still74(X86Guest *g,unsigned id,unsigned handle){
    static const unsigned short dims[][2]={{640,640},{512,768},{512,832},{640,480}};
    static const char *const files[]={"CSEL_BG00.PNG","CSEL_BG01.PNG","CSEL_ICON00.PNG"};
    if(id>=4)return 0;
    Still74 *s=still74+id;
    unsigned w=dims[id][0],h=dims[id][1];
    unsigned p=mb_span(g,handle,4)?RD32(g,handle):0;
    unsigned va=mb_span(g,p,64)?RD32(g,p+8):0;
    d9_tex *t=va?tex_find(va):NULL;
    if(t && t->va==va && (t->pix_va || map_native46[t-g_tex]) &&
       t->w==w && t->h==h){
        if(!s->tex)tex_bind(&s->tex,va);
        if(va==s->tex && RD32(g,p+40)==w && RD32(g,p+44)==h &&
           RD32(g,p+56) && RD32(g,p+60))return handle;
    }
    /* This also covers a failed first load. Keep decoded pixels in native
       storage so a fragmented guest heap doesn't block recovery. */
    if(!s->tex && !s->tried){
        s->tried=1;
        if(id==3)menu_load74(g,s);
        else if(pick_load49(g,files[id],w,h,&s->tex,&s->proxy))
            mb_detail64[tex_find(s->tex)-g_tex]=0;
        fprintf(stderr,"[r75-sheet] layer=%u guest=%08X restored=%08X\n",id,handle,s->tex);
    }
    if(!s->tex)return 0;
    if(!s->proxy)s->proxy=hle_heap_alloc_noreuse(80);
    unsigned out=s->proxy;
    unsigned char *b=mb_span(g,out,80);
    if(!b)return 0;
    if(RD32(g,out)!=out+8 || RD32(g,out+16)!=s->tex ||
       RD32(g,out+48)!=w || RD32(g,out+52)!=h || !RD32(g,out+64) || !RD32(g,out+68)){
        memset(b,0,80);
        WR32(g,out,out+8);WR32(g,out+8,w);WR32(g,out+12,h);
        WR32(g,out+16,s->tex);WR32(g,out+20,s->tex+64);
        WR32(g,out+48,w);WR32(g,out+52,h);
        float uv[]={1.f/w,1.f/h};
        memcpy(b+64,uv,sizeof uv);
    }
    return out;
}

