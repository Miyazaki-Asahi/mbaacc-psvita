#include "viewport116.inc"
/* AIR 7206/7207 and 4021/24021 packed as aligned RGBA. Load once for a Saber match.
   Touch the texture only after the GPU fence, never while drawing. */
#include <stdlib.h>
static struct {
    unsigned want,tick,mirror,attempted,alpha,flip,index;
    unsigned char *file,*buf;
    unsigned aux,effects,cloud,backdrop,total,cursor;
    int reading;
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
    if(memcmp(h,"SABER068",8) || h[2]!=512 || h[51]!=size)return 0;
    for(unsigned i=256;i<466;i++)if(((const unsigned char*)h)[i]>=16)return 0;
    for(unsigned k=2;k<51;k++)if(h[k]>=h[k+1] || h[k+1]-h[k]>530000)return 0;
    return 1;
}
/* Split app0 reads over VS frames. Never nest a file operation in
   rendering and never commit a partial archive. A direct entry to
   training takes the same path. Ordinary attacks require no reads. */
static void arc_open67(void){
    if(!arc67.attempted){
        arc67.attempted=1;
        int fd=sceIoOpen("app0:/ARC68.bin",SCE_O_RDONLY,0);
        if(fd<0)return;
        int n=sceIoLseek32(fd,0,SCE_SEEK_END);
        if(n<=512 || n>(6<<20) || sceIoLseek32(fd,0,SCE_SEEK_SET)!=0 ||
           !(arc67.file=malloc(n))){sceIoClose(fd);return;}
        arc67.reading=fd;arc67.cursor=0;arc67.total=n;
    }
    unsigned char *b=arc67.file;
    unsigned left=arc67.total-arc67.cursor;
    unsigned take=left>49152?49152:left;
    int ok=arc_read67(arc67.reading,b+arc67.cursor,take);
    if(ok && (arc67.cursor+=take)<arc67.total)return;
    sceIoClose(arc67.reading);
    arc67.total=0;arc67.file=NULL;
    if(!ok || !arc_header67((const unsigned*)b,arc67.cursor)){free(b);return;}
    unsigned char *buf=malloc(529408);
    if(!buf){free(b);return;}
    vita2d_texture *tex=vita2d_create_empty_texture(1024,544);
    if(!tex){free(buf);free(b);return;}
    arc67.aux=~0u;arc67.effects=arc67.cloud=arc67.backdrop=0;arc67.buf=buf;
    vita2d_texture_set_filters(tex,SCE_GXM_TEXTURE_FILTER_LINEAR,SCE_GXM_TEXTURE_FILTER_LINEAR);
    arc67.file=b;arc67.image=tex;arc67.index=~0u;
}
static void arc_clear67(void){
    if(arc67.total){sceIoClose(arc67.reading);arc67.total=0;}
    if(arc67.image)vita2d_free_texture(arc67.image);
    free(arc67.buf);arc67.buf=NULL;free(arc67.file);arc67.file=NULL;arc67.image=NULL;arc67.alpha=0;
}
/* One independent LZ4 block per pose. Longer matches are permitted here
   than in the actor cache (a full 512x256 texture versus a 96 KiB page). */
#include "lz70.inc"
static int arc_len67(const unsigned char **s,const unsigned char *end,unsigned *len){
    unsigned x;
    do{if(*s==end)return 0;x=*(*s)++;*len+=x;}while(x==255);
    return *len<=529408;
}
static int arc_decode67(const unsigned char *s,unsigned len,unsigned char *dest,unsigned capacity){
    if(capacity>529408)return 0;
    const unsigned char *end=s+len;
    unsigned used=0;
    while(s<end){
        unsigned tag=*s++,literal=tag>>4;
        if(literal==15 && !arc_len67(&s,end,&literal))return 0;
        if(literal>(unsigned)(end-s) || literal>capacity-used)return 0;
        if(literal){lz_literal70(dest+used,s,literal,(unsigned)(end-s),capacity-used);s+=literal;used+=literal;}
        if(s==end)return used==capacity;
        if(end-s<2)return 0;
        unsigned back=s[0]+s[1]*256u,count=(tag&15)+4;s+=2;
        if(back==0 || back>used || (count==19 && !arc_len67(&s,end,&count)) || count>capacity-used)return 0;
        lz_match70(dest+used,back,count,capacity-used);
        used+=count;
    }
    return 0;
}
/* A single padded atlas lives only during a Saber match. The left
   half is shared by the two animations and the night sky. The right
   half holds the reusable flare sheet and the beam/background slot. */
static int arc_tile68(unsigned index,unsigned x,unsigned y,unsigned w,unsigned h){
    const unsigned *off=(const unsigned*)arc67.file+2;
    unsigned char *out=(unsigned char*)vita2d_texture_get_datap(arc67.image);
    if(!out || !arc_decode67(arc67.file+off[index],off[index+1]-off[index],arc67.buf,w*h*4))return 0;
    for(unsigned line=0;line<h;line++)
        memcpy(out+4*((y+line)*1024+x),arc67.buf+4*w*line,4*w);
    return 1;
}
static unsigned arc_air68(unsigned t){
    if(t<35)return t*60/35;
    if(t<45)return 60+(t-35)*14/10;
    if(t<110)return 74+(t-45)*60/65;
    if(t<116)return 134+(t-110)*10/6;
    return 144+(t-116)*66/39;
}
static void arc_prepare67(void){
    arc67.alpha=0;
    if(!arc67.want){
        if(arc67.attempted){arc_clear67();arc67.attempted=0;}
        return;
    }
    if(!arc67.attempted || arc67.total)arc_open67();
    unsigned t=arc67.tick;
    if(!arc67.image || !t)return;
    /* Decode the reusable overlays on separate, inactive transfers. */
    if(t==128){
        if(!arc67.effects){
            if(!arc_tile68(40,512,0,512,256))goto fail;
            arc67.effects=1;
        }else if(!arc67.backdrop){
            if(!arc_tile68(39,864,256,128,256))goto fail;
            arc67.backdrop=1;
        }
        return;
    }
    arc67.flip=arc67.mirror;
    if(t<128){
        unsigned k=t<13?0:t<28?1+(t-13)/5:t<38?4:5+(t-38)/5;
        if(k!=arc67.index){
            if(!arc_tile68(k,0,0,512,256))goto fail;
            arc67.index=k;arc67.cloud=0;
        }
        arc67.alpha=t<8?t*32:t>112?(128-t)*16:255;
        return;
    }
    if(t<256 || t>=510)return;
    t-=256;
    if(!arc67.effects){
        if(!arc_tile68(40,512,0,512,256))goto fail;
        arc67.effects=1;
    }
    if(t<155){
        unsigned k=23+arc67.file[256+arc_air68(t)];
        if(!arc67.backdrop){
            if(!arc_tile68(39,864,256,128,256))goto fail;
            arc67.backdrop=1;
        }
        if(t>=112 && arc67.aux!=43+((t-112)/4)%6){
            /* The backdrop uses the far right of the lower atlas. */
            unsigned beam=43+((t-112)/4)%6;
            if(!arc_tile68(beam,512,256,320,180))goto fail;
            arc67.aux=beam;
        }
        if(arc67.index!=k){
            if(!arc_tile68(k,0,0,376,352))goto fail;
            arc67.index=k;arc67.cloud=0;
        }
    }else{
        /* Use the white flash to preload the sky, halo and first beam
           on different frames. Seeking straight to release also works. */
        if(arc67.index!=41){
            if(!arc_tile68(41,0,0,480,270))goto fail;
            arc67.index=41;
        }
        if(t>=163 && !arc67.cloud){
            if(!arc_tile68(42,0,288,256,256))goto fail;
            arc67.cloud=1;
        }
        if(t>=175){
            unsigned k=43+(t<193?0:((t-193)/4)%6);
            if(k!=arc67.aux){
                if(!arc_tile68(k,512,256,320,180))goto fail;
                arc67.aux=k;
            }
        }
    }
    arc67.alpha=t<4?64+t*48:t>238?(254-t)*16-1:255;
    return;
fail:
    arc_clear67();
}
/* Extend the scissor into the side margins for the wide cinematic.
   Keep the centre and HUD strips. Clip UVs before horizontal reflection. */
static inline float arcMargin117(void){return full116?(960.f*543.f/544.f-724.f)*.5f:0.f;}
static void arc_quad68(float u,float v,float w,float h,float x,float y,
                       float dx,float dy,unsigned color,unsigned opacity){
    float r=x+dx,b=y+dy;
    float rim=arcMargin117();
    if(!opacity || r<=-rim || x>=724+rim || b<=58 || y>=504)return;
    float sx=dx/w,sy=dy/h;
    if(x< -rim){u-= (x+rim)/sx;x= -rim;}
    if(y<58){v+=(58-y)/sy;y=58;}
    if(r>724+rim)r=724+rim;
    if(b>504)b=504;
    unsigned a=(arc67.alpha*opacity+127)/255;
    if(!a)return;
    vita2d_draw_texture_tint_part_scale(arc67.image,px116(arc67.flip?842-x:118+x),py116(y),
        u,v,(r-x)/sx,(b-y)/sy,(arc67.flip?-sx:sx)*view116.kx,sy*view116.ky,color|(a<<24));
}
static void arc_flare68(float x,float y,float w,float h,unsigned c,unsigned a){
    arc_quad68(792,0,200,200,x-w*.5f,y-h*.5f,w,h,c,a);
}
static void arc_light68(unsigned t){
    /* SFF 6034/36/37/38. Fresh embers every sixteen ticks, driven by
       the actor clock so a frozen frame can never accumulate emitters. */
    for(unsigned i=0;i<4;i++){
        unsigned n=(t&15)+16*i;
        if(n>=56)continue;
        unsigned a=n<8?32+n*20:n>40?32+(56-n)*10:192;
        float x=(int)(((t+64-n)/16*199)%850)-220.f;
        arc_quad68(512+94*((t+64-n)/16%3),52,90,113,x,416.f-6*n,272,530,0xffffff,a*2/3);
    }
    unsigned p=t%48;
    arc_quad68(512,0,237,48,-180,365.f-4.5f*p,1090,202,0xffffff,p<24?32+p*4:32+(48-p)*4);
    for(unsigned i=0;i<5;i++){
        unsigned age=(t+i*17)%31;
        float x=(float)(((t+100-age+i*41)*47)%770);
        arc_flare68(x,544.f-19*age,3+i*1.5f,70+i*23,0xb1eaff,85);
    }
    arc_flare68(362,531,1350,345,0x19cfff,192);
    if(t<43){
        arc_flare68(274,65,730,210,0x11deff,t<32?205:(43-t)*18);
    }
    if(t>32 && t<116){
        unsigned a=t<48?(t-32)*14:t>100?(116-t)*14:224;
        arc_flare68(79,94,370,395,0x6ff5ff,a);
        arc_flare68(95,93,94,590,0xff873a,a*3/4);
        arc_flare68(85,95,364,35,0xffefe4,a);
        arc_flare68(68,93,172,222,0xffffff,a);
    }
    if(t>=112){
        unsigned a=t<122?(t-112)*24:240;
        arc_quad68(656,186,128,66,-arcMargin117(),60,724+2*arcMargin117(),442,0xffffff,a/4);
        /* Lead the flash with the actual oblique beam, from the
           right of the face down to the lower edge. */
        float x=302.f-(t-112)*6;
        arc_quad68(512,256,320,180,x-284,0,998,543,0xffffff,a);
        arc_flare68(x+432,134,446,820,0x73e8ff,a*3/4);
        arc_flare68(x+284,496,476,415,0x4bdfff,a*3/4);
    }
}
static void arc_second68(unsigned t){
    SceGxmFragmentProgram *normal=_vita2d_textureTintFragmentProgram;
    if(t<155){
        float x=-(float)((t*8)%384);
        if(x> -arcMargin117())x-=384;
        for(;x<724+arcMargin117();x+=384)
            arc_quad68(864,256,128,256,x,0,384,543,0xffffff,255);
        unsigned air=arc_air68(t);
        float zoom=air<67?1.f:air<137?1.f+(air-67)*.002f:air<146?1.14f:air<155?1.f+(155-air)*.014f:1.f;
        float s=2.48f*zoom;
        float shift=t<35?54.f:t<45?(45-t)*5.4f:0;
        arc_quad68(0,0,376,352,362-188*s+shift,278-176*s,376*s,352*s,0xffffff,255);
        if(add_ready38==3)_vita2d_textureTintFragmentProgram=add38[2];
        arc_light68(t);
    }else if(t>=193){
        unsigned n=t-193;
        arc_quad68(0,0,480,270,-121,0,966,543,0xffffff,255);
        if(add_ready38==3)_vita2d_textureTintFragmentProgram=add38[2];
        float d=180+6.f*n;
        arc_quad68(0,288,256,256,406-d*.5f,324-d*.5f,d,d,0xffd491,152);
        arc_quad68(512,170,80,84,90-n*1.8f,337+n*.6f,352,184,0xffdaaa,164);
        arc_quad68(512,256,320,180,-122,0,966,543,0xffffff,255);
        arc_quad68(596,170,56,84,350-n,149-n*.5f,144+2*n,278+n,0xffffff,180);
        arc_flare68(573,160,348+n,332+n,0x3dbeff,237);
        arc_flare68(574,160,152,156,0xf8ffff,255);
        arc_flare68(253,482,332+9*n,270+5*n,0x67c7ff,158+(n<24?4*n:96));
    }
    _vita2d_textureTintFragmentProgram=normal;
    unsigned a=t<141?0:t<155?(t-140)*17:t<193?255:t<201?(201-t)*28:0;
    if(a)vita2d_draw_rectangle(full116?0:view116.x,py116(58),full116?960:view116.w,py116(446),(a<<24)|0xffffffu);
}
static void arc_draw67(void){
    if(!arc67.alpha || !arc67.image)return;
    if(arc67.tick>=256){arc_second68(arc67.tick-256);return;}
    /* ScreenWidth=724, ScreenHeight=543. Keep 70% / 30% pivots and
       crop texture coordinates to the central 4:3 viewport. */
    float scale=543.f*1.28f/256.f;
    float u=256.f-724.f*.7f/scale;
    unsigned a=arc67.alpha;
    if(full116){
        /* Same 70/30 horizontal pivot. Crop vertically with uniform
           magnification, without sampling outside the cut-in tile. */
        float s=scale*(960.f/724.f);
        vita2d_draw_rectangle(0,0,960,544,((a*3u/5u)<<24)|0x381505);
        vita2d_draw_texture_tint_part_scale(arc67.image,arc67.flip?960.f:0.f,0.f,
            u,128.f-272.f/s,960.f/s,544.f/s,arc67.flip?-s:s,s,(a<<24)|0xffffffu);
        return;
    }
    vita2d_draw_rectangle(view116.x,0,view116.w,view116.h,((a*3u/5u)<<24)|0x381505);
    vita2d_draw_texture_tint_part_scale(arc67.image,px116(arc67.flip?842.f:118.f),0.f,
        u,128.f-271.5f/scale,724.f/scale,543.f/scale,(arc67.flip?-scale:scale)*view116.kx,scale*view116.ky,(a<<24)|0xffffffu);
}

