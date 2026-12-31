/* 004A9C50 transforms the map plane, then projects the labels independently.
 * Vita2D texture vertices lack the RHW field of XYZRHW. Subdivide the plane
 * in its local coordinates before projecting each point to match its labels.
 * Constant-depth and flat UI batches pass through unchanged. */
static int map_plane46(const D9Vertex *v){
    float lo=v[0].rhw,hi=lo;
    for(unsigned k=0;k<4;k++){
        float q=v[k].rhw;
        if(!(q>.0001f && q<1000.f) || v[k].c!=v[0].c)return 0;
        if(q<lo)lo=q;
        if(q>hi)hi=q;
    }
    return hi>lo*1.003f;
}
static D9Vertex map_point46(const D9Vertex *v,const float *w,float x,float y){
    const float a[4]={(1.f-x)*(1.f-y),x*(1.f-y),(1.f-x)*y,x*y};
    float sx=0.f,sy=0.f,d=0.f,u=0.f,t=0.f;
    for(unsigned i=0;i<4;i++){
        float f=a[i]*w[i];
        sx+=f*v[i].x;sy+=f*v[i].y;d+=f;u+=a[i]*v[i].u;t+=a[i]*v[i].v;
    }
    float inv=1.f/d;
    return (D9Vertex){sx*inv,sy*inv,0,inv,v[0].c,0,u,t};
}
/* The map plane, its column and the town names share one projection.
   Move only the flat character and destination panels from 004A9C50.
   The opening and closing halves of the curtain need one common pivot. */
static int map_flat120(int id,const D9Vertex *v){
    const float l=v[0].x,t=v[0].y,w=v[3].x-l,h=v[3].y-t;
    if(v[2].x!=l || v[1].y!=t || v[1].x!=v[3].x || v[2].y!=v[3].y)return 0;
    /* The preview shadow is an untextured quad in some builds. */
    if(id<0 && w==256 && h==128 && t==98)return 1;
    if(id<0)return h==2 && ((w==256 && t==412) || (w==240 && t==212)) ? (t==412?-1:1):0;
    if(w==512 && h==512){
        if(t==0)return 2;
        /* Both portrait layers enter from positive X. Waiting for X<=0
           made the shadow and face jump 117px on different frames. */
        if(t==-16)return -1;
    }
    /* Only the left name slides in from negative x. The right hand
       history passes those same y positions on the way down. */
    if(w==256 && h==32 && (t==380 || t==410) && l<=0)return -1;
    /* 4AB6B4/753/827/85B: number, name, previous encounters and
       the STAGE strip are one unit, including the moving rows. */
    if((w==64 && h==24) || (w==333 && h==34) ||
       (w==256 && (h==32 || h==128)))return 1;
    /* 4AB423 carries the same slide as the preview. X=404 only at rest. */
    if((h==32 && w==512 && t==18) ||
       (w==128 && h==16 && (t==196 || (t==449 && l==522))))return 1;
    return 0;
}
/* World layers have to move together. Leave the two shutters, thumbnail,
   route bars and dialogue textures in their own screen coordinates. */
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
static struct { int id[5]; float slide; } townView122;
#endif
static void map_draw46(int id,const D9Vertex *v,unsigned count){
    int wide=0;
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
    extern int mb_map_wide120(void);
    wide=mb_map_wide120();
    static D9Vertex shifted[16*4];
    if(wide && id>=0 && townView122.slide>0.f && count<=16){
        for(int k=0;k<5;k++)if(id==townView122.id[k]){
            /* At full zoom the selected point was underneath STAGE 1.
               Translate before tessellation so culling uses the new bounds. */
            for(unsigned j=0;j<count*4;j++){
                shifted[j]=v[j];
                shifted[j].x-=townView122.slide*68.f;
                shifted[j].y-=townView122.slide*38.f;
            }
            v=shifted;break;
        }
    }
#endif
    const float left=wide?-104.f:0.f;
    if(id<0 && !wide){mb_gpu_draw(id,v,count);return;}
    static D9Vertex line[2][25],quads[128*4];
    while(count){
        unsigned n=0;
        int side=0;
        while(n<count && (id<0 || !map_plane46(v+4*n))){
            if(wide && (side=map_flat120(id,v+4*n)))break;
            n++;
        }
        if(!n && side){
            D9Vertex q[4];
            for(unsigned k=0;k<4;k++){
                q[k]=v[k];
                if(side==2){
                    q[k].x=q[k].x*(45.f/34.f)-1760.f/17.f;
                    q[k].y=q[k].y*(45.f/34.f)-1320.f/17.f;
                }else q[k].x+=side*(1760.f/17.f);
            }
            mb_gpu_draw(id,q,1);
            count--;v+=4;continue;
        }
        if(n){mb_gpu_draw(id,v,n);count-=n;v+=n*4;continue;}
        float w[4],x0=v[0].x,x1=x0,y0=v[0].y,y1=y0;
        for(unsigned i=0;i<4;i++){
            w[i]=1.f/v[i].rhw;
            if(v[i].x<x0)x0=v[i].x;
            if(v[i].x>x1)x1=v[i].x;
            if(v[i].y<y0)y0=v[i].y;
            if(v[i].y>y1)y1=v[i].y;
        }
        const float right=wide?744.f:640.f;
        /* Projected cells lie inside the corner bounds (positive W). */
        if(x1<left || x0>right || y1<0.f || y0>480.f){count--;v+=4;continue;}
        unsigned size=(x1-x0>240 || y1-y0>240)?24:(x1-x0>100 || y1-y0>100)?8:3;
        for(unsigned y=0;y<=size;y++){
            D9Vertex *a=line[(y+1)&1],*b=line[y&1];
            for(unsigned x=0;x<=size;x++)b[x]=map_point46(v,w,(float)x/size,(float)y/size);
            if(!y)continue;
            for(unsigned x=0;x<size;x++){
                if((a[x].x<left && a[x+1].x<left && b[x].x<left && b[x+1].x<left) ||
                   (a[x].x>right && a[x+1].x>right && b[x].x>right && b[x+1].x>right) ||
                   (a[x].y>480 && a[x+1].y>480 && b[x].y>480 && b[x+1].y>480) ||
                   (a[x].y<0 && a[x+1].y<0 && b[x].y<0 && b[x+1].y<0))continue;
                D9Vertex *p=quads+4*n++;
                p[0]=a[x];p[1]=a[x+1];p[2]=b[x];p[3]=b[x+1];
                if(n==128){mb_gpu_draw(id,quads,n);n=0;}
            }
        }
        if(n)mb_gpu_draw(id,quads,n);
        count--;v+=4;
    }
}

