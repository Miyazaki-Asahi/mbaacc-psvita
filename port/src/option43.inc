/* PC 004A3030 fills the D3DDISPLAYMODE vector from the startup dialog.
 * The Vita starts without that dialog. An empty range makes the OPTION
 * resolution control index element 0 of an empty vector at 0042F76B and
 * 00432022. Supply one mode before the original 004A3270 vector copy.
 * Both the labels and selected index still come from the PC constructor. */
static __attribute__((noinline)) void mb_option_modes43(X86Guest *g){
    const uint32_t begin=RD32(g,0x7b08c4),end=RD32(g,0x7b08c8);
    if(begin && end>begin && !((end-begin)&15u) && mb_span(g,begin,end-begin))return;
    const uint32_t mode=hle_heap_alloc(16);
    if(!mode || !mb_span(g,mode,16)){
        fprintf(stderr,"[r65-option] display mode allocation failed\n");
        return;
    }
    /* Same logical display as the D3D9 adapter, before Vita scaling. */
    WR32(g,mode,640);WR32(g,mode+4,480);
    WR32(g,mode+8,60);WR32(g,mode+12,22);
    WR32(g,0x7b08c4,mode);WR32(g,0x7b08c8,mode+16);WR32(g,0x7b08cc,mode+16);
    WR32(g,0x76e76c,0);
    fprintf(stderr,"[r65-option] seeded 640x480 display mode at %08X\n",mode);
}

/* 004327E7 is a full 640x480 white-tinted draw even if 00432508
 * returned no texture. Use the PC DDS as a private texture for that
 * packet only. 004325B0 continues to own the original file handle. */
#include "pal.h"

/* Sample only the four original OPTION call sites. Split menu logic,
 * the two draws of the character, and label submission from Present. */
static void mb_option_timing45(unsigned site){
    static unsigned then,phase,logic,actor,text,count,reports;
    if(reports>=5)return;
    unsigned tick=pal_time_ms();
    if(site==0x4327a8){then=tick;phase=1;return;}
    if(site==0x432695 && phase==1){logic+=tick-then;then=tick;phase=2;}
    if(site==0x4327b8 && phase==2){actor+=tick-then;then=tick;phase=3;}
    if(site==0x4327e7 && phase==3){
        phase=0;text+=tick-then;
        if(++count==30){
            char line[120];
            int n=snprintf(line,sizeof line,"[r65-option] n=30 logic_us=%u actor_us=%u text_us=%u\n",
                           logic*1000/30,actor*1000/30,text*1000/30);
            extern void mb_measure40(const char *,int);
            if(n>0 && n<(int)sizeof line)mb_measure40(line,n);
            logic=actor=text=count=0;reports++;
        }
    }
}

extern const char *g_ext_root;
extern int mb_option_dds44(const unsigned char *,unsigned,unsigned char *);
extern uint32_t d9_tex_create(X86Guest *,uint32_t,uint32_t);
extern uint32_t mb_texture_pixels(X86Guest *,uint32_t,uint32_t,uint32_t);
extern void mb_cg_tex_release(uint32_t);
extern void hle_heap_free(uint32_t);
static uint32_t option_proxy44,option_tex44;
static int option_attempt44;
static void mb_option_release44(void){
    if(option_tex44)mb_cg_tex_release(option_tex44);
    if(option_proxy44)hle_heap_free(option_proxy44);
    option_proxy44=option_tex44=option_attempt44=0;
}
static __attribute__((noinline)) uint32_t mb_option_bg44(X86Guest *g,uint32_t incoming){
    /* 0042C813 has the same geometry, DXT1 format and guest wrapper.
       Only the packet receives this handle. The PC scene owns its original.
       One cache slot covers both mutually exclusive menus. */
    int network=g_x86_insn==0x42c813u;
    int owner=network?2:1;
    if(option_attempt44 && option_attempt44!=owner)mb_option_release44();
    if(option_attempt44)return option_proxy44?option_proxy44:incoming;
    option_attempt44=owner;
    enum { SIZE=128+640*480/2 };
    char path[256];
    int len=snprintf(path,sizeof path,network?"%s/0003/NET_VS_BG.DDS":"%s/0003/OPT_BG.DDS",g_ext_root);
    pal_file *fp=len>0 && len<(int)sizeof path?pal_open(path,"rb"):NULL;
    unsigned char *raw=fp && pal_size(fp)==SIZE?malloc(SIZE):NULL;
    int read_ok=raw && pal_read(raw,SIZE,fp)==SIZE;
    if(fp)pal_close(fp);
    uint32_t tex=read_ok?d9_tex_create(g,640,480):0;
    uint32_t addr=tex?mb_texture_pixels(g,tex,640,480):0;
    int ok=addr && mb_option_dds44(raw,SIZE,mb_span(g,addr,640*480*4));
    free(raw);
    uint32_t p=ok?hle_heap_alloc(80):0;
    unsigned char *block=p?mb_span(g,p,80):NULL;
    if(block){
        memset(block,0,80);
        WR32(g,p,p+8);WR32(g,p+8,640);WR32(g,p+12,480);
        WR32(g,p+16,tex);WR32(g,p+20,tex+64);WR32(g,p+24,21);WR32(g,p+28,1);
        WR32(g,p+48,640);WR32(g,p+52,480);
        float uv[]={1.f/640,1.f/480};memcpy(block+64,uv,sizeof uv);
        option_proxy44=p;option_tex44=tex;
    }else{
        if(tex)mb_cg_tex_release(tex);
        if(p)hle_heap_free(p);
    }
    fprintf(stderr,network?"[r67-network] source=%08X background=%08X texture=%08X\n":
                   "[r65-option] source=%08X background=%08X texture=%08X\n",
            incoming,option_proxy44,option_tex44);
    return option_proxy44?option_proxy44:incoming;
}

/* The two volume loops and both copies of the resolution label use
 * decimal digits in a short MSVC string. Match 004C1EC0's cdecl return
 * without the desktop CRT's locale and vararg wrappers. */
static __attribute__((noinline)) int mb_option_number44(X86Guest *g,uint32_t site){
    int pair=site==0x4312c6u || site==0x431994u;
    if(!pair && site!=0x43078au && site!=0x4308aau)return 0;
    uint32_t sp=g->r[4],obj=g->r[6];
    if(!mb_span(g,sp,pair?16:12) || !mb_span(g,obj,28) ||
       RD32(g,sp+4)!=(pair?0x53655cu:0x536410u))return 0;
    uint32_t a=RD32(g,sp+8),b=pair?RD32(g,sp+12):0;
    if(a>65535 || b>65535)return 0;
    unsigned char *s=mb_span(g,obj+4,16);
    unsigned pos=0;
    for(int k=0;k<=pair;k++){
        uint32_t value=k?b:a,div=1;
        if(k)s[pos++]='x';
        while(value/div>=10)div*=10;
        do{s[pos++]='0'+value/div;value%=div;div/=10;}while(div);
    }
    s[pos]=0;
    WR32(g,obj+20,pos);WR32(g,obj+24,15);
    g->r[0]=obj;g->r[4]=sp+4;
    return 1;
}
