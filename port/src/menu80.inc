/* The original game uses the 95-character system atlas for menu labels,
 * even when GameMenuInfo has already been localized. Translate the *draw*
 * string only. Navigation, vectors, replay names, settings and keys keep the
 * original bytes and the caller remains responsible for stack arguments. */
#if defined(MB_VITA) && (defined(__arm__) || defined(TEST_MENU80))
#include "menu80data.inc"
extern unsigned d9_tex_create(X86Guest *,unsigned,unsigned);
extern unsigned mb_texture_pixels(X86Guest *,unsigned,unsigned,unsigned);
extern unsigned hle_heap_alloc_noreuse(unsigned);
extern void mb_cg_tex_release(unsigned);
extern void f_004194B0(X86Guest *);
extern int mb_chinese50(void);

static const ZhRow80 *zhRow80(const unsigned char *s,unsigned limit){
    char word[48];
    unsigned n=0,space=0;
    for(unsigned i=0;;i++){
        if(i==limit)return NULL;
        unsigned c=s[i];
        if(!c)break;
        if(c==' '){space=n>0;continue;}
        if(c<32 || c>126 || n+space+1>=sizeof word)return NULL;
        if(space){word[n++]=' ';space=0;}
        word[n++]=c>='a' && c<='z'?c-32:c;
    }
    if(n<2)return NULL;
    word[n]=0;
    unsigned lo=0,hi=sizeof zhRows80/sizeof zhRows80[0];
    while(lo<hi){
        unsigned mid=(lo+hi)/2;
        int c=strcmp(word,zhRows80[mid].key);
        if(!c)return zhRows80+mid;
        if(c<0)hi=mid;else lo=mid+1;
    }
    return NULL;
}
static unsigned ink80(const unsigned char *mask,unsigned i){
    return 17u*((i&1)?mask[i>>1]&15u:mask[i>>1]>>4);
}
/* One permanent process-owned texture. 512 KiB in guest memory, no per-
 * frame texture changes. Bake a one-pixel keyline so outlined labels
 * cost one sprite per character instead of five. */
static unsigned sheet80(X86Guest *g){
    static unsigned handle;
    if(handle)return handle;
    unsigned tex=d9_tex_create(g,512,256);
    if(!tex)return 0;
    unsigned va=mb_texture_pixels(g,tex,512,256);
    uint32_t *buf=(uint32_t *)mb_span(g,va,512*256*4);
    unsigned h=buf?hle_heap_alloc_noreuse(80):0;
    unsigned char *block=mb_span(g,h,80);
    if(!block){mb_cg_tex_release(tex);return 0;}
    memset(block,0,80);
    WR32(g,h,h+8);WR32(g,h+8,512);WR32(g,h+12,256);
    WR32(g,h+16,tex);WR32(g,h+20,tex+64);WR32(g,h+24,21);WR32(g,h+28,1);
    WR32(g,h+48,512);WR32(g,h+52,256);
    const float uv[]={1.f/512,1.f/256};memcpy(block+64,uv,8);
    for(unsigned c=0;c<zhCount80;c++){
        const unsigned char *mask=zhInk80+221*c;
        unsigned start=c/24*21*512+c%24*21;
        for(unsigned i=0;i<441;i++){
            unsigned x=i%21,y=i/21,a=ink80(mask,i);
            unsigned edge=0;
            if(x)edge+=ink80(mask,i-1);
            if(x!=20)edge+=ink80(mask,i+1);
            if(y)edge+=ink80(mask,i-21);
            if(y!=20)edge+=ink80(mask,i+21);
            if(edge>255)edge=255;
            unsigned cover=a+((255-a)*edge+127)/255;
            unsigned grey=cover?(a*255+cover/2)/cover:0;
            buf[start+y*512+x]=(cover<<24)|grey*0x010101u;
        }
    }
    return handle=h;
}

#if defined(__arm__) || defined(TEST_OPTIONS85)
#define MB_PREF85
#include "option85data.inc"
#undef MB_PREF85
extern unsigned mb_settings60(void);
static unsigned optionSheet85(X86Guest *g){
    static unsigned handle;
    if(handle)return handle;
    unsigned tex=d9_tex_create(g,512,256);
    if(!tex)return 0;
    unsigned va=mb_texture_pixels(g,tex,512,256);
    uint32_t *buf=va?(uint32_t*)mb_span(g,va,512*256*4):NULL;
    unsigned h=buf?hle_heap_alloc_noreuse(80):0;
    unsigned char *block=h?mb_span(g,h,80):NULL;
    if(!block){mb_cg_tex_release(tex);return 0;}
    memset(block,0,80);memset(buf,0,512*256*4);
    WR32(g,h,h+8);WR32(g,h+8,512);WR32(g,h+12,256);
    WR32(g,h+16,tex);WR32(g,h+20,tex+64);WR32(g,h+24,21);WR32(g,h+28,1);
    WR32(g,h+48,512);WR32(g,h+52,256);
    const float uv[]={1.f/512,1.f/256};memcpy(block+64,uv,8);
    for(unsigned k=0;k<sizeof prefBox85/sizeof *prefBox85;k++){
        const unsigned char *mask=prefInk85+prefBox85[k].off;
        unsigned w=prefBox85[k].w,height=prefBox85[k].h;
        unsigned start=prefBox85[k].x+512*prefBox85[k].y;
        for(unsigned y=0;y<height;y++)for(unsigned x=0;x<w;x++){
            unsigned a=ink80(mask,y*w+x);
            if(!a)continue;
            uint32_t *dst=buf+start+y*512+x;
            *dst=a<<24;
        }
        for(int y=-1;y<=(int)height;y++)for(int x=-1;x<=(int)w;x++){
            unsigned i=start+y*512+x;
            unsigned a=buf[i]>>24;
            /* Source coverage stays in the high byte until every outline
               has been evaluated. The low bytes hold the finished values. */
            unsigned edge=0;
            if(x>=0 && x<(int)w){
                if(y>0)edge+=buf[i-512]>>24;
                if(y+1<(int)height)edge+=buf[i+512]>>24;
            }
            if(y>=0 && y<(int)height){
                if(x>0)edge+=buf[i-1]>>24;
                if(x+1<(int)w)edge+=buf[i+1]>>24;
            }
            if(edge>255)edge=255;
            unsigned cover=a+((255-a)*edge+127)/255;
            unsigned grey=cover?(255*a+cover/2)/cover:0;
            buf[i]|=(cover<<8)|grey;
        }
    }
    for(unsigned i=0;i<512*256;i++)buf[i]=(buf[i]<<16&0xff000000u)|(buf[i]&255)*0x010101u;
    return handle=h;
}
static int drawOption85(X86Guest *g,unsigned sp){
    /* 4D82B5 supplies the current row in ESI and its label in EBX.
       Keep the original positions, fade, layer and native selection bar. */
    unsigned row=g->r[6];
    if(!row || !mb_span(g,row,0x58) || g->r[3]!=row+0x24 ||
       RD32(g,row)!=0x53604c || RD32(g,row+0x50)!=9 ||
       memcmp(mb_span(g,row+0x40,8),"VitaPref",8))return 0;
    unsigned field=RD8(g,row+0x48)-'1';
    if(field>5)return 0;
    unsigned alpha=RD8(g,sp+12),value=mb_settings60();
    unsigned lang=(value>>4)&3,song=(value>>8)&255,system=(value>>17)&3;
    unsigned voice=(value>>20)&31;
    if(song>=85 || lang>2 || system>2 || voice>20)return 0;
    unsigned index=field==0?12+lang:field==1?(!song && lang<2?26+lang:28+song):
                   field==2?15+lang*2+((value>>2)&1):field==3?21+system:
                   field==5?(!voice && lang==1?18:121+voice):116+((value>>19)&1);
    if(alpha){
        unsigned handle=optionSheet85(g);
        if(!handle)return 0;
        unsigned cx=g->r[1]+320,w=prefBox85[index].w;
        const unsigned ids[]={field==5?118+lang:field==4?113+lang:lang*4+field,index,24,25};
        const int x[]={g->r[1],cx-w/2,cx-w/2-16,cx+(w+1)/2+8};
        unsigned site=g_x86_insn,func=g_x86_cur,level=RD8(g,sp+8);
        unsigned y=RD32(g,sp+4),layer=RD32(g,sp+20);
        X86Guest saved=*g;
        WR8(g,0x56447f,2);
        for(unsigned j=0;j<4;j++){
            /* Match SE VOLUME: no left arrow on OFF or right arrow at 20. */
            if(field==5 && ((j==2 && !voice) || (j==3 && voice==20)))continue;
            unsigned k=ids[j],height=prefBox85[k].h,width=prefBox85[k].w;
            uint32_t args[]={0x41d584u,handle,x[j]-1,y+(14-height)/2-1,width+2,height+2,
                prefBox85[k].x-1,prefBox85[k].y-1,width+2,height+2,0,layer};
            memcpy(mb_span(g,sp-48,48),args,48);
            g->r[4]=sp-48;g->r[2]=(alpha<<24)|level*0x010101u;
            f_004194B0(g);
        }
        *g=saved;g_x86_insn=site;g_x86_cur=func;
    }
    WR8(g,0x564b02,1);WR8(g,0x56447f,1);
    g->r[0]=1;g->r[4]=sp+4;return 1;
}
#endif

int mb_menu_draw80(X86Guest *g,unsigned target){
#if defined(__arm__) || defined(TEST_OPTIONS85)
    /* Suppress only the native selector arrows for the two fixed rows.
       ESI owns the row. The label, value and focus remain intact. */
    if(target==0x41d710 && (g_x86_insn==0x4d83a5 || g_x86_insn==0x4d83ee) &&
       RD32(g,0x55d1d0)==12){
        unsigned row=g->r[6];
        if(row && mb_span(g,row,0x58) && RD32(g,row)==0x536654 && RD32(g,row+84)==15 &&
           (!memcmp(mb_span(g,row+64,10),"FrameSkip",10) ||
            !memcmp(mb_span(g,row+64,13),"ASPECT_RATIO",13))){
            g->r[0]=1;g->r[4]+=4;return 1;
        }
    }
    if(target==0x41d710 && g_x86_insn==0x4d82b5 && RD32(g,0x55d1d0)==12 &&
       g->r[4]>=0x10000 && mb_span(g,g->r[4]-48,72) && drawOption85(g,g->r[4]))return 1;
#endif
    if(!mb_chinese50())return 0;
    unsigned sp=g->r[4],outline=target==0x41d710u;
    if(sp<0x10000 || !mb_span(g,sp-48,88))return 0;
    unsigned ptr=outline?g->r[3]:RD32(g,sp+8);
    const unsigned char *text=mb_span(g,ptr,64);
    if(!text || text[0]<' ' || text[0]>126)return 0;
    const ZhRow80 *row=zhRow80(text,64);
    if(!row)return 0;
    unsigned level=RD8(g,sp+(outline?8:12)),alpha=RD8(g,sp+(outline?12:16));
    unsigned y=RD32(g,sp+4),layer=(unsigned)(int16_t)RD16(g,sp+20);
    int h=(int16_t)RD16(g,sp+(outline?16:28));
    if(!outline){
        unsigned font=RD32(g,sp+24);
        if(font!=0x55d260 && font!=0x55d680 && font!=0x55daa0)return 0;
        if(h<0)h=(int)RD32(g,font+0x40c);
    }
    if(h<0)h=16;
    if(h<8 || h>36)return 0;
    unsigned handle=alpha?sheet80(g):0;
    if(alpha && !handle)return 0;
    unsigned width=(unsigned)h, x=g->r[1];
    if(outline && g->r[0]==1)x-=row->n*width/2;
    else if(outline && g->r[0]==2)x-=row->n*width;
    /* Mirror 41D340's layer and tint and let 4194B0 emit the ordinary
       415580 rectangle. This works with both GXM and software fallback. */
    if(alpha){
        X86Guest saved=*g;
        unsigned site=g_x86_insn,func=g_x86_cur;
        WR8(g,0x56447f,2);
        uint32_t args[]={0x41d584u,handle,x,y,width,(unsigned)h,0,0,21,21,0,layer};
        for(unsigned i=0;i<row->n;i++){
            unsigned index=zhLetters80[row->off+i];
            args[2]=x+i*width;
            args[6]=index%24*21;args[7]=index/24*21;
            memcpy(mb_span(g,sp-48,48),args,48);
            g->r[4]=sp-48;
            g->r[2]=(alpha<<24)|level*0x010101u;
            f_004194B0(g);
        }
        *g=saved;g_x86_insn=site;g_x86_cur=func;
    }
    WR8(g,0x564b02,1);WR8(g,0x56447f,1);
    g->r[0]=1;g->r[4]=sp+4;return 1;
}

/* The modal Re.ACT reader has its own CPU surface and never draws via
   Direct3D. Share only the immutable glyphs with its fixed prompts. */
int mb_caption80(uint32_t *pixels,int y,const char *s,unsigned ink){
    if(!mb_chinese50() || y<0 || y>450)return 0;
    const ZhRow80 *row=zhRow80((const unsigned char *)s,64);
    if(!row)return 0;
    unsigned x=(640-row->n*21)/2;
    for(unsigned i=0;i<row->n;i++){
        const unsigned char *mask=zhInk80+221*zhLetters80[row->off+i];
        for(unsigned j=0;j<441;j++){
            unsigned a=ink80(mask,j);
            if(!a)continue;
            uint32_t *p=pixels+(y+4+j/21)*640+x+i*21+j%21;
            uint32_t v=*p,b=256-a;
            *p=0xff000000u|((((v&0xff00ff)*b+(ink&0xff00ff)*a)>>8)&0xff00ff)|
                            ((((v&0x00ff00)*b+(ink&0x00ff00)*a)>>8)&0x00ff00);
        }
    }
    return 1;
}
#else
int mb_menu_draw80(X86Guest *g,unsigned target){(void)g;(void)target;return 0;}
#endif
