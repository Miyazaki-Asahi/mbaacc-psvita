#ifdef MB_VITA
#include "closing65.inc"
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
/* Run only at the main menu's EXIT_GAME commit, before CRT teardown.
   Draw once on the current device; leave the frame on screen while idle. */
static void goodbye65(void){
    extern unsigned char *hle_fb_ptr(void);
    extern int mb_op_frame37(unsigned char *,unsigned);
    extern int mb_gpu_ready,pf_present(const unsigned char *,int,int);
    extern void mb_gpu_sync(void);
    mb_menu_sync60(0,mb_song60());
    unsigned char *fb=hle_fb_ptr();
    unsigned *surface=mb_gpu_ready?(unsigned*)malloc(640*480*4):NULL;
    if(surface || fb){
        const int w=sizeof closing65[0],h=sizeof closing65/w;
        for(int y=0;y<480;y++)for(int x=0;x<640;x++){
            int dx=x-(640-w)/2,dy=y-(480-h)/2;
            unsigned a=((unsigned)dx<w && (unsigned)dy<h)?closing65[dy][dx]:0;
            unsigned blue=13+(240-abs(y-240))/14;
            unsigned r=4+(a*245)/255,g=4+(a*247)/255,b=blue+((255-blue)*a)/255;
            if(surface)surface[640*y+x]=0xff000000|(r<<16)|(g<<8)|b;
            if(fb){unsigned char *p=fb+3*(640*y+x);p[0]=r;p[1]=g;p[2]=b;}
        }
        if(mb_gpu_ready)mb_gpu_sync();
        if(!surface || !mb_op_frame37((unsigned char*)surface,65)){
            if(fb)pf_present(fb,640,480);
        }
        sceKernelDelayThread(1650000);
        free(surface);
    }
    sceKernelExitProcess(0);
}
#endif

