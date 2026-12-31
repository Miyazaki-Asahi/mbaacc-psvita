/* Capture the completed PC command at 00406EFA. The main actor and
   its previous poses take different shader branches but submit here.
   Keep guest memory unchanged, matching the sorted packets at Present. */
#if defined(__vita__) && defined(__arm__)
extern void mb_draw_mask80(int,const D9Vertex*,unsigned,int);
typedef struct {int id; unsigned color; D9Vertex v[4];} EdgeSprite80;
static EdgeSprite80 edgeList80[48];
/* Keep the packet layout stable for the sorted guest batches. The
   00454130 afterimage uses TecCharaDraw_Edge, which emits zero outside
   the contour. Its RGBA is not an instruction to redraw the fighter. */
static unsigned char edgeOnly87[48];
static int edgeFrame80=-1;
static unsigned edgeCount80;
/* A pair of supers can enqueue dozens of edge poses among hundreds of
   unrelated effect draws. Only compare vertices for candidate sheets. */
static unsigned edgeSlots96[(D9_TEX_MAX+31)/32];
static unsigned channel80(float f){
    return f>0.f ? (f<1.f ? (unsigned)(255.f*f+.5f) : 255u) : 0;
}
void mb_edge_queue80(X86Guest *g){
    if(RD32(g,0x55d1d0)!=1u || !g->r[7] || !g->r[5])return;
    const unsigned char *arg=mb_span(g,RD32(g,g->r[4]+4),140);
    const unsigned char *cmd=mb_span(g,g->r[5],48);
    if(!arg || !cmd)return;
    uint32_t tex;memcpy(&tex,arg+136,4);
    d9_tex *t=tex_find(tex);
    if(!t || t->w>1024 || t->h>1024)return;
    float c[4];memcpy(c,cmd+28,sizeof c);
    uint32_t diffuse;memcpy(&diffuse,arg+24,4);
    /* SH_CHARA.CFX, ps_2_0 at 0x2a8: mad r1, c1, r1, v1.
       Preserve the 45-tick pulse, original 12-step trail fade and the
       authored hit flash. Perform the clamp only after both terms. */
    uint32_t spec;memcpy(&spec,arg+28,4);
    c[0]=(c[0]*((diffuse>>16)&255u)+((spec>>16)&255u))*(1.f/255.f);
    c[1]=(c[1]*((diffuse>>8)&255u)+((spec>>8)&255u))*(1.f/255.f);
    c[2]=(c[2]*(diffuse&255u)+(spec&255u))*(1.f/255.f);
    unsigned a=channel80((c[3]*(diffuse>>24)+(spec>>24))*(1.f/255.f));
    if(!a)return;
    if(edgeFrame80!=d9_frame_count){
        edgeFrame80=d9_frame_count;edgeCount80=0;
        memset(edgeSlots96,0,sizeof edgeSlots96);

    }
    if(edgeCount80>=sizeof edgeList80/sizeof *edgeList80)return;
    /* Require the afterimage draw mode as well as the shader flag.
       The actor and 32-bit effects retain their full source sprite. */
    edgeOnly87[edgeCount80]=RD32(g,g->r[5]+44) && RD32(g,g->r[5]+8)==2 &&
        g->r[3] && mb_span(g,g->r[3],48) && RD32(g,g->r[3]+44)==8;
    EdgeSprite80 *e=edgeList80+edgeCount80++;
    e->id=(int)(t-g_tex);
    edgeSlots96[e->id>>5]|=1u<<(e->id&31);
    e->color=(a<<24)|(channel80(c[0])<<16)|(channel80(c[1])<<8)|channel80(c[2]);
    memcpy(e->v,arg+8,128);
}
static int same80(const D9Vertex *a,const D9Vertex *b){
    return a[0].c==b[0].c && !memcmp(a,b,4*sizeof *a);
}
static void render80(int id,const D9Vertex *v,unsigned count){
    unsigned begin=0;
    if((unsigned)id<D9_TEX_MAX && edgeFrame80==d9_frame_count && edgeCount80 &&
       (edgeSlots96[id>>5]&(1u<<(id&31)))){
        unsigned first=0;
        while(first<edgeCount80 && edgeList80[first].id!=id)++first;
        if(first<edgeCount80)for(unsigned j=0;j<count;++j){
            const D9Vertex *q=v+4*j;
            for(unsigned k=first;k<edgeCount80;k++){
                EdgeSprite80 *e=edgeList80+k;
                if(e->id!=id || !same80(e->v,q))continue;
                if(j>begin)mb_gpu_draw(id,v+begin*4,j-begin);
                mb_draw_mask80(id,q,e->color,0);
                e->id=-1;begin=j+edgeOnly87[k];
                /* Completed packets are not candidates for any later
                   actor, stage or HUD batch of this draw frame. */
                while(edgeCount80 && edgeList80[edgeCount80-1].id<0)--edgeCount80;
                break;
            }
        }
    }
    if(begin<count)mb_gpu_draw(id,v+4*begin,count-begin);
}
#else
#define render80 mb_gpu_draw
#endif
