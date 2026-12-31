/* 00472B77 -> 00417EA0. The PC samples a black transition surface,
 * 40 x 30 cells. Retain its original randomized drift and its own clock
 * in 00558600, including pause/slow motion. Only replace the draw calls.
 * 00417630 still generates the table and advances the shared RNG. */
static struct {
    int frame, pending;
    float phase;
} round71;

int mb_round_queue71(X86Guest *g){
    if(!mb_gpu_ready || bypass || pause48.holding || RD32(g,0x55d1d0)!=1 ||
       !mb_span(g,g->r[4],4) || RD32(g,g->r[4])!=0x472b7cu ||
       !mb_span(g,0x55df28,1200u*16u))return 0;
    uint32_t bits=RD32(g,0x558600);
    float phase;
    memcpy(&phase,&bits,sizeof phase);
    if(!(phase>=0 && phase<1))return 0;
    round71.phase=phase;
    round71.frame=d9_frame_count;
    round71.pending=1;
    g->r[0]=40;
    g->r[4]+=4;
    return 1;
}

static inline void curtainDraw117(const D9Vertex *v,unsigned n){
#if defined(__vita__) && defined(__arm__)
    extern void mb_gpu_curtain117(const D9Vertex *,unsigned);
    mb_gpu_curtain117(v,n);
#else
    mb_gpu_draw(-1,v,n);
#endif
}
static void round_rect71(D9Vertex *batch,unsigned *n,unsigned char *fb,
                         int x,int y,int w,int h,unsigned alpha){
    int x1=x+w,y1=y+h;
    if(x<0)x=0;
    if(y<0)y=0;
    if(x1>640)x1=640;
    if(y1>480)y1=480;
    if(x1<=x || y1<=y || !alpha)return;
    if(fb){
        r2d_fill(fb,x,y,x1-x,y1-y,0,0,0,alpha);
        return;
    }
    D9Vertex *q=batch+4*(*n);
    for(unsigned k=0;k<4;k++)
        q[k]=(D9Vertex){k&1?x1:x,k&2?y1:y,0,1,alpha<<24,0,0,0};
    if(++*n==128){
        curtainDraw117(batch,128);
        *n=0;
    }
}

/* Composite on the 4:3 battle area after the last RT copy and before
 * text/side panels. Keep at most 128 quads in CPU scratch at a time.
 * The unopened, fully opaque columns are one solid rectangle. */
static void mb_round_draw71(X86Guest *g,int software){
    static D9Vertex batch[128*4];
    if(!round71.pending)return;
    round71.pending=0;
    if(round71.frame!=d9_frame_count || RD32(g,0x55d1d0)!=1 || pause_menu48(g))return;
    unsigned char *fb=software?hle_fb_ptr():NULL;
    if(software && !fb)return;
    const unsigned char *cells=mb_span(g,0x55df28,1200u*16u);
    if(!cells)return;
    unsigned n=0;
#if defined(__vita__) && defined(__arm__)
    /* 9495: the 16 by 12 grid starts opening at bottom left. 9496:
       the whole black curtain dissolves together. The guest still owns
       the same phase, startup and RNG. Use one rectangle for any row's
       uninterrupted opaque run. No texture reads or additional target. */
    extern int mb_system73(void);
    int mode76=mb_system73();
    if(mode76==1){
        round_rect71(batch,&n,fb,0,0,640,480,(unsigned)((1-round71.phase)*255));
        if(n)curtainDraw117(batch,n);
        return;
    }
    if(mode76==2){
        for(int row=0;row<12;row++)for(int col=0;col<16;col++){
            float s=(round71.phase*33.f-(col+11-row))/7.f;
            if(s<=0){
                round_rect71(batch,&n,fb,col*40,row*40,640-col*40,40,255);
                break;
            }
            if(s>=1.f)continue;
            int h=(int)(s*20.f);
            unsigned a=(unsigned)((1.f-s)*255);
            round_rect71(batch,&n,fb,col*40+h,row*40+h,40-2*h,40-2*h,a);
        }
        if(n)curtainDraw117(batch,n);
        return;
    }
#endif
    for(int col=0;col<40;col++){
        float t=2.f*round71.phase-col*.025f;
        if(t<=0){
            round_rect71(batch,&n,fb,col*16,0,640-col*16,480,255);
            break;
        }
        if(t>=1)continue;
        int size=(int)((1.f-t)*16.f);
        if(!size)continue;
        int inset=(16-size)/2;
        unsigned alpha=(unsigned)((1.f-t)*255.f);
        for(int row=0;row<30;row++){
            float drift[2];
            memcpy(drift,cells+16*(row*40+col)+8,sizeof drift);
            if(!(drift[0]>=0 && drift[0]<=100 && drift[1]>=-30 && drift[1]<=30))continue;
            int x=16*col+(int)(inset+t*drift[0]);
            int y=16*row+(int)(inset+t*drift[1]);
            round_rect71(batch,&n,fb,x,y,size,size,alpha);
        }
    }
    if(n)curtainDraw117(batch,n);
}
