/* Original Re.ACT lines, indexed by MbPage48.voice. The reader owns file I/O
 * and ADPCM decode. The mixer uses its existing slot and interpolation code.
 * The generation is private to this mode so the MBAACC script interpreter
 * cannot be made to wait for a Re.ACT line, or vice versa. */
#if defined(__vita__) || defined(MB_VOICE48_TEST)
#include "arcmeta73.inc"
static int line_fill48(PendingVoice *r,unsigned k){
    if(!r->line48 || stale40(r))return 0;
    /* Banks 1/3 hold Re.ACT/MBAC results, 2 holds EXTRA. Low word is the
       existing one-based line number. Both queues share skip / cancel. */
    unsigned result=r->line48>>16,line=r->line48&65535u;
    if(result>3 || !line)return 0;
    int mod=result==2;
    if(mod && line>=sizeof cues52/sizeof *cues52)return 0;
#ifdef __vita__
    const char *path=result==3?"ux0:data/mbaacc/audio83/arc73.bin":mod?"ux0:data/mbaacc/extra50/sounds50.bin":result?"ux0:data/mbaacc/mb48/results49.bin":"ux0:data/mbaacc/mb48/voice48.bin";
#else
    const char *path=result==3?"build/arc73.bin":mod?"build/extra50/sounds50.bin":result?"build/mb48/results49.bin":"build/mb48/voice48.bin";
#endif
    FILE *f=fopen(path,"rb");
    if(!f)return 0;
    int ok=0;
    unsigned pos,samples,rate,want=0;
    unsigned char hdr[16],row[16];
    if(mod){
        pos=cues52[line][0];samples=cues52[line][1];rate=24000;
        if(pos<8 || !samples || samples>sizeof large_voice/2 || fread(hdr,1,8,f)!=8 ||
           memcmp(hdr,"MBSND050",8) || fseek(f,pos,SEEK_SET))goto done;
    }else{
    if(fread(hdr,1,16,f)!=16 || memcmp(hdr,result==3?"MBARC073":result?"MBWIN049":"MBVOIC48",8))goto done;
    unsigned count=get32(hdr+8),size=get32(hdr+12);
    if(count>65535 || line>count || (result==3?(size!=ARC_BYTES73 || count!=ARC_VOICES73):size>60000000) ||
       fseek(f,16*line,SEEK_SET) || fread(row,1,16,f)!=16)goto done;
    pos=get32(row);samples=get32(row+4);rate=get32(row+8);want=get32(row+12);
    if(pos<16*(1+count) || pos>=size || !samples || samples>sizeof large_voice/2 ||
       (samples+1)/2>size-pos || rate<8000 || rate>48000 || fseek(f,pos,SEEK_SET))goto done;
    if(result==1 && (count!=293 || pos<16193388u))goto done;
    }
    unsigned char *dst=voice_data[k];
    if(samples>VOICE_BYTES/2){
        /* A skipped long line can still own the buffer until the mixer's
         * next 256-sample period. Never reuse its storage while playing. */
#ifdef __vita__
        for(unsigned n=0;n<20 && __atomic_load_n(&large_owner,__ATOMIC_ACQUIRE);n++){
            if(stale40(r))goto done;
            sceKernelDelayThread(1000);
        }
#endif
        unsigned empty=0;
        if(!__atomic_compare_exchange_n(&large_owner,&empty,k+1,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE))goto done;
        dst=large_voice;
    }
    static BgmBlock block;
    int value=0,index=0;
    unsigned hash=2166136261u;
    for(unsigned off=0;off<samples;){
        unsigned n=samples-off;
        if(n>24000)n=24000;
        unsigned bytes=(n+1)/2;
        if(stale40(r))goto done;
        if(mod){
            if(fread(&block,1,sizeof block,f)!=sizeof block || (unsigned)block.index>88 ||
                block.value < -32768 || block.value>32767)goto done;
            value=block.value;index=block.index;
        }else{
            if(fread(block.data,1,bytes,f)!=bytes)goto done;
            hash=hash_bytes(hash,block.data,bytes);
        }
        for(unsigned j=0;j<n;j++){
            int16_t pcm=music_decode(&block,j,&value,&index);
            memcpy(dst+2*(off+j),&pcm,2);
        }
        off+=n;
    }
    if((!mod && hash!=want) || stale40(r))goto done;
    r->clip=(Clip){dst,dst,2*samples,samples,rate,16};
    ok=1;
done:
    fclose(f);
    return ok;
}
int mb_line_live48(void){
    return __atomic_load_n(&line_live48,__ATOMIC_ACQUIRE)!=0;
}
/* Only the game thread issues lines and stage transitions. */
static unsigned line_winner60;
static void queue_line48(unsigned voice,unsigned bank){
    line_winner60=(voice<65535 && (bank==1 || bank==3));
    unsigned token=__atomic_add_fetch(&line_generation48,1,__ATOMIC_ACQ_REL);
    __atomic_store_n(&line_live48,0,__ATOMIC_RELEASE);
    if(voice>=65535)return;
#ifdef __vita__
    if(!audio_start() || !audio_io_start())return;
#endif
    for(unsigned k=0;k<VOICE_SLOTS;k++){
        PendingVoice *r=requests+k;
        if(state_of(r)!=FREE)continue;
        r->win=0;r->id40=0;r->story46=0;r->name[0]=0;
        r->line48=(bank<<16)|(voice+1);r->token40=token;
        r->serial=__atomic_load_n(&serial,__ATOMIC_ACQUIRE);
        __atomic_store_n(&line_live48,token,__ATOMIC_RELEASE);
        set_state(r,PENDING);
        notify40();
        return;
    }
}
void mb_speech52(unsigned snd){queue_line48(snd?snd-1:65535u,2);}
void mb_line48(unsigned voice){queue_line48(voice,0);}
void mb_win_line49(unsigned voice){queue_line48(voice,1);}
void mb_ac_line73(unsigned voice){queue_line48(voice,3);}
#else
void mb_win_line49(unsigned voice){(void)voice;}
int mb_line_live48(void){return 0;}
void mb_line48(unsigned voice){(void)voice;}
#endif

/* Multiple pages with the same soundtrack share the current playback
 * position. A new cue or 65535 invalidates queued packets immediately. */
void mb_bgm48(unsigned id){
#if defined(__vita__) || defined(MB_VOICE48_TEST)
    if(id>=sizeof react_tracks48/sizeof *react_tracks48 || !react_tracks48[id].total){
        music_request(0,0);
        return;
    }
    unsigned song=128u|id;
    unsigned token=MUSIC_LOAD(bg_wanted);
    if((token&255u)==song && MUSIC_LOAD(bg_done43)!=token)return;
#ifdef __vita__
    if(!audio_start() || !audio_io_start())return;
#endif
    MUSIC_PUT(bg_loop,0);
    MUSIC_PUT(bg_wanted,(++bg_sequence<<8)|song);
    notify40();
#else
    (void)id;
#endif
}
