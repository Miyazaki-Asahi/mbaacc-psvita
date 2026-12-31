/* Re.ACT's SE n uses one replaceable STORY sound channel (451387).
 * One producer on voice_reader and one consumer in render. A new cue
 * retires its predecessor without advancing the dialogue generation.
 * Store only eight 16 KiB pages, never load a whole sound into a slot. */
#if defined(__vita__) || defined(MB_STORY_SE78_TEST)
#ifndef MB_STORY_SE78_PATH
#define MB_STORY_SE78_PATH "app0:/storyse78.bin"
#endif
enum { SE_PAGES78=8, SE_FRAMES78=4096 };
typedef struct {
    unsigned token,frames;
    int16_t pcm[2*SE_FRAMES78];
} SePage78;
static SePage78 se_pages78[SE_PAGES78];
static unsigned se_want78,se_in78,se_out78;

void mb_story_se78(unsigned id){
    if(id>23)return;
#ifdef __vita__
    if(id && (!audio_start() || !audio_io_start()))return;
#endif
    /* The game thread owns this sequence. Repeated IDs restart at zero. */
    unsigned seq=__atomic_load_n(&se_want78,__ATOMIC_RELAXED);
    __atomic_store_n(&se_want78,((seq+32u)&~31u)|id,__ATOMIC_RELEASE);
    notify40();
}

static FILE *se_open78(unsigned id,unsigned *left){
    unsigned char h[16+23*8];
    FILE *f=fopen(MB_STORY_SE78_PATH,"rb");
    if(!f)return NULL;
    if(fread(h,1,sizeof h,f)==sizeof h && !memcmp(h,"MBSE0078",8) &&
       get32(h+12)==23 && !fseek(f,0,SEEK_END)){
        unsigned len=get32(h+8),off=get32(h+16+8*(id-1)),n=get32(h+20+8*(id-1));
        if(len<=16u*1024*1024 && ftell(f)==(long)len &&
           off>=sizeof h && !(off&3u) && off<len && n && n<=(len-off)/4 &&
           !fseek(f,(long)off,SEEK_SET)){
            *left=n;
            return f;
        }
    }
    fclose(f);
    return NULL;
}

static int story_fill78(void){
    static FILE *file;
    static unsigned current,left;
    unsigned wanted=__atomic_load_n(&se_want78,__ATOMIC_ACQUIRE);
    if(wanted!=current){
        if(file)fclose(file);
        current=wanted;
        file=(wanted&31u)?se_open78(wanted&31u,&left):NULL;
    }
    if(!file)return 0;
    unsigned w=__atomic_load_n(&se_in78,__ATOMIC_RELAXED);
    if(w-__atomic_load_n(&se_out78,__ATOMIC_ACQUIRE)>=SE_PAGES78)return 0;
    SePage78 *p=&se_pages78[w%SE_PAGES78];
    unsigned n=left>SE_FRAMES78?SE_FRAMES78:left;
    if(fread(p->pcm,4,n,file)!=n){fclose(file);file=NULL;return 0;}
    left-=n;
    if(!left){fclose(file);file=NULL;}
    if(current!=__atomic_load_n(&se_want78,__ATOMIC_ACQUIRE))return 1;
    p->token=current;
    p->frames=n;
    __atomic_store_n(&se_in78,w+1,__ATOMIC_RELEASE);
    return 1;
}

static int story_mix78(int16_t *out,int se){
    static unsigned pos;
    unsigned r=__atomic_load_n(&se_out78,__ATOMIC_RELAXED);
    unsigned w=__atomic_load_n(&se_in78,__ATOMIC_ACQUIRE);
    if(r==w)return 0;
    unsigned wanted=__atomic_load_n(&se_want78,__ATOMIC_ACQUIRE);
    unsigned frames=0;
    while(r!=w && frames<PERIOD){
        const SePage78 *p=&se_pages78[r%SE_PAGES78];
        if(p->token==wanted){
            unsigned n=p->frames-pos;
            if(n>PERIOD-frames)n=PERIOD-frames;
            for(unsigned i=0;i<2*n;i++){
                int sample=out[2*frames+i]+scale116(p->pcm[2*pos+i],se)/2;
                out[2*frames+i]=(int16_t)(sample>32767?32767:sample< -32768?-32768:sample);
            }
            pos+=n;
            frames+=n;
            if(pos<p->frames)break;
        }
        pos=0;
        ++r;
    }
    __atomic_store_n(&se_out78,r,__ATOMIC_RELEASE);
    return frames!=0;
}
#endif

