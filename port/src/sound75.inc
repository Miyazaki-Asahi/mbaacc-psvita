/* Original front-end samples use the normal SE queue. Decode once on the
 * producer thread, keeping addresses stable while the mixer holds a lease.
 * No allocations for Current Code or unhandled fighter/stage effects. */
#if defined(__vita__) || defined(MB_CLASSIC_TEST75)
#include "sounddata75.inc"
#ifdef __vita__
#define PATH75 "app0:/sound75.bin"
#else
#define PATH75 "build/sound75.bin"
#endif
static FILE *bank75(void){
    static FILE *file;
    if(!file){
        char magic[8];
        FILE *f=fopen(PATH75,"rb");
        if(!f)return NULL;
        if(fread(magic,8,1,f)!=1 || memcmp(magic,"MBSND075",8) ||
           fseek(f,0,SEEK_END) || ftell(f)!=soundBytes75){
            fclose(f);return NULL;
        }
        file=f;
    }
    return file;
}
static const Clip *sample87(Clip *c,const unsigned q[2]){
    unsigned n=q[1];
    if(!n)return NULL;
    if(c->samples)return c;
    FILE *f=bank75();
    if(!f || fseek(f,q[0],SEEK_SET))return NULL;
    unsigned bytes=(n+1)/2;
    int16_t *pcm=malloc(n*2);
    if(!pcm)return NULL;
    /* The decoded output catches up with the input only on the last
       sample. Stash the two input nibbles before writing the first. */
    uint8_t *code=(uint8_t*)pcm+2*n-bytes;
    if(fread(code,1,bytes,f)!=bytes){free(pcm);return NULL;}
    int value=0,index=0;
    for(unsigned j=0;j<n;j+=2){
        unsigned x=code[j/2];
        pcm[j]=nibble75(x>>4,&value,&index);
        if(j+1<n)pcm[j+1]=nibble75(x&15,&value,&index);
    }
    *c=(Clip){(uint8_t*)pcm,(uint8_t*)pcm,n*2,n,22050,16};
    return c;
}
static const Clip *sound75(unsigned mode,unsigned event){
    static Clip cache[2][154];
    if(!mode || mode>2 || !event || event>=154)return NULL;
    return sample87(&cache[mode-1][event],lines75[mode-1][event]);
}
/* MBAC 1.03A NextStage. Prime the ping before starting the map clock,
   then only publish cached samples from the producer. The two borrowed
   Re.ACT/Ver.B player IDs cannot affect the selected cue. */
static Clip marker87;
int mb_map_audio87(void){
    if(!bank75())return 0;
    sample87(&marker87,mapPing87);
    mb_track52(mapOffset87,mapSamples87,~0u,10);
    return mb_extra_live50() && MUSIC_LOAD(ext_bank52)==10 &&
           MUSIC_LOAD(ext_adr50)==mapOffset87;
}
void mb_map_pulse87(void){
    if(!marker87.samples || !mb_extra_live50() || MUSIC_LOAD(ext_bank52)!=10 ||
       MUSIC_LOAD(ext_adr50)!=mapOffset87)return;
    unsigned h=__atomic_load_n(&head,__ATOMIC_RELAXED);
    if(h-__atomic_load_n(&tail,__ATOMIC_ACQUIRE)>=64)return;
    events[h&63u]=marker87;
    __atomic_store_n(&head,h+1,__ATOMIC_RELEASE);
}
static int vsCue75(void){
    unsigned mode=mb_system73();
    if(!mode || mode>2 || !bank75())return 0;
    const unsigned *q=lines75[mode-1][0];
    mb_track52(q[0],q[1],~0u,10);
    return mb_extra_live50() && MUSIC_LOAD(ext_bank52)==10;
}
#endif

/* These short PC cues must survive the old scene's late DirectSound
 * stop, BGM worker stalls, actor preload and voice-generation changes.
 * Keep seven packed one-second blocks per style. Only the render thread
 * publishes a new selection. The audio thread owns all decode cursors.
 * No blocking, file operations or allocation on the mixer thread. */
#if defined(__vita__) || defined(MB_CLASSIC_TEST75)
static BgmBlock vsBlocks76[2][7];
static unsigned vsLoaded76[2],vsPublish76,vsSerial76,vsPlayed76;
static int primeVS76(unsigned mode){
    if(mode<1 || mode>2)return 0;
    const unsigned *q=lines75[mode-1][0];
    if(!vsLoaded76[mode-1]){
        unsigned n=(q[1]+23999u)/24000u;
        FILE *f=bank75();
        BgmBlock *b=vsBlocks76[mode-1];
        if(!f || !n || n>7 || fseek(f,q[0],SEEK_SET) ||
           fread(b,sizeof *b,n,f)!=n)return 0;
        for(unsigned i=0;i<n;i++)if((unsigned)b[i].index>88 ||
            b[i].value>32767 || b[i].value< -32768)return 0;
        vsLoaded76[mode-1]=1;
    }
    return 1;
}
static int startVS76(unsigned mode){
    if(!primeVS76(mode))return 0;
    /* Stop the old selector only. Its eventual stop or pause doesn't
       own the one-shot. Publish after the last byte has been checked. */
    MUSIC_PUT(bg_wanted,0);
    MUSIC_PUT(vsPlayed76,0);
    MUSIC_PUT(vsPublish76,(++vsSerial76<<2)|mode);
    return 1;
}
static int mixVS76(int *sum){
    static unsigned serial,pos;
    static int value,index;
    unsigned token=MUSIC_LOAD(vsPublish76);
    if(!token)return 0;
    if(token!=serial){pos=0;serial=token;}
    unsigned mode=(token&3u)-1u;
    unsigned len=lines75[mode][0][1];
    if(pos>=len)return 0;
    unsigned dst=0;
    while(dst<PERIOD && pos<len){
        const BgmBlock *b=&vsBlocks76[mode][pos/24000];
        unsigned at=pos%24000;
        if(!at){value=b->value;index=b->index;}
        do{
            int s=music_decode(b,at++,&value,&index);
            sum[dst++]+=s;sum[dst++]+=s;
            ++pos;
        }while(at<24000 && dst<PERIOD && pos<len);
    }
    MUSIC_PUT(vsPlayed76,pos);
    return 1;
}
void mb_vs_release76(void){
    unsigned token=MUSIC_LOAD(vsPublish76);
    if(!token)return;
    MUSIC_PUT(vsPublish76,0);
#if defined(__vita__) && defined(__arm__)
    extern void mb_measure40(const char*,int);
    char line[112];
    int z=snprintf(line,sizeof line,"[r76-vsaudio] mode=%u mixed=%u total=%u\n",token&3u,
                  MUSIC_LOAD(vsPlayed76),lines75[(token&3u)-1u][0][1]);
    if(z>0 && z<(int)sizeof line)mb_measure40(line,z);
#endif
}
#endif
