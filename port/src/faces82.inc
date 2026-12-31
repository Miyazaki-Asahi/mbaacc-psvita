/* Re.ACT renders into a 640x480 software canvas. Cache its two opaque
   portrait regions at three times the linear resolution in the spare prompt
   slot. No separate video buffer, and no stale mesh on page changes. */
extern unsigned mb_face_scene82(const unsigned char *);
static unsigned kind82;
static unsigned face_y82(unsigned kind,unsigned side){return kind==1?8+296*side:296;}
static unsigned face_x82(unsigned kind,unsigned side){return kind==1?32:side?504:0;}
static void faces_fill82(unsigned char *out,unsigned stride){
    unsigned w=kind82==1?112:136,h=kind82==1?156:184;
    for(unsigned n=0;n<2;n++)
        portrait91(out+n*w*12,stride,(const unsigned char*)(cells82+n*w*h),w*4,w,h);
}
int mb_faces_upload82(const unsigned char *screen,unsigned width,unsigned height){
    if(width!=640 || height!=480)return 0;
    unsigned kind=mb_face_scene82(screen);
    if(!kind)return 0;
    unsigned w=kind==1?112:136,h=kind==1?156:184;
    int dirty=kind82!=kind;
    for(unsigned n=0;n<2;n++){
        const unsigned char *src=screen+4*(face_y82(kind,n)*640+face_x82(kind,n));
        uint32_t *dst=cells82+n*w*h;
        for(unsigned y=0;y<h;y++,dst+=w){
            if(memcmp(src+2560*y,dst,4*w)){memcpy(dst,src+2560*y,4*w);dirty=1;}
        }
    }
    if(dirty)mb_gpu_dirty(NSLOTS-1);
    kind82=kind;
    return mb_gpu_upload(NSLOTS-1,(const unsigned char*)cells82,w*6,h*3,w*24);
}
void mb_faces_draw82(void){
    unsigned w=kind82==1?112:136,h=kind82==1?156:184;
    D9Vertex v[8]={0};
    for(unsigned n=0;n<2;n++)for(unsigned a=0;a<4;a++){
        D9Vertex *t=&v[n*4+a];
        t->x=face_x82(kind82,n)+w*(a&1);
        t->y=face_y82(kind82,n)+h*(a>>1);
        t->u=.5f*(n+(a&1));t->v=(float)(a>>1);t->c=~0u;
    }
    mb_gpu_draw(NSLOTS-1,v,2);
}
