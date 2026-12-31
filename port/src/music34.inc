/* Local PC soundtrack cache. Worker owns the stream. A generation tag
 * makes old packets harmless on scene changes, including in-flight reads.
 * The worker primes a partial ADPCM block before handing it to the mixer. */
#if defined(__vita__) || defined(MB_BGM_TEST) || defined(MB_WIN_TEST)
typedef struct {char name[32];unsigned offset,total;} BgmEntry;
typedef struct {int value,index;unsigned char data[12000];} BgmBlock;
#if (defined(__vita__) && defined(__arm__)) || defined(MB_STEREO_TEST82)
#define STEREO82
static inline int nibble75(int,int*,int*);
#include "stereo82.inc"
#endif
typedef struct {
    unsigned token,first,count,join88;
    BgmBlock block;
#ifdef STEREO82
    unsigned stereo;
    Stereo82 pair;
#endif
} BgmPacket;
static BgmPacket music[4];
static unsigned bg_in,bg_out,bg_wanted,bg_sequence,bg_loop,bg_done43;
static const BgmEntry soundtrack[]={
#include "tracks34.inc"
};
#include "loops88.inc"
/* Reserve the high bit of the track byte for the separate Re.ACT bank.
 * Never expose Re.ACT ids to the MBAACC filename lookup or loop table. */
static const BgmEntry react_tracks48[]={
#include "tracks48.inc"
#include "rolltrack52.inc"
};
_Static_assert(sizeof(soundtrack)/sizeof(*soundtrack)<128,"No overlapping track ids");
#define MUSIC_LOAD(a) __atomic_load_n(&(a),__ATOMIC_ACQUIRE)
#define MUSIC_PUT(a,v) __atomic_store_n(&(a),(v),__ATOMIC_RELEASE)
static unsigned music_find(const char *name){
    char stem[32];unsigned i=0;
    for(;i<31 && name[i] && name[i]!='.';i++){
        unsigned c=(unsigned char)name[i];stem[i]=(c>='a' && c<='z')?c-32:c;
    }
    stem[i]=0;
    for(unsigned j=0;j<sizeof(soundtrack)/sizeof(*soundtrack);j++)
        if(!strcmp(soundtrack[j].name,stem))return j+1;
    return 0;
}
/* The PC checks whether the existing stream is still live before a new
 * round. A temporarily empty ring is not EOF. Conversely a non-looping
 * file remains live until the mixer has consumed its final queued block. */
int mb_music_live43(const char *name){
    unsigned token=MUSIC_LOAD(bg_wanted);
    if(!token || !name || (token&255u)!=music_find(name))return 0;
    return MUSIC_LOAD(bg_done43)!=token || MUSIC_LOAD(bg_in)!=MUSIC_LOAD(bg_out);
}
static void music_request(unsigned id,unsigned loop){
    if(!id || id>sizeof(soundtrack)/sizeof(*soundtrack)){MUSIC_PUT(bg_wanted,0);return;}
    MUSIC_PUT(bg_loop,loop);
    MUSIC_PUT(bg_wanted,(++bg_sequence<<8)|id);
}
/* Additional modal tracks use the existing mixer ring and its audio clock.
   Track 255 is outside both the PC range and the Re.ACT table. */
static unsigned ext_adr50,ext_count50,ext_read50,ext_pause50,ext_bank52,ext_first55;
static void music_range55(unsigned offset,unsigned count,unsigned loop,unsigned bank,unsigned first){
    MUSIC_PUT(bg_wanted,0);MUSIC_PUT(ext_pause50,0);MUSIC_PUT(ext_read50,0);
    if(bank>10 || first>=count || count>24000u*3600 || offset<8 || offset>512u*1024*1024)return;
#ifdef __vita__
    if(!audio_start() || !audio_io_start())return;
#endif
    MUSIC_PUT(ext_first55,first);MUSIC_PUT(ext_read50,first);
    MUSIC_PUT(ext_adr50,offset);MUSIC_PUT(ext_count50,count);MUSIC_PUT(bg_loop,loop);
    MUSIC_PUT(ext_bank52,bank);
    MUSIC_PUT(bg_wanted,(++bg_sequence<<8)|255u);
#ifdef __vita__
    notify40();
#endif
}
void mb_track52(unsigned offset,unsigned count,unsigned loop,unsigned bank){
    music_range55(offset,count,loop,bank,0);
}
/* [first,end) are absolute 24 kHz sample positions in one original track.
 * A page request retires any queued samples from a skipped line. */
void mb_drama_slice55(unsigned offset,unsigned first,unsigned end){
    music_range55(offset,end,~0u,2,first);
}
#ifdef __vita__
#define MB_WIN_PATH59 "app0:/mbwin59.bin"
#define MB_REACT_PATH59 "ux0:data/mbaacc/mb48/music48.bin"
#else
#ifndef MB_WIN_PATH59
#define MB_WIN_PATH59 "build/mbwin59.bin"
#endif
#ifndef MB_REACT_PATH59
#define MB_REACT_PATH59 "build/mb48/music48.bin"
#endif
#endif
#if defined(__vita__) || defined(MB_RESULT_TEST59)
/* MB.EXE 0040F56E requests 98.MP3 from data00.p. Re.ACT's 10.p
 * shadows that file with another recording. Keep both independently
 * addressable, without changing the Re.ACT script music table. */
enum {winOffset59=32,winSamples59=931004};
static int original_bank59(FILE *f){
    unsigned meta[8];
    unsigned end=winOffset59+((winSamples59+23999)/24000)*sizeof(BgmBlock);
    return f && fread(meta,sizeof meta,1,f)==1 && !memcmp(meta,"MBWIN059",8) &&
        meta[2]==98 && meta[3]==winOffset59 && meta[4]==winSamples59 && meta[5]==24000 &&
        meta[6]==sizeof(BgmBlock) && meta[7]==end && !fseek(f,0,SEEK_END) && ftell(f)==(long)end;
}
static int result_bank59(FILE *f){
    const BgmEntry *track=&react_tracks48[98];
    unsigned char magic[8];
    unsigned count,entry[3];
    unsigned end=track->offset+((track->total+23999)/24000)*sizeof(BgmBlock);
    return f && fread(magic,1,8,f)==8 && !memcmp(magic,"MBMUS048",8) &&
        fread(&count,4,1,f)==1 && count>=13 && !fseek(f,12+12*12,SEEK_SET) &&
        fread(entry,sizeof entry,1,f)==1 && entry[0]==98 && entry[1]==track->offset &&
        entry[2]==track->total && !fseek(f,0,SEEK_END) && ftell(f)>=(long)end;
}
extern int mb_system73(void);
int mb_result_song59(unsigned id,unsigned scene,unsigned site){
    extern int mb_react_match59(void);
    extern void mb_bgm48(unsigned);
    if(id!=98 || scene!=5 || site!=0x483c4eu)return 0;
#if defined(__vita__) || defined(MB_CLASSIC_TEST75)
    /* 10.p/98 is the Re.ACT cue heard in the source movie. data00.p/98
       belongs to the earlier MB. Keep it as a recovery stream only. */
    if(mb_system73()!=1)return 0;
    static int preferred75;
    if(!preferred75){
        FILE *f=fopen(MB_REACT_PATH59,"rb");
        preferred75=result_bank59(f)?1:-1;
        if(f)fclose(f);
    }
    if(preferred75>0){
        mb_bgm48(98);
        return (MUSIC_LOAD(bg_wanted)&255u)==(128u|98u);
    }
#else
    if(!mb_react_match59())return 0;
#endif
    static int original,react;
    if(!original){
        FILE *f=fopen(MB_WIN_PATH59,"rb");
        original=original_bank59(f)?1:-1;
        if(f)fclose(f);
    }
    if(original>0){
        music_range55(winOffset59,winSamples59,0,6,0);
        return (MUSIC_LOAD(bg_wanted)&255u)==255u && MUSIC_LOAD(ext_bank52)==6;
    }
    /* Keep the older MB bank as a fallback. A missing or truncated bank
       returns control to the existing PC music path without queuing it. */
    if(!react){
        FILE *f=fopen(MB_REACT_PATH59,"rb");
        react=result_bank59(f)?1:-1;
        if(f)fclose(f);
    }
    if(react<0)return 0;
    mb_bgm48(98);
    return (MUSIC_LOAD(bg_wanted)&255u)==(128u|98u);
}
#endif
#if defined(__vita__) || defined(VERB_BGM_TEST53)
#include "stage_tracks53.inc"
#if defined(__vita__) || defined(MB_ARC_TEST73)
#include "arctracks73.inc"
#endif
int mb_extra_live50(void);
/* Match both MOD identifiers for the Ver.B BG28 track. An unrelated
 * voice or movie using the same ring is never a live battle track. */
int mb_ver_song53(unsigned id,int play){
    extern int mb_ver_b50(void);
#if defined(__vita__) || defined(MB_CLASSIC_TEST75)
    extern unsigned mb_scene75(void),mb_select_song75(unsigned *);
    unsigned mode75=mb_system73();
    if(mode75==1 && id==99){
        unsigned count,off=mb_select_song75(&count);
        if(mb_extra_live50() && MUSIC_LOAD(ext_bank52)==5 && MUSIC_LOAD(ext_adr50)==off)return 1;
        if(play){
            if(count==1567347u)mb_track52(off,seam88[0][0],seam88[0][1],5);
            else mb_track52(off,count,0,5);
        }
        return mb_extra_live50() && MUSIC_LOAD(ext_bank52)==5 && MUSIC_LOAD(ext_adr50)==off;
    }
#endif
#if defined(__vita__) || defined(MB_ARC_TEST73)
    /* A missing AACC stage can be represented by a substitute map. Use
       the original ladder record for the song, before commit50 remaps it. */
    unsigned local113=0;
#if defined(__arm__) && defined(__vita__) && defined(MB_VITA)
    extern unsigned mb_classic_cue113(unsigned);
    local113=mb_classic_cue113(id);
#endif
    if(local113 || (id>0 && id<60) || id==69){
        extern unsigned mb_arc_stage73(void);
        unsigned stage=local113?local113:mb_arc_stage73(),no=stage&255,which=stage>>8;
#if defined(__vita__) || defined(MB_CLASSIC_TEST75)
        if(!which && mode75 && mb_scene75()==1){which=mode75;no=id==69?28:id;}
#endif
        /* The original story sends 85, 88 and 91 to BT as well as
           standard stage IDs. Those samples live in the reader bank. */
        if(which==1 && (no==85 || no==88 || no==91)){
            const BgmEntry *song=react_tracks48+no;
            const unsigned *join=seam88[no==85?22:no==88?23:24];
            if(play)mb_track52(song->offset,join[0],join[1],1);
            return mb_extra_live50() && MUSIC_LOAD(ext_bank52)==1 &&
                   MUSIC_LOAD(ext_adr50)==song->offset;
        }
        if(which && which<=2 && no<34){
            const unsigned *cue=arcTracks73[which-1][no];
            if(cue[1]){
                /* Re.ACT discs fade after repeated phrases. The Ver.B
                   bank already carries original PC loop positions. */
                const unsigned *join=which==1 && no>=1 && no<=21?seam88[no]:cue+1;
                if(play)mb_track52(cue[0],join[0],join[1],9);
                return mb_extra_live50() && MUSIC_LOAD(ext_bank52)==9 &&
                       MUSIC_LOAD(ext_adr50)==cue[0];
            }
        }
    }
#endif
    if(id!=28 && id!=69 && id!=33 && id!=98 && id!=99)return 0;
#if defined(__vita__) || defined(MB_CLASSIC_TEST75)
    if(mode75!=2)return 0;
#else
    if(!mb_ver_b50())return 0;
#endif
    const unsigned *q=verbMusic53[id==98?2:id==99?3:id==33];
    /* A selector re-entry may reissue BGM 99 while switching between
       character, style and colour. Never rewind a live selection track.
       Use the authored loop point after the initial play. */
    if(id==99 && mb_extra_live50() && MUSIC_LOAD(ext_bank52)==3 &&
       MUSIC_LOAD(ext_adr50)==q[0])return 1;
    if(play)mb_track52(q[0],q[1],q[2],3);
    return mb_extra_live50() && MUSIC_LOAD(ext_bank52)==3 && MUSIC_LOAD(ext_adr50)==q[0];
}
#endif
void mb_extra_sound50(unsigned offset,unsigned count){mb_track52(offset,count,~0u,2);}
unsigned mb_extra_clock50(void){return MUSIC_LOAD(ext_read50)/24u;}
int mb_extra_live50(void){
    unsigned t=MUSIC_LOAD(bg_wanted);
    return (t&255)==255 && (MUSIC_LOAD(bg_done43)!=t || MUSIC_LOAD(bg_in)!=MUSIC_LOAD(bg_out));
}
void mb_extra_pause50(unsigned pause){MUSIC_PUT(ext_pause50,pause);}
/* R81 select56 ADPCM resides in the unchanged 94-block suffix. Resolve
 * the displacement once, including after a failed descriptor is reopened. */
static int bankMusic81(long bytes,unsigned *shift){
    if(bytes<1128752L || bytes>28974936L)return 0;
    *shift=28974936u-(unsigned)bytes;
    return 1;
}
/* Extra52 stores 313 original ADPCM blocks immediately after the image
   prefix. Audio uses a separate descriptor and never touches UI handles. */
static int extraMusic83(long bytes,unsigned *shift){
    if(bytes<3758504L || bytes>12718796L)return 0;
    *shift=12718796u-(unsigned)bytes;
    return 1;
}
static int music_read(unsigned pos,BgmBlock *b,unsigned react){
    static unsigned shift81,shift83;
    if(react==3 && (pos<8960292u || pos>12718796u-sizeof(*b)))return 0;
    if(react==5 && (pos<27846184u || pos>28974936u-sizeof(*b)))return 0;
    if(react>10)return 0;
#ifdef __vita__
    static int sources[11]={-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1};
    int fd=sources[react];
    if(fd<0){
        const char *path=react==10?"app0:/sound75.bin":react==9?"ux0:data/mbaacc/audio83/arc73.bin":react==8?"app0:/mbarc64.bin":react==7?"app0:/menu60.bin":react==6?MB_WIN_PATH59:react==5?"app0:/select56.bin":react==4?"app0:/mbend52.bin":react==3?"app0:/extra52.bin":react==2?"ux0:data/mbaacc/extra50/sounds50.bin":react?MB_REACT_PATH59:"ux0:data/mbaacc/audio83/bgm34.bin";
        sources[react]=fd=sceIoOpen(path,SCE_O_RDONLY,0);
        if(fd>=0 && react==5 && !bankMusic81(sceIoLseek32(fd,0,SEEK_END),&shift81))goto failed;
        if(fd>=0 && react==3 && !extraMusic83(sceIoLseek32(fd,0,SEEK_END),&shift83))goto failed;
    }
    if(fd<0)return 0;
    if(react==5)pos-=shift81;
    if(react==3)pos-=shift83;
    if(sceIoLseek32(fd,pos,SCE_SEEK_SET)!=(int)pos)goto failed;
    unsigned got=0;
    while(got<sizeof(*b)){
        int n=sceIoRead(fd,(char*)b+got,sizeof(*b)-got);
        if(n<=0)goto failed;
        got+=n;
    }
    return 1;
failed:
    sceIoClose(fd);sources[react]=-1;return 0;
#else
    static FILE *sources[11];
    FILE *f=sources[react];
    int newly81=f==NULL;
    if(!f)sources[react]=f=fopen(react==10?"build/sound75.bin":react==9?"build/arc73.bin":react==8?"build/mbarc64.bin":react==7?"build/menu60.bin":react==6?MB_WIN_PATH59:react==5?"build/select56.bin":react==4?"build/mbend52.bin":react==3?"build/extra52.bin":react==2?"build/extra50/sounds50.bin":react?MB_REACT_PATH59:"build/bgm34.bin","rb");
    if(react==3 && f){
        if(newly81 && (fseek(f,0,SEEK_END) || !extraMusic83(ftell(f),&shift83))){
            fclose(f);sources[react]=NULL;return 0;
        }
        pos-=shift83;
    }
    if(react==5 && f){
        if(newly81 && (fseek(f,0,SEEK_END) || !bankMusic81(ftell(f),&shift81))){
            fclose(f);sources[react]=NULL;return 0;
        }
        pos-=shift81;
    }
    return f && !fseek(f,pos,SEEK_SET) && fread(b,sizeof(*b),1,f)==1;
#endif
}
/* Menu songs share the existing reader and output port. Keep two seconds
 * parked on pause, including the partially consumed ADPCM block and its
 * predictor. Starting another soundtrack can never overwrite that cursor. */
typedef struct {
    const char *label;
    unsigned bank,offset,total;
} MenuSong60;
static const MenuSong60 menuSongs60[]={
#include "menutracks60.inc"
};
_Static_assert(sizeof menuSongs60/sizeof *menuSongs60<=256,"menu index width");
_Static_assert(sizeof react_tracks48/sizeof *react_tracks48<=126,"menu id reserved");
enum { menuID60=254 };
static BgmPacket menuPackets60[2];
static unsigned menuIn60,menuOut60;
int mb_menu_count60(void){return (int)(sizeof menuSongs60/sizeof *menuSongs60);}
const char *mb_menu_label60(int index){
    if((unsigned)index>=(unsigned)mb_menu_count60())index=0;
    return menuSongs60[index].label;
}
/* Only the UI thread changes the current selection. External music requests
 * can preempt the stream at any time, including before the menu's exit hook. */
void mb_menu_sync60(int active,int index){
    static unsigned held,serial;
    unsigned now=MUSIC_LOAD(bg_wanted);
    /* 0 pauses the current stream for OPTION / EXTRA. Leaving for a game,
       title or network discards its identity, even when the guest has
       already requested a different song. The mixer owns the cursors. */
    if(active<=0){
        if(active<0)held=0;
        if((now&255u)==menuID60)MUSIC_PUT(bg_wanted,0);
        return;
    }
    if(index<=0 || index>=mb_menu_count60()){
        held=0;
        if(now)MUSIC_PUT(bg_wanted,0);
        return;
    }
    if(((held>>8)&255u)!=(unsigned)index)
        held=(++serial<<16)|((unsigned)index<<8)|menuID60;
    if(now==held)return;
#ifdef __vita__
    if(!audio_start() || !audio_io_start())return;
#endif
    MUSIC_PUT(bg_wanted,held);
#ifdef __vita__
    notify40();
#endif
}
static int menu_fill60(unsigned token){
    static unsigned tag,pos;
#ifdef __vita__
    static unsigned faultAt,wait;
#endif
    unsigned id=(token>>8)&255u,w=MUSIC_LOAD(menuIn60);
    if(!id || id>=(unsigned)mb_menu_count60() || w-MUSIC_LOAD(menuOut60)>=2)return 0;
    const MenuSong60 *s=menuSongs60+id;
    if(tag!=token){
        tag=token;pos=0;
#ifdef __vita__
        wait=0;
#endif
    }
#ifdef __vita__
    /* Resume can invalidate a file descriptor. music_read retires it on
       failure. Retry the same sample block without spinning or muting
       an unchanged selection permanently after a single failed read. */
    if(wait && (unsigned)(sceKernelGetProcessTimeLow()-faultAt)<wait)return 0;
#endif
    BgmPacket *p=menuPackets60+(w&1);
#ifdef STEREO82
    p->stereo=!s->bank && stream82(&p->pair,s->offset+(pos/24000)*sizeof(BgmBlock),
                                    0,s->total-pos<24000?s->total-pos:24000);
    if(!p->stereo)
#endif
    if(!music_read(s->offset+(pos/24000)*sizeof(BgmBlock),&p->block,s->bank) ||
        (unsigned)p->block.index>88 || p->block.value>32767 || p->block.value< -32768){
#ifdef __vita__
        if(!wait)fprintf(stderr,"[menu60] track %u read failed at %u, retrying\n",id,pos);
        faultAt=sceKernelGetProcessTimeLow();
        wait=!wait?125000u:wait<4000000u?wait*2u:4000000u;
#endif
        return 0;
    }
#ifdef __vita__
    wait=0;
#endif
    p->token=token;p->first=0;
    p->count=s->total-pos<24000?s->total-pos:24000;
    if(MUSIC_LOAD(bg_wanted)!=token)return 0;
    pos+=p->count;
    if(pos==s->total)pos=0; /* Always include the intro and trim block padding. */
    MUSIC_PUT(menuIn60,w+1);
    return 1;
}
static int music_decode(const BgmBlock *,unsigned,int *,int *);
static int music_fill(void){
    static unsigned current,pos,loop;
    unsigned token=MUSIC_LOAD(bg_wanted),w=MUSIC_LOAD(bg_in);
    if((token&255u)==menuID60)return menu_fill60(token);
    if(!token || w-MUSIC_LOAD(bg_out)>=4)return 0;
    unsigned react=(token>>7)&1u,track=token&127u,first=0;
    BgmEntry ext={"EXTRA",0,0};
    if((token&255)==255){
        react=MUSIC_LOAD(ext_bank52);ext.offset=MUSIC_LOAD(ext_adr50);ext.total=MUSIC_LOAD(ext_count50);
        first=MUSIC_LOAD(ext_first55);
        if(token!=MUSIC_LOAD(bg_wanted))return 0;
    }else if(react ? track>=sizeof(react_tracks48)/sizeof(*react_tracks48) :
             (!track || track>sizeof(soundtrack)/sizeof(*soundtrack)))return 0;
    /* Library requests can address all banks, including 0/1. Only the
       normal stream IDs index the two tables. */
    int range=(token&255u)==255u;
    const BgmEntry *e=range?&ext:react?&react_tracks48[track]:&soundtrack[track-1];
    /* 44966F uses 96.MP3 once for the original STORY credits. Keep the
       immutable cue in app0, separate from the existing R48 music bank. */
    if(!range && react==1 && track==96)react=4;
    if(current!=token){loop=!range && react==4?~0u:MUSIC_LOAD(bg_loop);current=token;pos=first;}
    unsigned wrapped88=pos>=e->total;
    if(wrapped88){
        if(loop>=e->total){
            if(MUSIC_LOAD(bg_done43)!=token)MUSIC_PUT(bg_done43,token);
            return 0;
        }
        pos=loop;
    }
    BgmPacket *p=&music[w&3];
    p->token=token;p->first=pos%24000;
    /* Only the first packet of a genuine music loop can bridge a seam.
       Pauses, newly queued voices and explicit seeks start unmodified. */
    p->join88=wrapped88 && (range?(react==9 || (react==5 && loop) ||
        (react==1 && loop) || (react==3 && loop && ext.offset!=12250484u)):
        (!react && (track==74 || (track>=2 && track<=52))));
    p->count=e->total-pos<24000-p->first?e->total-pos:24000-p->first;
#ifdef STEREO82
    p->stereo=!react && stream82(&p->pair,e->offset+(pos/24000)*sizeof(BgmBlock),p->first,p->count);
    if(!p->stereo)
#endif
    {
        if(!music_read(e->offset+(pos/24000)*sizeof(BgmBlock),&p->block,react) ||
            (unsigned)p->block.index>88 || p->block.value>32767 || p->block.value< -32768){
            fprintf(stderr,"[r65-music] bad packet %s %u\n",e->name,pos);
            pos=loop=~0u;MUSIC_PUT(bg_done43,token);return 0;
        }
        /* Restore the predictor on the file worker rather than spend as
         * many as 23999 decode iterations in the 5.33 ms mixer callback. */
        for(unsigned i=0;i<p->first;i++)
            music_decode(&p->block,i,&p->block.value,&p->block.index);
    }
    if(token!=MUSIC_LOAD(bg_wanted))return 0;
    pos+=p->count;
    MUSIC_PUT(bg_in,w+1);
    return 1;
}
int mb_roll_live52(void){
    unsigned t=MUSIC_LOAD(bg_wanted);
    return (t&255)==(128u|96u) && (MUSIC_LOAD(bg_done43)!=t || MUSIC_LOAD(bg_in)!=MUSIC_LOAD(bg_out));
}
static inline int nibble75(int q,int *value,int *index){
    static const unsigned short step_table[]={
        7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,
        60,66,73,80,88,97,107,118,130,143,157,173,190,209,230,253,279,307,
        337,371,408,449,494,544,598,658,724,796,876,963,1060,1166,1282,1411,
        1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,
        5358,5894,6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,
        16818,18500,20350,22385,24623,27086,29794,32767};
    static const signed char delta[]={-1,-1,-1,-1,2,4,6,8};
    int step=step_table[*index];
    int diff=(step>>3)+((q&4)?step:0)+((q&2)?step>>1:0)+((q&1)?step>>2:0);
    int s=*value+((q&8)?-diff:diff),k=*index+delta[q&7];
    *index=k<0?0:k>88?88:k;
    return *value=s< -32768?-32768:s>32767?32767:s;
}
static int music_decode(const BgmBlock *b,unsigned i,int *value,int *index){
    return nibble75((b->data[i/2]>>((i&1)?0:4))&15,value,index);
}
static unsigned storyFade78;
void mb_fade78(unsigned tick){
    static const uint16_t gain[91]={32768,31454,30192,28981,27819,26703,25632,24604,23617,22670,21761,20888,20050,19246,18474,17733,17022,16339,15684,15055,14451,13871,13315,12781,12268,11776,11304,10851,10415,9998,9597,9212,8842,8488,8147,7820,7507,7206,6917,6639,6373,6117,5872,5636,5410,5193,4985,4785,4593,4409,4232,4062,3899,3743,3593,3449,3311,3178,3050,2928,2810,2698,2590,2486,2386,2290,2198,2110,2026,1944,1866,1792,1720,1651,1585,1521,1460,1401,1345,1291,1239,1190,1142,1096,1052,1010,970,931,893,857,823};
    MUSIC_PUT(storyFade78,32768-gain[tick<90?tick:90]);
}
/* EXTRA bank 2 contains spoken tracks before the Heroine12 cues, then
   game effects and looping themes. Classify the track with the same
   token used to dequeue it, so a seek cannot apply the next bus early. */
#include "extra_voice52.inc"
enum { FIRST_HERO117=22, FIRST_LINE117=91 };
enum { TRACK_BGM117, TRACK_SE117, TRACK_SPEECH117 };
static unsigned trackBus117; /* mixer-owned, describes only this period */
static int music_mix(int *sum){
#ifdef STEREO82
    memset(side82,0,sizeof(side82));
    static int right82[2],step82[2];
#endif
    typedef struct {unsigned at;int value,index;} MusicState60;
    /* Preserve the last decoded pair across a period boundary. The mixer
       owns both tails. Stereo and mono fallback can alternate per block. */
    static int tailL88;
    static unsigned seamToken88,age88=64;
#ifdef STEREO82
    static int tailR88,lastR88;
#endif
    static MusicState60 state[2];
    unsigned token=MUSIC_LOAD(bg_wanted),i=0;
    int menu=(token&255u)==menuID60;
    BgmPacket *packets=menu?menuPackets60:music;
    unsigned *in=menu?&menuIn60:&bg_in,*out=menu?&menuOut60:&bg_out;
    unsigned r=MUSIC_LOAD(*out),mask=menu?1:3;
    MusicState60 *current=state+menu;
    unsigned at=current->at;
    int value=current->value,index=current->index;
    static unsigned prevToken117;
    static int prev117;
    unsigned clock=0;
    trackBus117=TRACK_BGM117;
    if((token&255)==255){
        if(MUSIC_LOAD(ext_pause50))return 0;
        unsigned bank=MUSIC_LOAD(ext_bank52);
        if(bank==10)trackBus117=TRACK_SE117;
        if(bank==2 && MUSIC_LOAD(bg_loop)==~0u)
            trackBus117=MUSIC_LOAD(ext_adr50)<cues52[FIRST_HERO117][0]?TRACK_SPEECH117:TRACK_SE117;
        clock=MUSIC_LOAD(ext_read50);
    }
    while(i<PERIOD && r!=MUSIC_LOAD(*in)){
        BgmPacket *p=&packets[r&mask];
        if(token!=MUSIC_LOAD(bg_wanted))break;
        if(token && token==p->token){
            unsigned begin88=i;
            if(!at){
                if(p->join88){
                    tailL88=value;seamToken88=token;age88=0;
#ifdef STEREO82
                    tailR88=lastR88;
#endif
                }
#ifdef STEREO82
                if(p->stereo){
                    value=p->pair.lv;index=p->pair.li;
                    right82[menu]=p->pair.rv;step82[menu]=p->pair.ri;
                }else
#endif
                {value=p->block.value;index=p->block.index;}
                at=p->first;
            }
#ifdef STEREO82
            if(p->stereo){
                int rv=right82[menu],ri=step82[menu];
                unsigned frame=2*at;
                while(i<PERIOD && frame<2*(p->first+p->count)){
                    int l=sample82(p->pair.left,frame,&value,&index);
                    int rch=sample82(p->pair.right,frame,&rv,&ri);
                    /* Add voices and effects to both channels before clipping. */
                    sum[i]+=l;side82[i++]=rch-l;++frame;
                }
                at=frame>>1;right82[menu]=rv;step82[menu]=ri;
            }else
#endif
            if(trackBus117==TRACK_SPEECH117){
                /* A 24 kHz radio line keeps its original sample clock.
                   Interpolate the half-step across blocks, but never
                   borrow a sample from the other side of a seek. */
                while(i<PERIOD && at<p->first+p->count){
                    int pcm=music_decode(&p->block,at++,&value,&index);
                    sum[i++]+=prevToken117==token?(prev117+pcm)/2:pcm;
                    sum[i++]+=pcm;prev117=pcm;prevToken117=token;
                }
            }else while(i<PERIOD && at<p->first+p->count){
                int pcm=music_decode(&p->block,at++,&value,&index);
                sum[i++]+=pcm;sum[i++]+=pcm;
            }
            /* 64 sample pairs (2.67 ms). Interpolate separately in L/R
               after decoding, never modify the ADPCM predictor. Begin at
               the preceding sample, then restore original PCM exactly.
               Normally just the packet-end comparison is executed. */
            if(age88<64 && seamToken88==token){
                for(unsigned j=begin88;j<i && age88<64;j+=2,age88++){
                    int a=(int)age88;
                    for(unsigned k=j;k<j+2;k++){
                        int l=sum[k];
                        int left=(l*a+tailL88*(64-a))>>6;
#ifdef STEREO82
                        int right=((l+side82[k])*a+tailR88*(64-a))>>6;
                        side82[k]=right-left;
#endif
                        sum[k]=left;
                    }
                }
            }
            if(at<p->first+p->count)break;
#ifdef STEREO82
            if(!menu)lastR88=p->stereo?right82[menu]:value;
#endif
        }
        at=0;MUSIC_PUT(*out,++r);
    }
    unsigned fade=MUSIC_LOAD(storyFade78);
    if(fade && (token&128) && (token&255)!=255){
        /* music_mix runs first on the cleared period, before SE and voice. */
        for(unsigned j=0;j<i;j++)sum[j]=(sum[j]*(int)(32768-fade))>>15;
    }
    *current=(MusicState60){at,value,index};
    if(i && (token&255)==255 && token==MUSIC_LOAD(bg_wanted))
        __atomic_compare_exchange_n(&ext_read50,&clock,clock+i/2,0,__ATOMIC_RELEASE,__ATOMIC_RELAXED);
    return i!=0;
}
#else
static int music_mix(int *sum){return 0;}
#endif

