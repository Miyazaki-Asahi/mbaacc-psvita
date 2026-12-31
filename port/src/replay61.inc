/* ReplayVS data for the native 00440F50 controller. 00446C90 on PC
 * issues three WriteFile calls per pad event and reports success even
 * on open/write failure. Batch the same field order, never host pointers.
 * Use a checksum trailer after the final round (ignored by the PC reader).
 * Only manage names created here, never user paths from replay data. */
#ifndef TEST_REPLAY61
#include <psp2/io/dirent.h>
#include <psp2/io/stat.h>
#include <psp2/io/fcntl.h>
#define REPDIR61 "ux0:data/mbaacc/gamedata/ReplayVS"
#else
#include <dirent.h>
#include <errno.h>
#endif
#define REC61 0x77bf34u
enum { maxRounds61=32, maxBytes61=5*1024*1024 };
static unsigned nextRep61;
static int playReady61;
static unsigned int word61(const void *p){
    unsigned v;memcpy(&v,p,4);return v;
}
static int repName61(const char *s){
    if(s[0]!='R' || strlen(s)!=11 || strcmp(s+7,".rep"))return 0;
    int k=0;
    for(int i=1;i<=6;i++){
        if(s[i]<'0' || s[i]>'9')return 0;
        k=10*k+s[i]-'0';
    }
    return k;
}
static void repPath61(char *path,unsigned id){
    snprintf(path,96,REPDIR61 "/R%06u.rep",id);
}
static int repOrder61(const void *a,const void *b){
    return *(const int*)b-*(const int*)a;
}
static int repList61(int **list){
    int n=0,cap=0,rc=0;
    *list=NULL;
#ifndef TEST_REPLAY61
    int handle=sceIoDopen(REPDIR61);
    if(handle<0){
        if(sceIoMkdir(REPDIR61,0777)<0)return -1;
        handle=sceIoDopen(REPDIR61);
        if(handle<0)return -1;
    }
    SceIoDirent entry;
    for(;;){
        memset(&entry,0,sizeof entry);
        rc=sceIoDread(handle,&entry);
        if(rc<=0)break;
        int id=repName61(entry.d_name);
#else
    DIR *dir=opendir(REPDIR61);
    if(!dir)return -1;
    for(;;){
        errno=0;struct dirent *e=readdir(dir);
        if(!e){rc=errno?-1:0;break;}
        int id=repName61(e->d_name);
#endif
        if(!id)continue;
        if(n==cap){
            int *newList=realloc(*list,(cap?2*cap:32)*sizeof(int));
            if(!newList){rc=-1;break;}
            *list=newList;cap=cap?2*cap:32;
        }
        (*list)[n++]=id;
    }
#ifndef TEST_REPLAY61
    sceIoDclose(handle);
#else
    closedir(dir);
#endif
    if(rc<0){free(*list);*list=NULL;return -1;}
    if(n>1)qsort(*list,n,sizeof(int),repOrder61);
    return n;
}
static int removeRep61(unsigned id){
    if(!id || id>999999)return 0;
    char path[96];repPath61(path,id);
#ifndef TEST_REPLAY61
    return sceIoRemove(path)>=0;
#else
    return !remove(path);
#endif
}
static unsigned repNext61(void){
    int *list=NULL,n=repList61(&list);
    unsigned id=n<0?0:n?list[0]+1:1;
    free(list);
    return id<=999999?id:0;
}
static unsigned repHash61(unsigned h,const unsigned char *p,unsigned bytes){
    while(bytes--)h=(h^*p++)*16777619u;
    return h;
}
typedef struct {
    FILE *file;
    unsigned bytes,hash;
} RepSink61;
static int repWrite61(RepSink61 *s,const void *p,unsigned n){
    if(!n)return 1;
    if(!p || n>maxBytes61-s->bytes || fwrite(p,1,n,s->file)!=n)return 0;
    s->hash=repHash61(s->hash,p,n);s->bytes+=n;return 1;
}
/* Byte 15 is outside the PC signature. 53h is already reserved for
 * R63/R64 Saber files. Only interpret a system marker after checksum
 * validation, and only while the PC controller is in playback mode. */
#if defined(MB_VITA) && !defined(TEST_REPLAY61)
/* 71/72 were recorded under the R73 combat rules. 75/76 are the
 * same two presentations with stock AACC combat. Keep the AACC 00
 * and pre-R65 Saber 53 tags unchanged. */
static int replaySystem73,replayRules74;
int mb_replay_rules74(void){
    return g_valid_guest && RD32(g_valid_guest,0x77bf2c)==2 ? replayRules74:0;
}
extern int mb_system73(void);
int mb_replay_system73(void){
    return g_valid_guest && RD32(g_valid_guest,0x77bf2c)==2 ? replaySystem73:-1;
}
#endif
static int repValidHeader61(const unsigned char *header){
    if(memcmp(header,"MBAAReplayFile",15) || word61(header+16)!=0xc0000004u)return 0;
    for(int i=0x3c;i<0x5c;i+=0x10){
        unsigned who=word61(header+i+4),style=word61(header+i+8);
        if(who>=128 || word61(header+i+12)>=36)return 0;
        if(style>2 && !(style==8 && who==53) &&
           !(style==9 && (who==16 || who==58 || who==59 || who==72 || who==73 || who==85)))return 0;
    }
    return 1;
}
static int packRounds61(X86Guest *g, RepSink61 *s){
    unsigned char header[96];
    unsigned start=RD32(g,REC61+0x64),end=RD32(g,REC61+0x68),nr=(end-start)/0x140;
    if(!nr || nr>maxRounds61 || (end-start)%0x140 || !mb_span(g,start,end-start))return 0;
    memcpy(header,mb_span(g,REC61+4,92),92);
    /* The guest CRT initializer for CReplayFile is not run at boot. */
    memcpy(header,"MBAAReplayFile",15);header[15]=0;
#if defined(MB_VITA) && !defined(TEST_REPLAY61)
    int system=mb_system73();
    if(system==1 || system==2)header[15]=0x74+system;
#endif
    unsigned version=0xc0000004u;memcpy(header+16,&version,4);
    memcpy(header+92,&nr,4);
    if(!repValidHeader61(header) || !repWrite61(s,header,96))return 0;
    for(unsigned r=start;r<end;r+=0x140){
        if(!repWrite61(s,mb_span(g,r,0x8c),0x8c))return 0;
        unsigned pads=RD32(g,r+0x120);
        if(RD32(g,r+0x124)-pads!=128 || !mb_span(g,pads,128))return 0;
        for(int j=0;j<4;j++){
            unsigned p=pads+j*32,b=RD32(g,p+4),e=RD32(g,p+8),n=(e-b)/8;
            if(n>120000 || (e-b)%8 || !repWrite61(s,&n,4))return 0;
            const unsigned char *src=mb_span(g,b,e-b);
            if(n && !src)return 0;
            /* 00445700 stores the two action bytes in reverse order,
             * omits native padding, then stores the duration. */
            while(n){
                unsigned char batch[256*6];unsigned k=n>256?256:n;
                for(unsigned i=0;i<k;i++,src+=8){
                    batch[6*i]=src[1];batch[6*i+1]=src[0];
                    memcpy(batch+6*i+2,src+4,4);
                }
                if(!repWrite61(s,batch,6*k))return 0;
                n-=k;
            }
        }
        unsigned b=RD32(g,r+0x134),bytes=RD32(g,r+0x138)-b,n=bytes/4;
        if(bytes%4 || n>120000 || !repWrite61(s,&n,4) ||
           !repWrite61(s,mb_span(g,b,bytes),bytes) || !repWrite61(s,mb_span(g,r+0x8c,144),144))return 0;
    }
    unsigned trailer[2]={0x31365652u,s->hash};
    return fwrite(trailer,1,8,s->file)==8;
}
static int repSave61(X86Guest *g,unsigned id){
    if(!id || id>999999 || !mb_span(g,REC61,0xb0))return 0;
    char path[96],tmp[104];repPath61(path,id);
    snprintf(tmp,sizeof tmp,"%s.part",path);
    FILE *existing=fopen(path,"rb");
    if(existing){fclose(existing);return 0;}
    RepSink61 s={fopen(tmp,"wb"),0,2166136261u};
    if(!s.file)return 0;
    int ok=packRounds61(g,&s);
    if(fclose(s.file))ok=0;
#ifndef TEST_REPLAY61
    if(ok && sceIoRename(tmp,path)>=0)return 1;
    sceIoRemove(tmp);
#else
    if(ok && !rename(tmp,path))return 1;
    remove(tmp);
#endif
    return 0;
}
/* Decode to a detached guest vector. Only commit once all records have
 * passed structural checks. Memory stays owned by the PC replay manager;
 * its normal 00440A60 release on the next match can free every vector. */
typedef struct {
    unsigned char header[96];
    unsigned root,n;
} RepReady61;
static RepReady61 staged61;
static unsigned repAlloc61(X86Guest *g,unsigned bytes){
    if(!bytes)return 0;
    unsigned p=hle_heap_alloc(bytes);
    unsigned char *m=mb_span(g,p,bytes);
    if(!p || !m){if(p)hle_heap_free(p);return 0;}
    memset(m,0,bytes);
    return p;
}
static unsigned repVector61(X86Guest *g,unsigned v,unsigned bytes){
    unsigned p=repAlloc61(g,bytes);
    WR32(g,v+4,p);WR32(g,v+8,p?p+bytes:0);WR32(g,v+12,p?p+bytes:0);
    return p;
}
static void repDiscard61(X86Guest *g,RepReady61 *a){
    if(!a->root)return;
    for(unsigned i=0;i<a->n;i++){
        unsigned r=a->root+i*0x140,pads=RD32(g,r+0x120),hashes=RD32(g,r+0x134);
        if(pads){
            for(int j=0;j<4;j++){
                unsigned p=RD32(g,pads+j*32+4);
                if(p)hle_heap_free(p);
            }
            hle_heap_free(pads);
        }
        if(hashes)hle_heap_free(hashes);
    }
    hle_heap_free(a->root);a->root=0;
}
static int repDecode61(X86Guest *g,RepReady61 *a,const unsigned char *p,unsigned len){
    if(len<96+304+8 || len>maxBytes61+8 || !repValidHeader61(p) ||
       word61(p+len-8)!=0x31365652u ||
       word61(p+len-4)!=repHash61(2166136261u,p,len-8))return 0;
    const unsigned char *end=p+len-8;
    memcpy(a->header,p,96);a->n=word61(p+92);p+=96;
    if(!a->n || a->n>maxRounds61 || !(a->root=repAlloc61(g,0x140*a->n)))return 0;
    for(unsigned i=0;i<a->n;i++){
        unsigned r=a->root+i*0x140;
        if(end-p<304)goto failed;
        memcpy(mb_span(g,r,0x8c),p,0x8c);p+=0x8c;
        unsigned pads=repVector61(g,r+0x11c,4*32);
        if(!pads)goto failed;
        for(int j=0;j<4;j++){
            if(end-p<4)goto failed;
            unsigned n=word61(p);p+=4;
            if(n>120000 || end-p<6*n)goto failed;
            if(!n)continue;
            unsigned dst=repVector61(g,pads+j*32,n*8);
            if(!dst)goto failed;
            unsigned char *m=mb_span(g,dst,n*8);
            for(unsigned k=0;k<n;k++,m+=8,p+=6){
                m[0]=p[1];m[1]=p[0];memcpy(m+4,p+2,4);
            }
        }
        if(end-p<148)goto failed;
        unsigned n=word61(p);p+=4;
        if(n>120000 || end-p<4*n+144)goto failed;
        if(n){
            unsigned dst=repVector61(g,r+0x130,n*4);
            if(!dst)goto failed;
            memcpy(mb_span(g,dst,4*n),p,4*n);p+=4*n;
        }
        /* 441010 restores at most ten 32-bit values per character. */
        if(word61(p+12)>10 || word61(p+12+52)>10)goto failed;
        memcpy(mb_span(g,r+0x8c,144),p,144);p+=144;
    }
    if(p==end)return 1;
failed:
    repDiscard61(g,a);
    return 0;
}
static int repPrepare61(X86Guest *g,unsigned id){
    if(!g || !id || id>999999 || staged61.root || !mb_span(g,REC61,0xb0))return 0;
    char path[96];repPath61(path,id);
    FILE *f=fopen(path,"rb");if(!f)return 0;
    long len=fseek(f,0,SEEK_END)?-1:ftell(f);
    unsigned char *data=len>=408 && len<=maxBytes61+8?malloc((size_t)len):NULL;
    int ok=data && !fseek(f,0,SEEK_SET) && fread(data,1,len,f)==(size_t)len;
    fclose(f);
    ok=ok && repDecode61(g,&staged61,data,(unsigned)len);
    free(data);return ok;
}
/* The four VS save notices go through the desktop CRT formatter, then
 * GDI. Keep the original result widget, input, transitions and destructor.
 * Only replace these two text calls. A nonzero low 20 bits is the file id.
 * The notification is scoped to the one live +BC child of the VS menu. */
static unsigned repBox64,repStatus64;
unsigned mb_rep_notice64(unsigned box){
    return box && box==repBox64?repStatus64:0;
}
static int repNotice64(X86Guest *g,unsigned target,unsigned ret){
    unsigned sp=g->r[4],owner=RD32(g,0x774c38);
    if(!mb_span(g,owner,0xe0) || RD32(g,owner)!=0x538cc8 || owner!=g->r[3])return 0;
    unsigned box=RD32(g,owner+0xbc);
    if(!mb_span(g,box,0xc8) || RD32(g,box)!=0x538cf8 || RD32(g,box+0xc4))return 0;
    if(target==0x4d8ca0){
        /* 00482947 calls +2C with one argument (thiscall). No GDI
         * texture is acquired. The normal destructor sees a null +C4. */
        if(ret!=0x482949 || box!=g->r[1] || !mb_rep_notice64(box))return 0;
        g->r[0]=1;g->r[4]=sp+8;return 1;
    }
    unsigned fmt=RD32(g,sp+4),kind;
    const char *label;
    if(ret==0x48286d && fmt==0x538bdc){kind=1;label="Saved";}
    else if(ret==0x4828fc && fmt==0x538c28){kind=2;label="Already saved";}
    else if(ret==0x48289e && fmt==0x538c00){kind=3;label="Save failed";}
    else if(ret==0x482762 && fmt==0x538b9c){kind=4;label="Match too long";}
    else return 0;
    unsigned id=0,dst=g->r[6];
    if(kind<=2){
        const char *name=(const char*)mb_span(g,RD32(g,sp+8),12);
        if(name && !name[11])id=repName61(name);
    }
    /* Return a short MSVC string to the original copy and cleanup calls.
     * 004C1EC0 is cdecl. The caller discards its variable arguments. */
    unsigned char *obj=mb_span(g,dst,28);
    if(!obj)return 0;
    unsigned len=strlen(label);
    memset(obj,0,28);memcpy(obj+4,label,len);
    WR32(g,dst+20,len);WR32(g,dst+24,15);
    repBox64=box;repStatus64=(kind<<20)|id;
    g->r[0]=dst;g->r[4]=sp+4;return 1;
}
static int repSaveHook61(X86Guest *g,unsigned target){
    unsigned sp=g->r[4];
    if(!mb_span(g,sp,12) || RD32(g,0x55d1d0)!=5)return 0;
    unsigned ret=RD32(g,sp);
    if(target==0x4c1ec0 || target==0x4d8ca0)return repNotice64(g,target,ret);
    if(target==0x441350 && (ret==0x4827b9 || ret==0x4827f0)){
        /* Output parameter is a freshly constructed MSVC small string.
         * Avoid the unsupported timestamp/name template on this host. */
        unsigned dst=g->r[7];
        unsigned char *obj=mb_span(g,dst,28);
        if(!obj)return 0;
        nextRep61=repNext61();
        memset(obj,0,28);snprintf((char*)obj+4,16,"R%06u.rep",nextRep61);
        WR32(g,dst+20,11);WR32(g,dst+24,15);
        g->r[0]=dst;g->r[4]=sp+8;return 1;
    }
    if(target==0x446c90 && ret==0x482843 && RD32(g,sp+4)==REC61){
        int ok=repSave61(g,nextRep61);
        trace51("VS save id/ok/size",nextRep61,ok,RD32(g,REC61+0x68)-RD32(g,REC61+0x64));
        nextRep61=0;
        g->r[0]=ok;g->r[4]=sp+12;return 1;
    }
    return 0;
}
/* Local VS only. 004825A0 selects state 5 on the SAVE_REPLAY edge
 * (or its auto-save tick). The following tick would divert all input to
 * a desktop modal child. Finish the command at 0043AADD, between update
 * and draw, while the original menu and its cursor still own this frame.
 * Do not consume the draw call or send a synthetic confirm/cancel. */
static unsigned repOwner72,repLine72,repTick72,repCursor72;
static unsigned repIndex72(X86Guest *g,unsigned m){
    unsigned vec=RD32(g,m+0x10);
    if(!mb_span(g,vec,4) || RD32(g,m+0x14)<=vec)return ~0u;
    unsigned row=RD32(g,vec);
    return mb_span(g,row,0x44)?RD32(g,row+0x40):~0u;
}
unsigned mb_rep_message72(X86Guest *g,unsigned m){
    return m && m==repOwner72 && RD32(g,m+0x84)==2 &&
           RD32(g,m+0x80)-repTick72<80 ? repLine72:0;
}
static unsigned repWrite72(X86Guest *g,unsigned name){
    if((int32_t)RD32(g,0x77bfe4)<=0)return 4u<<20;
    if(name!=0x774c1c || !mb_span(g,name,28))return 3u<<20;
    /* The result manager owns this MSVC string. Retain its reserved
     * allocation and do not mark the match saved until rename succeeds. */
    unsigned len=RD32(g,name+20),cap=RD32(g,name+24);
    unsigned dst=cap>=16?RD32(g,name+4):name+4;
    char *slot=(char*)mb_span(g,dst,12);
    /* PC 00519220 -> 00482C20 runs from the CRT. On Vita the static
     * result name starts zero-filled. It still owns a 16-byte inline
     * buffer, and 00439592 clears its length on a rematch. Only repair
     * an empty, never-constructed slot and commit it after the file. */
    int cold84=!cap && !len;
    if((cap<11 && !cold84) || !slot)return 3u<<20;
    if(len){
        unsigned id=len==11 && !slot[11]?repName61(slot):0;
        return (2u<<20)|id;
    }
    unsigned id=repNext61();
    char label[12];
    if(!id || snprintf(label,sizeof label,"R%06u.rep",id)!=11 || !repSave61(g,id))
        return 3u<<20;
    if(cold84)WR32(g,name+24,15);
    memcpy(slot,label,sizeof label);
    WR32(g,name+20,11);
    return (1u<<20)|id;
}
static void repMenu72(X86Guest *g){
    unsigned m=g->r[1];
    if(!m || m!=RD32(g,0x774c38) || RD32(g,0x55d1d0)!=5 ||
       RD32(g,0x562a74)!=0x11 || RD32(g,0x77bf2c)==2 ||
       !mb_span(g,m,0xe0) || RD32(g,m)!=0x538cc8 ||
       RD32(g,m+0xbc) || RD32(g,m+0xc0) || RD32(g,m+0xd8) ||
       RD32(g,m+0xdc) || RD32(g,0x774c18))return;
    if(RD32(g,m+0x84)!=5){
        if(!mb_rep_message72(g,m) || repCursor72!=repIndex72(g,m))repOwner72=0;
        return;
    }
#if defined(MB_VITA) && !defined(TEST_REPLAY61)
    extern int mb_link_live63(void);
    if(mb_link_live63())return; /* live peers share the PC command stream */
#endif
    unsigned automatic=RD32(g,m+0xd0)==100;
    repLine72=repWrite72(g,RD32(g,m+0xcc));
    repOwner72=m;repCursor72=repIndex72(g,m);repTick72=RD32(g,m+0x80);
    /* 00482952 / 004829BD: acknowledge once even on failure, allowing
     * a manual retry. +1C belongs to this press, not the next update. */
    if(automatic)WR32(g,m+0xd0,255);
    WR32(g,m+0x1c,0);
    WR32(g,m+0xc4,1);WR32(g,m+0x88,1);
    WR32(g,m+0x84,2);WR32(g,m+0x7c,1);
    trace51("VS save72 status/auto/cursor",repLine72,automatic,repCursor72);
}
static int repStart61(X86Guest *g){
    if(!playReady61 || !staged61.root)return 0;
    playReady61=0;
    X86Guest old=*g;
    unsigned sp=g->r[4],ip=g_x86_insn,fn=g_x86_cur;
    if(sp<0x10000 || !mb_span(g,sp-8,8)){
        repDiscard61(g,&staged61);return 0;
    }
    /* Stock VS_REPLAY setup (42B541), release the preceding vector with
     * its PC destructor, then enter through the same path as 437D7A. */
    g->r[4]=sp-8;WR32(g,sp-8,0x42b54e);WR32(g,sp-4,0);
    g_x86_insn=0x42b549;x86_call(g,0x42a300);
    if(RD32(g,REC61+0x64)){
        g->r[3]=REC61+0x60;g->r[4]=sp-4;WR32(g,sp-4,0x44607a);
        g_x86_insn=0x446075;x86_call(g,0x447380);
    }
    WR32(g,REC61,0x5371d0);
#if defined(MB_VITA) && !defined(TEST_REPLAY61)
    extern void mb_saber_replay63(unsigned);
    /* R63/R64 marked an alternate in byte 15 and shared id 30 on
     * both sides. Upgrade only this validated, in-memory copy. */
    unsigned mask65=0;
    for(unsigned j=0;j<2;j++){
        unsigned char *slot=staged61.header+0x40+16*j;
        if(staged61.header[15]==0x53 && word61(slot)==30){
            unsigned id=21;memcpy(slot,&id,4);
        }
        if(word61(slot)==21)mask65|=1u<<j;
    }
    mb_saber_replay63(mask65);
    unsigned tag73=staged61.header[15];
    replayRules74=tag73==0x71 || tag73==0x72 ? tag73-0x70:0;
    replaySystem73=tag73==0x75 || tag73==0x76 ? tag73-0x74:replayRules74;
    staged61.header[15]=0;
#endif
    memcpy(mb_span(g,REC61+4,92),staged61.header,92);
    WR32(g,REC61+0x64,staged61.root);
    WR32(g,REC61+0x68,staged61.root+0x140*staged61.n);
    WR32(g,REC61+0x6c,staged61.root+0x140*staged61.n);
    WR32(g,0x77bf28,0);WR32(g,0x77bf30,0);WR32(g,0x54f970,1);
    staged61.root=0;
    g->r[4]=sp-4;WR32(g,sp-4,0x437d7f);
    g_x86_insn=0x437d7a;x86_call(g,0x440f50);
    *g=old;g_x86_insn=ip;g_x86_cur=fn;
    trace51("VS replay scene/kind/rounds",RD32(g,0x55d1d0),RD32(g,0x77bf2c),staged61.n);
    return RD32(g,0x55d1d0)==8 && RD32(g,0x77bf2c)==2;
}
static int repBrowserHook61(X86Guest *);

