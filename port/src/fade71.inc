/* Front buffer transitions. In this libvita2d build get_current_fb returns
 * the last queued scanout (index 0x24c), distinct from the next render
 * target (0x248). Fence it before sampling. Never retain the pointer across
 * swaps, touch the upload arena, or read pixels back to the CPU. */
#include <psp2/kernel/threadmgr.h>
static unsigned entering71,fromBlack71,extraAlpha71;
unsigned mb_picker_shade72;
static int front71(vita2d_texture *tex){
    void *p=vita2d_get_current_fb();
    if(!p || sceGxmTextureInitLinear(&tex->gxm_tex,p,
        SCE_GXM_TEXTURE_FORMAT_X8U8U8U8_1BGR,960,544,1)<0)return 0;
    vita2d_texture_set_filters(tex,SCE_GXM_TEXTURE_FILTER_POINT,SCE_GXM_TEXTURE_FILTER_POINT);
    return 1;
}
void mb_menu_begin71(int black){
    entering71=7;fromBlack71=black;
}
void mb_menu_cancel71(void){entering71=0;}
static void menu_blend71(void){
    /* Compose the previous scanout over live main-menu frames. Successive
       weights multiply. At 60 Hz this settles within 117 ms. */
    static const unsigned weight[]={0,56,95,132,162,192,216,237};
    if(mb_picker_shade72){
        vita2d_draw_rectangle(full116?0:view116.x,0,full116?960:view116.w,view116.h,mb_picker_shade72<<24);
    }else if(extraAlpha71){
        vita2d_draw_rectangle(full116?0:view116.x,0,full116?960:view116.w,view116.h,extraAlpha71<<24);
    }else if(entering71){
        unsigned k=entering71--;
        if(fromBlack71)vita2d_draw_rectangle(full116?0:view116.x,0,full116?960:view116.w,view116.h,(k*32)<<24);
        else{
            vita2d_texture prev={0};
            if(front71(&prev))vita2d_draw_texture_tint(&prev,0,0,(weight[k]<<24)|0xffffffu);
        }
    }
}
/* Only for a foreground menu constructor. The guest may take >150 ms
 * before producing the first complete page. Spread the dimming across
 * that work instead of sleeping before it. No CPU framebuffer copy. */
#include <psp2/kernel/processmgr.h>
unsigned mb_page_busy71;
static unsigned lastPage71,progress71;
void mb_page_start71(void){
    progress71=0;lastPage71=sceKernelGetProcessTimeLow();
    mb_page_busy71=1;
}
static int dimFront71(unsigned alpha){
    mb_gpu_sync();
    vita2d_texture prev={0};
    if(!front71(&prev))return 0;
    mb_gpu_begin(0xff000000u);
    vita2d_draw_texture(&prev,0,0);
    vita2d_draw_rectangle(full116?0:view116.x,0,full116?960:view116.w,view116.h,alpha<<24);
    vita2d_end_drawing();
    vita2d_swap_buffers();submitted=1;
    return 1;
}
void mb_page_work71(void){
    static const unsigned char step[]={10,18,24,30,36,39,41,43,45,48,49,52};
    if(!mb_page_busy71 || current_surface>=0 || wideRadio53)return;
    unsigned now=sceKernelGetProcessTimeLow();
    if(now-lastPage71<16667u)return;
    if(now-lastPage71>500000u || !dimFront71(step[progress71]) || ++progress71>=sizeof step)
        mb_page_busy71=0;
    lastPage71=now;
}
/* EXTRA is an event-driven reader with no idle redraws. Render its short
 * fades here without running a second guest tick or decoding a sheet twice.
 * The side chains stay lit. Each outgoing step uses the preceding result. */
/* Charge rendering time against the fade interval. The gallery does
   not run the normal Present limiter. Unsigned deltas also handle wrap. */
void mb_extra_wait116(unsigned start){
    unsigned used=sceKernelGetProcessTimeLow()-start;
    if(used<16467u)sceKernelDelayThread(16667u-used);
}
void mb_extra_out71(void){
    static const unsigned alpha[]={15,33,54,82,126,187,255};
    entering71=0;
    if(!mb_gpu_ready || wideRadio53)return;
    for(unsigned i=0;i<sizeof alpha/sizeof *alpha;i++){
        unsigned start=sceKernelGetProcessTimeLow();
        if(!dimFront71(alpha[i]))break;
        mb_extra_wait116(start);
    }
    mb_gpu_sync();
}
void mb_extra_alpha71(unsigned a){extraAlpha71=a;}
