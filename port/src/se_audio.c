/* Local PCM sound effects. 004DE200 uses a 1500-byte event array,
 * not a stream of keyboard events. Input WAVs remain in the file cache. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pal.h"
#ifdef __vita__
#include <psp2/audioout.h>
#include <psp2/io/fcntl.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/kernel/processmgr.h>
#endif
#define SOUND_COUNT 200
#define MAX_BANK (8u<<20)
#define VOICES 12
#define PERIOD 256
#ifdef __vita__
/* The existing mixer owns the port. Only the producer writes write37,
   and only the mixer advances read37. No heap or file I/O in the callback. */
static int audio_start(void);
static int16_t ring37[16384];
static unsigned read37,write37,op_live37,cut53;
/* Keep one writer per cursor. On skip the next session begins at the last
   published sample, even if the mixer was still draining the old period. */
static unsigned op_read53(void){
    unsigned r=__atomic_load_n(&read37,__ATOMIC_ACQUIRE);
    unsigned cut=__atomic_load_n(&cut53,__ATOMIC_ACQUIRE);
    return (int32_t)(r-cut)<0?cut:r;
}
unsigned mb_op_pending53(void){
    unsigned w=__atomic_load_n(&write37,__ATOMIC_ACQUIRE);
    return w-op_read53();
}
void mb_op_audio37(const int16_t *v,unsigned n){
    if(!v){
        __atomic_store_n(&op_live37,0,__ATOMIC_RELEASE);
        __atomic_store_n(&cut53,__atomic_load_n(&write37,__ATOMIC_RELAXED),__ATOMIC_RELEASE);
        return;
    }
    if(!audio_start())return;
    unsigned w=__atomic_load_n(&write37,__ATOMIC_RELAXED);
    unsigned r=op_read53();
    if(w-r+n>16384)return;
    for(unsigned i=0;i<n;++i)ring37[(w+i)&16383]=v[i];
    __atomic_store_n(&write37,w+n,__ATOMIC_RELEASE);
    __atomic_store_n(&op_live37,1,__ATOMIC_RELEASE);
}
#endif
#define BANK_PATH "ux0:data/mbaacc/rebuild_system_se_v1.cache"
typedef struct {
    const uint8_t *raw,*pcm;
    unsigned bytes,samples,rate,bits;
} Clip;
static Clip clips[SOUND_COUNT];
static unsigned clip_count,total;
typedef struct {Clip sound;unsigned frame,frac,lease;} Voice;
static Voice mix[VOICES];
static Clip events[64];
static unsigned head,tail;
static unsigned get16(const uint8_t *p){return p[0]+256u*p[1];}
static unsigned get32(const uint8_t *p){return get16(p)+(get16(p+2)<<16);}
static int parse(Clip *c,const uint8_t *d,unsigned len){
    if(!d || len<44 || memcmp(d,"RIFF",4)||memcmp(d+8,"WAVE",4))return 0;
    unsigned rate=0,bits=0;
    for(unsigned i=12;i+8<=len;){
        unsigned n=get32(d+i+4);const uint8_t *p=d+i+8;
        if(n>len-i-8)return 0;
        if(!memcmp(d+i,"fmt ",4)){
            if(n<16 || get16(p)!=1 || get16(p+2)!=1)return 0;
            rate=get32(p+4);bits=get16(p+14);
            if(rate<8000 || rate>48000 || (bits!=8 && bits!=16))return 0;
        }else if(!memcmp(d+i,"data",4) && bits && n>=bits/8){
            *c=(Clip){d,p,len,n/(bits/8),rate,bits};
            return 1;
        }
        i+=8+n+(n&1);
    }
    return 0;
}
static int id_of(const char *s){
    if(!s)return -1;
    const char *p=s;
    for(const char *q=s;*q;++q)if(*q=='/'||*q=='\\')p=q+1;
    if(strlen(p)!=9 || (p[0]|32)!='s' || (p[1]|32)!='e' || p[5]!='.' ||
       (p[6]|32)!='w' || (p[7]|32)!='a' || (p[8]|32)!='v')return -1;
    int id=0;
    for(unsigned i=2;i<5;i++){
        if(p[i]<'0'||p[i]>'9')return -1;
        id=id*10+p[i]-'0';
    }
    return id<SOUND_COUNT?id:-1;
}
typedef struct {uint32_t magic,size,checksum,length[SOUND_COUNT];} Bank;
static int tried,written;
static unsigned hash_bytes(unsigned h,const uint8_t *p,unsigned n){
    for(unsigned i=0;i<n;i++)h=(h^p[i])*16777619u;
    return h;
}
static void load_bank(void){
    pal_file *file=pal_open(BANK_PATH,"rb");
    if(!file)return;
    Bank hdr;
    uint8_t *data=NULL;
    Clip temp[SOUND_COUNT]={0};
    unsigned pos=0,n=0;
    if(pal_read(&hdr,sizeof hdr,file)!=sizeof hdr || hdr.magic!=0x3145534d ||
       !hdr.size || hdr.size>MAX_BANK || pal_size(file)!=(int64_t)(hdr.size+sizeof hdr))goto done;
    data=malloc(hdr.size);
    if(!data || pal_read(data,hdr.size,file)!=hdr.size)goto done;
    unsigned check=hash_bytes(2166136261u,(const uint8_t*)hdr.length,sizeof hdr.length);
    if(hash_bytes(check,data,hdr.size)!=hdr.checksum)goto done;
    for(unsigned i=0;i<SOUND_COUNT;i++){
        unsigned size=hdr.length[i];if(!size)continue;
        if(size>hdr.size-pos || !parse(&temp[i],data+pos,size))goto done;
        pos+=size;n++;
    }
    if(pos!=hdr.size || !n)goto done;
    memcpy(clips,temp,sizeof clips);clip_count=n;total=pos;
    data=NULL;written=1;
    fprintf(stderr,"[r65-audio] cache clips=%u bytes=%u\n",n,pos);
done:
    free(data);pal_close(file);
}
static void write_bank(void){
    if(written || clip_count<2 || !total || total>MAX_BANK)return;
    written=1;
    Bank h={0x3145534d,total,0,{0}};
    for(unsigned i=0;i<SOUND_COUNT;i++)h.length[i]=clips[i].bytes;
    h.checksum=hash_bytes(2166136261u,(const uint8_t*)h.length,sizeof h.length);
    for(unsigned i=0;i<SOUND_COUNT;i++)h.checksum=hash_bytes(h.checksum,clips[i].raw,clips[i].bytes);
    pal_file *file=pal_open(BANK_PATH,"wb");
    if(!file)return;
    int ok=pal_write(&h,sizeof h,file)==sizeof h;
    for(unsigned i=0;i<SOUND_COUNT && ok;i++)if(clips[i].bytes)
        ok=pal_write(clips[i].raw,clips[i].bytes,file)==clips[i].bytes;
    if(pal_close(file)<0)ok=0;
    fprintf(stderr,"[r65-audio] store clips=%u bytes=%u ok=%d\n",clip_count,total,ok);
}
unsigned char *mb_se_lookup(const char *path,unsigned *n){
    int id=id_of(path);if(id<0)return NULL;
    if(!tried){tried=1;load_bank();}
    if(!clips[id].bytes)return NULL;
    *n=clips[id].bytes;
    return (unsigned char*)clips[id].raw;
}
void mb_se_register(const char *path,const unsigned char *p,unsigned n){
    int id=id_of(path);
    if(id>=0 && !clips[id].bytes && n<=MAX_BANK-total && parse(clips+id,p,n)){
        total+=n;clip_count++;
    }
}
/* The game thread publishes paths. A single I/O worker decodes them, and
   only the mixer may release a playing slot. No I/O or allocation in render. */
#define VOICE_SLOTS 8u
#define VOICE_BYTES (256u<<10)
static char voice_path[1100][160];
enum { FREE, PENDING, READY, PLAYING };
typedef struct {char name[160];unsigned state,serial,win,id40,token40,story46,line48;Clip clip;unsigned saberCue63,vs84;} PendingVoice;
static PendingVoice requests[VOICE_SLOTS];
static unsigned serial,voice_count;
/* Only the render thread releases playing requests. A Next Stage event
 * invalidates this class independently of music, fighters and dialogue. */
static unsigned win_generation60,vsGeneration84;
/* PC 004DE200 -> 0040F3A0 restarts the selected sound buffer at zero.
 * Never layer two copies of the same fighter slot on rapid retrigger. */
static unsigned versions40[1100];
/* The PC story interpreter sends a distinct file at 004C55B8. Read the
 * optional local ADPCM cache on the audio worker, never in the renderer. */
static unsigned story_token46,story_live46;
#ifdef __vita__
static unsigned story_tail50,story_stamp50;
#endif
static unsigned line_generation48,line_live48;
static void story_done46(unsigned token){
    if(token)__atomic_compare_exchange_n(&story_live46,&token,0,0,__ATOMIC_ACQ_REL,__ATOMIC_RELAXED);
}

static int stale40(const PendingVoice *r){
    return r->serial!=__atomic_load_n(&serial,__ATOMIC_ACQUIRE) ||
           (r->vs84 && r->vs84!=__atomic_load_n(&vsGeneration84,__ATOMIC_ACQUIRE)) ||
           (r->win && r->token40!=__atomic_load_n(&win_generation60,__ATOMIC_ACQUIRE)) ||
           (r->line48 && r->token40!=__atomic_load_n(&line_generation48,__ATOMIC_ACQUIRE)) ||
           (r->story46 && r->story46!=__atomic_load_n(&story_token46,__ATOMIC_ACQUIRE)) ||
           (r->id40 && r->token40!=__atomic_load_n(&versions40[r->id40-400],__ATOMIC_ACQUIRE));
}
/* Immutable requests from the scene to the single I/O thread. Only the
 * reader accesses the cache itself. Playing voices use separate slot RAM.
 * The first four SE entries on each side include common intro cues. */
#define PRE_SIZE40 (128u<<10)
typedef struct {char path[160];unsigned serial,index;} PreRequest40;
static PreRequest40 pre40[16];
static unsigned in40,out40;
typedef struct {char path[160];unsigned size;unsigned char data[PRE_SIZE40];} Cached40;
static Cached40 cache40[8];
static unsigned cache_hits40;
#ifdef __vita__
static int audio_io_start(void);
static int wake40=-1;
static void notify40(void){if(wake40>=0)sceKernelSignalSema(wake40,1);}
#else
static void notify40(void){}
#endif
static unsigned bank40(unsigned id){
    unsigned i=id-400;
    return i<500 && i%250<4 ? 4*(i/250)+i%250 : 8;
}
static void warm40(unsigned id,const char *path){
    unsigned j=bank40(id);
    if(j>=8)return;
    unsigned n=__atomic_load_n(&in40,__ATOMIC_RELAXED);
    if(n-__atomic_load_n(&out40,__ATOMIC_ACQUIRE)>=16)return;
#ifdef __vita__
    if(!audio_io_start())return;
#endif
    PreRequest40 *r=pre40+(n&15);
    strcpy(r->path,path);r->index=j;
    r->serial=__atomic_load_n(&serial,__ATOMIC_ACQUIRE);
    __atomic_store_n(&in40,n+1,__ATOMIC_RELEASE);
    notify40();
}
static unsigned char voice_data[VOICE_SLOTS][VOICE_BYTES];
static unsigned char large_voice[2u<<20];
static unsigned large_owner;
static unsigned state_of(PendingVoice *r){return __atomic_load_n(&r->state,__ATOMIC_ACQUIRE);}
static void set_state(PendingVoice *r,unsigned state){__atomic_store_n(&r->state,state,__ATOMIC_RELEASE);}
static void release_slot(unsigned k){
    story_done46(requests[k].story46);
    if(requests[k].line48){
        unsigned token=requests[k].token40;
        __atomic_compare_exchange_n(&line_live48,&token,0,0,__ATOMIC_ACQ_REL,__ATOMIC_RELAXED);
        requests[k].line48=0;
    }
    if(__atomic_load_n(&large_owner,__ATOMIC_ACQUIRE)==k+1)__atomic_store_n(&large_owner,0,__ATOMIC_RELEASE);
    requests[k].saberCue63=requests[k].vs84=0;
    set_state(requests+k,FREE);
}
void mb_voice_reset(void){
    __atomic_add_fetch(&serial,1,__ATOMIC_ACQ_REL);
    memset(voice_path,0,sizeof voice_path);voice_count=0;
}
int mb_voice_bind(unsigned i,const char *path){
    if(i<400 || i>=1500 || !path || !*path || strlen(path)>=sizeof voice_path[0])return 0;
    strcpy(voice_path[i-400],path);
#if defined(__vita__) || defined(MB_SABER_VOICE_TEST)
    extern int mb_saber63(unsigned);
    if(i>=900 || !mb_saber63((i-400)/250))
#endif
        warm40(i,path);
    if(++voice_count<=2 || !(voice_count%50))fprintf(stderr,"[r65-voice] indexed=%u id=%u\n",voice_count,i);
    return 1;
}
#include "music34.inc"
#include "sound75.inc"
/* Resolve the OGG actually requested by the PC's victory script.
 * Do not race, predict the line, or replace the scene's music channel. */
#if defined(__vita__) || defined(MB_WIN_TEST)
typedef struct {uint32_t size,key,pos,samples;} Win35;
static const Win35 wins35[]={
#include "wins35.inc"
};
static int win_identify35(const unsigned char *s,unsigned size){
    if(!s || size<192 || memcmp(s,"OggS",4))return -1;
    uint32_t h=2166136261u;
    for(int i=0;i<192;i++)h=(h^s[i<96?i:size-192+i])*16777619u;
    for(unsigned i=0;i<sizeof wins35/sizeof wins35[0];i++)
        if(wins35[i].size==size && wins35[i].key==h)return (int)i;
    return -1;
}
static int win_fill35(PendingVoice *r,unsigned k){
    unsigned j=r->win-1;
    if(j>=sizeof wins35/sizeof wins35[0])return 0;
    const Win35 *w=&wins35[j];
    if(!w->samples || w->samples>sizeof large_voice/2 || __atomic_load_n(&large_owner,__ATOMIC_ACQUIRE))return 0;
    __atomic_store_n(&large_owner,k+1,__ATOMIC_RELEASE);
#ifdef __vita__
    FILE *f=fopen("ux0:data/mbaacc/wins35.bin","rb");
    if(!f)f=fopen("app0:/wins35.bin","rb");
#else
    FILE *f=fopen("build/wins35.bin","rb");
#endif
    if(!f)return 0;
    int ok=!fseek(f,w->pos,SEEK_SET);
    static BgmBlock b;
    int value=0,index=0;
    for(unsigned pos=0;ok && pos<w->samples;){
        unsigned n=w->samples-pos;if(n>24000)n=24000;
        if(stale40(r) || fread(b.data,1,(n+1)/2,f)!=(n+1)/2){ok=0;break;}
        for(unsigned i=0;i<n;i++){
            int16_t pcm=music_decode(&b,i,&value,&index);
            memcpy(large_voice+2*(pos+i),&pcm,2);
        }
        pos+=n;
    }
    fclose(f);
    if(ok)r->clip=(Clip){large_voice,large_voice,2*w->samples,w->samples,24000,16};
    return ok;
}
#endif


#if defined(__vita__) || defined(MB_STORY_TEST)
typedef struct {char name[32];uint32_t pos,samples;} StoryEntry46;
static StoryEntry46 lines46[2200];
static unsigned count46;
static int story_fill46(PendingVoice *r,unsigned k){
#ifdef __vita__
    FILE *file=fopen("ux0:data/mbaacc/story46.bin","rb");
#else
    FILE *file=fopen("dist/story46.bin","rb");
#endif
    if(!file)return 0;
    int ok=0;
    if(!count46){
        unsigned char hdr[16];
        if(fread(hdr,1,16,file)!=16 || memcmp(hdr,"STORY046",8))goto done;
        unsigned n=get32(hdr+8);
        if(!n || n>2200 || fread(lines46,40,n,file)!=n ||
           hash_bytes(2166136261u,(const uint8_t*)lines46,n*40)!=get32(hdr+12))goto done;
        if(fseek(file,0,SEEK_END))goto done;
        long end=ftell(file);
        unsigned off=16+40*n;
        for(unsigned j=0;j<n;j++){
            StoryEntry46 *e=lines46+j;
            if(e->name[31] || !*e->name || !e->samples || e->samples>sizeof large_voice/2 ||
               e->pos!=off || (j && strcmp(e[-1].name,e->name)>=0))goto done;
            off+=(e->samples+1)/2;
        }
        if(end<=0 || (unsigned long)end!=off)goto done;
        count46=n;
    }
    for(unsigned lo=0,hi=count46;lo<hi;){
        unsigned mid=(lo+hi)/2;
        const StoryEntry46 *e=lines46+mid;
        int cmp=strcmp(r->name,e->name);
        if(cmp<0){hi=mid;continue;}
        if(cmp>0){lo=mid+1;continue;}
        if(fseek(file,e->pos,SEEK_SET))goto done;
        unsigned char *dest=voice_data[k];
        if(2*e->samples>VOICE_BYTES){
            /* Wait for mixer to retire the previous long utterance. */
            if(__atomic_load_n(&large_owner,__ATOMIC_ACQUIRE)){
#ifdef __vita__
                for(unsigned i=0;i<20 && __atomic_load_n(&large_owner,__ATOMIC_ACQUIRE);i++)sceKernelDelayThread(1000);
#endif
                if(__atomic_load_n(&large_owner,__ATOMIC_ACQUIRE))goto done;
            }
            __atomic_store_n(&large_owner,k+1,__ATOMIC_RELEASE);dest=large_voice;
        }
        static BgmBlock block;
        int value=0,index=0;
        for(unsigned off=0;off<e->samples;){
            unsigned n=e->samples-off;if(n>24000)n=24000;
            if(stale40(r) || fread(block.data,1,(n+1)/2,file)!=(n+1)/2)goto done;
            for(unsigned j=0;j<n;j++){
                int16_t sample=music_decode(&block,j,&value,&index);
                memcpy(dest+2*(off+j),&sample,2);
            }
            off+=n;
        }
        r->clip=(Clip){dest,dest,2*e->samples,e->samples,16000,16};ok=1;break;
    }
done:
    fclose(file);
    return ok;
}
#endif
static int read_wave40(const char *name,unsigned k,Cached40 *warm,Clip *clip){
    int ok=0;int64_t size=-1;
#ifdef __vita__
        int h=sceIoOpen(name,SCE_O_RDONLY,0);
        if(h>=0){size=sceIoLseek(h,0,SCE_SEEK_END);if(sceIoLseek(h,0,SCE_SEEK_SET)<0)size=-1;}
#else
        FILE *h=fopen(name,"rb");
        if(h){fseek(h,0,SEEK_END);size=ftell(h);rewind(h);}
#endif
        unsigned char *buf=warm?warm->data:voice_data[k];
        if(warm){if(size>PRE_SIZE40)size=-1;}
        else if(size>VOICE_BYTES){
            if(size<=sizeof large_voice && !__atomic_load_n(&large_owner,__ATOMIC_ACQUIRE)){
                __atomic_store_n(&large_owner,k+1,__ATOMIC_RELEASE);buf=large_voice;
            }else size=-1;
        }
        if(size>=44){
            unsigned got=0;
            while(got<(unsigned)size){
#ifdef __vita__
                int n=sceIoRead(h,buf+got,(unsigned)size-got);
#else
                int n=fread(buf+got,1,(unsigned)size-got,h);
#endif
                if(n<=0)break;
                got+=n;
            }
            ok=got==size && parse(clip,buf,got);
        }
#ifdef __vita__
        if(h>=0)sceIoClose(h);
#else
        if(h)fclose(h);
#endif
    return ok;
}
static int prefetch40(void){
    unsigned n=__atomic_load_n(&out40,__ATOMIC_RELAXED);
    if(n==__atomic_load_n(&in40,__ATOMIC_ACQUIRE))return 0;
    PreRequest40 job=pre40[n&15];
    __atomic_store_n(&out40,n+1,__ATOMIC_RELEASE);
    if(job.serial!=__atomic_load_n(&serial,__ATOMIC_ACQUIRE))return 1;
    Cached40 *c=&cache40[job.index];
    if(c->size && !strcmp(c->path,job.path))return 1;
    Clip clip;
    c->size=0;
    if(read_wave40(job.path,0,c,&clip)){
        strcpy(c->path,job.path);c->size=clip.bytes;
    }
    return 1;
}
#include "mb_voice48.inc"
/* Native _AAGameData stores attenuation codes, not the labels shown by
   OPTION. Publish both gains together; only the game thread reads guest RAM.
   A muted channel still advances its clocks, releases voices and drains I/O. */
static unsigned gains116=20u | (20u<<8);
static unsigned voiceLevel117=10; /* 10 = unity, independent of the guest SE field */
static inline int scale116(int pcm,int level){
    return level==20?pcm:pcm*level/20;
}
#include "storyse78.inc"
#if defined(__vita__) || defined(MB_SABER_VOICE_TEST)
#include "sabervoice63_audio.inc"
#endif
void mb_stage_voice60(void){
    __atomic_add_fetch(&win_generation60,1,__ATOMIC_ACQ_REL);
#if defined(__vita__) || defined(MB_VOICE48_TEST)
    if(line_winner60)mb_line48(65535);
#endif
}
static int fill_slot(unsigned k){
    PendingVoice *r=requests+k;
    if(state_of(r)!=PENDING)return 0;
#if defined(__vita__) || defined(MB_SABER_VOICE_TEST)
    if(r->saberCue63){
        if(saber_fill63(r,k))set_state(r,READY);
        else release_slot(k);
        return 1;
    }
#endif
    int ok=0;
#if defined(__vita__) || defined(MB_VOICE48_TEST)
    if(r->line48){
        if(line_fill48(r,k))set_state(r,READY);
        else release_slot(k);
        return 1;
    }
#endif
#if defined(__vita__) || defined(MB_STORY_TEST)
    if(r->story46){
        ok=!stale40(r) && story_fill46(r,k);
        fprintf(stderr,"[r65-story] voice=%s ready=%d samples=%u\n",r->name,ok,ok?r->clip.samples:0);
        if(ok)set_state(r,READY);else release_slot(k);
        return 1;
    }
#endif
#if defined(__vita__) || defined(MB_WIN_TEST)
    if(r->win){
        ok=!stale40(r) && win_fill35(r,k) && !stale40(r);
        fprintf(stderr,"[r65-win] line=%u ready=%d samples=%u\n",r->win,ok,ok?r->clip.samples:0);
        if(ok)set_state(r,READY);else release_slot(k);
        return 1;
    }
#endif
    if(!stale40(r)){
        unsigned j=bank40(r->id40);
        Cached40 *c=j<8?&cache40[j]:NULL;
        if(c && c->size && !strcmp(c->path,r->name)){
            memcpy(voice_data[k],c->data,c->size);
            ok=parse(&r->clip,voice_data[k],c->size);
            ++cache_hits40;
        }else ok=read_wave40(r->name,k,NULL,&r->clip);
    }
    if(ok)set_state(r,READY);
    else release_slot(k);
    return 1;
}
#ifdef __vita__
static int voice_reader(unsigned n,void *arg){
    for(;;){
        unsigned work=0;
        for(unsigned k=0;k<VOICE_SLOTS;k++)work+=fill_slot(k);
        work+=story_fill78();
        work+=music_fill();
        if(!work)work=prefetch40();
        if(!work){
            unsigned timeout=8000;
            if(wake40>=0)sceKernelWaitSema(wake40,1,&timeout);
            else sceKernelDelayThread(2000);
        }
    }
    return 0;
}
static int audio_io_start(void){
    static int io;
    if(!io){
        wake40=sceKernelCreateSema("mb_voice_ready",0,0,1,NULL);
        io=sceKernelCreateThread("mb_voice",voice_reader,0x10000100,0x10000,0,0,NULL);
        if(io>=0 && sceKernelStartThread(io,0,NULL)<0)io=-1;
    }
    return io>=0;
}
#endif
static int queue_slot40(const char *name,unsigned id){
    if(id && (id<400 || id>=1500))return 0;
#ifdef __vita__
    if(!audio_io_start())return 0;
#endif
    for(unsigned k=0;k<VOICE_SLOTS;k++){
        PendingVoice *r=requests+k;
        if(state_of(r)!=FREE)continue;
        r->story46=0;r->win=0;strcpy(r->name,name);r->id40=id;
        if(!id && !strcmp(name,"app0:/vs35.wav"))
            r->vs84=__atomic_add_fetch(&vsGeneration84,1,__ATOMIC_ACQ_REL);
#if defined(__vita__) || defined(MB_SABER_VOICE_TEST)
        r->saberCue63=saber_battle63(id);
#endif
        r->token40=id?__atomic_add_fetch(&versions40[id-400],1,__ATOMIC_ACQ_REL):0;
        r->serial=__atomic_load_n(&serial,__ATOMIC_ACQUIRE);
        set_state(r,PENDING);notify40();return 1;
    }
    return 0;
}
/* PC intro actions wait for an individual voice slot, not the shared
 * DirectSound proxy. The game thread owns id/token/serial until FREE.
 * Include I/O and mixer startup, and release on EOF, reset or decode failure. */
int mb_fight_voice52(unsigned id){
    if(id<400 || id>=1500)return 0;
    unsigned token=__atomic_load_n(&versions40[id-400],__ATOMIC_ACQUIRE);
    if(!token)return 0;
    unsigned generation=__atomic_load_n(&serial,__ATOMIC_ACQUIRE);
    for(unsigned k=0;k<VOICE_SLOTS;k++){
        PendingVoice *r=requests+k;
        if(state_of(r)!=FREE && r->id40==id && r->token40==token &&
           r->serial==generation)return 1;
    }
    return 0;
}
static int queue_voice(const char *name){return queue_slot40(name,0);}
static void release_voice(Voice *v){
    if(v->lease)release_slot(v->lease-1);
    v->lease=v->sound.samples=0;
}
static void begin_voice(Clip clip,unsigned lease){
    unsigned k=VOICES;
    for(unsigned j=0;j<VOICES;j++){
        if(!mix[j].sound.samples){k=j;break;}
        /* A long spoken line would otherwise be the first voice evicted
           by a burst of short effects. Only the active story owns this lease. */
        if(mix[j].lease && requests[mix[j].lease-1].story46)continue;
        if(k==VOICES || mix[j].frame>mix[k].frame)k=j;
    }
    if(k==VOICES){if(lease)release_slot(lease-1);return;}
    release_voice(mix+k);
    mix[k]=(Voice){clip,0,0,lease};
}
static int sample(const Clip *c,unsigned i){
    return c->bits==8 ? ((int)c->pcm[i]-128)*256 : (int16_t)get16(c->pcm+2*i);
}
/* Four-point interpolation for low-rate PCM clips. Endpoint sampling
   extends the clip, never a neighbour. Q8 Horner intermediates fit int32. */
static inline int voice_sample82(const Clip *c,unsigned i,unsigned frac){
    int b=sample(c,i);
    if(!frac || i+1>=c->samples)return b;
    int a=i?sample(c,i-1):b, d=sample(c,i+1),e=i+2<c->samples?sample(c,i+2):d;
    int t=(int)((frac*256u+24000u)/48000u);
    int v=((3*(b-d)+e-a)*t>>8)+2*a-5*b+4*d-e;
    v=((v*t)>>8)+d-a;
    return b+((v*t+256)>>9);
}
#include "voice117.inc"
static int render(int16_t *out){
    unsigned gains=__atomic_load_n(&gains116,__ATOMIC_RELAXED);
    int bgm=gains&255u,se=gains>>8;
    int speech=2*(int)__atomic_load_n(&voiceLevel117,__ATOMIC_RELAXED);
    unsigned t=__atomic_load_n(&tail,__ATOMIC_RELAXED);
    unsigned h=__atomic_load_n(&head,__ATOMIC_ACQUIRE);
#ifdef __vita__
    if(__atomic_load_n(&op_live37,__ATOMIC_ACQUIRE)){
        /* Movies bypass the ordinary mixer. Retire cancelled lines at
           movie entry too, so a long quote cannot hold the shared buffer. */
        for(unsigned j=0;j<VOICES;j++){
            unsigned lease=mix[j].lease;
            if(lease && stale40(requests+lease-1))release_voice(mix+j);
        }
        for(unsigned k=0;k<VOICE_SLOTS;k++)
            if(state_of(requests+k)==READY && stale40(requests+k))release_slot(k);
        unsigned r=op_read53();
        unsigned w=__atomic_load_n(&write37,__ATOMIC_ACQUIRE);
        for(unsigned i=0;i<PERIOD;i++)out[2*i]=out[2*i+1]=r==w?0:scale116(ring37[(r++)&16383],bgm);
        __atomic_store_n(&read37,r,__ATOMIC_RELEASE);
        return 1;
    }
#endif
    /* Invalidate retired fighters, and stop the old copy before starting
       the replacement, including when another I/O request finished late. */
    for(unsigned j=0;j<VOICES;j++){
        unsigned lease=mix[j].lease;
        if(lease && stale40(requests+lease-1))release_voice(mix+j);
    }
    for(unsigned k=0;k<VOICE_SLOTS;k++){
        PendingVoice *r=requests+k;
        if(state_of(r)!=READY)continue;
        if(stale40(r)){release_slot(k);continue;}
        set_state(r,PLAYING);begin_voice(r->clip,k+1);
    }
    while(t!=h){begin_voice(events[t&63u],0);++t;}
    __atomic_store_n(&tail,t,__ATOMIC_RELEASE);
    /* Scale each bus once per frame. Muted lines still retire on time. */
    int music116[PERIOD]={0},sum[PERIOD]={0},spoken117[PERIOD]={0};
    int active=music_mix(music116);
#if defined(__vita__) || defined(MB_BGM_TEST) || defined(MB_WIN_TEST)
    if(trackBus117==TRACK_SE117)bgm=se;
    if(trackBus117==TRACK_SPEECH117)bgm=speech;
#endif
#if defined(__vita__) || defined(MB_CLASSIC_TEST75)
    if(mixVS76(sum))active=1;
#endif
    for(unsigned j=0;j<VOICES;j++){
        Voice *v=mix+j;Clip *c=&v->sound;
        if(!c->samples)continue;
        active=1;
#if defined(__vita__) || defined(MB_VOICE48_TEST)
        if(v->lease && (requests[v->lease-1].line48>>16)==2 && MUSIC_LOAD(ext_pause50))continue;
#endif
        int spoken=spoken_clip117(v->lease);
        int *bus=spoken?spoken117:sum;
        for(unsigned i=0;i<PERIOD;i++){
            if(spoken){
                if(speech)bus[i]+=speech_sample117(c,v->frame,v->frac);
            }else bus[i]+=voice_sample82(c,v->frame,v->frac);
            v->frac+=c->rate;
            if(v->frac>=48000){v->frac-=48000;v->frame++;}
            if(v->frame>=c->samples){
#ifdef __vita__
                /* The mixer is one double-buffered period ahead of the DAC.
                   Keep the last two periods visible to the script wait. */
                unsigned tag=v->lease?requests[v->lease-1].story46:0;
                if(tag){
                    __atomic_store_n(&story_stamp50,sceKernelGetProcessTimeLow(),__ATOMIC_RELAXED);
                    __atomic_store_n(&story_tail50,tag,__ATOMIC_RELEASE);
                }
#endif
                release_voice(v);break;
            }
        }
    }
    for(unsigned i=0;i<PERIOD;i++){
        int fx=scale116(sum[i],se)+scale116(spoken117[i],speech);
        int v=(fx+scale116(music116[i],bgm))/2;
        out[2*i]=v>32767?32767:v< -32768?-32768:v;
#ifdef STEREO82
        v=(fx+scale116(music116[i]+side82[i],bgm))/2;
        out[2*i+1]=v>32767?32767:v< -32768?-32768:v;
#else
        out[2*i+1]=out[2*i];
#endif
    }
#if defined(__vita__) || defined(MB_STORY_SE78_TEST)
    if(story_mix78(out,se))active=1;
#endif
    return active;
}
#if defined(__vita__) || defined(MB_CLASSIC_TEST75)
/* Skip only the transition cue. mb_voice_reset would also discard
   the next fighters' newly registered samples and outstanding reads. */
void mb_vs_cancel84(void){
    mb_vs_release76();
    __atomic_add_fetch(&vsGeneration84,1,__ATOMIC_ACQ_REL);
    if(mb_extra_live50() && MUSIC_LOAD(ext_bank52)==10)music_request(0,0);
}
#endif
#ifdef __vita__
static int run_audio(SceSize argc,void *argv){
    int port=sceAudioOutOpenPort(SCE_AUDIO_OUT_PORT_TYPE_MAIN,PERIOD,48000,SCE_AUDIO_OUT_MODE_STEREO);
    if(port<0){fprintf(stderr,"[r65-audio] port fail=%08X\n",port);return 0;}
    fprintf(stderr,"[r65-audio] port open\n");
    int16_t out[2][PERIOD*2];unsigned b=0;
    int playing=0;
    for(;;){
        if(render(out[b])){
            if(sceAudioOutOutput(port,out[b])<0)break;
            b^=1;playing=1;
        }else{
            if(playing)sceAudioOutOutput(port,NULL);
            playing=0;sceKernelDelayThread(4000);
        }
    }
    sceAudioOutReleasePort(port);
    return 0;
}
#endif

#ifdef __vita__
static int audio_start(void){
        static int thread;
        if(!thread){
            thread=sceKernelCreateThread("mb_pcm",run_audio,0x10000100,0x10000,0,0,NULL);
            if(thread>=0 && sceKernelStartThread(thread,0,NULL)<0)thread=-1;
        }
    return thread>=0;
}
void mb_victory35(const unsigned char *data,unsigned n){
    int which=win_identify35(data,n);
    if(which<0 || !audio_start() || !audio_io_start())return;
    for(unsigned i=0;i<VOICE_SLOTS;i++){
        PendingVoice *r=&requests[i];
        if(state_of(r)!=FREE)continue;
        r->serial=__atomic_load_n(&serial,__ATOMIC_ACQUIRE);
        r->story46=0;r->win=which+1;r->id40=0;
        r->token40=__atomic_load_n(&win_generation60,__ATOMIC_ACQUIRE);
        set_state(r,PENDING);notify40();
        fprintf(stderr,"[r65-win] requested=%d bytes=%u\n",which+1,n);return;
    }
}
void mb_vs_audio35(void){
    unsigned mode=mb_system73();
    if(mode && audio_start() && startVS76(mode))return;
    mb_vs_release76();
    if(!vsCue75() && audio_start())queue_voice("app0:/vs35.wav");
}
int mb_music34(const char *name,unsigned loop){
    unsigned id=music_find(name);
    if(!id || !audio_start() || !audio_io_start()){music_request(0,0);return 0;}
    /* Only auto-looping battle/selector cues have PC marks. Explicit
       offsets and one-shot requests (including endings) retain their policy. */
    if(!loop && pcLoop88[id])loop=pcLoop88[id];
    music_request(id,loop);
    return 1;
}
void mb_music_stop34(void){music_request(0,0);}
#endif
/* Only replace the original sweep if it had no unhandled sound to play. */
int mb_se_events(const unsigned char *flags){
#if defined(__vita__) || defined(MB_CLASSIC_TEST75)
    unsigned mode75=mb_system73();
    if(!tried && !voice_count && !mode75)return 0;
#else
    if(!tried && !voice_count)return 0;
#endif
    if(!written)write_bank();
    int all=1;
    for(unsigned i=0;i<1500;i++)if(flags[i]==1){
        const char *path=i>=400?voice_path[i-400]:NULL;
        const Clip *sample=i<SOUND_COUNT?&clips[i]:NULL;
#if defined(__vita__) || defined(MB_CLASSIC_TEST75)
        const Clip *override=sound75(mode75,i);
        if(override)sample=override;
#endif
        if((!path || !*path) && (!sample || !sample->samples)){all=0;continue;}
#ifdef __vita__
        if(!audio_start()){all=0;continue;}
#endif
        if(path && *path){
            static unsigned queued,misses;
            if(!queue_slot40(path,i)){all=0;if(++misses<4)fprintf(stderr,"[r65-voice] queue busy id=%u\n",i);}
            else if(++queued<5)fprintf(stderr,"[r65-voice] request=%u id=%u\n",queued,i);
            continue;
        }
        unsigned h=__atomic_load_n(&head,__ATOMIC_RELAXED);
        if(h-__atomic_load_n(&tail,__ATOMIC_ACQUIRE)>=64)continue;
        events[h&63u]=*sample;
        __atomic_store_n(&head,h+1,__ATOMIC_RELEASE);
        static unsigned logs;
        if(logs++<12)fprintf(stderr,"[r65-audio] play=%u\n",i);
    }
    return all;
}


#if defined(__vita__) || defined(MB_STORY_TEST)
#include "x86rt.h"
#include "mb_psvmem.h"
void mb_sync_volume116(X86Guest *g,unsigned scene){
    /* OPTION updates these fields live at 00432271/004322B9. A load can
       also overwrite the same config in place after the initial poll. */
    (void)scene;
#if defined(__vita__) || defined(MB_VOICE117_TEST)
    extern unsigned mb_voice_level117(void);
    unsigned level=mb_voice_level117();
    if(level<=20 && level!=__atomic_load_n(&voiceLevel117,__ATOMIC_RELAXED))
        __atomic_store_n(&voiceLevel117,level,__ATOMIC_RELAXED);
#endif
    unsigned cfg=RD32(g,0x554140);
    if(!cfg || !mb_span(g,cfg,0x14c))return;
    unsigned bg=RD32(g,cfg+0x144),fx=RD32(g,cfg+0x148);
    if(bg>21 || fx>21)return;
    /* The selector maps 20..1 to 0..19 and OFF to 21. */
    unsigned gains=(bg<20?20-bg:0) | ((fx<20?20-fx:0)<<8);
    if(gains!=__atomic_load_n(&gains116,__ATOMIC_RELAXED))
        __atomic_store_n(&gains116,gains,__ATOMIC_RELAXED);
}
static unsigned story_queue46(const char *name){
    const char *base=name;
    for(const char *s=name;*s;s++)if(*s=='/' || *s=='\\')base=s+1;
    char key[32];unsigned n=0;
    for(;base[n] && base[n]!='.';n++){
        if(n>=sizeof key-1)return 0;
        unsigned c=(unsigned char)base[n];key[n]=c>='a' && c<='z'?c-32:c;
    }
    if(!n)return 0;
    key[n]=0;
#ifdef __vita__
    if(!audio_start() || !audio_io_start())return 0;
#endif
    unsigned tok=__atomic_add_fetch(&story_token46,1,__ATOMIC_ACQ_REL);
    __atomic_store_n(&story_live46,0,__ATOMIC_RELEASE);
    for(unsigned k=0;k<VOICE_SLOTS;k++){
        PendingVoice *r=requests+k;
        if(state_of(r)!=FREE)continue;
        r->win=0;r->id40=0;r->token40=0;r->story46=tok;strcpy(r->name,key);
        r->serial=__atomic_load_n(&serial,__ATOMIC_ACQUIRE);
        __atomic_store_n(&story_live46,tok,__ATOMIC_RELEASE);
        set_state(r,PENDING);notify40();return 1;
    }
    return 0;
}
/* A press while the typewriter is active must reach 004C62B1 on the
   same update. Only the current holder may consume it. Recheck the voice,
   line and script to discard requests that crossed an automatic advance. */
static struct {unsigned waiting,holder,ptr,script,token,index;} skip51;
void mb_cancel_review88(void){
    skip51.waiting=0;
    __atomic_add_fetch(&story_token46,1,__ATOMIC_ACQ_REL);
    __atomic_store_n(&story_live46,0,__ATOMIC_RELEASE);
}
int mb_story_press51(X86Guest *g,int edge){
    unsigned w=RD32(g,0x7676a0),i=RD32(g,0x768b54);
    if(i>=5 || w>=200 || w%100!=i || !RD32(g,0x76e7f0))return 0;
    unsigned rec=0x767738+i*88,n=RD32(g,rec+36),p=RD32(g,rec+84);
    if(!RD32(g,rec) || !n || n>255 || !p || !mb_span(g,p,n*2))return 0;
    if(edge){
        skip51.holder=i;skip51.ptr=p;skip51.script=RD32(g,0x76e7f0);
        skip51.token=__atomic_load_n(&story_token46,__ATOMIC_ACQUIRE);
        skip51.index=RD32(g,0x767e20);skip51.waiting=1;
        WR32(g,rec+20,n);
    }
    return 1;
}
static int story_consume51(X86Guest *g){
    if(!skip51.waiting)return 0;
    skip51.waiting=0;
    if(RD32(g,0x768b54)!=skip51.holder ||
       RD32(g,0x767738+88*skip51.holder+84)!=skip51.ptr ||
       RD32(g,0x76e7f0)!=skip51.script || RD32(g,0x767e20)!=skip51.index ||
       __atomic_load_n(&story_token46,__ATOMIC_ACQUIRE)!=skip51.token)return 0;
    /* Invalidate queued and playing copies together. The mixer notices
       stale40 and releases its own slot at the next audio period. */
    __atomic_add_fetch(&story_token46,1,__ATOMIC_ACQ_REL);
    __atomic_store_n(&story_live46,0,__ATOMIC_RELEASE);
    return 1;
}
int mb_story46(X86Guest *g,uint32_t target){
    uint32_t sp=g->r[4],site=RD32(g,sp);
    if(target==0x4de280u && site==0x4c55bdu){
        const char *path=(const char*)mb_span(g,g->r[6],128);
        if(!path || !memchr(path,0,128))return 0;
        unsigned ok=story_queue46(path);
        if(!ok)return 0;
        WR32(g,0x76e848,100);
        g->r[0]=1;
    }else if(target==0x4de260u && site==0x4c62b6u && story_consume51(g)){
        g->r[0]=0;g->r[3]=2;
    }else if(target==0x4de260u && site==0x4c62b6u && __atomic_load_n(&story_token46,__ATOMIC_ACQUIRE)){
        g->r[0]=__atomic_load_n(&story_live46,__ATOMIC_ACQUIRE)!=0;
#ifdef __vita__
        if(!g->r[0] && __atomic_load_n(&story_tail50,__ATOMIC_ACQUIRE)==
                         __atomic_load_n(&story_token46,__ATOMIC_ACQUIRE)){
            unsigned age=sceKernelGetProcessTimeLow()-__atomic_load_n(&story_stamp50,__ATOMIC_RELAXED);
            if(age<(2u*PERIOD*1000000u+47999u)/48000u)g->r[0]=1;
        }
#endif
        /* 004C62AC sets EBX=2 after 120 ticks, *before* polling the
           sound channel. 004C62E4 would close the window even though
           004DE260 returned "playing". Mask just this automatic advance.
           Do not touch the guest timer: a completed line can advance on
           the very next tick, and the explicit chapter skip stays intact. */
        if(g->r[0] && g->r[3]==2)g->r[3]=0;
    }else return 0;
    g->r[4]=sp+4;
    return 1;
}
#endif
