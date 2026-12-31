/* The guest renders 640x480. Add the two 118x544 gutters to the display
   only, after the final composite. They do not consume guest texture slots. */
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#define SIDE_SIZE47 (120u*544u*4u)
static struct {
    unsigned char slot[128];
    unsigned want[2],resident[2],fade[2],failed[2],step[2];
    vita2d_texture *tex[3];
    int ready,fd;
} sides47;
static int plate_read47(unsigned dest,unsigned k){
    if(k>33 || dest>2 || !sides47.tex[dest])return 0;
    unsigned char *p=(unsigned char*)vita2d_texture_get_datap(sides47.tex[dest]);
#ifdef MB_VITA
    if(k==33 && p){
        int fd=sceIoOpen("app0:/saber63/plate63.bin",SCE_O_RDONLY,0);
        if(fd<0)return 0;
        unsigned count=0;
        while(count<SIDE_SIZE47){
            int n=sceIoRead(fd,p+count,SIDE_SIZE47-count);
            if(n<=0)break;
            count+=n;
        }
        sceIoClose(fd);
        return count==SIDE_SIZE47;
    }
#endif
    if(!p || sceIoLseek32(sides47.fd,128+SIDE_SIZE47*k,SCE_SEEK_SET)!=(int)(128+SIDE_SIZE47*k))return 0;
    for(unsigned done=0;done<SIDE_SIZE47;){
        int n=sceIoRead(sides47.fd,p+done,SIDE_SIZE47-done);
        if(n<=0 || (unsigned)n>SIDE_SIZE47-done)return 0;
        done+=(unsigned)n;
    }
    return 1;
}
#ifdef MB_VITA
static vita2d_texture *plain65;
static void plain_boot65(void){
    int fd=sceIoOpen("app0:/plain65.bin",SCE_O_RDONLY,0);
    if(fd<0)return;
    vita2d_texture *t=vita2d_create_empty_texture(120,544);
    unsigned char *p=t?(unsigned char*)vita2d_texture_get_datap(t):NULL;
    unsigned done=0;
    while(p && done<SIDE_SIZE47){
        int n=sceIoRead(fd,p+done,SIDE_SIZE47-done);
        if(n<=0)break;
        done+=n;
    }
    sceIoClose(fd);
    if(done==SIDE_SIZE47){
        vita2d_texture_set_filters(t,SCE_GXM_TEXTURE_FILTER_POINT,SCE_GXM_TEXTURE_FILTER_POINT);
        plain65=t;
    }else if(t)vita2d_free_texture(t);
}
#endif
static vita2d_texture *chain47(void){
    /* EXTRA retains the main outer sigils. Inner chains use the plain texture. */
    return sides47.tex[0];
}
static void rails_boot47(void){
    int f=sceIoOpen("app0:/sides47.bin",SCE_O_RDONLY,0);
    if(f<0)return;
    sides47.fd=f;
    if(sceIoRead(f,sides47.slot,128)!=128 || memcmp(sides47.slot+120,"MB47",4) || sides47.slot[124]!=33)goto fail;
    for(unsigned k=0;k<3;k++){
        sides47.tex[k]=vita2d_create_empty_texture(120,544);
        if(sides47.tex[k])vita2d_texture_set_filters(sides47.tex[k],SCE_GXM_TEXTURE_FILTER_POINT,SCE_GXM_TEXTURE_FILTER_POINT);
    }
    if(!plate_read47(0,0))goto fail;
#ifdef MB_VITA
    plain_boot65();
#endif
    sides47.ready=1;
    return;
fail:
    sceIoClose(f);
    for(unsigned k=0;k<3;k++)if(sides47.tex[k]){vita2d_free_texture(sides47.tex[k]);sides47.tex[k]=NULL;}
}
void mb_sides47(unsigned left,unsigned right){
    for(unsigned j=0;j<2;j++){
        unsigned id=j?right:left,k=id<120?sides47.slot[id]:0;
        if(k>32)k=0;
#ifdef MB_VITA
        if(id==21)k=33;
#endif
        if(k!=sides47.want[j]){sides47.want[j]=k;sides47.failed[j]=0;}
    }
}
/* Called after the GXM fence. No card reads during stable play, even
   when the archive is incomplete or a portrait failed to allocate. */
static void plates_prepare47(void){
    if(!sides47.ready)return;
    for(unsigned j=0;j<2;j++){
        unsigned k=sides47.want[j];
        if(k && k!=sides47.resident[j] && !sides47.failed[j] && !sides47.step[j]){
            sides47.fade[j]=0;
            sides47.resident[j]=plate_read47(1+j,k)?k:0;
            sides47.failed[j]=!sides47.resident[j];
        }
    }
}
static void plate_draw47(unsigned side,unsigned slot,unsigned alpha){
    vita2d_texture_vertex *p=vita2d_pool_memalign(4*sizeof(*p),8);
    if(!p)return;
    float x=side?842.f:0.f;
    for(unsigned k=0;k<4;k++){
        p[k]=(vita2d_texture_vertex){x+(k&1?118.f:0.f),k&2?544.f:0.f,.5f,
            ((k&1)^side)?118.f/120.f:0.f,k&2?1.f:0.f};
    }
    vita2d_draw_array_textured(slot?sides47.tex[slot]:chain47(),SCE_GXM_PRIMITIVE_TRIANGLE_STRIP,p,4,0xffffffu|(alpha<<24));
}
/* Ease toward chains before overwriting a visible portrait. The CPU
   and GPU both advance this curve once per presented image. */
static unsigned opacity51(unsigned j){
    static const unsigned char ramp[]={0,5,19,40,66,96,128,159,189,215,236,250,255};
    unsigned n=sides47.step[j];
    if(sides47.want[j] && sides47.want[j]==sides47.resident[j])n+=n<12;
    else n-=n>0;
    sides47.step[j]=n;
    return sides47.fade[j]=ramp[n];
}
static void rails_draw47(void){
    for(unsigned j=0;j<2;j++){
        if(!sides47.ready){vita2d_draw_rectangle(j?842:0,0,118,544,0xff371227u);continue;}
        unsigned a=opacity51(j);
        if(a!=255)plate_draw47(j,0,255);
        if(a)plate_draw47(j,j+1,a);
    }
}


/* CPU presentation is also used between scenes, when no GXM pass exists.
   Read the same three fenced plates as the GPU path. Always restore the
   544th scanline as well. Do not read any card data on a steady frame. */
void mb_rails_cpu49(uint32_t *fb){
    if(!fb || !sides47.ready)return;
    plates_prepare47();
    for(unsigned side=0;side<2;side++){
        unsigned a=opacity51(side);
        const uint32_t *chain=(const uint32_t*)vita2d_texture_get_datap(chain47());
        const uint32_t *p=a?(const uint32_t*)vita2d_texture_get_datap(sides47.tex[1+side]):chain;
        if(!p || !chain)continue;
        for(unsigned y=0;y<544;y++,p+=120,chain+=120){
            uint32_t *row=fb+y*960;
            if(a>0 && a<255){
                for(unsigned x=0;x<118;x++){
                    uint32_t u=chain[x],v=p[x];
                    unsigned rb=(((u&0xff00ff)*(256-a)+(v&0xff00ff)*a)>>8)&0xff00ff;
                    unsigned g=(((u&0xff00)*(256-a)+(v&0xff00)*a)>>8)&0xff00;
                    row[side?959-x:x]=0xff000000u|rb|g;
                }
            }else if(side)for(unsigned x=0;x<118;x++)row[959-x]=p[x];
            else memcpy(row,p,118*4);
        }
    }
}
