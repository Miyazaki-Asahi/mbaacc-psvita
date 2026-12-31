/* This file is included by se_audio.c. Resolve on the game thread and
 * pass an immutable cue number to the single I/O worker. The existing
 * mixer owns the slot, fighter token, result generation and PCM lifetime. */
#include "sabervoice63_bank.inc"
extern int mb_saber63(unsigned side);
#ifndef MB_SABER_BANK63
#ifdef __vita__
#define MB_SABER_BANK63 "app0:/sabervoice63.bin"
#else
#define MB_SABER_BANK63 "build/sabervoice63/sabervoice63.bin"
#endif
#endif
static unsigned saber_battle63(unsigned id){
    if(id<400 || id>=900)return 0;
    unsigned actor=id-400,side=actor/250;
    const unsigned char *group=saberGroups63[actor%250];
    if(!group[0] || !mb_saber63(side))return 0;
    /* Variants follow this slot's trigger count, without advancing the
       game's random state. Versions are incremented after the lookup. */
    unsigned n=__atomic_load_n(&versions40[actor],__ATOMIC_RELAXED);
    return group[1+n%group[0]];
}
static int saber_ui63(unsigned line,int result){
#ifdef __vita__
    if(!audio_start() || !audio_io_start())return 0;
#endif
    for(unsigned k=0;k<VOICE_SLOTS;k++){
        PendingVoice *r=requests+k;
        if(state_of(r)!=FREE)continue;
        r->win=result;r->id40=r->story46=r->line48=0;r->name[0]=0;
        r->saberCue63=line+1;
        r->serial=__atomic_load_n(&serial,__ATOMIC_ACQUIRE);
        r->token40=__atomic_load_n(&win_generation60,__ATOMIC_ACQUIRE);
        set_state(r,PENDING);notify40();
        return 1;
    }
    return 0;
}
int mb_saber_result_voice63(unsigned line){
    return line<11 && saber_ui63(line,1);
}
void mb_saber_select_voice63(unsigned side){
    static unsigned next[2]={0,1};
    if(side<2 && saber_ui63(11+next[side],0))next[side]=(next[side]+1)%3;
}
static int saber_fill63(PendingVoice *r,unsigned k){
    unsigned cue=r->saberCue63;
    if(!cue || cue>=sizeof saberCues63/sizeof *saberCues63 || stale40(r))return 0;
    const unsigned n=saberCues63[cue].samples,offset=saberCues63[cue].offset;
    if(!n || n>sizeof large_voice/2 || offset<16)return 0;
    FILE *f=fopen(MB_SABER_BANK63,"rb");
    if(!f)return 0;
    unsigned char header[16],*dst=voice_data[k];
    int ok=0,value=0,index=0;
    static BgmBlock block;
    unsigned h=2166136261u;
    if(fread(header,1,16,f)!=16 || memcmp(header,"SBVOICE3",8) ||
       get32(header+8)!=sizeof saberCues63/sizeof *saberCues63-1 ||
       get32(header+12)!=24000 || fseek(f,offset,SEEK_SET))goto done;
    if(n>VOICE_BYTES/2){
#ifdef __vita__
        for(unsigned i=0;i<20 && __atomic_load_n(&large_owner,__ATOMIC_ACQUIRE);i++){
            if(stale40(r))goto done;
            sceKernelDelayThread(1000);
        }
#endif
        unsigned empty=0;
        if(!__atomic_compare_exchange_n(&large_owner,&empty,k+1,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE))goto done;
        dst=large_voice;
    }
    for(unsigned pos=0;pos<n;){
        unsigned part=n-pos;
        if(part>2*sizeof block.data)part=2*sizeof block.data;
        unsigned bytes=(part+1)/2;
        if(stale40(r) || fread(block.data,1,bytes,f)!=bytes)goto done;
        h=hash_bytes(h,block.data,bytes);
        for(unsigned j=0;j<part;j++){
            int16_t sample=music_decode(&block,j,&value,&index);
            memcpy(dst+2*(pos+j),&sample,sizeof sample);
        }
        pos+=part;
    }
    if(h!=saberCues63[cue].hash || stale40(r))goto done;
    r->clip=(Clip){dst,dst,2*n,n,24000,16};
    ok=1;
done:
    fclose(f);
    return ok;
}
