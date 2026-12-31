/* PC SH_BLUR.CFX / BgPointBlur. libvita2d has no arbitrary PS 2.0 support.
   Run the shader's two spatial transforms on a mesh. Keep colour correction
   and the three-channel mean on GXM, without a framebuffer readback.
   Attribute values are derived from the actual, animated PC command. */
#include "field82.inc"
enum { STRIP82=CH82*(2*(CW82+1)+2)-2 };
static SceGxmFragmentProgram *heatPrograms82[3];
static unsigned heatReady82;
static int heatProgramsReady82(void){
    if(heatReady82==3)return 1;
    if(heatReady82 || alpha_ready34!=4 || add_ready38!=3)return 0;
    SceGxmShaderPatcher *p=vita2d_get_shader_patcher();
    if(!p)return 0;
    for(int i=0;i<3;i++){
        SceGxmBlendInfo b={0};
        /* 0 writes EXFADE08 into alpha. 1 copies the unwarped centre.
           2 adds the blurred field, modulated by the same destination A. */
        b.colorMask=i?(SCE_GXM_COLOR_MASK_R|SCE_GXM_COLOR_MASK_G|SCE_GXM_COLOR_MASK_B):SCE_GXM_COLOR_MASK_A;
        b.alphaFunc=b.colorFunc=SCE_GXM_BLEND_FUNC_ADD;
        b.alphaSrc=SCE_GXM_BLEND_FACTOR_ONE;b.alphaDst=SCE_GXM_BLEND_FACTOR_ZERO;
        b.colorSrc=i==1?SCE_GXM_BLEND_FACTOR_ONE_MINUS_DST_ALPHA:SCE_GXM_BLEND_FACTOR_DST_ALPHA;
        b.colorDst=i==1?SCE_GXM_BLEND_FACTOR_ZERO:SCE_GXM_BLEND_FACTOR_ONE;
        const SceGxmProgram *v=sceGxmVertexProgramGetProgram(i?_vita2d_textureVertexProgram:_vita2d_colorVertexProgram);
        if(!v || sceGxmShaderPatcherCreateFragmentProgram(p,heatIds82[i!=0],SCE_GXM_OUTPUT_REGISTER_FORMAT_UCHAR4,
            SCE_GXM_MULTISAMPLE_NONE,&b,v,&heatPrograms82[i])<0 || !heatPrograms82[i]){
            heatReady82=4;return 0;
        }
        ++heatReady82;
    }
    return 1;
}
static int heatSource82;
int mb_heat_start82(unsigned raw,unsigned tone){
    if(raw>=MB_NTARGETS || !heatProgramsReady82() ||
       !mb_surface_get(raw,960,544))return 0;
    if(tone<MB_NTARGETS && tone!=raw && mb_surface_get(tone,960,544))heatSource82=tone;
    else heatSource82=raw;
    mb_surface_begin(raw,0xff000000u,1);
    heatCapture82=1;
    return 1;
}
static void heatQuad82(vita2d_texture_vertex *q,float x,float w,float h,float du){
    q[0]=(vita2d_texture_vertex){x,0,.5f,((full116?0.f:118.f)+du)/960.f,0};
    q[1]=(vita2d_texture_vertex){x+w,0,.5f,((full116?960.f:842.f)+du)/960.f,0};
    q[2]=(vita2d_texture_vertex){x,h,.5f,((full116?0.f:118.f)+du)/960.f,(full116?1.f:543.f/544.f)};
    q[3]=(vita2d_texture_vertex){x+w,h,.5f,((full116?960.f:842.f)+du)/960.f,(full116?1.f:543.f/544.f)};
}
static unsigned gray82(float c){
    unsigned k=c>=255?255:c>0?(unsigned)(c+.5f):0;
    /* Never let vita2d bypass the tinted program for white RGB. */
    return 0xfe000000u|k*0x010101;
}
void mb_heat_finish82(unsigned raw,float value,float adjust){
    heatCapture82=0;mb_surface_end();
    if(heatSource82==(int)raw)return;
    int tone=heatSource82;
    heatSource82=raw;
    vita2d_texture *pic=surfaces[raw].tex;
    if(sceGxmTextureGetType(&pic->gxm_tex)!=SCE_GXM_TEXTURE_LINEAR)return;
    void *pixels=vita2d_texture_get_datap(pic);
    vita2d_texture plane={0};
    /* 1:1 point samples of each channel of the linear 960x544 ABGR
       surface. A virtual R8 view uses the same row stride, no copy. */
    if(!pixels || sceGxmTextureInitLinear(&plane.gxm_tex,pixels,SCE_GXM_TEXTURE_FORMAT_U8_1RRR,3840,544,1)<0)return;
    vita2d_texture_set_filters(&plane,SCE_GXM_TEXTURE_FILTER_POINT,SCE_GXM_TEXTURE_FILTER_POINT);
    mb_surface_begin(tone,0xff000000u,1);
    vita2d_texture_vertex *q=vita2d_pool_memalign(16*sizeof(*q),8);
    if(q){
        float gain=255.f*(1.f+value*adjust);
        unsigned mono=gray82(gain*value*(1.f/6.f));
        unsigned color=gray82(gain*(1.f-.5f*value));
        vita2d_set_blend_mode_add(1);
        heatQuad82(q,full116?0:118,full116?960:724,full116?544:543,0);
        vita2d_draw_array_textured(pic,SCE_GXM_PRIMITIVE_TRIANGLE_STRIP,q,4,color);
        for(int i=0;i<3 && (mono&255);i++){
            heatQuad82(q+4*(i+1),full116?0:118,full116?960:724,full116?544:543,.25f*i-.375f);
            vita2d_draw_array_textured(&plane,SCE_GXM_PRIMITIVE_TRIANGLE_STRIP,q+4*(i+1),4,mono);
        }
        vita2d_set_blend_mode_add(0);heatSource82=tone;
    }
    mb_surface_end();
}
static float clamp82(float x,float low,float high){return x<low?low:x>high?high:x;}
static float iradius82(float x,float y){
    /* Close to the centre the PC direction vector has no length. Limit
       the singularity to one mesh cell. The adjacent texels still move. */
    float r=x*x+y*y;
    return 1.f/__builtin_sqrtf(r>.0004f?r:.0004f);
}
typedef struct {float u,v,a,b;} Displace82;
static Displace82 radial82(float x,float y,float m,float cx,float cy,float power){
    /* Temp0 first shifts by .2*power toward image centre. Its final
       lookup is at UV + 3*power*mask toward the orbiting centre.
       Original stage surfaces have 1024x512 normalised texel units. */
    float u=x*(1.f/1024.f),v=y*(1.f/512.f);
    float dx=cx*(1.f/1024.f)-u,dy=cy*(1.f/512.f)-v;
    float s=3.f*power*m*iradius82(dx,dy);
    u+=s*dx;v+=s*dy;
    dx=320.f/1024.f-u;dy=240.f/512.f-v;
    s=.2f*power*iradius82(dx,dy);
    float scaleX=(1024.f*181.f)/(160.f*960.f),scaleY=(512.f*181.f)/(160.f*544.f);
    if(full116){
        /* The stage capture has already been projected, including
           camera crop. Convert both the orbit and its displacement
           back to that texture, without changing the PC parameters. */
        scaleX=1024.f/640.f;scaleY=(512.f/480.f)*mb_scale117;
        v+=mb_y117/(512.f*mb_scale117);
    }
    return (Displace82){(full116?0.f:118.f/960.f)+u*scaleX,v*scaleY,s*dx*scaleX,s*dy*scaleY};
}
int mb_heat_draw82(float cx,float cy,float power){
    const unsigned bytes=STRIP82*(sizeof(vita2d_color_vertex)+4*sizeof(vita2d_texture_vertex))+4*(sizeof(vita2d_texture_vertex)+sizeof(vita2d_color_vertex));
    if(heatReady82!=3 || current_surface==heatSource82 ||
       vita2d_pool_free_space()<bytes+580u*1024u)return 0;
    vita2d_color_vertex *a=vita2d_pool_memalign(bytes,8);
    if(!a)return 0;
    vita2d_texture_vertex *q=(vita2d_texture_vertex*)(a+STRIP82);
    vita2d_texture_vertex *t=q+4;
    const float ox=current_surface<0 && !full116?view116.x:0.f;
    const float w=current_surface<0?(full116?960.f:view116.w):960.f*(full116 && final117()?14400.f/17.f:640.f)/surfaces[current_surface].w;
    const float h=current_surface<0?view116.h:544.f*480.f/surfaces[current_surface].h;
    heatQuad82(q,ox,w,h,0);
    /* Two rows retained. Stitch adjacent bands with degenerate vertices,
       so each weighted pair needs just one call. */
    Displace82 rows[2][CW82+1];unsigned n=0;
    unsigned char mask[2][CW82+1];
    for(unsigned y=0;y<=CH82;y++){
        /* Sample EXFADE at the same PC location as the shader. The
           33x25 grid, render target count and draw count stay fixed. */
        float py=y*20.f;
        if(full116)py=clamp82((py-mb_y117)/mb_scale117,0.f,480.f);
        float grid=py*.05f;
        unsigned lo=full116?(unsigned)grid:y,hi=lo<CH82?lo+1:lo;
        float f=grid-lo;
        for(unsigned x=0;x<=CW82;x++){
            unsigned m=field82[lo][x];
            if(full116){
                m=(unsigned)(m+f*((int)field82[hi][x]-(int)m)+.5f);
                /* Keep the centre fully transparent after resampling. */
                if(m==1)m=0;
            }
            mask[y&1][x]=m;
            rows[y&1][x]=radial82(x*20.f,py,m*(1.f/255.f),cx,cy,power);
        }
        if(!y)continue;
        for(int k=y==1?0:-1;k<2*(CW82+1)+(int)(y<CH82);k++){
            unsigned i=k<0?0:k>2*CW82+1?2*CW82+1:(unsigned)k;
            unsigned col=i/2,row=y-1+(i&1);
            Displace82 r=rows[row&1][col];
            float sx=ox+w*((float)col/CW82),sy=h*((float)row/CH82);
            a[n]=(vita2d_color_vertex){sx,sy,.5f,(unsigned)mask[row&1][col]<<24};
            for(unsigned j=0;j<4;j++){
                float u=clamp82(r.u+shift82[j]*r.a,(full116?.5f:118.5f)/960.f,(full116?959.5f:841.5f)/960.f);
                float v=clamp82(r.v+shift82[j]*r.b,.5f/544.f,(full116?543.5f:542.5f)/544.f);
                t[j*STRIP82+n]=(vita2d_texture_vertex){sx,sy,.5f,u,v};
            }
            n++;
        }
    }
    if(n!=STRIP82)return 0;
    vita2d_texture *src=surfaces[heatSource82].tex;
    SceGxmFragmentProgram *oldColor=_vita2d_colorFragmentProgram,*oldTint=_vita2d_textureTintFragmentProgram;
    _vita2d_colorFragmentProgram=heatPrograms82[0];
    vita2d_draw_array(SCE_GXM_PRIMITIVE_TRIANGLE_STRIP,a,n);
    _vita2d_colorFragmentProgram=oldColor;
    _vita2d_textureTintFragmentProgram=heatPrograms82[1];
    vita2d_draw_array_textured(src,SCE_GXM_PRIMITIVE_TRIANGLE_STRIP,q,4,0xfeffffffu);
    _vita2d_textureTintFragmentProgram=heatPrograms82[2];
    vita2d_texture_set_filters(src,SCE_GXM_TEXTURE_FILTER_LINEAR,SCE_GXM_TEXTURE_FILTER_LINEAR);
    for(int i=0;i<4;i++)vita2d_draw_array_textured(src,SCE_GXM_PRIMITIVE_TRIANGLE_STRIP,t+i*n,n,gray82(weight82[i]));
    vita2d_texture_set_filters(src,SCE_GXM_TEXTURE_FILTER_POINT,SCE_GXM_TEXTURE_FILTER_POINT);
    _vita2d_textureTintFragmentProgram=oldTint;
    /* Layer 11 lands on an opaque stage. Do not leak the intermediate
       EXFADE08 coverage into a later D3D target copy or fade. */
    vita2d_color_vertex *opaque=(vita2d_color_vertex*)(t+4*STRIP82);
    for(unsigned i=0;i<4;i++)opaque[i]=(vita2d_color_vertex){q[i].x,q[i].y,.5f,0xff000000u};
    _vita2d_colorFragmentProgram=heatPrograms82[0];
    vita2d_draw_array(SCE_GXM_PRIMITIVE_TRIANGLE_STRIP,opaque,4);
    _vita2d_colorFragmentProgram=oldColor;
    return 1;
}
