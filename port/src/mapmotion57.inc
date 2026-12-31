/* 004A9C50 Next Stage for MB, Ver.B and AA. PC time in 60 Hz ticks.
 * See tools/mapcapture57.py for how the camera and layer tracks are sampled.
 * Keep per-match art out of the global sprite cache; one read per layer. */
typedef struct {
    uint16_t city[512*512],labels[256*128],left[512*480],right[512*480],
        next[128*16],lamp[32*32],ray[32*256],intro[384*64],bar[10][333*34],
        letters[256*128],glow[384*64];
} MapArt57;
/* The eight BOSS slots have their own face bank. While it is present
 * reuse the otherwise idle legacy face buffers for scanline bounds.
 * Do not increase the heap loan for a map or retain art between stages. */
typedef struct {uint16_t begin,end;} Span103;
static void bounds103(Span103 *lines,const uint16_t *src,unsigned w,unsigned h){
    for(unsigned y=0;y<h;y++,src+=w){
        unsigned l=0,r=w;
        while(l<r && !(src[l]>>12))l++;
        while(r>l && !(src[r-1]>>12))r--;
        lines[y]=(Span103){l,r};
    }
}

typedef struct {
    MapArt57 art;
    float track[61][18];
    uint16_t shade[384*480],name[230*60],preview[512*32+256*32+256*128];
    union {
        struct {uint16_t faces[10][78*49],enemy[10][179*25];};
        struct {
            Span103 spans[4][480];
            /* The two margins fit in the unused legacy face bank. */
            uint16_t rim121[480][2][80];
        };
    };
    const unsigned *v;
    unsigned node,fixed,first97;
    uint16_t *boss97;
    uint16_t actor[];
} Map57;
static Map57 *loadMap57(FILE *f,const Session48 *s,int cn,unsigned *loan){
    unsigned n=s->kind==4?8:10;
    unsigned id=castSlot55(s->kind,s->player),idx=index54(id);
    char tag[8];
    if(id>=52 || idx>=32 || !townShade56[id] || s->round>=n ||
       townOpponent56(s,s->round)!=s->enemy || s->stage>=60 || !townBG0_56[s->stage] ||
       !load48(f,0,tag,8) || memcmp(tag,"MAP_A058",8))return NULL;
    const unsigned *v=figure55[idx];
    unsigned size=2*v[3]*v[4];
    unsigned rows=s->kind==4?(s->round<3?s->round+1:4):0;
    Map57 *m=allocate51(sizeof(Map57)+size+2*rows*bossRow97,loan);
    if(!m && rows){rows=0;m=allocate51(sizeof(Map57)+size,loan);}
    if(!m)return NULL;
    m->first97=s->round+1-rows;
    m->boss97=rows?m->actor+size/2:NULL;
    m->v=v;m->fixed=0;m->node=townNode57[s->stage];
    FILE *art=fopen(SELECT54_FILE,"rb");
    int ok=load48(art,v[0],m->actor,size);
    if(art)fclose(art);
    ui48->bg=~0u;
    if(!ok || !load48(f,townShade56[id],m->shade,sizeof m->shade) ||
       !townPlayerName92(f,id,cn,m->name) ||
       !load48(f,(cn?townBG1_56:townBG0_56)[s->stage],m->preview,sizeof m->preview) ||
       !load48(f,townMotion57+m->node*sizeof m->track,m->track,sizeof m->track) ||
       !load48(f,townArt57,&m->art,sizeof m->art) ||
       !load48(f,townSky57,ui48->scene,sizeof ui48->scene))goto fail;
    if(rows && v[4]<=480 && bossRead97(m->first97,rows,cn,m->boss97)){
        bounds103(m->spans[0],m->art.left,512,480);
        bounds103(m->spans[1],m->art.right,512,480);
        bounds103(m->spans[2],m->shade,384,480);
        bounds103(m->spans[3],m->actor,v[3],v[4]);
#if (defined(__vita__) && defined(__arm__)) || defined(TEST_READER_WIDE117)
        extern int mb_present_wide117(void);
        if(mb_present_wide117())for(int y=0;y<480;y++){
            const uint16_t *sky=ui48->scene+640*y;
            for(int x=0;x<80;x++){
                m->rim121[y][0][x]=sky[x];
                m->rim121[y][1][x]=sky[639-x];
            }
        }
#endif
        return m;
    }
    m->boss97=NULL;
    for(unsigned j=0;j<=s->round;j++){
        unsigned e=townOpponent56(s,j);
        if(e>=86 || !townFace56[e] || !load48(f,townFace56[e],m->faces[j],sizeof m->faces[j]) ||
           !load48(f,(cn?townNames1_56:townNames0_56)[e],m->enemy[j],sizeof m->enemy[j]))goto fail;
    }
    return m;
fail:
    release51(m,loan);return NULL;
}
static void clip57(const uint16_t *src,int x,int y,int w,int h,int stride,unsigned a){
    if(x>=width118() || y>=480 || x+w<=0 || y+h<=0 || !a)return;
    if(x<0){src-=x;w+=x;x=0;}
    if(y<0){src-=y*stride;h+=y;y=0;}
    if(w>width118()-x)w=width118()-x;
    if(h>480-y)h=480-y;
    if(stride==w){paintStamp54(src,x,y,w,h,a);return;}
    for(int j=0;j<h;j++)paintStamp54(src+j*stride,x,y+j,w,1,a);
}
static inline unsigned rgb57(unsigned c){
    return (((c&3840)<<8)|((c&240)<<4)|(c&15))*17;
}
#if defined(__ARM_NEON)
#include <arm_neon.h>
/* Same truncation as blend48. Full coverage is an exact copy in
 * paintStamp54; coverage 0 keeps the opaque destination unchanged. */
static inline uint8x8_t mix103(uint8x8_t dst,uint8x8_t src,uint8x8_t a){
    uint16x8_t v=vmlsl_u8(vshll_n_u8(dst,8),dst,a);
    return vshrn_n_u16(vmlal_u8(v,src,a),8);
}
#endif
static void layer103(const uint16_t *src,int x,int y,int w,int h,const Span103 *lines){
    if(x>=640 || x+w<=0 || y>=480 || y+h<=0)return;
    int end=h<480-y?h:480-y;
    for(int j=y<0?-y:0;j<end;j++){
        int l=lines[j].begin,r=lines[j].end;
        if(l< -x)l= -x;
        if(r>640-x)r=640-x;
        if(l>=r)continue;
        const uint16_t *p=src+j*w+l;
        uint32_t *d=ui48->out+(j+y)*640+(x+l);
        int n=r-l;
#if defined(__ARM_NEON)
        const uint8x8_t mask=vdup_n_u8(15),k=vdup_n_u8(17),full=vdup_n_u8(255);
        for(;n>=8;n-=8,p+=8,d+=8){
            uint16x8_t c=vld1q_u16(p);
            uint8x8_t high=vshrn_n_u16(c,8);
            uint8x8_t a=vmul_u8(vshr_n_u8(high,4),k);
            uint8x8x4_t out;
            out.val[0]=vmul_u8(vand_u8(vmovn_u16(c),mask),k);
            out.val[1]=vmul_u8(vand_u8(vshrn_n_u16(c,4),mask),k);
            out.val[2]=vmul_u8(vand_u8(high,mask),k);
            out.val[3]=full;
            if(vget_lane_u64(vreinterpret_u64_u8(a),0)!=UINT64_MAX){
                uint8x8x4_t bg=vld4_u8((const uint8_t *)d);
                uint8x8_t exact=vceq_u8(a,full);
                out.val[0]=vbsl_u8(exact,out.val[0],mix103(bg.val[0],out.val[0],a));
                out.val[1]=vbsl_u8(exact,out.val[1],mix103(bg.val[1],out.val[1],a));
                out.val[2]=vbsl_u8(exact,out.val[2],mix103(bg.val[2],out.val[2],a));
            }
            vst4_u8((uint8_t *)d,out);
        }
#endif
        for(int i=0;i<n;i++){
            unsigned c=p[i],a=c>>12;
            if(a)d[i]=a==15?0xff000000u|rgb57(c):blend48(d[i],rgb57(c),a*17);
        }
    }
}
static void unpackBoss103(void){unpackScene54();}
static void fadeBoss103(unsigned color,unsigned alpha){
#if defined(__ARM_NEON)
    uint8x8_t c=vdup_n_u8((uint8_t)color),a=vdup_n_u8((uint8_t)alpha);
    for(int i=0;i<640*480;i+=8){
        uint8_t *p=(uint8_t *)(ui48->out+i);
        uint8x8x4_t out=vld4_u8(p);
        out.val[0]=mix103(out.val[0],c,a);
        out.val[1]=mix103(out.val[1],c,a);
        out.val[2]=mix103(out.val[2],c,a);
        vst4_u8(p,out);
    }
#else
    box48(0,0,640,480,color,alpha);
#endif
}

/* Both the native field and extended margins use the same fixed-point
 * 16-pixel spans. Reject projections above the camera horizon. */
static inline void cityBand121(const uint16_t *src,const float *b,int y,
                               uint32_t *d,int first,int end){
    float ax=y*b[1]+b[2],ay=y*b[4]+b[5],az=y*b[7]+b[8];
    float w0=az+first*b[6];
    float scale=w0>0.125f?4096.f/w0:0;
    int px=(int)((ax+first*b[0])*scale),py=(int)((ay+first*b[3])*scale);
    for(int x=first;x<end;x+=16){
        int sx=px+(256<<12),sy=py+(256<<12);
        float w=az+(x+16)*b[6];
        int skip=!scale || w<=0.125f;
        scale=w>0.125f?4096.f/w:0;
        px=(int)((ax+(x+16)*b[0])*scale);
        py=(int)((ay+(x+16)*b[3])*scale);
        if(skip)continue;
        int dx=(px+(256<<12)-sx)>>4,dy=(py+(256<<12)-sy)>>4;
        for(int i=0;i<16;i++,sx+=dx,sy+=dy){
            if((unsigned)(sx|sy)>=(512u<<12))continue;
            unsigned c=src[((sy>>12)<<9)+(sx>>12)],a=c>>12;
            if(a)d[x-first+i]=a==15?0xff000000u|rgb57(c):blend48(d[x-first+i],rgb57(c),a*17);
        }
    }
}
static void city57(const uint16_t *src,const float *b){
    for(int y=0;y<480;y++)cityBand121(src,b,y,ui48->out+y*640,0,640);
}
static void pin57(const float *m,const short *p,int *x,int *y){
    float w=m[6]*p[0]+m[7]*p[1]+m[8];
    *x=(int)((m[0]*p[0]+m[1]*p[1]+m[2])/w);
    *y=(int)((m[3]*p[0]+m[4]*p[1]+m[5])/w);
}
/* PC 004ABD88 uses a separate glyph atlas until the nine letters settle,
 * then the glow, the 512x64 title and finally the small shutter logo. */
static void next58(const MapArt57 *a,int t){
    if(t>=86){clip57(a->next,522,449,128,16,128,256);return;}
    if(!t)return;
    if(t<24){
        static const short x[]={0,39,78,120,168,205,235,279,319};
        static const unsigned char glyph[]={0,1,2,3,4,3,5,6,1};
        int anchor=t<6?133-(6-t)*200/6:133;
        int span=t<6?0:324-(24-t)*(24-t);
        for(int i=0;i<9;i++){
            int g=glyph[i];
            clip57(a->letters+64*(g%4)+16384*(g/4),anchor+x[i]*span/324,209,64,64,256,256);
        }
        int pulse=t>12?24-t:t;
        for(int y=-28;y<=28;y++){
            int h=(28*28-y*y)*pulse/48;
            uint32_t *p=ui48->out+(y+240)*640;
            for(int x=-320;x<320;x++){
                int alpha=(102400-x*x)*h/65536;
                if(alpha>0)p[x+320]=blend48(p[x+320],0xffffff,alpha);
            }
        }
        return;
    }
    if(t<=66){
        if(t>=24){
            int slope=t>=52?-37:64-(t-24)*101/28;
            for(int y=0;y<480;y++){
                int x=307+(y-240)*slope/64;
                uint32_t *p=ui48->out+y*640+x;
                p[-1]=p[0]=p[1]=0xffffffff;
                p[-2]=p[2]=0xff999999;
            }
        }
        clip57(a->glow,128,208,384,64,384,(66-t)*256/42);
        clip57(a->intro,128,208,384,64,384,256);
        return;
    }
    /* Scale towards the small lettering inside the bottom shutter. */
    int d=t-66,w=384-16*d,h=64-8*d/3;
    int x0=320+266*d/18-w/2,y0=240+216*d/18-h/2;
    for(int j=0;j<h;j++){
        const uint16_t *p=a->intro+(j*64/h)*384;
        uint32_t *dst=ui48->out+640*(y0+j)+x0;
        for(int i=0;i<w;i++){
            unsigned c=p[i*384/w];
            if(c>>12)dst[i]=blend48(dst[i],rgb57(c),(c>>12)*17);
        }
    }
}
/* PC 004AB827 adds a short white flash to the entering portrait and
 * halves RGB for previous opponents. The names cover the lower edge. */
static void bossFaceDraw97(const uint16_t *src,int x,int y,int flash,int history,unsigned opacity){
    if(x>=640 || y>=480 || !opacity)return;
    int width=x+176>640?640-x:176;
    unsigned color[16];
    for(int i=0;i<16;i++){
        unsigned c=history?i*17/2:i*17+flash;
        color[i]=c>255?255:c;
    }
    for(int j=0;j<106;j++,src+=176){
        uint32_t *d=ui48->out+(y+j)*640+x;
        for(int k=0;k<width;k++){
            unsigned c=src[k],a=c>>12;
            if(!a)continue;
            unsigned rgb=(color[(c>>8)&15]<<16)|(color[(c>>4)&15]<<8)|color[c&15];
            d[k]=a==15 && opacity==256?0xff000000u|rgb:blend48(d[k],rgb,(a*17*opacity)>>8);
        }
    }
}
/* In PC order STAGE n arrives first and STAGE 1 last. A 48-tick
 * quadratic ease spans 24 row heights; the current row stops at (264,326). */
static void route58(const Map57 *m,const Session48 *s,int t){
    if(t<240)return;
    int last=s->kind==4?7:9;
    /* The PC submits name, face, bar in descending stage order to a
     * last-in-first-out list. Paint older BOSS rows first so the active
     * portrait rises above their bars, below its own name. */
    for(int step=0;step<=last;step++){
        int i=m->boss97?step:last-step;
        int d=288+3*(last-i)-t;
        if(d>48)continue;
        if(d<0)d=0;
        int row=i-(int)s->round;
        int x=264-20*row+20*d*d/96;
        int y=326+32*row-(32*d*d+95)/96;
        /* The 256x128 preview now occupies y=92..219. Do not expose
         * a torn row behind it on late-stage maps when motion stops. */
        if(y<220 || y>=480 || x>=640)continue;
        unsigned alpha=y<238?(y-220)*256/18:256;
        if(row<0)alpha=alpha*3/4;
        /* Quiet the projected street names underneath the thin black bar. */
        int w=640-x-28;if(w>273)w=273;
        if(w>0)box48(x+28,y+11,w,20,0x080712,alpha/3);
        clip57(m->art.bar[i],x,y,333,34,333,alpha);
        if(m->boss97 && row<=0 && (unsigned)i>=m->first97){
            unsigned k=i-m->first97,count=s->round+1-m->first97;
            if(row<0 || t>=348){
                int px=mapSlide97(t/60.f,x+120,i,s->round,8);
                int flash=!row && t<390?(390-t)*255/42:0;
                bossFaceDraw97(m->boss97+k*bossFace97,px+52,y-94+20,flash,row<0,alpha);
            }
            int dt=!row && t<348?348-t:0;
            if(dt<=32)clip57(m->boss97+count*bossFace97+k*bossName97,
                             x+76+28+256*dt*dt/900,y+2+6,200,24,200,alpha);
            continue;
        }
        if(row>0 || (!row && t<=318))continue;
        int dt=!row && t<348?348-t:0;
        int slide=256*dt*dt/900;
        /* Other ladders and installations with just map56.bin. */
        if(row<0 || t>348)clip57(m->faces[i],x+253,y-17,78,49,78,alpha);
        clip57(m->enemy[i],x+96+slide,y+7,179,25,179,alpha);
    }
}
/* Keep the authored 60 Hz timeline even at 40 Hz presentation. Half
 * keyframes interpolate the camera and the six moving layer anchors. */
static void drawMapTick65(Map57 *m,const Session48 *s,int t){
    int frame=t/2;
    const MapArt57 *a=&m->art;
    const short *q=townLayers57[frame<118?frame:117];
    short mid[6];
    if((t&1) && frame<117){
        for(int j=0;j<6;j++)mid[j]=(q[j]+townLayers57[frame+1][j])/2;
        q=mid;
    }
    if(t<=66){
        for(int i=0;i<640*480;i++)ui48->out[i]=0xff000000u;
        next58(a,t);return;
    }
    if(m->boss97)unpackBoss103();
    else unpackScene54();
    if(t<84){
        if(m->boss97)fadeBoss103(0xffffff,(84-t)*255/18);
        else box48(0,0,640,480,0xffffff,(84-t)*255/18);
    }
    if(t>=92){
        const float *mat=m->track[frame<106?frame-46:60];
        float interp[18];
        if((t&1) && frame<106){
            for(int j=0;j<18;j++)interp[j]=.5f*(mat[j]+m->track[frame-45][j]);
            mat=interp;
        }
        int x,y;
        if(!m->fixed){
            city57(a->city,mat+9);
            for(int i=0;i<16;i++){
                pin57(mat,townLabels57[i],&x,&y);
                clip57(a->labels+4096*(i/2)+128*(i%2),x-8,y-8,128,16,256,256);
            }
            /* This is the last camera pose. The beam, marker, actor and
             * labels that move after it never enter this static cache. */
            if(t>=212){townCache56();m->fixed=1;}
        }
        pin57(mat,townStage57[m->node],&x,&y);
        int pulse=t%36;if(pulse>18)pulse=36-pulse;
        if(t>=180){
            int w=t<194?(t-178)*2:32;
            clip57(a->ray+(32-w)/2,x-w/2,y-244,w,256,32,128+pulse*2);
        }
        clip57(a->lamp,x-16,y-16,32,32,32,110+pulse*8);
    }
    route58(m,s,t);
    if(t>180){
        int x=q[5],dt=t<186?30:t<216?216-t:0;
        clip57(m->preview,120,18,512,32,512,256);
        clip57(m->preview+512*32,376+320*dt*dt/900,58,256,32,256,256);
        if(x<634)box48(x+6,98,634-x,128,0,128);
        clip57(m->preview+768*32,x,92,256,128,256,256);
    }
    if(m->boss97){
        layer103(a->left,q[0],0,512,480,m->spans[0]);
        layer103(a->right,q[1],0,512,480,m->spans[1]);
        if(t<84)fadeBoss103(0,(84-t)*178/18);
    }else{
        clip57(a->left,q[0],0,512,480,512,256);
        clip57(a->right,q[1],0,512,480,512,256);
        if(t<84)box48(0,0,640,480,0,(84-t)*178/18);
    }
    next58(a,t);
    if(t<92)return;
    const unsigned *v=m->v;
    int actor=t<236?q[3]:-64-(t-90)*32/360;
    if(m->boss97){
        layer103(m->shade,q[2]+128,0,384,480,m->spans[2]);
        layer103(m->actor,actor+128+(int)v[1],v[2],v[3],v[4],m->spans[3]);
    }else{
        clip57(m->shade,q[2]+128,0,384,480,384,256);
        clip57(m->actor,actor+128+(int)v[1],v[2],v[3],v[4],v[3],256);
    }
    int dt=t<102?30:t<132?132-t:0;
    clip57(m->name,q[4]+32,380,230,32,230,256);
    clip57(m->name+32*230,-256*dt*dt/900,412,230,28,230,256);
}
static void drawMap57(Map57 *m,const Session48 *s,int frame){
    drawMapTick65(m,s,frame*2);
}
#if (defined(__vita__) && defined(__arm__)) || defined(TEST_READER_WIDE117)
/* At tick 212 the moving city and its lettering become a 565 image.
 * Comparing the submitted colours to that image misclassifies ink as
 * scenery for one frame. Always copy the composed field at native size.
 * Extend the authored shutters outside it, over the original sky. */
typedef struct {
    ReaderLayer117 layer;
    const Map57 *map;
    int t;
} MapLayer121;
static void paintMap121(const ReaderLayer117 *layer,unsigned char *out,unsigned stride){
    const MapLayer121 *p=(const MapLayer121 *)layer;
    const Map57 *m=p->map;
    int t=p->t,frame=t/2;
    const short *q=townLayers57[frame<118?frame:117];
    int x0=q[0],x1=q[1];
    if((t&1) && frame<117){
        x0=(x0+townLayers57[frame+1][0])/2;
        x1=(x1+townLayers57[frame+1][1])/2;
    }
    const uint16_t *col=readerColumns117();
    float mat[18];
    int lx[16],ly[16];
    if(t>=92){
        int n=frame<106?frame-46:60;
        for(int j=0;j<18;j++)mat[j]=(t&1) && frame<106?
            .5f*(m->track[n][j]+m->track[n+1][j]):m->track[n][j];
        for(int j=0;j<16;j++)pin57(mat,townLabels57[j],&lx[j],&ly[j]);
    }
    for(int y=0;y<480;y++){
        uint32_t *dst=(uint32_t *)(out+y*stride);
        memcpy(dst+104,ui48->out+y*640,640*4);
        for(int side=0;side<2;side++){
            uint32_t *edge=dst+(side?744:0);
            if(t<=66){
                for(int i=0;i<104;i++)edge[i]=0xff000000u;
                continue;
            }
            const uint16_t *art=(side?m->art.right:m->art.left)+y*512;
            const uint16_t *sky=m->rim121[y][side];
            int origin=side?640:-104,first=origin-(side?x1:x0);
            uint32_t line[112];
            uint32_t *row=line+(side?0:8);
            memset(line+(side?104:0),0,8*sizeof *line);
            for(int i=0;i<104;i++)row[i]=expand117(sky[col[side?i:103-i]]);
            if(t>=92){
                int from=side?640:-112;
                cityBand121(m->art.city,mat+9,y,line,from,from+112);
                for(int j=0;j<16;j++){
                    int v=y-ly[j]+8,u=lx[j]-8-origin;
                    if((unsigned)v>=16 || u>=104 || u<=-128)continue;
                    const uint16_t *label=m->art.labels+4096*(j/2)+128*(j%2)+v*256;
                    for(int i=u<0?0:u;i<104 && i<u+128;i++){
                        unsigned c=label[i-u];
                        if(c>>12)row[i]=(c>>12)==15?0xff000000u|rgb57(c):blend48(row[i],rgb57(c),(c>>12)*17);
                    }
                }
            }
            for(int i=0;i<104;i++){
                int x=first+i;
                /* Column 511 on the right is transparent atlas padding. */
                unsigned c=art[x<0?0:side && x>=511?510:x];
                unsigned v=row[i];
                if(t<84)v=blend48(v,0xffffff,(84-t)*255/18);
                if(c>>12)v=(c>>12)==15?0xff000000u|rgb57(c):blend48(v,rgb57(c),(c>>12)*17);
                if(t<84)v=blend48(v,0,(84-t)*178/18);
                edge[i]=v;
            }
        }
    }
}
static void showMap121(const Map57 *m,int tick){
    extern int mb_present_wide117(void);
    if(!m->boss97 || !mb_present_wide117()){show48();return;}
    const MapLayer121 frame={{paintMap121},m,tick};
    readerLayer117=&frame.layer;
    show48();
    readerLayer117=NULL;
}
#else
#define showMap121(m,t) show48()
#endif
#include "map84.inc"
static void map56(const Session48 *s){
#ifdef __vita__
    extern void mb_stage_voice60(void);
    mb_stage_voice60();
#endif
    if((s->kind==3 || s->kind==1) && mapB84(s))return;
    FILE *f=openBank81(TOWNFILE56,"MAP_A058",townBytes56,townBytes56);if(!f)return;
    unsigned loan=0;
    Map57 *m=loadMap57(f,s,mb_chinese50(),&loan);
    closeBank81(f);
    if(!m){staticMap56(s);return;}
    int cue=mapCue59();
    /* Shiki's first NEXT STAGE stays up until the VS cut at +7.8 s.
     * Other ladders retain their own clocks. */
    unsigned end=s->kind==4 && !s->round && s->player==7?234u:216u;
    unsigned start=now48(),frame=0;
    do{
        unsigned target=now48();
        int tick=(now48()-start)*3u/50000u;
        drawMapTick65(m,s,tick);
        showMap121(m,tick);
        do{
            if(edgeDue65(target,16667)&(accept48|back48|SCE_CTRL_START))goto done;
        }while(now48()-target<16667);
        frame=(now48()-start)*3u/100000u;
    }while(frame<end);
done:
    if(cue)mb_music_stop34();
    release51(m,&loan);
    ui48->bg=~0u;
}
