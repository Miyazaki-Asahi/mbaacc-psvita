/* Park the OPTION song and its partially mixed packet in the menu ring.
 * The listening room uses the normal stream and its pause/sample clock.
 * Index zero ("NONE") belongs to OPTION only. */
typedef struct {const char *title;unsigned bank,offset,samples;} LibrarySong65;
static const LibrarySong65 librarySongs65[]={
#include "librarytracks65.inc"
};
enum {songs65=COUNT50(librarySongs65)-1,perPage65=7};
static void musicSign65(int x,int y,int paused,unsigned ink){
    if(paused){
        box48(x,y,4,14,ink,256);box48(x+8,y,4,14,ink,256);
    }else{
        for(int j=0;j<7;j++)box48(x+2*j,y+j,2,15-2*j,ink,256);
    }
}
static void showMusic65(int row,int song,int pause,int error,unsigned ms){
    unsigned gold=0xffdb9b;
    char text[40];
    int page=(row-1)/perPage65;
    libraryTitle65(4);moonPage85(4,page);
    snprintf(text,sizeof text,"%03d / %03d",row,songs65);
    label48(50,15,text,gold);
    snprintf(text,sizeof text,"%02d / %02d",page+1,(songs65+perPage65-1)/perPage65);
    label48(518,19,text,0xd9c2ff);
    for(int i=0;i<perPage65;i++){
        int index=1+page*perPage65+i;
        if(index>songs65)break;
        const LibrarySong65 *q=librarySongs65+index;
        int y=113+i*35,sel=index==row;
        box48(16,y,607,33,sel?0x593976:0x100921,sel?253:192);
        if(sel)box48(16,y,4,33,gold,256);
        snprintf(text,sizeof text,"%03d",index);
        label48(32,y+1,text,sel?gold:0xa699bb);
        if(index==song)musicSign65(83,y+9,pause,gold);
        label48(111,y+1,q->title,song==index?gold:sel?0xffffff:0xe1d9ef);
        unsigned secs=q->samples/24000;
        snprintf(text,sizeof text,"%02u:%02u",secs/60,secs%60);
        label48(535,y+1,text,sel?0xffffff:0xc7b1f4);
    }
    box48(16,363,607,69,0x160e2b,236);
    if(song){
        const LibrarySong65 *q=librarySongs65+song;
        unsigned pos=(uint64_t)ms*24%q->samples,elapsed=pos/24000,total=q->samples/24000;
        musicSign65(33,381,pause,gold);
        label48(62,373,q->title,gold);
        snprintf(text,sizeof text,"%02u:%02u / %02u:%02u",elapsed/60,elapsed%60,total/60,total%60);
        label48(437,373,text,0xfff2ff);
        box48(32,413,575,4,0x463566,256);
        box48(32,413,(uint64_t)pos*575/q->samples,4,gold,256);
    }else mask59(320,397,error?7:12,error?0xff996b:0xd6c8eb);
    box48(16,438,607,34,0x0a071b,230);
    mask59(320,454,11,0xfff2ff);
    show48();
}
static unsigned listen65(int *row){
    int song=0,paused=0,error=0;
    unsigned k=0;
    while(ui48->missing!=2){
        if(song && !mb_extra_live50()){
            song=paused=0;error=1;
        }
        unsigned ms=mb_extra_clock50();
        bindShelf117(4,*row);
        if(galleryPaint82){
            shelfTotal117=songs65;listening117=song;
            duration117=song?librarySongs65[song].samples:0;
            elapsed117=duration117?(uint64_t)ms*24%duration117:0;
        }
        showMusic65(*row,song,paused,error,ms);
        pendingRoot60=NULL;galleryPaint82=NULL;
        do{
            k=edge48();
        }while(!k && (!song || paused || (mb_extra_live50() && mb_extra_clock50()-ms<160u)));
        if(k&(back48|SCE_CTRL_LTRIGGER|SCE_CTRL_RTRIGGER))break;
        if(k&SCE_CTRL_SQUARE){
            mb_music_stop34();mb_extra_pause50(0);
            song=paused=error=0;
        }else if(k&(accept48|SCE_CTRL_TRIANGLE)){
            if(k&SCE_CTRL_TRIANGLE)*row=(song?song:*row)%songs65+1;
            if(*row==song){
                paused=!paused;mb_extra_pause50(paused);
            }else{
                const LibrarySong65 *q=librarySongs65+*row;
                song=*row;paused=error=0;
                mb_track52(q->offset,q->samples,0,q->bank);
            }
        }else if(k&(SCE_CTRL_LEFT|SCE_CTRL_RIGHT)){
            int pages=(songs65+perPage65-1)/perPage65;
            int page=((*row-1)/perPage65+(k&SCE_CTRL_RIGHT?1:pages-1))%pages;
            *row=1+page*perPage65+(*row-1)%perPage65;
            if(*row>songs65)*row=songs65;
        }else if(k&(SCE_CTRL_UP|SCE_CTRL_DOWN)){
            *row=1+(*row-1+(k&SCE_CTRL_DOWN?1:songs65-1))%songs65;
        }
    }
    mb_music_stop34();mb_extra_pause50(0);ui48->bg=~0u;
    return k;
}
