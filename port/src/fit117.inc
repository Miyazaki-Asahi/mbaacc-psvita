/* Two spaces. Fighters and overlay artwork use the same 17/15 density
 * on both axes for UI. Stage, actors and effects share a 1.5x projection.
 * Primary targets, backgrounds and original movies have separate policies.
 * Pixel values, input coordinates and every guest hitbox stay unchanged. */
static unsigned scene117;
static inline int introSurface117(int k){
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
    return fight72 && (unsigned)k<MB_NTARGETS && (mb_intro117&(1u<<k));
#else
    (void)k;return 0;
#endif
}
unsigned char mb_field117[1024];
/* Atlas, inline marks, horizontal offset, vertical offset. */
int mb_caption121[4]={-1,-1,0,0};
float mb_scale117=1.f,mb_x117,mb_y117;
int mb_present_wide117(void){return full116!=0;}
/* A common 1024x512 final target has spare columns. Use them so the
 * guest's 640 pixels retain their original sampling density. */
void mb_terminal117(int k){
    terminal117=(unsigned)k<MB_NTARGETS && surfaces[k].w>=848 && surfaces[k].h>=480 ? k:-1;
}
static inline int victory117(int k){
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
    return scene117==5 && (unsigned)k<MB_NTARGETS && (mb_winner117&(1u<<k));
#else
    (void)k;return 0;
#endif
}
static inline int final117(void){return current_surface>=0 && current_surface==terminal117;}
static inline void terminalFit117(float *sx,float *sy,float *ox){
    *ox=*sx*(1760.f/17.f);
    (void)sy;
}
static inline int fullQuad117(const D9Vertex *v){
    return (v[0].x<=1.f && v[3].x>=639.f && v[0].y<=1.f && v[3].y>=479.f &&
            v[0].x==v[2].x && v[1].x==v[3].x && v[0].y==v[1].y && v[2].y==v[3].y);
}
static inline int stageLayer117(int id){
    return (unsigned)id<1024 && mb_field117[id];
}
static inline int dialogPlate120(int id){
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
    return mb_dialog120 && (scene117==1 || scene117==9 || scene117==10) &&
        (unsigned)id<NSLOTS-2 && cache[id].width==640 && cache[id].height==480 &&
        !stageLayer117(id);
#else
    (void)id;return 0;
#endif
}
static inline void fit117(int id,const D9Vertex *v,unsigned n,float *sx,float *sy,float *x,float *y){
    if(!full116 || wideRadio53 || !n)return;
    int leaf=(final117() || victory117(current_surface)) && !heatCapture82;
    if(introSurface117(current_surface) && !heatCapture82){
        /* The card and letters stay centred at the same pixel density.
           Only the full-width matte and scrolling noise fill the gutters. */
        terminalFit117(sx,sy,x);
        if(n==1 && v[0].x==0.f && v[3].x==640.f && v[0].y==0.f &&
           (v[3].y==160.f || v[3].y==480.f)){
            *x=0.f;*sx*=45.f/34.f;
        }
        return;
    }
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
    if(freezeDest117>=0 && n==1 && fullQuad117(v) &&
       ((current_surface==freezeDest117 && id==NSLOTS+terminal117) ||
        (current_surface<0 && id==NSLOTS+freezeDest117))){
        *x=0.f;*sx*=45.f/34.f;return;
    }
#endif
    if(current_surface>=0 && !leaf && !heatCapture82)return;
    if(leaf)terminalFit117(sx,sy,x);
    if(heatCapture82){*sx=*sy=17.f/15.f;*x=352.f/3.f;}
    if(!heatCapture82 && introSurface117(id-NSLOTS) && n==1 &&
       v[0].x==0.f && v[3].x==640.f && v[0].u<.002f && v[3].u>.8271f && v[3].u<.8273f){
        *x=0.f;*sx*=45.f/34.f;return;
    }
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
    if(!heatCapture82 && (fight72 || scene117==5)){
        unsigned fx=(unsigned)id<NSLOTS-2?mb_fx117[id]:0;
        if(scene117==5 && id>=0 && (id==mb_caption121[0] ||
           (id==mb_caption121[1] && v[0].y>=338.f && v[0].y<=432.f &&
            (v[3].y-v[0].y==22.f || v[3].y-v[0].y==32.f)))){
            *x+=*sx*mb_caption121[2];*y+=*sy*mb_caption121[3];
            return;
        }
        if(scene117==5 && n==1 && fullQuad117(v)){
            if(victory117(id-NSLOTS) && v[0].u<.002f && v[3].u>.8271f && v[3].u<.8273f){
                *x=0.f;*sx*=45.f/34.f;return;
            }
            /* Match the CPU 4:3 freeze even if the last picture is
               retained on the GPU. Never widen the guest copy itself. */
            if(heldWide117 && id==RESULT_DRAW95){
                *x=0.f;*sx*=45.f/34.f;return;
            }
            unsigned k=(unsigned)(id-NSLOTS);
            int first=current_surface<0 && k<MB_NTARGETS &&
               (mb_freeze117&(1u<<k)) && v[0].u>=0.f && v[0].u<.002f &&
               __builtin_fabsf(v[3].u*surfaces[k].w-640.f)<1.f &&
               __builtin_fabsf(v[3].v*surfaces[k].h-480.f)<1.f;
            if(first || id==RESULT_DRAW95 || fx==SNAP117){
                *x=0.f;*y=-(*sy)*(1320.f/17.f);
                *sx*=45.f/34.f;*sy*=45.f/34.f;return;
            }
        }
        if(fight72 && fx==FLASH117){
            /* One transform for the halo, all rotated rays and the
               gradient. Keep the PC light pivot at the UI height 128. */
            *x=0.f;*y=-(*sy)*(128.f*11.f/34.f);
            *sx*=45.f/34.f;*sy*=45.f/34.f;return;
        }
        if(fight72 && fx==CUT117 && v[0].y==0 && v[3].y==512 &&
           __builtin_fabsf(v[3].x-v[0].x)==512.f){
            *x+=(*sx)*(v[0].x>v[3].x?1760.f/17.f:-1760.f/17.f);return;
        }
    }
#endif
    if(heatCapture82 || stageLayer117(id)){
        *x+=mb_x117*(*sx);*y=mb_y117*(*sy);
        *sx*=mb_scale117;*sy*=mb_scale117;
        return;
    }
    if(terminal117>=0 && id==NSLOTS+terminal117 && current_surface<0){
        *x=0;*sx=1.5f;return;
    }
    /* Only the two VS side sheets use these 256x512 targets.
       Never rescale the art or apply this to the 1024-wide terminal. */
    if(scene117==8 && id>=NSLOTS && id<NSLOTS+MB_NTARGETS && n==1 &&
       surfaces[id-NSLOTS].w==256 && surfaces[id-NSLOTS].h==512){
        float left=v[0].x,right=v[3].x;
        if(left>right){float hold=left;left=right;right=hold;}
        if(right-left>=255.f && right-left<=257.f){
            if(left<=1.f)*x-=*sx*(1760.f/17.f);
            else if(right>=639.f)*x+=*sx*(1760.f/17.f);
        }
        return;
    }
    if(id==NSLOTS-2 && cache[id].height!=1536){
        const Cached *m=cache+id;
        if(m->width==960 && m->height==544){
            *x=0;*sx=1.5f;return;
        }
        /* OP120 is already cropped. Scale uniformly to width and clip
           less than half a pixel at each vertical edge. */
        if(scene117==8 && m->width==592 && m->height==336){
            *sx=1.5f;*x=0.f;
            *sy=(336.f/480.f)*(960.f/592.f);
            *y=(544.f-480.f*(*sy))*.5f;return;
        }
        if(m->width==848 && m->height==480){
            /* 848px is the smallest eight-byte aligned 480p wide plate.
             * The extra fraction of a pixel is outside the display. */
            *sx=848.f*(17.f/15.f)/640.f;*x=(960.f-640.f*(*sx))*.5f;return;
        }
        /* Baked 4:3 cinematics have no independent UI or side scenery.
         * Uniform centre crop. Never apply the movie crop to reader pages. */
        if(m->width<640 || ((scene117==8 || (scene117==2 && fullQuad117(v))) && m->width==640 && m->height==480)){
            *x=0;*y=-(*sy)*(1320.f/17.f);
            *sx*=45.f/34.f;*sy*=45.f/34.f;return;
        }
    }
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
    if(fight72 && id==ROUND_DRAW77 && n==1 && v[0].x==0.f && v[3].x==640.f){
        *x=0.f;*sx*=45.f/34.f;return;
    }
#endif
    if((id<0 && n>1) || !fullQuad117(v))return;
    if(id<0 || (unsigned)id<NSLOTS-2){
        /* Full-screen planes, scene fades and the final primary RT blit.
         * Font and portrait atlases never take this transform. */
#if defined(__vita__) && defined(MB_GXM)
        extern unsigned char mb_detail64[NSLOTS-2];
        if((unsigned)id<NSLOTS-2 && mb_detail64[id] && mb_detail64[id]!=5)return;
#endif
        /* Consecutive story plates share the same uniform crop through
           a fade and when the opening switches to in-battle dialogue.
           mb_gpu_draw separates any smaller quads on the same sheet. */
        int plate=dialogPlate120(id);
        if(id>=0 && n>1 && !plate)return;
        *x=0;*sx*=45.f/34.f;
        if(id>=0 && (!fight72 || plate) && cache[id].width>=640 && cache[id].height>=480){
            *y=-(*sy)*(1320.f/17.f);*sy*=45.f/34.f;
        }
    }
}
