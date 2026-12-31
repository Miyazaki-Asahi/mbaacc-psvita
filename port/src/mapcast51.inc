/* PC 4A8870 stores one CSEL_Cnn and one MAP_CSnn surface. It can
 * recycle the indirect handles between Next Stage visits. Own one pair
 * only for this map, never replace the handles seen by the PC destructor. */
static int winner_visible47(const unsigned char *,unsigned,unsigned);
/* Holding a texture reference keeps the slot alive, but a later PC upload
 * can clear or replace the surface in that slot. Cache one alpha byte per
 * visible layer. A normal frame then costs a span check and one read. */
static int portrait_live54(X86Guest *g,d9_tex *t,unsigned *sample){
    if(!t || !t->w || !t->h || t->w>1024 || t->h>1024 || t->pitch!=4*t->w)return 0;
    unsigned bytes=t->pitch*t->h;
    const unsigned char *p=t->pix_va?mb_span(g,t->pix_va,bytes):map_native46[t-g_tex];
    if(!p)return 0;
    if(*sample && *sample<bytes && p[*sample])return 1;
    *sample=0;
    for(unsigned y=0;y<t->h;y+=4)
        for(unsigned x=0;x<t->w;x+=4){
            unsigned a=y*t->pitch+4*x+3;
            if(p[a]){*sample=a;return 1;}
        }
    return 0;
}
static unsigned map_sample54[2];
static PickPair49 map_pair51;
static unsigned map_try51[2],map_age51;
/* The PC allocates up to sixteen independent MAP_Cnn sheets at 004A925D.
 * Keep the stock handle when it has pixels. A missing/cleared sheet gets
 * one private replacement until this map closes, never a guest-owned slot. */
typedef struct { unsigned id,tex,handle,alpha,retry; } MapFace58;
static MapFace58 map_faces58[16];
static unsigned map_rows58;
void mb_map_end51(void){
    for(unsigned i=0;i<map_rows58;i++){
        MapFace58 *f=map_faces58+i;
        if(f->tex)tex_release(tex_find(f->tex));
        f->tex=f->alpha=f->retry=0;
    }
    map_rows58=0;
    if(!map_age51)return;
    map_sample54[0]=map_sample54[1]=0;
    pick_drop49(&map_pair51);map_age51=map_try51[0]=map_try51[1]=0;
}
/* 4AB822 emits each MAP_C portrait separately from its stage bar. History
 * rows come down at 50 ms intervals; their native alpha ramps up only near
 * the end of the descent. Ease them in horizontally during that same tail.
 * The current row has a separate 5.8 s white reveal. Leave specular, UVs,
 * y, the scene clock, the stage history and the original endpoint alone. */
#include "mapslide97.h"
static void map_slide60(X86Guest *g,unsigned row){
    unsigned sp=g->r[4],count=RD32(g,0x74e48c),current=RD32(g,0x74e490);
    if(current>=count || count>16 || !mb_span(g,sp,52) || RD32(g,sp)!=0x4ab827 ||
       g->r[2]!=256 || RD32(g,sp+20)!=128 || RD32(g,sp+48)!=0x208)return;
    unsigned x=RD32(g,sp+12);
    if(x>=640)return;
    unsigned raw=RD32(g,0x74e38c);
    float t;memcpy(&t,&raw,sizeof t);
    if(!(t>=4.f && t<6.3f))return;
    unsigned pos=mapSlide97(t,x,row,current,count);
    if(pos!=x)WR32(g,sp+12,pos);
}
uint32_t mb_map_row58(X86Guest *g,unsigned row,uint32_t handle){
    extern unsigned char *hle_extract_slurp(const char *,unsigned *);
    extern int mb_map_dds58(const unsigned char *,unsigned,unsigned char *);
    if(!mb_gpu_ready || row>=16 || RD32(g,0x55d1d0)!=10 || RD32(g,0x562a74)!=0x10 ||
       row>=RD32(g,0x74e48c) || row>RD32(g,0x74e490))return handle;
    unsigned id=RD32(g,0x74e3d0+12*row);
    if(id>99)return handle;
    map_slide60(g,row);
    MapFace58 *f=map_faces58+row;
    if(row>=map_rows58)map_rows58=row+1;
    if(f->id!=id){
        if(f->tex)tex_release(tex_find(f->tex));
        f->id=id;f->tex=f->alpha=f->retry=0;
    }
    unsigned obj=handle && mb_span(g,handle,4)?RD32(g,handle):0;
    unsigned va=obj && mb_span(g,obj,48)?RD32(g,obj+8):0;
    d9_tex *t=va?tex_find(va):NULL;
    if(t && t->va==va && t->w==256 && t->h==128 &&
       RD32(g,obj+40)==256 && RD32(g,obj+44)==128 && portrait_live54(g,t,&f->alpha))return handle;
    if(!f->tex){
        if(f->retry){f->retry--;return handle;}
        f->retry=23;
        if(!f->handle)f->handle=hle_heap_alloc_noreuse(80);
        if(!f->handle || !mb_span(g,f->handle,80))return handle;
        unsigned size=0;char file[24];
        snprintf(file,sizeof file,"MAP_C%02u.DDS",id);
        unsigned char *raw=hle_extract_slurp(file,&size);
        if(!raw)return handle;
        unsigned char *pixels=malloc(256*128*4);
        int ok=pixels && mb_map_dds58(raw,size,pixels);
        free(raw);
        unsigned tex=ok?d9_tex_create(g,256,128):0;
        d9_tex *newtex=tex?tex_find(tex):NULL;
        if(!newtex){free(pixels);return handle;}
        map_native46[newtex-g_tex]=pixels;
        f->tex=tex;
        mb_gpu_dirty(newtex-g_tex);
    }
    unsigned h=f->handle;
    if(RD32(g,h)!=h+8 || RD32(g,h+16)!=f->tex || RD32(g,h+48)!=256 || RD32(g,h+52)!=128){
        memset(mb_span(g,h,80),0,80);
        WR32(g,h,h+8);WR32(g,h+8,256);WR32(g,h+12,128);
        WR32(g,h+16,f->tex);WR32(g,h+20,f->tex+64);
        WR32(g,h+24,21);WR32(g,h+28,1);WR32(g,h+48,256);WR32(g,h+52,128);
        WR32(g,h+64,0x3b800000);WR32(g,h+68,0x3c000000);
    }
    return h;
}
static int shadow51(X86Guest *g,PickPair49 *p){
    extern unsigned char *hle_extract_slurp(const char *,unsigned *);
    extern int mb_ko_dds35(const unsigned char *,unsigned,unsigned char *,unsigned,unsigned);
    char file[32];unsigned size=0;
    snprintf(file,sizeof file,"MAP_CS%02u.DDS",p->id);
    unsigned char *src=hle_extract_slurp(file,&size);
    if(!src)return 0;
    unsigned char *pixels=size==262272?malloc(512*512*4):NULL;
    int ok=pixels && mb_ko_dds35(src,size,pixels,512,512);
    free(src);
    unsigned va=ok?d9_tex_create(g,512,512):0;
    d9_tex *t=va?tex_find(va):NULL;
    if(!t){free(pixels);return 0;}
    map_native46[t-g_tex]=pixels;p->tex[1]=va;
    mb_gpu_dirty(t-g_tex);
    return 1;
}
uint32_t mb_map_cast51(X86Guest *g,unsigned k,uint32_t handle){
    if(!mb_gpu_ready || k>1 || RD32(g,0x55d1d0)!=10 || RD32(g,0x562a74)!=0x10)return handle;
    unsigned id=RD32(g,0x74e3c8);
    if(id>99)return handle;
    PickPair49 *p=&map_pair51;
    if(map_age51 && id!=p->id)mb_map_end51();
    p->id=id;map_age51++;
    unsigned obj=handle && mb_span(g,handle,4)?RD32(g,handle):0;
    unsigned va=obj && mb_span(g,obj,48)?RD32(g,obj+8):0;
    d9_tex *t=va?tex_find(va):NULL;
    int valid=t && t->va==va && t->w==512 && t->h==512 &&
        (map_native46[t-g_tex] || (t->pix_va && mb_span(g,t->pix_va,512*512*4))) &&
        RD32(g,obj+40)==512 && RD32(g,obj+44)==512;
    /* R51 counted a blank but allocated CSEL texture as a valid face.
       Check its actual pixels before pinning. The independent MAP_CS
       shadow may be healthy even when the PNG has no visible pixel. */
    if(p->tex[k] && !portrait_live54(g,tex_find(p->tex[k]),map_sample54+k)){
        unsigned stale=p->tex[k];
        tex_bind(p->tex+k,0);
        if(stale==va)valid=0;
        map_try51[k]=0;
    }
    if(!p->tex[k] && valid){
        valid=portrait_live54(g,t,map_sample54+k);
        if(valid)tex_bind(p->tex+k,va);
    }
    if(valid && va==p->tex[k])return handle;
    if(!p->tex[k]){
        if(map_try51[k] && map_age51-map_try51[k]<24)return handle;
        map_try51[k]=map_age51;
        int fixed=k?shadow51(g,p):pick_decode49(g,p,0);
        if(map_age51<=2 || fixed){
            extern void mb_measure40(const char *,int);
            char line[128];
            int n=snprintf(line,sizeof line,"[r65-mapface] id=%u layer=%u old=%x valid=%u fixed=%u live=%u\n",
                           id,k,va,valid,fixed,tex_live);
            if(n>0 && n<(int)sizeof line)mb_measure40(line,n);
        }
        if(!fixed){
            if(p->tex[k])tex_bind(p->tex+k,0);
            return handle;
        }
    }
    if(!p->handle[k])p->handle[k]=hle_heap_alloc_noreuse(80);
    unsigned h=p->handle[k];
    if(!h || !mb_span(g,h,80) || !tex_find(p->tex[k]))return handle;
    if(RD32(g,h)!=h+8 || RD32(g,h+16)!=p->tex[k] || RD32(g,h+48)!=512 || RD32(g,h+52)!=512){
        memset(mb_span(g,h,80),0,80);
        WR32(g,h,h+8);WR32(g,h+8,512);WR32(g,h+12,512);
        WR32(g,h+16,p->tex[k]);WR32(g,h+20,p->tex[k]+64);
        WR32(g,h+24,21);WR32(g,h+28,1);WR32(g,h+48,512);WR32(g,h+52,512);
        WR32(g,h+64,0x3b000000);WR32(g,h+68,0x3b000000);
    }
    return h;
}
