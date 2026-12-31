#ifdef MB_VITA
extern void mb_lobby_view63(unsigned *);
extern unsigned mb_lobby_visible85(void);
#define MB_NET85
#include "option85data.inc"
#undef MB_NET85
/* Reserve three unused rows of the existing HUD texture. Headers retain
   the 32-pixel logical left margin of 4DA8DC and the 14px type scale. */
static void netCaption85(unsigned char *pixels,unsigned lang){
    memset(pixels+512*32*14,0,512*32*3);
    for(unsigned j=0;j<3;j++){
        unsigned k=j==2?6+lang:2*lang+j,w=netBox85[k].w,h=netBox85[k].h;
        unsigned char *dest=pixels+512*((14+j)*32+(32-h)/2);
        for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
            unsigned i=y*w+x,a=netInk85[netBox85[k].off+(i>>1)];
            dest[y*512+x]=17*((i&1)?a&15:a>>4);
        }
    }
}
extern int mb_language60(void);
static void hud_draw63(void){
    static vita2d_texture *tex;
    static unsigned loaded=99;
    unsigned v[4];
    mb_lobby_view63(v);
    unsigned n=v[0];
    extern unsigned mb_link_seat63(void);
    unsigned seat=mb_link_seat63();
    unsigned active=mb_lobby_visible85();
    if((!active && !seat) || n>15)return;
    static unsigned short left[14];
    unsigned lang=mb_language60();
    if(lang>2)lang=1;
    if(!tex){
        tex=vita2d_create_empty_texture(512,592);
        if(!tex)return;
    }
    if(loaded!=lang){
        int fd=sceIoOpen("app0:/hud63.bin",SCE_O_RDONLY,0);
        if(fd<0)return;
        unsigned sz=512u*592,done=0;
        unsigned char *pixels=vita2d_texture_get_datap(tex);
        if(pixels && sceIoLseek32(fd,lang*sz,SCE_SEEK_SET)==(int)(lang*sz)){
            while(done<sz){
                int r=sceIoRead(fd,pixels+done,sz-done);
                if(r<=0)break;
                done+=r;
            }
        }
        sceIoClose(fd);if(done!=sz)return;
        netCaption85(pixels,lang);
        for(unsigned j=0;j<14;j++){
            unsigned x=512;
            for(unsigned y=0;y<32;y++)for(unsigned k=0;k<x;k++)
                if(pixels[512*(j*32+y)+k]){x=k;break;}
            left[j]=x<512?x:0;
        }
        for(unsigned i=sz;i>0;i--)((unsigned*)pixels)[i-1]=0xffffffu|((unsigned)pixels[i-1]<<24);
        loaded=lang;
    }
    if(seat){
        float x=seat==1?124:780;
        if(full116)x+=seat==1?-117.f:117.f;
        vita2d_draw_rectangle(px116(x),py116(5),56*view116.kx,py116(32),0xdf281209);
        vita2d_draw_texture_tint_part_scale(tex,px116(x),py116(5),400+(seat-1)*56,544,56,32,view116.kx,view116.ky,0xffffffffu);
    }
    if(!active)return;
    extern unsigned mb_lobby_alpha72(void);
    unsigned a=n<5?mb_lobby_alpha72():255;
    if(!a)return;
    /* Match a 640x80 Information strip at logical y=380..460. The
       foreground uses the same margins as OPTION and leaves both
       decorative side panels untouched, including during code entry. */
    const unsigned ink=(a<<24)|0xffffff;
    vita2d_draw_rectangle(full116?0:px116(118),py116(430),full116?960:724*view116.kx,py116(90),((a*180+127)/255)<<24);
    vita2d_draw_rectangle(full116?0:px116(118),py116(435),full116?960:724*view116.kx,py116(1),(a<<24)|0xdcdcdc);
    vita2d_draw_rectangle(full116?0:px116(118),py116(515),full116?960:724*view116.kx,py116(1),(a<<24)|0xdcdcdc);
    vita2d_draw_texture_tint_part_scale(tex,full116?36:px116(154),py116(410),0,14*32,512,32,view116.kx,view116.ky,ink);
    unsigned crop=n && n<=14?left[n-1]:0;
    unsigned row=n==15?16:n?n-1:15;
    vita2d_draw_texture_tint_part_scale(tex,full116?36:px116(154),py116(451),crop,row*32,512-crop,32,view116.kx,view116.ky,ink);
    if(v[0] && v[3]){
        unsigned z=v[1];
        for(int j=5;j>=0;j--){
            int x=330+j*52;
            unsigned chosen=v[3]==2 && j==(int)v[2];
            vita2d_draw_rectangle(px116(x),py116(242),40*view116.kx,py116(48),chosen?0xffb76523:0xe92f1811);
            vita2d_draw_texture_tint_part_scale(tex,px116(x),py116(242),(z%10)*40,544,40,48,view116.kx,view116.ky,0xffffffffu);
            vita2d_draw_rectangle(px116(x),py116(289),40*view116.kx,py116(chosen?3:1),chosen?0xffffffff:0xffc28859);
            z/=10;
        }
    }
}
#endif
