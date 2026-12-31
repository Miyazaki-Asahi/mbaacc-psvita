/* Increase the number of reusable 96 KiB windows only during preloading.
 * These supplementary banks may be exchanged by balance62 or repurposed
 * for a trim shadow. Keep both ownership and the old memory accounting. */
#if (defined(__vita__) && defined(__arm__)) || defined(MB_STRIP111_TEST)
#define STRIP111 1
static void release_bank111(WarmBank44 *w){
    if(w->block==-1)free(w->windows45);
    else sceKernelFreeMemBlock(w->block);
    used44-=w->bytes;
}
static unsigned spare_heap111(void){
#ifdef MB_STRIP111_TEST
    extern unsigned heap_probe111(void);
    return heap_probe111();
#else
    extern unsigned int _get_vita_heap_size(void);
    size_t cap=_get_vita_heap_size(),used=mallinfo().uordblks;
    return cap>used?(unsigned)(cap-used):0;
#endif
}
static void grow_windows111(unsigned mask){
    /* Leave at least the 36 MiB used by R67's spill guard for the game,
       stage and FX allocations. No heap operations on a live frame. */
    unsigned budget=12u<<20;
    for(unsigned j=0;j<MB_CG_SLOTS;j++)
        if(warm44[j].windows45 && warm44[j].block==-1){
            if(budget<=warm44[j].bytes)return;
            budget-=warm44[j].bytes;
        }
    while(mask && budget>=8*WINDOW){
        unsigned j=MB_CG_SLOTS,largest=0;
        for(unsigned i=0;i<MB_CG_SLOTS;i++){
            if((mask&(1u<<i)) && atlases[i].size>largest){
                j=i;largest=atlases[i].size;
            }
        }
        if(j>=MB_CG_SLOTS)return;
        mask&=~(1u<<j);
        WarmBank44 *w=warm44+j;
        Atlas *a=atlases+j;
        if(!a->ways37 || a->ways37>48 || !a->win || !a->file || a->memory ||
           w->data || stream50[j].released51 || stream50[j].shadow51 ||
           (w->windows45 && (w->block==-1 || !spare62(j))))continue;
        unsigned count=(a->size+WINDOW-1)/WINDOW;
        if(count>48)count=48;
        if(count<=a->ways37+w->n45)continue;
        unsigned room=spare_heap111();
        if(room<=36u<<20)return;
        room-=36u<<20;
        if(room>budget)room=budget;
        unsigned ways=count-a->ways37;
        if(ways>room/WINDOW)ways=room/WINDOW;
        if(ways<w->n45+4)continue;
        unsigned len=ways*WINDOW;
        if(used44-w->bytes>(92u<<20)-len)continue;
        unsigned char *p=malloc(len);
        if(!p)continue;
        if(w->windows45)release_bank111(w);
        *w=(WarmBank44){NULL,-1,len,p,ways};
        used44+=len;budget-=len;
        /* Previously unused ways can contain ages from an old shadow.
           Never treat the uninitialized backing as decoded bytes. */
        for(unsigned k=a->ways37;k<a->ways37+ways;k++)
            a->len37[k]=a->age37[k]=0;
    }
}
#endif
