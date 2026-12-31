/* PC queue command 8 (004153B0) emits two independent endpoints per line.
 * Treating the next rain streak as vertices 2/3 of a strip joins unrelated
 * drops, producing large translucent triangles across the entire screen. */
enum { LINE_TAG101 = 0x4c4e3130u };
typedef struct {float x,y,z,rhw;uint32_t c,s;float u,v;} LineVertex101;

/* A host fallback must never rasterize the bounding box of a diagonal
 * streak. Use the same endpoint colors, with clipping at the destination. */
static void sw_lines101(X86Guest *g,const unsigned char *data,unsigned count,
                        unsigned stride,int expanded){
    mb_target dst=mb_color_target(g);
    if(!dst.ptr)return;
    unsigned step=expanded?2*stride:stride;
    for(unsigned i=0;i<count;i++,data+=step*2){
        LineVertex101 a,b;
        memcpy(&a,data,32);memcpy(&b,data+step,32);
        if(expanded){
            LineVertex101 other;
            memcpy(&other,data+stride,32);
            float x=(other.x-a.x)*.5f,y=(other.y-a.y)*.5f;
            a.x+=x;b.x+=x;a.y+=y;b.y+=y;
        }
        float dx=b.x-a.x,dy=b.y-a.y;
        float ax=dx<0?-dx:dx,ay=dy<0?-dy:dy;
        if(!(ax<=8192 && ay<=8192))continue;
        unsigned n=(unsigned)((ax>ay?ax:ay)+.5f);
        for(unsigned j=0;j<n;j++){
            float k=(float)j/n,x=a.x+k*dx+.5f,y=a.y+k*dy+.5f;
            if(!(x>=0 && x<dst.w && y>=0 && y<dst.h))continue;
            unsigned char *pixel=dst.ptr+((unsigned)y*dst.w+(unsigned)x)*dst.step;
            #define MIX101(shift) mb_tween((a.c>>(shift))&255u,(b.c>>(shift))&255u,j,n)
            mb_plot(pixel,dst.step,MIX101(16),MIX101(8),MIX101(0),MIX101(24));
            #undef MIX101
        }
    }
}

#ifdef MB_GXM
/* Convert directly into the recorder. The existing color shader interpolates
 * endpoint alpha (BG55 uses 50 -> 0). Preserve positions at both ends. */
static void expand_lines101(unsigned char *out,const unsigned char *data,unsigned count){
    for(unsigned i=0;i<count;i++,data+=64,out+=128){
        LineVertex101 q[4];
        memcpy(q,data,32);memcpy(q+2,data+32,32);
        float x=q[2].x-q[0].x,y=q[2].y-q[0].y;
        float len2=x*x+y*y;
        if(!(len2>0.f && len2<=134217728.f)){memset(out,0,128);continue;}
        float half=.5f/__builtin_sqrtf(len2),w=-y*half,h=x*half;
        q[1]=q[0];q[3]=q[2];
        for(unsigned k=0;k<4;k+=2){
            q[k].x-=w;q[k].y-=h;q[k+1].x+=w;q[k+1].y+=h;
        }
        memcpy(out,q,sizeof q);
    }
}
#endif
