/* Local stage roster. See the read and cleanup loops at 004B4A80 and
 * 004B4A50 and the two original exclusion lists in 00488760. */
#include "x86rt.h"
#include "mb_psvmem.h"
#include "pal.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern const char *g_ext_root;
extern uint32_t hle_heap_alloc_noreuse(uint32_t);
enum { STAGE_COUNT=100, TABLE=0x74fc08, CURRENT=0x74fd98 };
typedef struct {
    char stem[32];
    uint32_t info,selectable,giant;
    float brightness;
} Stage;
_Static_assert(sizeof(Stage)==48,"PC stage ABI");
static Stage entries[STAGE_COUNT];
static uint32_t pool;
static unsigned stage_count;
#if (defined(__vita__) && defined(__arm__)) || defined(MB_CLASSIC113_TEST)
#include "classic113.inc"
#else
enum { N113=0 };
#endif

extern void mb_measure40(const char *,int);
static void cpu_hex44(char *p,unsigned n,unsigned val){
    while(n){p[--n]="0123456789ABCDEF"[val&15u];val>>=4;}
}
/* Saber uses RIES's state machine but has no CPF. 00451D7E addresses
 * plan[100][43] after a 188-byte header. Only type 16's +6 operand is
 * a command ID (00451EC2). The shared RIES and RIES_1 plans use 112/113
 * for 236B/A. Saber's 236B/A are 36/37 in every style, including Half
 * where the old IDs would select unrelated 63214 commands. Adapt the
 * loaded copy once, before both the command check and execution. */
static void saber_profile115(unsigned char *buf,unsigned size){
    for(unsigned i=188; i+44<=size; i+=44){
        if(buf[i]!=16 || buf[i+7])continue;
        if(buf[i+6]==112)buf[i+6]=36;
        else if(buf[i+6]==113)buf[i+6]=37;
    }
}
/* 4509D0 reads min(size, 0x2e3cc) into one profile. Only the two
 * offline 450B40 requests are redirected. 450C11 still chooses whether
 * to retry the unsuffixed file. Never serve an optional-file dummy. */
int mb_profile33(X86Guest *g){
    const unsigned stride=0x2e3cc,side=g->r[1],sp=g->r[4];
    if(side>=4 || !mb_span(g,sp,8))return 0;
    unsigned addr=RD32(g,sp+4),n=0;
    char file[64],path[384];
    for(unsigned i=0;;i++){
        if(i>=260 || !mb_span(g,addr+i,1))return 0;
        unsigned c=RD8(g,addr+i);
        if(c==0)break;
        if(c=='/' || c=='\\'){n=0;continue;}
        if(n+1>=sizeof file || c<32 || c>=127)return 0;
        file[n++]=(c>='a' && c<='z')?c-32:c;
    }
    file[n]=0;
    if(n<5 || strcmp(file+n-4,".CPF"))return 0;
    for(unsigned i=0;i<n-4;i++){
        unsigned c=file[i];
        if(c!='_' && c!='-' && !(c>='A' && c<='Z') && !(c>='0' && c<='9'))return 0;
    }
    unsigned char *buf=mb_span(g,0x564f18+stride*side,stride);
    unsigned char *state=mb_span(g,0x564b98+0xe0*side,0xe0);
    if(!buf || !state || !g_ext_root || !*g_ext_root)return 0;
    const char *source=file;
    if(!strcmp(file,"SABER_1.CPF"))source="RIES_1.CPF";
    else if(!strcmp(file,"SABER.CPF") || !strcmp(file,"SABER_0.CPF") ||
            !strcmp(file,"SABER_2.CPF") || !strcmp(file,"SABER_9.CPF"))
        source="RIES.CPF";
    int count=snprintf(path,sizeof path,"%s/0002/%s",g_ext_root,source);
    if(count<=0 || count>=(int)sizeof path)return 0;
    /* The CPU loader bypasses CreateFileA. On the original unsuffixed
     * retry use the same G666 profile already supplied by the Ver.B data. */
    const char *profile=path;
#if defined(__vita__) && defined(__arm__)
    if(!strcmp(file,"G_CHAOS.CPF")){
        extern const char *mb_rare_file50(const char *);
        const char *rare=mb_rare_file50(file);
        if(rare)profile=rare;
    }
#endif
    pal_file *f=pal_open(profile,"rb");
    int64_t len=f?pal_size(f):0;
    /* PC 00450A14 clears this slot, then 00450AA7 clamps the file to
       its capacity. A positive short read on Vita is not EOF. Never let
       the next style inherit rows from the previous match. */
    unsigned need=len<=0?0:len>=stride?stride:(unsigned)len;
    unsigned got=0;
    while(got<need){
        unsigned left=need-got;
        size_t chunk=pal_read(buf+got,left,f);
        if(!chunk || chunk>left)break;
        got+=(unsigned)chunk;
    }
    if(got<stride)memset(buf+got,0,stride-got);
    int ok=need>=4 && got==need && RD32(g,0x564f18+stride*side)<=100;
    if(f)pal_close(f);
    if(ok && source!=file)saber_profile115(buf,got);
    if(ok)memset(state,0,0xe0);
    else memset(buf,0,stride);
    static unsigned lines;
    if(lines++<64){
        char line[128]="[r65-cpu] side=0 ok=0 read=00000 file=";
        unsigned start=sizeof("[r65-cpu] side=0 ok=0 read=00000 file=")-1;
        line[15]=(char)('0'+side);line[20]=(char)('0'+ok);
        cpu_hex44(line+27,5,got);
        memcpy(line+start,file,n);line[start+n]='\n';
        mb_measure40(line,(int)(start+n+1));
    }
    g->r[0]=ok;g->r[4]=sp+4;
    return 1;
}
/* 00451EED executes a CPF type 16 command after the PC gate.
   Observe acceptance and requested animation without modifying either. */
extern void f_0046CEA0(X86Guest *);
void mb_cpu_command44(X86Guest *g){
    static unsigned lines;
    unsigned a=g->r[0],cmd=RD32(g,g->r[4]+4);
    f_0046CEA0(g);
    if(lines<96 && mb_span(g,a,0x310)){
        char line[]="[r65-skill] slot=00 id=00 cmd=0000 ok=0 anim=0000\n";
        cpu_hex44(line+17,2,RD8(g,a+4));
        cpu_hex44(line+23,2,RD8(g,a+5));
        cpu_hex44(line+30,4,cmd);
        line[38]=(char)('0'+!!g->r[0]);
        cpu_hex44(line+45,4,g->r[0]?RD16(g,a+0x30c):0);
        mb_measure40(line,(int)sizeof(line)-1);
        ++lines;
    }
}
static int installed;

static char *space(char *s){
    while(*s==' ' || *s=='\t')s++;
    return s;
}
static int section(char *s){
    if(strncmp(s,"[Bg_",4))return -1;
    unsigned id=0;
    for(int i=4;i<7;i++){
        if(s[i]<'0'||s[i]>'9')return -1;
        id=id*10+(s[i]-'0');
    }
    return s[7]==']'&&id<STAGE_COUNT?(int)id:-1;
}
static unsigned parse_stages(char *buf){
    memset(entries,0,sizeof entries);
    entries[0].selectable=1;
    unsigned n=0;
    int id=-1;
    for(char *line=buf;line;){
        char *s=space(line);
        line=strchr(s,'\n');if(line)*line++=0;
        char *cut=strstr(s,"//");if(cut)*cut=0;
        if(*s=='['){id=section(s);continue;}
        if(id<=0)continue;
        Stage *e=entries+id;
        char *key=s;
        while(*s && *s!='=' && *s!=' ' && *s!='\t')s++;
        if(!*s)continue;
        char *v=space(s);
        if(*v!='=')continue;
        *s=0;v=space(v+1);
        char *end=v;while(*end && (unsigned char)*end>32)end++;
        *end=0;
        if(!strcmp(key,"DataFile")){
            if(!*v || end-v>=32)continue;
            char *p=v;
            while((*p>='a' && *p<='z')||(*p>='A' && *p<='Z')||(*p>='0' && *p<='9')||*p=='_')p++;
            if(!*p){if(!e->stem[0])n++;memcpy(e->stem,v,(size_t)(end-v)+1);}
        }else if(!strcmp(key,"InfoFile"))e->info=*v=='1';
        else if(!strcmp(key,"IsSelectAble"))e->selectable=*v=='1';
        else if(!strcmp(key,"IsGiantStage"))e->giant=*v=='1';
        else if(!strcmp(key,"StageColorVal")){
            float sign=1,value=0,unit=1;
            if(*v=='-'){sign=-1;v++;}
            while(*v>='0' && *v<='9')value=10*value+(*v++-'0');
            if(*v=='.')for(v++;*v>='0' && *v<='9';v++){
                value=value*10+(*v-'0');unit*=10;
            }
            if(!*v && unit>0 && value<=unit*16)e->brightness=sign*value/unit;
        }
    }
    return n;
}
static int load_table(X86Guest *g){
    if(!stage_count){
        char path[256];
        int n=snprintf(path,sizeof path,"%s/0000/BGLIST.INI",g_ext_root);
        if(n<=0 || n>=(int)sizeof path)return 0;
        pal_file *f=pal_open(path,"rb");
        if(!f)return 0;
        int64_t len=pal_size(f);
        char *data=len>0 && len<=65536?malloc((size_t)len+1):NULL;
        if(data && pal_read(data,(size_t)len,f)==(size_t)len){
            data[len]=0;stage_count=parse_stages(data);
        }
        free(data);pal_close(f);
        if(!stage_count)return 0;
    }
    if(!pool)pool=hle_heap_alloc_noreuse(sizeof entries);
    void *dst=pool?mb_span(g,pool,sizeof entries):NULL;
    if(!dst || !mb_span(g,TABLE,400))return 0;
    memcpy(dst,entries,sizeof entries);
    for(unsigned i=0;i<STAGE_COUNT;i++)
        WR32(g,TABLE+i*4,(!i || entries[i].stem[0])?pool+i*sizeof(Stage):0);
    installed=1;
    static unsigned n;
    if(n++<5)fprintf(stderr,"[r65-stage] table=%08X stages=%u random=1\n",pool,stage_count);
    return 1;
}
int mb_stage_table(X86Guest *g,int release){
    if(release){
        if(!installed || RD32(g,TABLE)!=pool)return 0;
        /* The native pool is one persistent block. Never call PC delete
           on an interior pointer when returning to the title. */
        for(unsigned i=0;i<STAGE_COUNT;i++)WR32(g,TABLE+i*4,0);
        installed=0;
        g->r[0]=0;
    }else{
        if(!load_table(g))return 0;
        g->r[0]=1;
    }
    g->r[4]+=4;
    return 1;
}
#ifdef __vita__
/* The retail BGLIST has 55/57/58, but 00488530 drops these rows when
 * their thumbnail is absent. Share the original assets with the lazy
 * picker. hle_extract_slurp supplies an uppercase
 * basename, normally without an extension. Layout: magic, then JP, EN
 * and the BGRA preview for each of BG55, BG57 and BG58 in that order. */
unsigned char *mb_hidden_sheet106(const char *name,unsigned *size){
    enum { LABEL=8320, PREVIEW=98432, RECORD=2*LABEL+PREVIEW };
    if(!name || strncmp(name,"CHR_STSEL_",10))return NULL;
    const char *p=name+10;
    unsigned offset=0,bytes=LABEL;
    if(!strncmp(p,"JP",2))p+=2;
    else if(!strncmp(p,"EN",2)){offset=LABEL;p+=2;}
    else if(!strncmp(p,"VIEW",4)){offset=2*LABEL;bytes=PREVIEW;p+=4;}
    else return NULL;
    if(p[0]!='5' || (p[1]!='5' && p[1]!='7' && p[1]!='8') ||
       (p[2] && strcmp(p+2,".DDS")))return NULL;
    offset+=8+(p[1]=='5'?0:p[1]=='7'?1:2)*RECORD;
    pal_file *fp=pal_open("app0:/hidden106.bin","rb");
    if(!fp)return NULL;
    const uint32_t dims[2]={bytes==LABEL?32u:96u,256};
    unsigned char header[8],*raw=NULL;
    if(pal_size(fp)==8+3*RECORD && pal_read(header,8,fp)==8 &&
       !memcmp(header,"MBSTG106",8) && !pal_seek(fp,offset,0)){
        raw=malloc(bytes+16);
        if(raw && (pal_read(raw,bytes,fp)!=bytes || memcmp(raw,"DDS ",4) ||
                   memcmp(raw+12,dims,sizeof dims) ||
                   memcmp(raw+84,bytes==LABEL?"DXT5":"\0\0\0\0",4))){
            free(raw);raw=NULL;
        }
    }
    pal_close(fp);
    if(raw){
        memset(raw+bytes,0,16);
        if(size)*size=bytes;
    }
    return raw;
}
#endif

#if defined(CLASSIC113) && defined(__vita__)
/* Cue IDs 81..84 also mean Challenger, Continue, Game Over and VS.
 * Only route the stage-start/keep query for the currently loaded DAT. */
unsigned mb_classic_cue113(unsigned id){
    X86Guest *g=g_valid_guest;
    if(!g || id>=100 || slot113(id)<0 || RD32(g,0x55d1d0)!=1 ||
       RD32(g,CURRENT)!=id || RD32(g,0x54ce90)!=id || RD8(g,0x76e653)!=id)return 0;
    unsigned mode=RD32(g,0x562a74);
    if(mode!=1 && mode!=0x11 && mode!=0x12 && mode!=0x1010)return 0;
    static const unsigned char refs[]={15,28,2,3,5,9,16,17,26,1,7,12,16,18,11,15,33};
    return (id>=77 && id<=81?0x100u:0x200u) | (id<68?id:refs[id-68]);
}
#endif

/* Training, local and paired VS use the same visible order: retail VS,
 * these hidden stages, then the classic stages. Neither random list is
 * modified, including the additional 16 retail training random choices. */
static const unsigned char extraStages105[]={3,18,21,23,49,52,4,20,31,32,43,44,47,50,51,54,55,57,58};
static int stageRow120(X86Guest *g,unsigned table,unsigned end,unsigned id){
    unsigned bytes=(id+1)*4;
    if(!table || end<table || end-table<bytes || !mb_span(g,table,bytes) || !RD32(g,TABLE+4*id))return 0;
    unsigned row=RD32(g,table+4*id);
    return row && mb_span(g,row,12) && RD32(g,row) && RD32(g,row+4) && RD32(g,row+8);
}
#if defined(__vita__) && defined(__arm__)
/* 427590 resets CURRENT to random on colour confirmation. Only restore
 * a map explicitly carried from this training session. Validate the new
 * row instead of retaining its old texture pointers across destruction. */
void mb_restore_training120(X86Guest *g,unsigned id){
    if(id>=STAGE_COUNT || !stageRow120(g,RD32(g,0x76e970),RD32(g,0x76e974),id))id=0;
    WR32(g,CURRENT,id);
    WR32(g,0x76e988,id);
    WR32(g,0x76e980,0);
}
#endif
static unsigned manualStages105(X86Guest *g,unsigned mode,const unsigned char *blocked,unsigned char *ids){
    if(RD32(g,0x55d1d0)!=20 ||
       !(mode==1 || mode==0x11 || mode==0x1010 || (mode==0x12 && !RD32(g,0x5585f4))))return 0;
    unsigned table=RD32(g,0x76e970),end=RD32(g,0x76e974),n=0;
    if(!table || end<table)return 0;
    for(unsigned k=0;k<sizeof extraStages105+N113;k++){
#ifdef CLASSIC113
        unsigned id=k<sizeof extraStages105?extraStages105[k]:levels113[k-sizeof extraStages105].id;
#else
        unsigned id=extraStages105[k];
#endif
        if(blocked[id] && stageRow120(g,table,end,id))ids[n++]=(unsigned char)id;
    }
    return n;
}
#if defined(__vita__) && defined(__arm__)
/* Sync the constructed row set before the first paired input. The two
 * clients may use different languages or different guest allocations.
 * Only compare IDs and availability, never texture handles or addresses.
 * Scene 8 and battle still validate the final ID independently. */
unsigned mb_link_maps122(X86Guest *g,unsigned key){
    unsigned table=RD32(g,0x76e970),end=RD32(g,0x76e974);
    if(!table || end<table || end-table!=4*STAGE_COUNT || !mb_span(g,table,4*STAGE_COUNT))return key;
    for(unsigned i=0;i<STAGE_COUNT;i++){
        unsigned state=RD32(g,TABLE+4*i)?(stageRow120(g,table,end,i)?2:1):0;
        key=key*16777619u^state;
    }
    return key;
}
#endif
/* One bounded lap for input (00488820) and the scrolling list
 * (00488A80). Only blocked IDs can be appended, so at most 100 entries
 * survive, including random. No virtual slot escapes into the match. */
void mb_stage_move(X86Guest *g){
    int32_t delta=(int32_t)g->r[0];
    unsigned start=g->r[1],mode=RD32(g,0x562a74);
    if(!delta){g->r[0]=start;g->r[4]+=4;return;}
    unsigned skip=mode==0x1010?0x54cebc:0x54cf68;
    if(mode==0x1010 && RD32(g,0x55d1d0)==20){
        /* Outside the constructed picker the guest still uses its own
         * practice table. All scroll deltas inside use the VS order. */
        unsigned a=RD32(g,0x76e970);
        if(a && RD32(g,0x76e974)==a+STAGE_COUNT*4 && mb_span(g,a,STAGE_COUNT*4))skip=0x54cf68;
    }
    unsigned char blocked[100]={0},available[100];
    for(unsigned i=0;i<100;i++){
        unsigned id=RD32(g,skip+i*4);
        if(id==0xffffffffu)break;
        if(id<100)blocked[id]=1;
    }
#ifdef CLASSIC113
    for(unsigned i=0;i<N113;i++)blocked[levels113[i].id]=1;
#endif
    unsigned count=0;
    for(int pass=0;pass<2;pass++){
        unsigned char extra[sizeof extraStages105+N113];
        int slots=STAGE_COUNT+(int)manualStages105(g,mode,blocked,extra);
        int id=start<STAGE_COUNT?(int)start:(delta<0?0:slots-1);
        for(int j=STAGE_COUNT;j<slots;j++)if(extra[j-STAGE_COUNT]==start)id=j;
        for(int i=0;i<slots;i++){
            id+=delta<0?-1:1;
            if(id<0)id=slots-1;else if(id>=slots)id=0;
            if(id>=STAGE_COUNT)available[count++]=extra[id-STAGE_COUNT];
            else if(!blocked[id] && RD32(g,TABLE+4*id))available[count++]=(unsigned char)id;
        }
        if(count || pass || !load_table(g))break;
    }
    unsigned steps=delta<0?0u-(unsigned)delta:(unsigned)delta;
    g->r[0]=count?available[(steps-1)%count]:0;
    g->r[4]+=4;
    static unsigned reports;
    if(reports++<5 || (!count && reports%180==0))
        fprintf(stderr,"[r65-stage-move] mode=%X start=%u delta=%d eligible=%u next=%u\n",
                mode,start,delta,count,g->r[0]);
}

/* A worker can enter from a prologue, a rematch or a fresh selection.
 * 004B6C10 trusts the pointer in TABLE and 004B6C60 accepts an old
 * filename even after its DAT was released. Repair BEFORE the request.
 * Selection is still PC-owned. Do not substitute another fighter's map. */
void mb_stage_prepare47(X86Guest *g,unsigned id){
    if(!id || id>=STAGE_COUNT || id!=RD32(g,CURRENT))return;
#ifdef CLASSIC113
    /* Saved local replays can enter without first creating a picker. */
    if(slot113(id)>=0 && !entries[id].stem[0])install113(g);
#endif
    if(!stage_count || !pool || !entries[id].stem[0])return;
    uint32_t expected=pool+id*sizeof(Stage);
    const unsigned char *row=mb_span(g,expected,sizeof(Stage));
    int stale=!installed || RD32(g,TABLE+id*4u)!=expected ||
              !row || memcmp(row,entries+id,sizeof(Stage));
    if(stale && !load_table(g))return;
    if(stale || !RD32(g,0x767198) || RD32(g,0x54ce90)!=id)
        WR32(g,0x74fda0,0);
}

/* 004B6BF0 returns success and caches the name even if 0041F7C0
 * returned NULL. 004B69B0 also reports success with a null DAT. After
 * 00438E00 has dropped the previous stage there is no map to reuse.
 * Validate the program and embedded CG before passing the worker result
 * to 00439078. Retain the original loader for all normal requests. */
extern uint32_t hle_heap_size(uint32_t),hle_heap_alloc(uint32_t);
extern void hle_heap_free(uint32_t);
static int stage_dat41(X86Guest *g,uint32_t ptr,uint32_t size){
    unsigned char *b=size>=36?mb_span(g,ptr,size):NULL;
    if(!b || memcmp(b,"bgmake",6))return 0;
    uint32_t fx=RD32(g,ptr+20),bytes=RD32(g,ptr+24);
    uint32_t cg=RD32(g,ptr+28),len=RD32(g,ptr+32);
    if(bytes && (fx<36 || fx>size || bytes>size-fx))return 0;
    /* All 56 stock DATs end in a 16 KiB table after the CG. A read
       ending exactly at the CG used to pass validation with no table. */
    return cg>=36 && cg<=size && len>=0x4f30 && len<=size-cg && size-cg-len>=16384u &&
           !memcmp(b+cg,"BMP Cutter3",11);
}
#if defined(__vita__) || defined(MB_STAGE49_TEST)
/* In a fragmented guest heap BG37's 8,931,288-byte request can fail
 * repeatedly. Keep its program, effects, CG header and real 16 KiB trailer
 * in the guest and retain a descriptor for the original CG file in unused
 * space after the trailer. No fake tile, substituted stage or changed IDs. */
static int read_exact49(pal_file *f,unsigned off,void *dst,unsigned n){
    if(pal_seek(f,off,0)<0)return 0;
    unsigned char *p=dst;
    while(n){
        size_t got=pal_read(p,n,f);
        if(!got || got>n)return 0;
        p+=got;n-=(unsigned)got;
    }
    return 1;
}
/* R86. BG43 (Dust of Osiris) has a 1 MiB effect sheet BEFORE the CG.
 * BG18/19/20/47 have seven. If even the split DAT cannot fit, retain
 * the complete program, effect tables and original CG header, streaming
 * only the square BGRA payloads at 004184EA. The PC's effect offsets
 * are still file-relative. Check all 50 slots and exact end of payload
 * before enabling this representation. Never truncate an unknown DAT. */
static unsigned compact_fx86(pal_file *fp,const uint32_t hdr[9]){
    unsigned off=hdr[5],len=hdr[6],rel=0;
    if(len<0x9c6c+11840 || off+len!=hdr[7] ||
       !read_exact49(fp,off+0x9c68,&rel,4) || rel<0x9c6c || rel>len-11840)return 0;
    uint32_t pos[50],side[50];
    if(!read_exact49(fp,off+rel+28,pos,sizeof pos) ||
       !read_exact49(fp,off+rel+0xd64,side,sizeof side))return 0;
    unsigned next=11840;
    for(unsigned j=0;j<50;j++){
        if(!pos[j])continue;
        if(pos[j]!=next || (side[j]!=256 && side[j]!=512))return 0;
        unsigned n=4*side[j]*side[j];
        if(n>len-rel-next)return 0;
        next+=n;
    }
    return next>11840 && rel+next==len ? off+rel+11840 : 0;
}
static uint32_t split_stage49(X86Guest *g,pal_file *fp,unsigned bytes,const char *path){
    uint32_t hdr[9];
    if(!fp || bytes<36 || bytes>(32u<<20) ||
       !read_exact49(fp,0,hdr,36) || memcmp(hdr,"bgmake",6))return 0;
    unsigned cg=hdr[7],len=hdr[8],small=0x4f30;
    if(cg<36 || cg>bytes || len<=small || len>bytes-cg || bytes-cg-len!=16384 ||
       (hdr[6] && (hdr[5]<36 || hdr[5]>cg || hdr[6]>cg-hdr[5])) || strlen(path)>=320)return 0;
    unsigned kept=cg,end=kept+small+16384,n=end+332;
    uint32_t ptr=hle_heap_alloc(n);
    if(!ptr){
        kept=compact_fx86(fp,hdr);
        if(!kept)return 0;
        end=kept+small+16384;n=end+332;
        ptr=hle_heap_alloc(n);
        if(!ptr)return 0;
    }
    unsigned char *p=mb_span(g,ptr,n);
    if(!p || !read_exact49(fp,0,p,kept==cg?cg+small:kept) ||
       (kept!=cg && !read_exact49(fp,cg,p+kept,small)) ||
       !read_exact49(fp,cg+len,p+kept+small,16384))goto fail;
    if(kept!=cg){
        WR32(g,ptr+24,kept-hdr[5]);
        WR32(g,ptr+28,kept);
    }
    WR32(g,ptr+32,small);
    if(!stage_dat41(g,ptr,end))goto fail;
    WR32(g,ptr+end,kept==cg?0x3947424du:0x3647424du);
    WR32(g,ptr+end+4,cg);
    WR32(g,ptr+end+8,len);
    memset(p+end+12,0,320);
    memcpy(p+end+12,path,strlen(path));
    return ptr;
fail:
    hle_heap_free(ptr);
    return 0;
}
#endif
/* Share validation and the low-memory streaming path between the
 * normal recovery loader and Ver.B replacement files. */
static uint32_t read_stage50(X86Guest *g,const char *file,unsigned expected){
    pal_file *fp=pal_open(file,"rb");
    int64_t bytes=fp?pal_size(fp):0;
    if(expected && bytes!=expected){if(fp)pal_close(fp);return 0;}
    uint32_t ptr=bytes>=36 && bytes<=(32u<<20)?hle_heap_alloc((unsigned)bytes):0;
    unsigned char *dst=ptr?mb_span(g,ptr,(unsigned)bytes):NULL;
    unsigned got=0;
    while(dst && got<(unsigned)bytes){
        unsigned left=(unsigned)bytes-got;
        size_t read=pal_read(dst+got,left,fp);
        if(!read || read>left)break;
        got+=(unsigned)read;
    }
    int ok=ptr && got==bytes && stage_dat41(g,ptr,got);
#if defined(__vita__) || defined(MB_STAGE49_TEST)
    if(!ptr && bytes>=36 && bytes<=(32u<<20)){
        ptr=split_stage49(g,fp,(unsigned)bytes,file);
        ok=ptr!=0;
    }
#endif
    if(fp)pal_close(fp);
    if(ok)return ptr;
    if(ptr)hle_heap_free(ptr);
    return 0;
}
#if defined(__vita__) || defined(MB_VERB_TEST50)
#ifndef MB_BG_VERB50
#define MB_BG_VERB50 "ux0:data/mbaacc/extra50/bg/"
#endif
extern int mb_ver_b50(void);
static int verb_light28;
#ifndef VERB_BG33_PATH
#define VERB_BG33_PATH "app0:/bg33.dat"
#endif
void mb_ex_map53(X86Guest *g,int enable){
    static int owned;
    if(!stage_count || !pool || (!installed && enable) || (!owned && (!enable || entries[33].stem[0])))return;
    unsigned address=pool+33*sizeof(Stage);
    void *dst=mb_span(g,address,sizeof(Stage));
    if(!dst)return;
    Stage entry={"bg33",0,0,0,0.1f};
    if(!enable)memset(&entry,0,sizeof entry);
    entries[33]=entry;
    memcpy(dst,&entry,sizeof entry);
    if(installed && (enable || RD32(g,TABLE+4*33)==address))WR32(g,TABLE+4*33,enable?address:0);
    if(owned!=!!enable)WR32(g,0x74fda0,0);
    owned=!!enable;
}
const char *mb_stage_info50(const char *path){
    /* 004B6AB0 asks for the sidecar before 004B69B0 installs the CG.
       Do not apply Ver.B's second light to the stock version of BG28. */
    if(!verb_light28 || (verb_light28==1 && !mb_ver_b50()))return NULL;
    const char *base=path;
    for(const char *p=path;*p;p++)if(*p=='/' || *p=='\\')base=p+1;
    const char *key=verb_light28==2?"ac28info.txt":"bg28info.txt";
    for(unsigned i=0;i<12;i++){
        unsigned c=(unsigned char)base[i];
        if(c>='A' && c<='Z')c+=32;
        if(c!=key[i])return NULL;
    }
    return base[12]?NULL:MB_BG_VERB50 "bg28info.txt";
}
void mb_stage_mode50(X86Guest *g){
    /* 004B6C60 compares only the stock filename. Do not reuse it when
       switching between the two sets of identically named maps. */
    static int previous;
    int now=mb_ver_b50();
    if(previous!=now){WR32(g,0x74fda0,0);previous=now;verb_light28=0;}
}
uint32_t mb_stage_file50(X86Guest *g,unsigned id){
    static const unsigned expected[STAGE_COUNT]={
        [2]=4651236,[3]=4317732,[5]=7537076,[9]=9988352,[16]=6289760,
        [17]=6486148,[26]=20402828,[28]=11076492
    };
    verb_light28=0;
#ifdef CLASSIC113
    int idx=slot113(id);
    if(idx>=0 && !strcmp(entries[id].stem,levels113[idx].stem)){
        const Classic113 *v=levels113+idx;
        uint32_t stage=read_stage50(g,v->path,v->bytes);
        if(stage && id==69)verb_light28=2;
        return stage;
    }
#endif
    if(id>=STAGE_COUNT || !mb_ver_b50())return 0;
    const char *key=entries[id].stem;
    if(id==33 && !strcmp(key,"bg33"))return read_stage50(g,VERB_BG33_PATH,9320812);
    if((key[0]|32)!='b' || (key[1]|32)!='g' || key[2]<'0' || key[2]>'9' ||
       key[3]<'0' || key[3]>'9' || key[4])return 0;
    unsigned num=(key[2]-'0')*10+(key[3]-'0');
    if(!expected[num])return 0;
    char file[320];
    int z=snprintf(file,sizeof file,MB_BG_VERB50 "bg%02u.dat",num);
    if(z<=0 || z>=(int)sizeof file)return 0;
    uint32_t ptr=read_stage50(g,file,expected[num]);
    verb_light28=ptr && num==28;
    fprintf(stderr,"[r65-verB] stage=%u bg=%u bytes=%u\n",id,num,ptr?hle_heap_size(ptr):0);
    return ptr;
}
#endif
void mb_stage_retry41(X86Guest *g,unsigned id){
    if(!id || id>=STAGE_COUNT || id!=RD32(g,CURRENT))return;
    unsigned old=RD32(g,0x767198),size=old?hle_heap_size(old):0;
    if(RD32(g,0x54ce90)==id && stage_dat41(g,old,size)){
        WR32(g,0x76e7b4,0);
        return;
    }
    /* The caller unconditionally proceeds to 004B69B0. Detach bad
       input now, so a short retry cannot publish the previous map. */
    if(old){
        WR32(g,0x767198,0);
        if(size)hle_heap_free(old);
    }
    WR32(g,0x76e7b4,0);
    WR32(g,0x74fda0,0);
    g->r[0]=0;
    if(!g_ext_root || !*g_ext_root || (!stage_count && !load_table(g)))return;
    const char *stem=entries[id].stem;
    if(!*stem)return;
    if((!installed || RD32(g,TABLE+4*id)!=pool+id*sizeof(Stage)) && !load_table(g))return;
    uint32_t ptr=0;
#if defined(__vita__) || defined(MB_VERB_TEST50)
    ptr=mb_stage_file50(g,id);
#endif
    if(!ptr){
        char key[32],file[320];
        unsigned n=0;
        for(;stem[n];n++)key[n]=(stem[n]>='a' && stem[n]<='z')?stem[n]-32:stem[n];
        key[n]=0;
        int z=snprintf(file,sizeof file,"%s/0000/%s.DAT",g_ext_root,key);
        if(z<=0 || z>=(int)sizeof file)return;
        ptr=read_stage50(g,file,0);
    }
    if(ptr){
        /* Keep the PC ownership hand-off to mb_bg_memory at 004B6BB5. */
        WR32(g,0x767198,ptr);WR32(g,0x54ce90,id);WR32(g,0x76e7b4,0);
        g->r[0]=1;
    }
    unsigned got=ptr?hle_heap_size(ptr):0;
    int ok=ptr!=0;
    fprintf(stderr,"[r65-map-retry] stage=%u previous=%u bytes=%u ok=%d\n",id,size,got,ok);
}

#if defined(__vita__) || defined(MB_STAGE49_TEST)
/* 00439078 is the final ownership transfer after the VS thread hands the
 * guest back. A stale ready bit skips the installer and a missing DAT
 * otherwise produces success with no map. Recheck here, not just on load. */
void mb_stage_event49(X86Guest *g,unsigned at){
#if defined(__vita__) && defined(__arm__)
    extern unsigned mb_device44;
    if(!mb_device44)return;
    extern void mb_measure40(const char *,int);
    uint32_t dat=RD32(g,0x767198);
    unsigned n=dat?hle_heap_size(dat):0;
    char text[236];
    int z=snprintf(text,sizeof text,"[r65-map] at=%x scene=%u mode=%x stage=%u loaded=%u ready=%u dat=%08X size=%u stream=%u program=%08X atlas=%08X\n",
        at,RD32(g,0x55d1d0),RD32(g,0x562a74),RD32(g,CURRENT),RD32(g,0x54ce90),
        RD32(g,0x76e7b4),dat,n,n>=36 && RD32(g,dat+32)==0x4f30,RD32(g,0x750830),RD32(g,0x74fea0));
    if(z>0 && z<(int)sizeof text)mb_measure40(text,z);
#else
    (void)g;(void)at;
#endif
}
void mb_stage_commit49(X86Guest *g){
    unsigned id=RD32(g,CURRENT);
    if(!id || id>=STAGE_COUNT)return;
    unsigned old=RD32(g,0x767198),size=old?hle_heap_size(old):0;
    mb_stage_event49(g,0x439078u);
    if(RD32(g,0x54ce90)==id && stage_dat41(g,old,size)){
        WR32(g,0x76e7b4,0);
        return;
    }
    if(!old && RD32(g,0x76e7b4) && RD32(g,0x54ce94)==id &&
       RD32(g,0x54ce90)==id && RD32(g,0x750830) && RD32(g,0x74fea0) &&
       hle_heap_size(RD32(g,0x750830))>=36 && hle_heap_size(RD32(g,0x74fea0))>=0x330c)return;
    uint32_t saved=g->r[0];
    if(old && (size<36 || !mb_span(g,old,size) || memcmp(mb_span(g,old,36),"bgmake",6)))
        WR32(g,0x767198,0); /* This address might now own unrelated guest data. */
    mb_stage_prepare47(g,id);
    mb_stage_retry41(g,id);
    g->r[0]=saved;
    mb_stage_event49(g,0x4b6b50u);
}
#endif

/* Common 00415580 screen-aligned sprites. Leave pool growth, non-default
 * contexts and unrecognized texture shapes on the full generated path.
 * 004C0220 still owns layer linking and COM reference accounting. */
extern void f_004C0220(X86Guest *);
typedef struct {
    float x,y,z,rhw;
    uint32_t diffuse,specular;
    float u,v;
} LocalVertex;
_Static_assert(sizeof(LocalVertex)==32,"PC draw stride");
int mb_sprite_rect(X86Guest *g){
    const uint32_t sp=g->r[4],root=0x5550a8;
    if(!mb_span(g,sp,52) || RD32(g,sp+4))return 0;
    uint32_t handle=RD32(g,sp+8),layer=RD32(g,sp+48);
    uint32_t list=RD32(g,root),slots=RD32(g,root+8),index=RD32(g,root+24);
    if(!handle || layer>=512 || !list || !slots || !mb_span(g,slots,16) ||
       !mb_span(g,list,16*(layer+1)) || index>=RD32(g,slots+12) || index>=65536)return 0;
    uint32_t item=RD32(g,handle);
    if(!item || !mb_span(g,item,48))return 0;
    uint32_t tex=RD32(g,item+8),w=RD32(g,item+40),h=RD32(g,item+44);
    if(!tex || !w || !h || w>4096 || h>4096 || (w&(w-1)) || (h&(h-1)))return 0;
    uint32_t base=RD32(g,slots+4),slot;
    if(!base)return 0;
    if(RD32(g,slots)){
        if(!mb_span(g,base,(index+1)*4))return 0;
        slot=RD32(g,base+4*index);
    }else{
        if(RD32(g,slots+8)!=148 || !mb_span(g,base,148*(index+1)))return 0;
        slot=base+148*index;
    }
    if(!slot || (slot&3) || !mb_span(g,slot,148))return 0;
    unsigned x=RD32(g,sp+12),y=RD32(g,sp+16);
    unsigned left=RD32(g,sp+24),top=RD32(g,sp+28);
    unsigned dw=RD32(g,sp+32),dh=RD32(g,sp+36);
    if(left>w || top>h || !dw || !dh || dw>w-left || dh>h-top)return 0;
    float px[2]={(float)(int)x,(float)(int)(x+g->r[2])};
    float py[2]={(float)(int)y,(float)(int)(y+RD32(g,sp+20))};
    float u[2]={(left+.5f)/w,(float)(left+dw)/w};
    float v[2]={(top+.5f)/h,(float)(top+dh)/h};
    const unsigned color=RD32(g,sp+40),spec=RD32(g,sp+44);
    WR32(g,root+16,RD32(g,root+16)+1);WR32(g,root+24,index+1);
    WR32(g,slot,0);WR8(g,slot+4,1);
    WR8(g,slot+140,RD8(g,0x564b02));WR8(g,slot+141,RD8(g,0x56447f));
    WR16(g,slot+142,RD16(g,0x76e7c4));WR16(g,slot+144,RD16(g,0x767490));
    LocalVertex *dst=(LocalVertex *)mb_span(g,slot+8,128);
    for(unsigned i=0;i<4;i++)
        dst[i]=(LocalVertex){px[i&1],py[i>>1],0,1,color,spec,u[i&1],v[i>>1]};
    WR32(g,slot+136,tex);
    uint32_t esi=g->r[6],site=g_x86_insn,cur=g_x86_cur;
    g->r[0]=layer;g->r[1]=list;g->r[2]=spec;g->r[6]=slot;
    f_004C0220(g);
    g->r[6]=esi;g->r[0]=1;g_x86_insn=site;g_x86_cur=cur;
    return 1;
}


/* Preserve the original random entry on the current and outgoing layers.
   These three sheets must not alias the guest's reusable UI descriptors.
   Keep one reference for the process, independent of the guest vector. */
extern uint32_t d9_tex_create(X86Guest *,uint32_t,uint32_t);
extern uint32_t mb_texture_pixels(X86Guest *,uint32_t,uint32_t,uint32_t);
extern void mb_cg_tex_release(uint32_t);
extern int mb_stage_dds(const unsigned char *,unsigned,unsigned char *,unsigned);

#if defined(__vita__) && defined(__arm__)
/* A complete PC picker needs 168 D9 objects and 8.75 MiB of guest
 * pixels, before the two player portraits. Keep the packed source
 * for this visit and decode only the visible window of 00488A80.
 * At most 19 different names, one localized label and two incoming /
 * outgoing thumbnails are needed for a draw. A little extra room
 * avoids cycling the whole window when scrolling backwards. */
enum { LABEL107=2, NAME107=22, VIEW107=3, SLOTS107=LABEL107+NAME107+VIEW107 };
typedef struct { unsigned char *bytes; unsigned size; } Sheet107;
typedef struct { unsigned tex,stamp,token; } Slot107;
static Sheet107 sheets107[STAGE_COUNT][3];
static Slot107 slots107[SLOTS107];
static unsigned tokens107,array107,age107;
extern unsigned char *hle_extract_slurp(const char *,unsigned *);
extern unsigned char *mb_picker_pixels107(X86Guest *,unsigned,unsigned);

void mb_picker_drop107(void){
    if(!age107)return;
    for(unsigned i=0;i<SLOTS107;i++)if(slots107[i].tex)mb_cg_tex_release(slots107[i].tex);
    memset(slots107,0,sizeof slots107);
    for(unsigned i=0;i<STAGE_COUNT;i++)
        for(unsigned k=0;k<3;k++)free(sheets107[i][k].bytes);
    memset(sheets107,0,sizeof sheets107);
    age107=0;
}
/* Only the original vector and cursor belong to the PC. Remove the
 * non-owning rows before its destructor calls delete on each one. */
void mb_picker_detach107(X86Guest *g){
    if(!array107)return;
    if(RD32(g,0x76e970)==array107 && mb_span(g,array107,STAGE_COUNT*4)){
        for(unsigned i=0;i<STAGE_COUNT;i++)
            if(RD32(g,array107+4*i)==tokens107+12*i)WR32(g,array107+4*i,0);
    }
    array107=0;
    mb_picker_drop107();
}
int mb_picker_reserve107(X86Guest *g){
    const unsigned bytes=STAGE_COUNT*12+80*SLOTS107;
    if(!tokens107)tokens107=hle_heap_alloc_noreuse(bytes);
    return tokens107 && mb_span(g,tokens107,bytes);
}
static int validSheet107(const unsigned char *p,unsigned bytes,unsigned k){
    unsigned h=k==2?96:32;
    const unsigned dims[2]={h,256};
    if(!p || bytes<128 || memcmp(p,"DDS ",4) || memcmp(p+12,dims,8))return 0;
    if(bytes==128+256*h)return !memcmp(p+84,"DXT5",4) || !memcmp(p+84,"DXT3",4);
    /* The three supplemental views in hidden106.bin are BGRA8. */
    const unsigned bgra[6]={0,32,0xff0000,0xff00,0xff,0xff000000};
    return k==2 && bytes==128+1024*h && !memcmp(p+84,bgra,sizeof bgra);
}
#ifdef CLASSIC113
/* Round names are requested by basename during round-call setup. */
unsigned char *mb_round_stage113(const char *name,unsigned *size){
    if(strncmp(name,"RD_ST",5) || name[5]<'0' || name[5]>'9' ||
       name[6]<'0' || name[6]>'9' || (name[7] && strcmp(name+7,".BMP")))return NULL;
    int i=slot113((name[5]-'0')*10+name[6]-'0');
    if(i<0)return NULL;
    enum { BYTES=16440 };
    pal_file *f=pal_open("app0:/round113.bin","rb");
    if(!f)return NULL;
    unsigned char hdr[8],*p=NULL;
    if(pal_size(f)==8+N113*BYTES && read_exact49(f,0,hdr,8) && !memcmp(hdr,"MBRND113",8)){
        p=malloc(BYTES+16);
        if(p && (!read_exact49(f,8+i*BYTES,p,BYTES) || memcmp(p,"BM",2))){
            free(p);p=NULL;
        }
    }
    pal_close(f);
    if(p){memset(p+BYTES,0,16);if(size)*size=BYTES;}
    return p;
}
/* Open once. Each sheet belongs to the existing picker and is released
 * with it. Never publish an incomplete triple, even after a short read. */
static void classicSheets113(X86Guest *g){
    enum { LABEL=8320,VIEW=98432,REC=2*LABEL+VIEW };
    pal_file *fp=pal_open("app0:/stages113.bin","rb");
    if(!fp)return;
    unsigned char hdr[8];
    if(pal_size(fp)==8+N113*REC && read_exact49(fp,0,hdr,8) && !memcmp(hdr,"MBSTG113",8)){
        install113(g);
        for(unsigned j=0;j<N113;j++){
            Sheet107 *row=sheets107[levels113[j].id];
            for(unsigned k=0;k<3;k++){
                unsigned n=k==2?VIEW:LABEL;
                unsigned char *p=malloc(n+16);
                if(!p)break;
                if(!read_exact49(fp,8+j*REC+k*LABEL,p,n) || !validSheet107(p,n,k)){
                    free(p);break;
                }
                memset(p+n,0,16);
                row[k]=(Sheet107){p,n};
            }
        }
    }
    pal_close(fp);
}
#endif
static int sheet107(Sheet107 *s,unsigned k,unsigned id){
    static const char *const labels[3]={"JP","EN","VIEW"};
    char file[32];
    snprintf(file,sizeof file,"CHR_STSEL_%s%02u",labels[k],id);
    unsigned char *p=s->bytes=hle_extract_slurp(file,&s->size);
    return validSheet107(p,s->size,k);
}
void mb_picker_rows107(X86Guest *g){
    unsigned a=RD32(g,0x76e970);
    if(!a || RD32(g,0x76e974)!=a+STAGE_COUNT*4 || !mb_span(g,a,STAGE_COUNT*4))return;
    array107=a;age107=1;
#ifdef CLASSIC113
    classicSheets113(g);
#endif
    unsigned count=0;
    for(unsigned i=0;i<STAGE_COUNT;i++){
        if(RD32(g,a+4*i))continue;
        Sheet107 *s=sheets107[i];
#ifdef CLASSIC113
        if(slot113(i)>=0){
            if(!s[0].bytes || !s[1].bytes || !s[2].bytes)continue;
        }else
#endif
        if(!sheet107(s+2,2,i) || !sheet107(s+1,1,i) || !sheet107(s,0,i))continue;
        unsigned row=tokens107+12*i;
        for(unsigned k=0;k<3;k++)WR32(g,row+4*k,row+4*k);
        WR32(g,a+4*i,row);
        count++;
    }
    fprintf(stderr,"[picker107] packed=%u slots=%u\n",count,SLOTS107);
}
static unsigned picker107(X86Guest *g,unsigned token){
    unsigned n=(token-tokens107)/4,key=n%3,h=key==2?96:32;
    Sheet107 *s=&sheets107[n/3][key];
    if(!s->bytes || !age107)return UINT32_MAX;
    unsigned first=key==0?0:key==1?LABEL107:LABEL107+NAME107;
    unsigned end=key==0?LABEL107:key==1?LABEL107+NAME107:SLOTS107;
    unsigned chosen=first;
    for(unsigned i=first;i<end;i++){
        if(slots107[i].token==token){chosen=i;break;}
        if(slots107[i].stamp<slots107[chosen].stamp)chosen=i;
    }
    Slot107 *slot=slots107+chosen;
    if(slot->token!=token){
        /* A delayed draw can still own the oldest slot. Never rewrite
         * a referenced or pinned texture. Try the next oldest instead. */
        unsigned char *dst=NULL;
        unsigned tried=0;
        _Static_assert(SLOTS107<=32,"picker slot mask");
        for(;;){
            if(!slot->tex)slot->tex=d9_tex_create(g,256,h);
            if(slot->tex)dst=mb_picker_pixels107(g,slot->tex,h);
            if(dst)break;
            tried|=1u<<chosen;
            chosen=end;
            for(unsigned i=first;i<end;i++)
                if(!(tried&(1u<<i)) && (chosen==end || slots107[i].stamp<slots107[chosen].stamp))
                    chosen=i;
            if(chosen==end)return UINT32_MAX;
            slot=slots107+chosen;
        }
        unsigned p=tokens107+STAGE_COUNT*12+80*chosen;
        slot->token=0;
        if(s->size==128+1024*h)memcpy(dst,s->bytes+128,1024*h);
        else if(!mb_stage_dds(s->bytes,s->size,dst,h))return UINT32_MAX;
        unsigned char *block=mb_span(g,p,80);
        memset(block,0,80);
        WR32(g,p,p+8);WR32(g,p+8,256);WR32(g,p+12,h);
        WR32(g,p+16,slot->tex);WR32(g,p+20,slot->tex+64);WR32(g,p+24,21);WR32(g,p+28,1);
        WR32(g,p+48,256);WR32(g,p+52,h);
        float uv[2]={1.f/256,1.f/h};memcpy(block+64,uv,8);
        slot->token=token;
    }
    slot->stamp=++age107;
    return tokens107+STAGE_COUNT*12+80*chosen;
}
#endif
static uint32_t random_sheet[3];
static uint32_t random_proxy(X86Guest *g,unsigned key){
    if(random_sheet[key])return random_sheet[key];
    static const char *const file[3]={"CHR_STSEL_JP00.DDS","CHR_STSEL_EN00.DDS","CHR_STSEL_VIEW00.DDS"};
    const unsigned h=key==2?96:32,sz=128+h*256;
    char path[256];
    int n=snprintf(path,sizeof path,"%s/0003/%s",g_ext_root,file[key]);
    if(n<1 || n>=(int)sizeof path)return 0;
    pal_file *fp=pal_open(path,"rb");
    if(!fp)return 0;
    unsigned char *raw=pal_size(fp)==sz?malloc(sz):NULL;
    int ok=raw && pal_read(raw,sz,fp)==sz;
    pal_close(fp);
    uint32_t t=ok?d9_tex_create(g,256,h):0;
    uint32_t addr=t?mb_texture_pixels(g,t,256,h):0;
    ok=addr && mb_stage_dds(raw,sz,mb_span(g,addr,1024*h),h);
    free(raw);
    uint32_t p=ok?hle_heap_alloc_noreuse(80):0;
    unsigned char *block=mb_span(g,p,80);
    if(!block){if(t)mb_cg_tex_release(t);return 0;}
    memset(block,0,80);
    WR32(g,p,p+8);WR32(g,p+8,256);WR32(g,p+12,h);
    WR32(g,p+16,t);WR32(g,p+20,t+64);WR32(g,p+24,21);WR32(g,p+28,1);
    WR32(g,p+48,256);WR32(g,p+52,h);
    float uv[]={1.f/256,1.f/h};memcpy(block+64,uv,8);
    random_sheet[key]=p;
    fprintf(stderr,"[r65-random] file=%s tex=%08X size=256x%u\n",file[key],t,h);
    return p;
}
uint32_t mb_stage_sheet(X86Guest *g,uint32_t site,uint32_t incoming){
#if defined(__vita__) && defined(__arm__)
    if(array107 && incoming-tokens107<STAGE_COUNT*12 && !(incoming&3u))
        return picker107(g,incoming);
#endif
    unsigned key;
    switch(site){
    case 0x488df0:key=1;break; /* selected EN */
    case 0x488e4d:key=0;break; /* selected JP */
    case 0x488ece:key=2;break; /* zoomed preview */
    case 0x488f45:if(RD32(g,0x76e988))return 0;key=2;break;
    case 0x4891ee:if(g->r[6])return 0;key=1;break; /* scrolling */
    default:return 0;
    }
    uint32_t a=RD32(g,0x76e970);
    if(!incoming || !mb_span(g,a,4) || RD32(g,0x76e974)<=a)return 0;
    uint32_t row=RD32(g,a);
    if(!mb_span(g,row,12) || RD32(g,row+4*key)!=incoming)return 0;
    return random_proxy(g,key);
}

/* 004B8F80 builds 600 temporary pointer vectors, traverses each in reverse
 * priority and insertion order, then frees the vectors. One link per live
 * track gives that same order without any guest heap traffic. Keep both
 * original effect passes, their fade gates and the PC animator in 4B9540.
 * The list is strictly local to the current camera and tick. */
#if defined(__vita__) && defined(__arm__)
enum { FIRST65=0x750840, TRACKS65=2000, STRIDE65=44, PRIORITIES65=300 };
static inline int16_t s16_stage65(const unsigned char *p){
    int16_t n;memcpy(&n,p,2);return n;
}
static inline int32_t s32_stage65(const unsigned char *p){
    int32_t n;memcpy(&n,p,4);return n;
}
/* During a single 004B9540 invocation, 004B88B0 visits every occupied
 * 44-byte track (including status 1). Its final empty span is also empty
 * for movement, commands, conditions and drawing. Only the two emitter
 * calls in 004B8CD0 can populate other records. They invalidate the span
 * before running. Never retain a position, event, draw or cross-frame bit. */
enum { END108=FIRST65+TRACKS65*STRIDE65 };
static struct { X86Guest *owner; unsigned map,sp,end; } span108;
void mb_stage_open108(X86Guest *g){
    unsigned map=RD32(g,0x750830);
    span108.owner=NULL;
    if(RD32(g,0x55d1d0)!=1 || !map || !mb_span(g,map,0x454) ||
       g->r[4]<0x800000u || !mb_span(g,g->r[4]-0x1000,0x1010))return;
    span108.owner=g;span108.map=map;span108.sp=g->r[4]-4u;span108.end=END108;
}
void mb_stage_close108(void){span108.owner=NULL;}
void mb_stage_tail108(X86Guest *g,unsigned sp,unsigned first){
    if(g==span108.owner && sp==span108.sp && first>=FIRST65 &&
       first<END108 && !((first-FIRST65)%STRIDE65))span108.end=first;
}
unsigned mb_stage_end108(X86Guest *g,unsigned sp){
    if(g==span108.owner && sp==span108.sp && span108.map==RD32(g,0x750830))
        return span108.end;
    return END108;
}
/* The PC unrolls 4B8580 in groups of five for every DAT, including
 * the animated boss stages. There is no map-ID branch. Advance only fully
 * initialized groups. The next PC comparison overwrites flags, and
 * the original last group always runs. Reproduce the different
 * ECX/EDX/EDI writes of the first lane. Arithmetic wraps at 32 bits. */
void mb_fall76(X86Guest *g){
    if(g->r[3] || !g->r[6])return;
    uint32_t off=g->r[0]-(FIRST65+6);
    if(off>=399u*220u || off%220u)return;
    unsigned char *tracks=mb_span(g,FIRST65,TRACKS65*STRIDE65);
    const unsigned char *map=mb_span(g,g->r[6],0x454);
    if(!tracks || !map || (g->r[6]<FIRST65+TRACKS65*STRIDE65 && g->r[6]+0x454>FIRST65))return;
    unsigned end108=mb_stage_end108(g,g->r[4]+12u)-FIRST65;
    for(;off<399u*220u && off<end108;off+=220u){
        unsigned char *b=tracks+off;
        if((b[0]|b[44]|b[88]|b[132]|b[176])<2)continue;
        unsigned i;
        for(i=0;i<5;i++){
            const unsigned char *p=b+i*44;
            if(p[0]>=2 && (!p[6] || s32_stage65(map+84+4*p[1])==-1))break;
        }
        if(i!=5)break;
        for(i=0;i<5;i++){
            unsigned char *p=b+i*44;
            if(p[0]<2)continue;
            uint32_t q[6];memcpy(q,p+16,sizeof q);
            q[0]+=q[2];q[1]+=q[3];q[2]+=q[4];
            if(!i){g->r[7]=q[2];g->r[2]=q[3];g->r[1]=q[3]+q[5];}
            else {g->r[2]=q[4];g->r[1]=q[5];}
            q[3]+=q[5];memcpy(p+16,q,16);
        }
    }
    if(off>=end108)off=399u*220u; /* Keep the PC's final group. */
    g->r[0]=FIRST65+6+off;
}

static __attribute__((noinline)) int translation65(X86Guest *g,unsigned addr,float *out){
    const unsigned char *p=mb_span(g,addr,64);
    if(!p)return 0;
    float m[16];
    memcpy(m,p,sizeof m);
    if(!(m[0]>=.25f && m[0]<=4.f && m[5]>=.25f && m[5]<=4.f) ||
       m[1] || m[2] || m[3] || m[4] || m[6] || m[7] || m[8] || m[9] ||
       m[10]!=1.f || m[11] || m[14] || m[15]!=1.f)return 0;
    out[0]=m[12];out[1]=m[13];out[2]=m[0];out[3]=m[5];
    return isfinite(out[0]) && isfinite(out[1]);
}
typedef struct {
    unsigned map,atlas,rows;
    float camera[4],origin[4],right,bottom;
} StageCamera65;

/* Specialization of 00406AE0 for the affine, non-projective 4B7CE7
   command below. Flags C0000000, zero shader arguments, positive X/Y
   scales and z=0 give four corners with w=1. The caller has already
   performed the same four clip comparisons. Never cache a texture
   handle or a transformed vertex between tracks. */
typedef struct { float x,y,z,w; uint32_t color,specular; float u,v; } Vertex90;
/* 00416110 and the contiguous, in-capacity branch of 004162B0.
   A foreground flake and its siblings can use the same pool but never
   share an entry. Keep the real 004C0220 call: it links in priority
   order and takes the texture reference. Alternate/expanding pools
   and any intercepted submission fall back before the first write. */
static int enqueue91(X86Guest *g,unsigned base,unsigned dest,unsigned layer,
                     const Vertex90 *vertices,unsigned texture){
    if(dest || !texture)return 0;
    unsigned bp=g->r[5];
    if(bp && ((g->r[7] && mb_span(g,bp,48) && RD32(g,bp+40)) ||
              (!g->r[7] && mb_span(g,bp,68) && RD32(g,bp+64)==RD32(g,0x74fea0))))return 0;
    const unsigned queue=0x5550a8;
    unsigned pool=RD32(g,queue+8),count=RD32(g,queue+24);
    if(!pool || !mb_span(g,pool,16) || RD32(g,pool) || RD32(g,pool+8)!=148 ||
       count>=RD32(g,pool+12))return 0;
    unsigned first=RD32(g,pool+4);
    if(!first || count>(UINT32_MAX-first)/148)return 0;
    unsigned entry=first+count*148;
    unsigned char *p=mb_span(g,entry,148);
    if(!p)return 0;
    unsigned head[2]={0,1};
    WR32(g,queue+16,RD32(g,queue+16)+1);
    WR32(g,queue+24,count+1);
    memcpy(p,head,8); /* Match both WR32 stores in f_00416110_enter. */
    memcpy(p+8,vertices,128);
    memcpy(p+136,&texture,4);
    p[140]=RD8(g,0x564b02);p[141]=RD8(g,0x56447f);
    WR16(g,entry+142,RD16(g,0x76e7c4));
    WR16(g,entry+144,RD16(g,0x767490));
    unsigned si=g->r[6];
    g->r[0]=layer;g->r[1]=RD32(g,queue);g->r[6]=entry;
    g->r[4]=base-32;WR32(g,base-32,0x41619fu);
    g_x86_insn=0x41619au;x86_call(g,0x4c0220u);
    g->r[6]=si;g->r[0]=1;
    return 1;
}
#include "petals94.inc"
#include "blossom94.inc"

static void stage_quad90(X86Guest *g,unsigned base,unsigned atlas,unsigned idx,unsigned key,
                         unsigned dest,unsigned layer,unsigned color,
                         float left,float top,float right,float bottom,int width,int height){
    /* 00406CFF. Leave texture allocation, eviction, lookup and reference
       ownership to the actual PC loader and queue. */
    unsigned request[5]={atlas,idx,key,0,0};
    memcpy(mb_span(g,base+172,20),request,20);
    g->r[2]=base+172;g->r[4]=base-4;
    WR32(g,base-4,0x406d04u);
    g_x86_insn=0x406cffu;x86_call(g,0x406750u);
    unsigned handle=g->r[0],tex=handle?RD32(g,handle):0;
    unsigned texture=tex?RD32(g,tex+8):0;
    float u=tex?rd_f32(g,tex+56):0.f,v=tex?rd_f32(g,tex+60):0.f;
    float u0=.25f*u,v0=.25f*v;
    /* Reproduce both x87 FSTP m32 rounding points, including the
       subtraction and subsequent addition of the quarter texel. */
    float u1=(float)((double)width*u-u0),v1=(float)((double)height*v-v0);
    u1+=u0;v1+=v0;
    Vertex90 vertices[4]={{left,top,0,1,color,0,u0,v0},{right,top,0,1,color,0,u1,v0},
                          {left,bottom,0,1,color,0,u0,v1},{right,bottom,0,1,color,0,u1,v1}};
    if(!enqueue91(g,base,dest,layer,vertices,texture)){
        memcpy(mb_span(g,base+200,128),vertices,128);
        WR32(g,base+328,texture);
        g->r[0]=dest;g->r[4]=base-12;
        WR32(g,base-12,0x406effu);WR32(g,base-8,base+192);WR32(g,base-4,layer);
        g_x86_insn=0x406efau;x86_call(g,0x416110u);
    }
    g->r[1]=0;g->r[4]=base-12;WR32(g,base-12,0x406f06u);
    g_x86_insn=0x406f01u;x86_call(g,0x4be950u);
    g->r[4]=base-16;WR32(g,base-16,0x406f0cu);WR32(g,base-12,g->r[0]);
    g_x86_insn=0x406f07u;x86_call(g,0x4bea20u);
    g->r[4]=base+348;
}

/* Repeated simple CG layers (e.g. BG16 tracks 5,7,9). Special FX, camera
 * rotation/shear, crossfades and the stateful brightness change still go
 * through 4B7060. No position, texture handle or clip decision survives
 * this call. The affine fast path keeps the original texture, queue and
 * shader state calls. Other paths retain the full 406AE0. */
static int layer65(X86Guest *g,const StageCamera65 *view,const unsigned char *t,
                   unsigned sp,unsigned dest,unsigned layer,unsigned fade){
    unsigned off=RD32(g,view->map+0x54+4*t[1]);
    unsigned rel=60+132*t[2];
    if(off>(32u<<20) || off+rel>(32u<<20) || view->map>UINT32_MAX-off-rel)return 0;
    const unsigned char *fr=mb_span(g,view->map+off+rel,21);
    if(!fr || fr[20] || fr[9]>3 || (t[8] && RD32(g,0x558604)))return 0;
    unsigned idx=(unsigned)s16_stage65(fr)-10000u;
    if(idx>=3000)return 0;
    unsigned k=RD32(g,view->atlas+0x410+4*idx);
    if(k>=3000 || view->rows>UINT32_MAX-k*88)return 0;
    const unsigned char *r=mb_span(g,view->rows+88*k,88);
    if(!r)return 0;
    int x0=s32_stage65(r+48),y0=s32_stage65(r+52);
    int x1=s32_stage65(r+56),y1=s32_stage65(r+60);
    if(x0 < -32768 || x1 > 32767 || x0>x1 || y0 < -32768 || y1 > 32767 || y0>y1)return 0;
    /* Translation of (1,1,0) at 4B70DB, parallax at 4B71C5, actor's
       integer offset and final screen origin at 4B7C36. Don't combine
       adjacent additions: these round to single precision separately. */
    float factor=(float)s16_stage65(t+10)*(1.f/256.f)-1.f;
    float sx=view->camera[2]*view->origin[2], sy=view->camera[3]*view->origin[3];
    float x=view->camera[0]+factor*(view->camera[2]+view->camera[0]);
    float y=view->camera[1]+factor*(view->camera[3]+view->camera[1]);
    x=(((s32_stage65(t+16)>>7)+s16_stage65(fr+2))*view->camera[2]+x)*view->origin[2]+view->origin[0];
    y=(((s32_stage65(t+20)>>7)+s16_stage65(fr+4))*view->camera[3]+y)*view->origin[3]+view->origin[1];
    unsigned alpha=fr[9]?fr[10]:255;
    if(t[8]){
        float brightness=rd_f32(g,0x766000);
        if(!(brightness>=0 && brightness<=1))return 0;
        alpha=(unsigned)((double)alpha*brightness);
    }
    WR8(g,0x564b02,1);WR8(g,0x56447f,1);
    /* Match all four strict comparisons in 4062F0. A sprite touching
       an edge must continue to the guest, even at zero visible area. */
    if(!alpha || x+sx*(x1-127)<0 || y+sy*(y1-223)<0 ||
       x+sx*(x0-128)>view->right || y+sy*(y0-224)>view->bottom)return 1;
    alpha=(unsigned)(((double)fade/255.)*alpha);
    unsigned mode=fr[9]==2?2:fr[9]==3?4:1;
    unsigned matrix=sp-0x300,cmd=sp-0x240;
    float m[16]={sx,0,0,0,0,sy,0,0,0,0,1,0,x,y,0,1};
    unsigned key=((RD32(g,0x54ce94)|0x7000u)<<16)|idx;
    unsigned vector=RD32(g,view->atlas+0x3304u);
    if(alpha && RD32(g,0x51b3ec)==0x10000ed0u && RD32(g,view->atlas) &&
       vector && mb_span(g,vector,16) && RD32(g,vector+12)){
        WR8(g,0x564b02,mode);
        if(mode==2 || t[9])WR8(g,0x56447f,2);
        stage_quad90(g,sp-0x350-344,view->atlas,idx,key,dest,layer,(alpha<<24)|0xeaeaeau,
                     sx*(x0-128)+x,sy*(y0-224)+y,sx*(x1-127)+x,sy*(y1-223)+y,
                     x1-x0+1,y1-y0+1);
        WR8(g,0x564b02,1);WR8(g,0x56447f,1);
        return 1;
    }
    unsigned args[17]={dest,layer,mode,(alpha<<24)|0xeaeaeau,0,~0u,key,0,0,0,0,0,0,
                       0xc0000000u,idx,matrix,view->atlas};
    memcpy(mb_span(g,matrix,64),m,64);memcpy(mb_span(g,cmd,68),args,68);
    if(mode==2 || t[9])WR8(g,0x56447f,2);
    g->r[4]=sp-0x350;WR32(g,g->r[4],0x4b7cec);WR32(g,g->r[4]+4,cmd);
    g_x86_insn=0x4b7ce7u;x86_call(g,0x406ae0u);
    WR8(g,0x564b02,1);WR8(g,0x56447f,1);
    return 1;
}
/* BG55's DropObj_Type=1 rotates (0,H) by the bearing of its velocity
 * plus a quarter turn. The lifted CRT acos path at 0050EE18 does not
 * implement FPATAN. Compute the same rotated vector directly as -H*v/|v|.
 * Keep all motion, respawns, camera scaling, line alpha and priority in
 * the guest. Only plain stage transforms can take this path. */
static int rain101(X86Guest *g,unsigned sp){
    if(RD32(g,0x76e7a4)!=2 || RD32(g,0x76e7a8)!=1 || RD32(g,0x74fd98)!=55)
        return 0;
    unsigned count=RD32(g,0x54ce98),height=RD32(g,0x74fec8);
    float cam[4],origin[4];
    if(!count || count>100 || !height || height>1024 ||
       !translation65(g,0x77c158,cam) || !translation65(g,0x77c058,origin))return 0;
    float sx=cam[2]*origin[2],sy=cam[3]*origin[3];
    float tx=cam[0]*origin[2]+origin[0],ty=cam[1]*origin[3]+origin[1];
    if(!(tx>=-65536 && tx<=65536 && ty>=-65536 && ty<=65536))return 0;
    const unsigned char *drops=mb_span(g,0x766008,44u*count);
    if(!drops)return 0;
    for(unsigned i=0;i<count;i++){
        float v[2],xy[2];
        memcpy(v,drops+44*i+28,8);memcpy(xy,drops+44*i,8);
        float speed=v[0]*v[0]+v[1]*v[1];
        if(!(speed>=.0001f && speed<=1048576.f && xy[0]>=-65536 && xy[0]<=65536 &&
             xy[1]>=-65536 && xy[1]<=65536))return 0;
    }
    unsigned ink=(RD32(g,0x54ce9c)<<24)|0xeaeaeau;
    unsigned z=RD32(g,0x76e7a0)?255:522;
    for(unsigned i=0;i<count;i++){
        float v[2],xy[2];
        memcpy(v,drops+44*i+28,8);memcpy(xy,drops+44*i,8);
        float scale=(float)height/__builtin_sqrtf(v[0]*v[0]+v[1]*v[1]);
        float x=xy[0]*sx+tx,y=xy[1]*sy+ty;
        float tailX=x-scale*v[0]*sx,tailY=y-scale*v[1]*sy;
        uint32_t packet[8]={0x4b5f2e,(int32_t)x,(int32_t)y,(int32_t)tailX,(int32_t)tailY,
                            ink,0xffffffu,z};
        memcpy(mb_span(g,sp-32,32),packet,32);
        g->r[4]=sp-32;g_x86_insn=0x4b5f29u;x86_call(g,0x4153b0u);
    }
    g->r[4]=sp;
    return 1;
}
/* In BG58 the ledge is DAT track 0 (priority 250, sprite 10000).
 * Use the live fighters, not menu/session IDs. A rematch, side swap,
 * or VS_CPU launch can retain an unrelated selection on this stage.
 * Split only G_AKIHA's own PAT. Keep the player, effects, HUD and
 * projected shadows at the original priorities. */
enum { GIANT_BACK104=253, GIANT_LEDGE104=254, GIANT_ARM104=255 };
/* Flush counts alongside the existing bout summary, never per frame. */
unsigned mb_giant_draws107,mb_ledge_draws107;
static int giantActor107(X86Guest *g,unsigned actor){
    return (actor==0x555134 || actor==0x555134+0xafc) &&
           RD32(g,actor-4) && RD8(g,actor+1)==16;
}
static int giantStage107(X86Guest *g){
    return RD32(g,0x54ce90)==58 && RD32(g,0x55d1d0)==1 &&
           (giantActor107(g,0x555134) || giantActor107(g,0x555134+0xafc));
}
void mb_giant_layers104(X86Guest *g){
    unsigned cmd=g->r[7];
    if(RD32(g,0x54ce90)!=58 || RD32(g,0x55d1d0)!=1 ||
       !giantActor107(g,g->r[6]) || !mb_span(g,cmd,0x50) || RD32(g,cmd))return;
    /* 0041A63F supplies the GiantFlag=2 override at +34. 004062A1
       selects it for PAT priority >=128, keeping lower values on +04.
       This command is a temporary on the guest stack, not pose data. */
    if(RD32(g,cmd+0x34)!=0x10d)return;
    ++mb_giant_draws107;
    WR32(g,cmd+4,GIANT_ARM104);
    WR32(g,cmd+0x34,GIANT_BACK104);
}
/* The original stage walker is used with occupied guest buckets. Its
 * 004B90DE call passes the same track and priority as the fast path. */
void mb_giant_ledge107(X86Guest *g){
    unsigned sp=g->r[4];
    if(!mb_span(g,sp,24) || RD32(g,sp+16)!=10 || !giantStage107(g))return;
    unsigned pos=RD32(g,sp+8)-FIRST65;
    if(pos>=TRACKS65*STRIDE65 || pos%STRIDE65)return;
    const unsigned char *t=mb_span(g,FIRST65+pos,STRIDE65);
    if(t && t[0]>=2 && !t[1] && !t[8] && s16_stage65(t+12)==250){
        ++mb_ledge_draws107;
        WR32(g,sp+16,GIANT_LEDGE104);
    }
}
int mb_stage_draw65(X86Guest *g){
    unsigned sp=g->r[4],map=RD32(g,0x750830),atlas=RD32(g,0x74fea0);
    unsigned scene88=RD32(g,0x55d1d0);
    /* WinnerDemo retains the same animated DAT in the background.
       Reuse the battle draw path only while its two map IDs agree.
       Loading, detached demos and out-of-range IDs keep the PC path. */
    unsigned selected100=RD32(g,0x54ce90);
    int result100=scene88==5 && selected100>0 && selected100<60 &&
                  selected100==RD32(g,0x74fd98);
    /* GB 55 can also be redrawn from scene 10 while the script fades. */
    int rainScene101=scene88==10 && selected100==55 && RD32(g,0x74fd98)==55;
    if(!map || !atlas || (scene88!=1 && scene88!=9 && !result100 && !rainScene101) || !mb_span(g,map,0x454) ||
       !mb_span(g,atlas,0x330c) || sp<0x10000u || !mb_span(g,sp-0x1000,0x100c))return 0;
    const unsigned char *tracks=mb_span(g,FIRST65,STRIDE65*TRACKS65);
    const unsigned char *buckets=mb_span(g,0x74fed0,8*PRIORITIES65);
    float opacity=rd_f32(g,sp+8);
    if(!tracks || !buckets || !(opacity>=0 && opacity<=1))return 0;
    /* Never take over a PC list in progress or an unfamiliar priority. */
    /* Read all original bucket words before taking ownership. Four
       at a time avoids a compare-and-branch per empty bucket. */
    for(unsigned i=0;i<2*PRIORITIES65;i+=4){
        unsigned v[4];memcpy(v,buckets+4*i,sizeof v);
        if(v[0]|v[1]|v[2]|v[3])return 0;
    }
    uint16_t heads[2*PRIORITIES65]={0},links[TRACKS65];
    enum { GROUP87=(PRIORITIES65+31)/32 };
    uint32_t occupied87[2][GROUP87]={{0}};
    unsigned live=0;
    /* Direct draws scan the entire array. On 4B959B the two arguments
       put the called stack pointer eight bytes below the update stack. */
    unsigned limit108=(mb_stage_end108(g,sp+8u)-FIRST65)/STRIDE65;
    for(unsigned row=0;row<limit108;row+=8){
      const unsigned char *q=tracks+row*STRIDE65;
      if((q[0]|q[44]|q[88]|q[132]|q[176]|q[220]|q[264]|q[308])<2)continue;
      for(unsigned i=row;i<row+8;i++){
        const unsigned char *t=tracks+i*STRIDE65;
        if(t[0]<2)continue;
        unsigned z=(unsigned)s16_stage65(t+12);
        if(z>=PRIORITIES65)return 0;
        if(t[8]){if(!opacity)continue;z+=PRIORITIES65;}
        else if(z==255)z+=24;
        unsigned local=t[8]?z-PRIORITIES65:z;
        occupied87[t[8]!=0][local>>5]|=1u<<(local&31);
        links[i]=heads[z];heads[z]=(uint16_t)(i+1);++live;
      }
    }
    unsigned regs[8];memcpy(regs,g->r,sizeof regs);
    unsigned site=g_x86_insn,cur=g_x86_cur,skip=0,dest=RD32(g,sp+4);
    if(!RD32(g,0x76e7a0)){
        g->r[4]=sp-56;WR32(g,g->r[4],0x4b8f9b);
        g_x86_insn=0x4b8f96u;x86_call(g,0x4b7d80u);
        skip=g->r[0];
    }
    unsigned front=RD32(g,0x76e7a0)?200u:600u;
    int giant104=selected100==58 && giantStage107(g);
    unsigned fade=(unsigned)((double)opacity*255.);
    StageCamera65 view={map,atlas,RD32(g,atlas+0x32f4)};
    for(int pass=1;pass>=0;--pass){
        /* Affine validation is independent of the population. Complex
           tracks still use the lifted entry and its guest matrix calls. */
        int simple=live && !skip && view.rows &&
            translation65(g,0x77c158,view.camera) && translation65(g,0x77c058,view.origin);
        view.right=rd_f32(g,0x53d7fc);view.bottom=rd_f32(g,0x53d7f8);
        /* Walk only nonempty priorities in the original high-to-low order.
           Within a bucket retain the guest's reverse track order. */
        for(int group=GROUP87-1;group>=0;--group){
          uint32_t mask=occupied87[pass][group];
          while(mask){
            int bit=31-__builtin_clz(mask),z=32*group+bit;
            mask^=1u<<bit;
            if(skip && z!=(pass?255:279))continue;
            for(unsigned link=heads[pass*PRIORITIES65+z];link;link=links[link-1]){
                unsigned pos=(link-1)*STRIDE65,layer=pass?front:10;
                if(giant104 && !pass && z==250 && !tracks[pos+1]){
                    layer=GIANT_LEDGE104;
                    ++mb_ledge_draws107;
                }
                if(skip && s16_stage65(tracks+pos+12)!=255)continue;
                if(simple && layer65(g,&view,tracks+pos,sp-76,dest,layer,pass?fade:255))continue;
                g->r[4]=sp-76;
                WR32(g,sp-76,pass?0x4b9098:0x4b90e3);WR32(g,sp-72,dest);
                WR32(g,sp-68,FIRST65+pos);WR32(g,sp-64,pass?((fade<<24)|0xffffffu):~0u);
                WR32(g,sp-60,layer);WR32(g,sp-56,skip);
                g_x86_insn=pass?0x4b9093u:0x4b90deu;x86_call(g,0x4b7060u);
            }
          }
        }
        if(pass && !skip && !(selected100==55 && rain101(g,sp-56-0x204))){
            g->r[4]=sp-56;WR32(g,g->r[4],0x4b90b1);
            g_x86_insn=0x4b90acu;x86_call(g,0x4b5cc0u);
        }
    }
    memcpy(g->r,regs,sizeof regs);g->r[4]=sp+4;
    g_x86_cur=cur;g_x86_insn=site;
    return 1;
}
#endif

/* Only for a loaded local stage. Keep PC pause/stop and screen-effect
 * gates inside 4B9540. The optional static-stage switch is scoped to this
 * call. A completely cleared track list can be rebuilt from the live
 * program with 4B6E00. Never borrow pointers from a previous stage. */
extern void f_004B9540(X86Guest *);
extern void f_004B6E00(X86Guest *);
extern int d9_frame_count;
void mb_stage_tick33(X86Guest *g){
    static unsigned previous,master,owner,restarted,had_tracks,lines;
    unsigned map=RD32(g,0x750830),atlas=RD32(g,0x74fea0),tick=RD32(g,0x76e79c);
    unsigned c=RD32(g,0x554140),p=(c && mb_span(g,c,0x168))?c+0x164:0;
    unsigned before=RD32(g,0x5550c0),cfg=p?RD32(g,p):0;
    if(master!=map || owner!=atlas || tick<=previous){
        restarted=had_tracks=0;master=map;owner=atlas;
    }
    previous=tick;
    int log=tick==0 || tick==96 || tick==256 || (tick%120u)==0;
    if(!RD8(g,0x750840) && had_tracks && !restarted && mb_span(g,map,0x454) &&
       !RD32(g,0x562a70) && !RD8(g,0x55d203) && !RD32(g,0x562a48)){
        unsigned n=0;
        while(n<2000 && !RD8(g,0x750840+44*n))++n;
        if(n==2000 && g->r[4]>8 && mb_span(g,g->r[4]-4,4)){
            uint32_t saved[8];memcpy(saved,g->r,sizeof saved);
            g->r[4]-=4;WR32(g,g->r[4],0x4238c5u);
            f_004B6E00(g);
            memcpy(g->r,saved,sizeof saved);restarted=log=1;
        }
    }
    extern unsigned mb_map_check34(X86Guest *,uint32_t);
    mb_map_check34(g,atlas);
    if(cfg)WR32(g,p,0);
    f_004B9540(g);
    if(cfg)WR32(g,p,cfg);
    if(RD8(g,0x750840)>=2)had_tracks=1;
    if(log && lines++<96){
        unsigned active=0,after=RD32(g,0x5550c0),fx=0,ttl=0;
        for(unsigned j=0;j<2000;j++)active+=RD8(g,0x750840+44*j)>=2;
        for(unsigned j=0;j<1000;j++){
            unsigned v=0x67bde8+j*0x33c;
            if(RD8(g,v) && RD8(g,v+9)==31){++fx;ttl=RD32(g,v+28);}
        }
        fprintf(stderr,"[r65-stage] frame=%d tick=%u map=%08X atlas=%08X cfg=%u active=%u quads=%u restart=%u brightness=%08X cpu=%u,%u fx31=%u ttl=%u\n",
            d9_frame_count,tick,map,atlas,cfg,active,after-before,restarted,RD32(g,0x766000),RD8(g,0x555137),RD8(g,0x555c33),fx,ttl);
    }
}

#if (defined(__vita__) && defined(__arm__)) || defined(MB_PERF66_TEST)
extern unsigned mb_fx_pixels66(unsigned,unsigned char *,unsigned);
#else
#define mb_fx_pixels66(index,dst,bytes) 0u
#endif

/* 004AFBDD can request 14 successive full-screen frames. Reuse the
   indexed package descriptor. A failed or partial transfer never escapes
   to the decoder: restart each loose-file fallback at byte zero. */
static int fx_read52(const char *path,unsigned char *dst,unsigned bytes){
    if(!dst || !bytes)return 0;
#if defined(__vita__) || defined(MB_FX52_TEST)
    extern int mb_fast_read52(const char *,void *,unsigned);
    if(mb_fast_read52(path,dst,bytes))return 1;
#endif
    pal_file *fp=pal_open(path,"rb");
    if(!fp)return 0;
    unsigned got=0;
    if(pal_size(fp)==bytes)while(got<bytes){
        size_t n=pal_read(dst+got,bytes-got,fp);
        if(!n || n>bytes-got)break;
        got+=(unsigned)n;
    }
    pal_close(fp);
    return got==bytes;
}

uint32_t mb_ko_proxy35(X86Guest *g,unsigned key){
    extern int mb_ko_dds35(const unsigned char *,unsigned,unsigned char *,unsigned,unsigned);
    static uint32_t sheet[4];
    if(key>=4)return 0;
    unsigned w=512,h=key<2?512:128,sz=128+h*w;
    extern int mb_lockable_texture(X86Guest*,uint32_t);
    if(sheet[key] && RD32(g,sheet[key])==sheet[key]+8 &&
       mb_lockable_texture(g,sheet[key]+8))return sheet[key];
    char path[256];
    int n=snprintf(path,sizeof path,"%s/0003/KO_LOGO%02u.DDS",g_ext_root,key);
    if(n<1 || n>=(int)sizeof path)return 0;
    uint32_t t=d9_tex_create(g,w,h);
    uint32_t addr=t?mb_texture_pixels(g,t,w,h):0;
    unsigned char *dst=addr?mb_span(g,addr,4*w*h):NULL;
    int ok=mb_fx_pixels66(25+key,dst,4*w*h);
    if(!ok && dst){
        unsigned char *raw=malloc(sz);
        ok=fx_read52(path,raw,sz) && mb_ko_dds35(raw,sz,dst,w,h);
        free(raw);
    }
    uint32_t p=ok?hle_heap_alloc_noreuse(80):0;
    unsigned char *block=mb_span(g,p,80);
    if(!p || !block){if(t)mb_cg_tex_release(t);return 0;}
    memset(block,0,80);
    WR32(g,p,p+8);WR32(g,p+8,w);WR32(g,p+12,h);
    WR32(g,p+16,t);WR32(g,p+20,t+64);WR32(g,p+24,21);WR32(g,p+28,1);
    WR32(g,p+48,w);WR32(g,p+52,h);
    float uv[]={1.f/w,1.f/h};memcpy(block+64,uv,8);
    sheet[key]=p;
    fprintf(stderr,"[r65-ko] logo=%u tex=%08X size=%ux%u\n",key,t,w,h);
    return p;
}

uint32_t mb_landing36(X86Guest *g){
    extern int mb_lockable_texture(X86Guest*,uint32_t);
    static uint32_t saved;
    if(saved && RD32(g,saved)==saved+8 && mb_lockable_texture(g,saved+8))return saved;
    const unsigned w=256,h=256,sz=1048632;
    char path[256];
    int n=snprintf(path,sizeof path,"%s/0003/RINGEFF.BMP",g_ext_root);
    if(n<1 || n>=(int)sizeof path)return 0;
    uint32_t t=d9_tex_create(g,w,h);
    uint32_t addr=t?mb_texture_pixels(g,t,w,h):0;
    unsigned char *dst=addr?mb_span(g,addr,4*w*h):NULL;
    unsigned live=mb_fx_pixels66(29,dst,4*w*h);
    if(!live && dst){
        unsigned char *raw=malloc(sz);
        int ok=fx_read52(path,raw,sz);
        /* DIB is bottom-up, 32-bit BI_RGB with an alpha channel. Sample
           only the original first quadrant. Keep zero-alpha texels black
           on additive paths and remove unrelated artwork outside that mask. */
        uint32_t off=0,sw=0,sh=0,comp=0;
        if(ok){
            memcpy(&off,raw+10,4);memcpy(&sw,raw+18,4);memcpy(&sh,raw+22,4);
            memcpy(&comp,raw+30,4);
            ok=raw[0]=='B' && raw[1]=='M' && sw==512 && sh==512 && raw[28]==32 &&
               !comp && off>=54 && off<=sz-512*512*4;
        }
        if(ok)for(unsigned y=0;y<256;y++)for(unsigned x=0;x<256;x++){
            const unsigned char *src=raw+off+4*((511-y)*512+x);
            unsigned char *px=dst+4*(y*256+x);
            px[0]=px[1]=px[2]=src[3]?255:0;
            px[3]=src[3];live+=!!px[3];
        }
        free(raw);
    }
    int ok=live && live<65536;
    uint32_t p=ok?hle_heap_alloc_noreuse(80):0;
    unsigned char *block=mb_span(g,p,80);
    if(!p || !block){if(t)mb_cg_tex_release(t);return 0;}
    memset(block,0,80);
    WR32(g,p,p+8);WR32(g,p+8,w);WR32(g,p+12,h);
    WR32(g,p+16,t);WR32(g,p+20,t+64);WR32(g,p+24,21);WR32(g,p+28,1);
    WR32(g,p+48,w);WR32(g,p+52,h);
    float uv[]={1.f/w,1.f/h};memcpy(block+64,uv,8);
    saved=p;
#if defined(__vita__) && defined(__arm__) && defined(MB_VITA)
    extern void mb_ring117(uint32_t);
    mb_ring117(t);
#endif
    fprintf(stderr,"[r65-ring] mask=%u tex=%08X pixels=%08X\n",live,t,addr);
    return p;
}

/* The old 4AF4E0 loader is stubbed out. Supply lengths for the original
 * 4AF910 timer and stream the indexed frame requested by 4AFBDD. Never
 * expose the reusable texture to the PC table destructor. */
uint32_t mb_ko_frame38(X86Guest *g,unsigned bank,unsigned index){
    extern int mb_ko_dds35(const unsigned char *,unsigned,unsigned char *,unsigned,unsigned);
    extern int mb_lockable_texture(X86Guest*,uint32_t);
    enum { W=640,H=480,SZ=128+W*H };
    if(bank>1 || index>=(bank?11u:14u))return 0;
    static struct { uint32_t handle,key; } slot[2];
    unsigned k=index&1u,key=bank*20+index+1;
    uint32_t p=slot[k].handle;
    if(p && (RD32(g,p)!=p+8 || !mb_lockable_texture(g,p+8)))p=slot[k].handle=0;
    if(p && slot[k].key==key)return p;
    char path[256];
    int n=snprintf(path,sizeof path,"%s/0003/KO_EF%02u%02u.DDS",g_ext_root,bank,index);
    if(n<1 || n>=(int)sizeof path)return 0;
    uint32_t tex=p?RD32(g,p+16):d9_tex_create(g,W,H);
    uint32_t addr=tex?mb_texture_pixels(g,tex,W,H):0;
    unsigned char *dst=addr?mb_span(g,addr,W*H*4):NULL;
    slot[k].key=0;
    int ok=mb_fx_pixels66((bank?14:0)+index,dst,W*H*4);
    if(!ok && dst){
        unsigned char *raw=malloc(SZ);
        ok=fx_read52(path,raw,SZ) && mb_ko_dds35(raw,SZ,dst,W,H);
        free(raw);
    }
    if(!ok){if(tex && !p)mb_cg_tex_release(tex);return 0;}
    if(!p){
        p=hle_heap_alloc_noreuse(80);
        unsigned char *block=p?mb_span(g,p,80):NULL;
        if(!block){mb_cg_tex_release(tex);return 0;}
        memset(block,0,80);
        WR32(g,p,p+8);WR32(g,p+8,W);WR32(g,p+12,H);
        WR32(g,p+16,tex);WR32(g,p+20,tex+64);WR32(g,p+24,21);WR32(g,p+28,1);
        WR32(g,p+48,W);WR32(g,p+52,H);
        float uv[]={1.f/W,1.f/H};memcpy(block+64,uv,8);
        slot[k].handle=p;
    }
    slot[k].key=key;
    if(!index || index==(bank?10u:13u))
        fprintf(stderr,"[r65-ko-fx] set=%u frame=%u texture=%08X\n",bank,index,tex);
    return p;
}
