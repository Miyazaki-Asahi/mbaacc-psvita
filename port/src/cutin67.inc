/* AIR 7206/7207 packed as aligned RGBA. Load once for a Saber match.
   Touch the texture only after the GPU fence, never while drawing. */
#include <stdlib.h>
static struct {
    unsigned want,tick,mirror,attempted,alpha,flip,index;
    unsigned char *file;
    vita2d_texture *image;
} arc67;
void mb_arc_request67(unsigned want,unsigned tick,unsigned mirror){
    arc67.want=want;arc67.tick=tick;arc67.mirror=mirror;
}
static int arc_read67(int fd,unsigned char *out,unsigned bytes){
    while(bytes){
        int n=sceIoRead(fd,out,bytes);
        if(n<=0 || (unsigned)n>bytes)return 0;
        out+=n;bytes-=n;
    }
    return 1;
}
static int arc_header67(const unsigned *h,unsigned size){
    if(memcmp(h,"SABER067",8) || h[2]!=128 || h[25]!=size)return 0;
    for(unsigned k=2;k<25;k++)if(h[k]>=h[k+1] || h[k+1]-h[k]>530000)return 0;
    return 1;
}
static void arc_open67(void){
    arc67.attempted=1;
    int fd=sceIoOpen("app0:/ARC67.bin",SCE_O_RDONLY,0);
    if(fd<0)return;
    int n=sceIoLseek32(fd,0,SCE_SEEK_END);
    unsigned char *b=NULL;
    if(n>128 && n<=(6<<20) && sceIoLseek32(fd,0,SCE_SEEK_SET)==0){
        b=malloc(n);
        if(b && (!arc_read67(fd,b,n)||!arc_header67((const unsigned*)b,n))){free(b);b=NULL;}
    }
    sceIoClose(fd);
    if(!b)return;
    vita2d_texture *tex=vita2d_create_empty_texture(512,256);
    if(!tex){free(b);return;}
    vita2d_texture_set_filters(tex,SCE_GXM_TEXTURE_FILTER_LINEAR,SCE_GXM_TEXTURE_FILTER_LINEAR);
    arc67.file=b;arc67.image=tex;arc67.index=~0u;
}
static void arc_clear67(void){
    if(arc67.image)vita2d_free_texture(arc67.image);
    free(arc67.file);arc67.file=NULL;arc67.image=NULL;arc67.alpha=0;
}
/* One independent LZ4 block per pose. Longer matches are permitted here
   than in the actor cache (a full 512x256 texture versus a 96 KiB page). */
static int arc_len67(const unsigned char **s,const unsigned char *end,unsigned *len){
    unsigned x;
    do{if(*s==end)return 0;x=*(*s)++;*len+=x;}while(x==255);
    return *len<=524288;
}
static int arc_decode67(const unsigned char *s,unsigned len,unsigned char *dest){
    const unsigned char *end=s+len;
    unsigned used=0;
    while(s<end){
        unsigned tag=*s++,literal=tag>>4;
        if(literal==15 && !arc_len67(&s,end,&literal))return 0;
        if(literal>(unsigned)(end-s) || literal>524288-used)return 0;
        if(literal){memcpy(dest+used,s,literal);s+=literal;used+=literal;}
        if(s==end)return used==524288;
        if(end-s<2)return 0;
        unsigned back=s[0]+s[1]*256u,count=(tag&15)+4;s+=2;
        if(back==0 || back>used || (count==19 && !arc_len67(&s,end,&count)) || count>524288-used)return 0;
        unsigned char *dst=dest+used;used+=count;
        if(back>=count){memcpy(dst,dst-back,count);continue;}
        if(back==1){memset(dst,dst[-1],count);continue;}
        /* Repeat valid output by doubling. Source and destination never overlap. */
        while(count){unsigned copy=back<count?back:count;memcpy(dst,dst-back,copy);count-=copy;dst+=copy;back+=copy;}
    }
    return 0;
}
static void arc_prepare67(void){
    arc67.alpha=0;
    if(!arc67.want){
        if(arc67.attempted){arc_clear67();arc67.attempted=0;}
        return;
    }
    if(!arc67.attempted)arc_open67();
    unsigned t=arc67.tick;
    if(!arc67.image || !t || t>=128)return;
    unsigned k=t<13?0:t<28?1+(t-13)/5:t<38?4:5+(t-38)/5;
    if(k!=arc67.index){
        const unsigned *off=(const unsigned*)arc67.file+2;
        unsigned char *pixels=(unsigned char*)vita2d_texture_get_datap(arc67.image);
        if(!pixels || !arc_decode67(arc67.file+off[k],off[k+1]-off[k],pixels)){arc_clear67();return;}
        arc67.index=k;
    }
    arc67.flip=arc67.mirror;
    arc67.alpha=t<8?t*32:t>112?(128-t)*16:255;
}
static void arc_draw67(void){
    if(!arc67.alpha || !arc67.image)return;
    /* ScreenWidth=724, ScreenHeight=543. Keep 70% / 30% pivots and
       crop texture coordinates to the central 4:3 viewport. */
    float scale=543.f*1.28f/256.f;
    float u=256.f-724.f*.7f/scale;
    unsigned a=arc67.alpha;
    vita2d_draw_rectangle(118,0,724,543,((a*3u/5u)<<24)|0x381505);
    vita2d_draw_texture_tint_part_scale(arc67.image,arc67.flip?842.f:118.f,0.f,
        u,128.f-271.5f/scale,724.f/scale,543.f/scale,arc67.flip?-scale:scale,scale,(a<<24)|0xffffffu);
}

