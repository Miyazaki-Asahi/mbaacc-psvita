/* BMP Cutter3 for the battle loader. Keep the PC's sprite table, packed
 * alignment records, palette and handle layout. Page pixels are read on
 * demand from the original file. Never allocate a full CG in guest RAM. */
#include "x86rt.h"
#include "mb_psvmem.h"
#include "pal.h"
#if defined(__vita__) && defined(__arm__)
#include <malloc.h>
#include "samples111.inc"
#endif
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
extern const char *g_ext_root;
extern uint32_t hle_heap_alloc(uint32_t),d9_tex_create(X86Guest*,uint32_t,uint32_t);
extern void hle_heap_free(uint32_t),mb_cg_tex_release(uint32_t);
#define PAGE_N 65536u
#define MB_CG_SLOTS 12
#define MB_CG_CACHE 16
#define WINDOW 98304u
typedef struct {uint32_t off,pal;uint16_t next;uint8_t x,y,w,h,kind,wind_fx;} Tile;
typedef struct {uint32_t tex;uint16_t first,last;} Sheet;
typedef struct {
    pal_file *file;
    uint32_t size,file_off49,fill,owner,blocks[6],pages,used;
    unsigned ways37,stamp37,off37[48],len37[48],age37[48],recent60;
    uint32_t covered60[16],simple61[16],single65[16];
    Sheet *sheet; Tile *tiles;
    unsigned char *win,*memory;
    unsigned external_rgb;
    uint32_t owned,tile,rows,total;
    unsigned char *metadata,*index36;
    unsigned wind66;
} Atlas;
static Atlas atlases[MB_CG_SLOTS];
static struct { uint16_t slot,page; } binding91[1024];
typedef struct {uint32_t owner,page,age,*pixels;} Resident;
static Resident cached[MB_CG_CACHE];
static uint32_t epoch;
static uint32_t le(const void *p){uint32_t x;memcpy(&x,p,4);return x;}
static int16_t sh(const void *p){int16_t x;memcpy(&x,p,2);return x;}
static void put32(void *p,uint32_t v){memcpy(p,&v,4);}
static void put16(void *p,uint16_t v){memcpy(p,&v,2);}
/* Optional, per-match cache outside guest RAM. The guest palette, object
 * layout, mask, texture lifetime and CPU page cache stay unchanged. */
#if (defined(__vita__) && defined(__arm__)) || defined(MB_WARM44_TEST)
#ifndef MB_WARM44_TEST
#include <psp2/kernel/sysmem.h>
#endif
extern void mb_io_yield44(void);
extern void mb_measure40(const char *,int);
typedef struct {
    unsigned char *data;
    int block;
    unsigned bytes;
    unsigned char *windows45;
    unsigned n45;
} WarmBank44;
static WarmBank44 warm44[MB_CG_SLOTS];
static unsigned used44;
/* The R47 card reported 14 MiB normal headroom and no complete files
   cached. Keep the existing normal-memory strips as L1. A bounded L2
   stores only previously requested, aligned 96 KiB ranges in surplus
   CDRAM. It is never GXM-mapped and never allocated on a battle tick.
   24 MiB held back for mapped stage layers, 16 for the existing safety
   margin there, and 8 for other surfaces. Never require this allocation. */
#if (defined(__vita__) && defined(__arm__)) || defined(MB_CG48_TEST)
#define TILE_BANK48 1
enum { BANK_N48=160, BANK_KEEP48=48u<<20 };
static struct {
    unsigned char *data;
    unsigned tags[BANK_N48],count,bytes,hits,cold;
    int uid;
} banks48[MB_CG_SLOTS];
static unsigned bank_total48;
static void reserve48(unsigned j){
    Atlas *a=atlases+j;
    if(banks48[j].data || !a->file || !a->win || !a->ways37 || a->memory ||
       a->size<WINDOW || warm44[j].data)return;
    SceKernelFreeMemorySizeInfo info={sizeof info};
    if(sceKernelGetFreeMemorySize(&info)<0 || info.size_cdram<=(int)BANK_KEEP48)return;
    unsigned free=(unsigned)info.size_cdram-BANK_KEEP48;
    unsigned lim=(45u<<20)-bank_total48;
    if(free>lim)free=lim;
    free&=~0x3ffffu;
    unsigned ways=(a->size+WINDOW-1)/WINDOW;
    if(ways>BANK_N48)ways=BANK_N48;
    if(ways>free/WINDOW)ways=free/WINDOW;
    for(;ways>=16;ways/=2){
        unsigned len=(ways*WINDOW+0x3ffffu)&~0x3ffffu;
        if(len>free)continue;
        int id=sceKernelAllocMemBlock("MBA_cg48",SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW,len,NULL);
        if(id<0)continue;
        void *p=NULL;
        if(sceKernelGetMemBlockBase(id,&p)<0 || !p){sceKernelFreeMemBlock(id);continue;}
        banks48[j].uid=id;banks48[j].data=p;banks48[j].count=ways;
        banks48[j].bytes=len;bank_total48+=len;break;
    }
}
static void release48(unsigned j){
    if(!banks48[j].data)return;
    char line[120];
    int n=snprintf(line,sizeof line,"[r65-cache] slot=%u bytes=%u hits=%u reads=%u\n",j,
        banks48[j].bytes,banks48[j].hits,banks48[j].cold);
    if(n>0 && n<(int)sizeof line)mb_measure40(line,n);
    sceKernelFreeMemBlock(banks48[j].uid);
    bank_total48-=banks48[j].bytes;
    memset(banks48+j,0,sizeof banks48[j]);
}
#endif
#if (defined(__vita__) && defined(__arm__)) || defined(MB_CG49_TEST)
#define VICTIMS49 1
extern unsigned char *mb_gpu_tail49(unsigned *);
extern void mb_gpu_return49(void);
/* Spare GXM memory is a shared victim cache for file-backed strips. Keep
   the most recent strips in normal RAM. Only a displaced strip is written
   to the tail, never a duplicate of a hot L1 entry. */
enum { MAX49=(16u<<20)/WINDOW };
static struct {
    unsigned char *base;
    unsigned count,owners,age,hits,misses;
    struct {unsigned owner,base,len,age;} entries[MAX49];
} victims49;
#include "actors50.inc"
void mb_cg_drop49(void){
    if(!victims49.base)return;
#ifdef ACTORS50
    drop50();
#endif
    char line[108];
    int n=snprintf(line,sizeof line,"[r65-strips] count=%u hits=%u reads=%u\n",
        victims49.count,victims49.hits,victims49.misses);
    if(n>0 && n<(int)sizeof line)mb_measure40(line,n);
    memset(&victims49,0,sizeof victims49);
}
static void free_owner49(unsigned i){
#ifdef ACTORS50
    forget50(i);
#endif
    if(!(victims49.owners&(1u<<i)))return;
    for(unsigned j=0;j<victims49.count;j++)
        if(victims49.entries[j].owner==i+1)victims49.entries[j].owner=0;
    victims49.owners&=~(1u<<i);
    if(!victims49.owners){
        mb_cg_drop49();
        mb_gpu_return49();
    }
}
#ifdef ACTORS50
/* Normal-memory blocks are provisioned before residency is known. A
   packed hit needs only a memory decode, while a raw miss stalls on disk.
   Swap whole unused supplemental banks, including their allocation IDs.
   Five base ways, owner keys, PC palettes and pressure shadows stay local. */
static int spare62(unsigned i){
    const Atlas *a=atlases+i;
    if(!a->ways37 || !warm44[i].windows45 || !warm44[i].n45 ||
       stream50[i].shadow51 || stream50[i].released51)return 0;
    for(unsigned k=a->ways37;k<a->ways37+warm44[i].n45;k++)
        if(a->len37[k])return 0;
    return 1;
}
#include "strip111.inc"
#if defined(AHEAD112) && (defined(TRACK111) || defined(MB_AHEAD113_TEST))
/* On a 4 MiB USER budget three six-way banks leave only 2.31 MiB,
   disabling both mailboxes. Trade *empty* secondary ways for decoder
   slots only when every fighter and effect already has a packed source.
   Do not shrink the princess bank (also her trim shadow), base ways,
   heap-owned storage or a live file cache. No new work on battle ticks. */
static void lanes114(unsigned mask,unsigned heap){
    const unsigned lane=2*WINDOW+4096,guard=(2u<<20)+(512u<<10);
    unsigned available=heap>(36u<<20)+4096?(heap-(36u<<20)-4096)/(2*WINDOW+512):0;
    if(available>=2 || !pool50.loaded)return;
    unsigned room=user113(),target=guard+(2-available)*lane+32768;
    if(!room || room>=target)return;
    unsigned need=(target-room+WINDOW-1)/WINDOW,eligible=0,total=0,seen=0;
    for(unsigned i=0;i<MB_CG_SLOTS;i++)if(mask&(1u<<i)){
        Stream50 *s=stream50+i;
        if(!s->data || s->released51 || s->saber66)return;
        if(princess112(s)){seen=1;continue;}
        WarmBank44 *w=warm44+i;
        if(w->block<=0 || w->n45<3 || w->n45>6 || w->bytes!=w->n45*WINDOW ||
           !spare62(i) || atlases[i].ways37<5)continue;
        eligible|=1u<<i;
        total+=w->n45-2;
    }
    if(!seen || total<need)return;
    for(unsigned i=0;i<MB_CG_SLOTS && need;i++)if(eligible&(1u<<i)){
        WarmBank44 *w=warm44+i;
        unsigned cut=w->n45-2;
        if(cut>need)cut=need;
        unsigned ways=w->n45-cut,bytes=ways*WINDOW;
        if(sceKernelFreeMemBlock(w->block)<0)continue;
        used44-=w->bytes;
        memset(w,0,sizeof *w);
        need-=cut;
        int id=sceKernelAllocMemBlock("MBA_strips",SCE_KERNEL_MEMBLOCK_TYPE_USER_RW,bytes,NULL);
        if(id<0)continue;
        void *p=NULL;
        if(sceKernelGetMemBlockBase(id,&p)<0 || !p){sceKernelFreeMemBlock(id);continue;}
        *w=(WarmBank44){NULL,id,bytes,p,ways};
        used44+=bytes;
    }
}
#endif
static void balance62(unsigned mask){
    /* A raw atlas still gets first choice. When every atlas fits, GXM
       reclaims the low end of the loan first. Give that stream the largest
       idle bank now so trim51 can keep the displaced prefix in normal RAM.
       All packed payloads are slices of the same fenced loan. */
    unsigned first=MB_CG_SLOTS;
    for(unsigned i=0;i<MB_CG_SLOTS;i++)if(mask&(1u<<i)){
        if(!stream50[i].data){first=MB_CG_SLOTS;break;}
        if(stream50[i].loan65 && (first==MB_CG_SLOTS || stream50[i].data<stream50[first].data))first=i;
    }
    for(unsigned i=0;i<MB_CG_SLOTS;i++){
        if(!(mask&(1u<<i)) || (stream50[i].data && i!=first) || !spare62(i))continue;
        unsigned best=i;
        for(unsigned j=0;j<MB_CG_SLOTS;j++){
            if(!(mask&(1u<<j)) || !stream50[j].data ||
               warm44[j].n45<=warm44[best].n45 || !spare62(j))continue;
            if(atlases[i].ways37+warm44[j].n45>48 ||
               atlases[j].ways37+warm44[i].n45>48)continue;
            best=j;
        }
        if(best!=i){
            WarmBank44 saved=warm44[i];
            warm44[i]=warm44[best];
            warm44[best]=saved;
        }
    }
}
#endif
#ifdef AHEAD112
/* The small P_ARC_D is present in real matches alongside both fighters
   and EFFECT. Its 112256 bytes fit in the first two private windows.
   Store only complete reads, before deciding if the shared victims
   need to be kept exclusively for a file-backed actor. */
static int companion114(unsigned j){
    Atlas *a=atlases+j;
    Key50 *key=&stream50[j].key;
    return a->file && !a->memory && a->win && a->ways37>=2 &&
           a->size==112256 && key->size==a->size &&
           key->header==0xfb246440u && key->table==0x8b751534u;
}
static int companion_fill114(Atlas *a){
    for(unsigned i=0;i<2;i++){
        unsigned from=i*WINDOW,len=i?a->size-WINDOW:WINDOW;
        if(a->off37[i]==from && a->len37[i]==len)continue;
        unsigned char *p=a->win+from;
        a->len37[i]=a->age37[i]=0;
        if(!get(a,from,p,len/2) || !get(a,from+len/2,p+len/2,len-len/2))return 0;
        a->off37[i]=from;a->len37[i]=len;a->age37[i]=++a->stamp37;
    }
    return 1;
}
#endif
static int borrow49(void){
    unsigned mask=0;
    for(unsigned j=0;j<MB_CG_SLOTS;j++){
        Atlas *a=atlases+j;
        if(a->owner && a->file && a->win && a->ways37 && !a->memory &&
           a->size>=WINDOW && !warm44[j].data){
#ifdef AHEAD112
            if(companion114(j) && companion_fill114(a))continue;
#endif
            mask|=1u<<j;
        }
    }
    if(!mask)return 0;
    if(!victims49.base){
        unsigned bytes=0;
#ifdef ACTORS50
        unsigned to_load=mask;
        pal_file *packed=directory50(mask),*local=NULL;
#ifdef PERF66
        local=saber_pack66(&to_load);
#endif
#endif
#if defined(ACTORS50) && ((defined(__vita__) && defined(__arm__)) || defined(MB_CG65_TEST))
        measure_split76();
#endif
        unsigned char *p=mb_gpu_tail49(&bytes);
#ifdef ACTORS50
        mb_cg_hint50=0;
#endif
        if(!p || bytes<2*WINDOW){
#ifdef ACTORS50
            if(packed)pal_close(packed);
            if(local)pal_close(local);
            if(packed || local)drop50();
#endif
            if(p)mb_gpu_return49();
            return 0;
        }
        victims49.base=p;
        victims49.count=bytes/WINDOW;
        if(victims49.count>MAX49)victims49.count=MAX49;
#ifdef ACTORS50
        if(packed || local)preload50(packed,local,to_load,bytes);
#ifdef PERF66
        warm_fx66();
#endif
        if(!victims49.base)return 0;
        if(pool50.loaded)balance62(mask);
#ifdef STRIP111
#ifdef AHEAD112
#if defined(TRACK111) || defined(MB_AHEAD113_TEST)
        lanes114(mask,spare_heap111());
#endif
        start112(spare_heap111());
        open112(mask,spare_heap111());
        prime112(mask);
#endif
        grow_windows111(mask);
        /* Keep the shared victim slots available to the raw file path
           whenever an actor could not be pinned in compressed form. */
        pool50.reuse111=victims49.count>=4;
        for(unsigned i=0;i<MB_CG_SLOTS;i++)
            if((mask&(1u<<i)) && !stream50[i].data)pool50.reuse111=0;
#ifdef AHEAD112
        seed113(mask);
#endif
#endif
#endif
    }
    victims49.owners|=mask;
    return 1;
}
static int pull49(unsigned i,unsigned slot,unsigned pos,unsigned n,unsigned *base,unsigned *len,unsigned char *p){
    Atlas *a=atlases+i;
    unsigned found=MAX49,old=MAX49,min=~0u;
    for(unsigned j=0;j<victims49.count;j++){
        if(victims49.entries[j].owner==i+1 && pos>=victims49.entries[j].base &&
           pos-victims49.entries[j].base+n<=victims49.entries[j].len){
            found=j;
            continue;
        }
        unsigned t=victims49.entries[j].owner?victims49.entries[j].age:0;
        if(t<min){min=t;old=j;}
    }
    if(a->len37[slot] && old<MAX49){
        memcpy(victims49.base+old*WINDOW,p,a->len37[slot]);
        victims49.entries[old].owner=i+1;
        victims49.entries[old].base=a->off37[slot];
        victims49.entries[old].len=a->len37[slot];
        victims49.entries[old].age=++victims49.age;
#ifdef AHEAD112
        /* Keep the first cel of the three longest P_ARC supers through a
           repeat. Never reserve slots: these are ordinary eviction ages,
           bounded to 16 pages and discarded by the existing trim path. */
        if(nopen112<16 && pool50.reuse111 && victims49.count>=64 &&
           a->len37[slot]==WINDOW && i<MB_CG_SLOTS && stream50[i].data &&
           !stream50[i].saber66 && princess112(stream50+i)){
            unsigned k=a->off37[slot]/WINDOW;
            if((k-240<5 || k-538<7 || k-434<4) && victims49.age<~0u-1024 &&
               !opening_block112(stream50+i,k)){
                unsigned other=0;
                for(unsigned z=0;z<i;z++)if(stream50[z].data && princess112(stream50+z))other=1;
                if(!other || victims49.count>=128)victims49.entries[old].age+=1024;
            }
        }
#endif
    }
    a->len37[slot]=0;
    if(found==MAX49){++victims49.misses;return 0;}
    *base=victims49.entries[found].base;
    *len=victims49.entries[found].len;
    memcpy(p,victims49.base+found*WINDOW,*len);
#ifdef AHEAD112
    if(!victims49.entries[found].age && mb_timing88)++stats113[4];
#endif
    victims49.entries[found].owner=0;
    ++victims49.hits;
    return 1;
}
#endif
#if defined(TRACK111) && defined(ACTORS50)
void mb_cg_status111(void){
    unsigned held=0,ways=0;
    for(unsigned i=0;i<MB_CG_SLOTS;i++){
        if(stream50[i].data)held+=stream50[i].packed115?stream50[i].packed115:stream50[i].key.bytes;
        ways+=warm44[i].n45+atlases[i].ways37;
    }
    mb_samples111.lanes112=live112;
    mb_samples111.peak_resident=held;
    mb_samples111.peak_windows=ways;
    mb_samples111.cdram115=pool50.room115;
    mb_samples111.floor115=pool50.floor115;
    mb_samples111.kept115=pool50.kept115;
    mb_samples111.lost=pool50.lost51;
}
#endif
static void discard44(Atlas *a){
    if(a<atlases || a>=atlases+MB_CG_SLOTS)return;
    unsigned i=(unsigned)(a-atlases);
#ifdef TILE_BANK48
    release48(i);
#ifdef VICTIMS49
    free_owner49(i);
#endif
#endif
    if(!warm44[i].data && !warm44[i].windows45)return;
#ifdef STRIP111
    release_bank111(warm44+i);
#else
    sceKernelFreeMemBlock(warm44[i].block);
    used44-=warm44[i].bytes;
#endif
    memset(&warm44[i],0,sizeof warm44[i]);
}
void mb_cg_warm44(void){
    unsigned count=0,total=0,read44=0,miss=0,free45=0,partial45=0;
    for(unsigned j=0;j<MB_CG_SLOTS;j++){
        Atlas *a=atlases+j;
        if(!a->owner || a->memory || !a->file || a->size<0x4f30u || a->size>128u*1024u*1024u)continue;
        ++total;
        if(warm44[j].data){++count;continue;}
        if(warm44[j].windows45){++partial45;++miss;continue;}
        unsigned len=(a->size+4095u)&~4095u;
        SceKernelFreeMemorySizeInfo info={sizeof info};
        if(sceKernelGetFreeMemorySize(&info)<0 || info.size_user<=0){++miss;continue;}
        unsigned room=(unsigned)info.size_user;
        if(!free45)free45=room;
        int block=-1;
        /* P_ARC_D is smaller than two strips. Its complete file uses less
           memory than even the minimum supplemental bank. */
        unsigned margin67=a->size<=2*WINDOW?(3u<<20):(12u<<20);
        if(len<=(92u<<20)-used44 && room>=len+margin67)
            block=sceKernelAllocMemBlock("MBA_atlas",SCE_KERNEL_MEMBLOCK_TYPE_USER_RW,len,NULL);
        if(block<0){
            /* R44 device: 0/3 complete archives fit. Keep the existing five
               ways and add a bounded bank of demand-filled strips. No whole
               file read or extra libc heap pressure on this path. */
            ++miss;
            if(!a->ways37 || !a->win)continue;
#ifdef AHEAD112
            if(companion114(j))continue;
#endif
            /* R45 reported only 4 MiB of free user RAM. Limit each
               archive to six extra strips in this tier, leave at least
               2 MiB to the OS, and re-read the budget for each bank. */
            unsigned tiny46=room<(8u<<20);
            for(unsigned ways=tiny46?6:40;ways>=(tiny46?3:5);ways/=2){
                unsigned bytes=ways*WINDOW;
                if(ways+a->ways37>48 || bytes>(92u<<20)-used44 ||
                   room<bytes+(tiny46?(2u<<20):(6u<<20)))continue;
                int id=sceKernelAllocMemBlock("MBA_strips",SCE_KERNEL_MEMBLOCK_TYPE_USER_RW,bytes,NULL);
                if(id<0)continue;
                void *base=NULL;
                if(sceKernelGetMemBlockBase(id,&base)<0 || !base){
                    sceKernelFreeMemBlock(id);continue;
                }
                warm44[j].block=id;warm44[j].bytes=bytes;
                warm44[j].windows45=base;warm44[j].n45=ways;
                used44+=bytes;++partial45;break;
            }
            continue;
        }
        void *p=NULL;
        if(sceKernelGetMemBlockBase(block,&p)<0 || !p || pal_seek(a->file,0,0)<0){
            sceKernelFreeMemBlock(block);++miss;continue;
        }
        unsigned done=0;
        while(done<a->size){
            unsigned n=a->size-done;if(n>131072u)n=131072u;
            size_t got=pal_read((unsigned char *)p+done,n,a->file);
            if(!got || got>n)break;
            done+=(unsigned)got;
            mb_io_yield44();
        }
        if(done!=a->size){sceKernelFreeMemBlock(block);++miss;continue;}
        warm44[j].block=block;warm44[j].bytes=len;
        warm44[j].data=p;used44+=len;read44+=done;++count;
    }
#ifdef TILE_BANK48
#ifdef VICTIMS49
    if(!borrow49())
#endif
        for(unsigned j=0;j<MB_CG_SLOTS;j++)reserve48(j);
    char extra[128];
    unsigned strips=0;
#ifdef VICTIMS49
    strips=victims49.count;
#endif
    int z=snprintf(extra,sizeof extra,"[r65-cache] reserved=%u keep=%u borrowed=%u\n",bank_total48,BANK_KEEP48,strips*WINDOW);
    if(z>0 && z<(int)sizeof extra)mb_measure40(extra,z);
#endif
    char line[128];
    int n=snprintf(line,sizeof line,"[r65-atlas] ready=%u total=%u fallback=%u loaded=%u used=%u free=%u partial=%u\n",count,total,miss,read44,used44,free45,partial45);
    if(n>0 && n<(int)sizeof line)mb_measure40(line,n);
}
#endif
#include "fire76.inc"
#include "idle121.inc"
static int get(Atlas *a,uint32_t pos,void *out,uint32_t n){
#ifdef BG_IDLE121
    if(a==warm121.atlas){
        const unsigned char *p=view121(pos,n);
        if(p){memcpy(out,p,n);return 1;}
    }
#endif
#ifdef FIRE76
    if(a==fireCache76.atlas){
        const unsigned char *held=fire_view76(a,pos,n);
        if(held){memcpy(out,held,n);return 1;}
    }
#endif
    if(pos>a->size || n>a->size-pos || pal_seek(a->file,(int64_t)a->file_off49+pos,0)<0)return 0;
    unsigned char *p=out;
    while(n){size_t m=pal_read(p,n,a->file);if(!m || m>n)return 0;p+=m;n-=m;}
    return 1;
}
static int fetch(Atlas *,uint32_t,void *,uint32_t);
#if (defined(__vita__) && defined(__arm__)) || defined(MB_TEST_PACKED113)
extern int mb_cg_packed108(const pal_file *);
#endif
/* Return a borrowed range only until the next fetch. paint() consumes
 * each tile immediately, while palettes and multi-window ranges require
 * a durable copy. Never return the GPU lender's compressed backing. */
static const unsigned char *view57(Atlas *a,uint32_t pos,void *dst,uint32_t n){
    if(pos>a->size || n>a->size-pos)return 0;
    if(a->memory && !a->file)return a->memory+pos;
#ifdef BG_IDLE121
    if(a==warm121.atlas){
        const unsigned char *p=view121(pos,n);
        if(p)return p;
    }
#endif
#ifdef FIRE76
    if(a==fireCache76.atlas){
        const unsigned char *held=fire_view76(a,pos,n);
        if(held)return held;
    }
#endif
#if (defined(__vita__) && defined(__arm__)) || defined(MB_WARM44_TEST)
    if(a>=atlases && a<atlases+MB_CG_SLOTS && warm44[a-atlases].data){
        return warm44[a-atlases].data+pos;
    }
#endif
    if(n>WINDOW)return get(a,pos,dst,n)?dst:NULL;
    /* Alignment strips can alternate between distant palettes and pixels.
       Retain recent windows within this archive. A failed read leaves no hit. */
    if(!n)return dst;
    unsigned slot=0,ways=a->ways37;
    unsigned char *extra=NULL;
#if (defined(__vita__) && defined(__arm__)) || defined(MB_WARM44_TEST)
    if(a>=atlases && a<atlases+MB_CG_SLOTS){
        extra=warm44[a-atlases].windows45;
        if(extra)ways+=warm44[a-atlases].n45;
    }
#endif
    /* Consecutive strips normally occupy the same window. Revalidate
       the index and range, never cache a pointer into a reclaimable loan. */
    unsigned recent=a->recent60;
    if(recent<ways && pos>=a->off37[recent] && pos-a->off37[recent]+n<=a->len37[recent]){
#ifdef AHEAD112
        if(a->age37[recent]>a->stamp37 && mb_timing88)++stats113[4];
#endif
        a->age37[recent]=++a->stamp37;
        unsigned char *buf=recent<a->ways37?a->win+recent*WINDOW:extra+(recent-a->ways37)*WINDOW;
        return buf+(pos-a->off37[recent]);
    }
    for(unsigned i=0;i<ways;i++){
        if(pos>=a->off37[i] && pos-a->off37[i]+n<=a->len37[i]){
            a->recent60=i;
#ifdef AHEAD112
            if(a->age37[i]>a->stamp37 && mb_timing88)++stats113[4];
#endif
            a->age37[i]=++a->stamp37;
            unsigned char *buf=i<a->ways37?a->win+i*WINDOW:extra+(i-a->ways37)*WINDOW;
            return buf+(pos-a->off37[i]);
        }
        if(a->age37[i]<a->age37[slot])slot=i;
    }
    if(!a->ways37)return get(a,pos,dst,n)?dst:NULL;
    unsigned base=pos&~511u;
    if(pos-base+n>WINDOW)base=pos;
#ifdef TILE_BANK48
    unsigned idx=(unsigned)(a-atlases);
#ifdef VICTIMS49
    int borrowed49=idx<MB_CG_SLOTS && (victims49.owners&(1u<<idx));
#endif
#ifdef ACTORS50
    Stream50 *packed50=NULL;
    if(idx<MB_CG_SLOTS){
#ifdef PERF66
        packed50=source66(idx);
#else
        packed50=stream50+idx;
#endif
    }
#endif
    if(
#ifdef ACTORS50
       (packed50 && packed50->data) ||
#endif
       (idx<MB_CG_SLOTS && banks48[idx].data)
#if (defined(__vita__) && defined(__arm__)) || defined(MB_TEST_PACKED113)
       /* Virtual CGs decompress complete 96 KiB blocks. On a fallback
          read, a sector-aligned 96 KiB window usually touches two of
          them. Use the resident reader's existing split and tail checks.
          Raw files and embedded stage archives keep sector windows. */
       || (!a->memory && !a->file_off49 && mb_cg_packed108(a->file))
#endif
       ){
        base=(pos/WINDOW)*WINDOW;
        if(n>WINDOW-(pos-base)){
            unsigned part=WINDOW-(pos-base);
            return fetch(a,pos,dst,part) &&
                   fetch(a,pos+part,(unsigned char *)dst+part,n-part)?dst:NULL;
        }
    }
#endif
    uint32_t len=a->size-base;if(len>WINDOW)len=WINDOW;
    unsigned char *p=slot<a->ways37?a->win+slot*WINDOW:extra+(slot-a->ways37)*WINDOW;
#ifdef VICTIMS49
#ifdef ACTORS50
    if(borrowed49 && packed50->data){
        /* Use otherwise idle strip slots on GPU loans with spare room.
           Reclamation and owner invalidation remain those of pull49. */
#ifdef STRIP111
        int reused=pool50.reuse111 && victims49.count>=4 &&
                   pull49(idx,slot,pos,n,&base,&len,p);
#else
        int reused=0;
#endif
#ifdef TRACK111
        if(mb_timing88 && reused)++mb_samples111.restored;
#endif
        if(!reused){
            a->len37[slot]=0;
            if(!inflate50(packed50,base,p,len)){
                ++pool50.reads;
                if(!get(a,base,p,len))return 0;
            }
        }
    }else
#endif
    if(borrowed49){
        if(!pull49(idx,slot,pos,n,&base,&len,p)){
#ifdef ACTORS50
            ++pool50.reads;
#endif
            if(!get(a,base,p,len))return 0;
        }
    }else
#endif
    {
    a->len37[slot]=0;
#ifdef TILE_BANK48
    if(idx<MB_CG_SLOTS && banks48[idx].data){
        unsigned strip=base/WINDOW,mask=strip%banks48[idx].count;
        unsigned char *src=banks48[idx].data+mask*WINDOW;
        if(banks48[idx].tags[mask]==strip+1){
            memcpy(p,src,len);++banks48[idx].hits;
        }else{
            if(!get(a,base,p,len))return 0;
            memcpy(src,p,len);banks48[idx].tags[mask]=strip+1;
            ++banks48[idx].cold;
        }
    }else
#endif
    if(!get(a,base,p,len))return 0;
    }
    a->recent60=slot;
    a->off37[slot]=base;a->len37[slot]=len;a->age37[slot]=++a->stamp37;
    return p+(pos-base);
}
static int fetch(Atlas *a,uint32_t pos,void *dst,uint32_t n){
    const unsigned char *src=view57(a,pos,dst,n);
    if(!src)return 0;
    if(src!=dst)memcpy(dst,src,n);
    return 1;
}
static Atlas *lookup(uint32_t obj){
    if(obj)for(unsigned i=0;i<MB_CG_SLOTS;i++)if(atlases[i].owner==obj)return &atlases[i];
    return NULL;
}
static void drop_sprites(uint32_t);
static void unbind(Atlas *a){
    free(a->metadata);a->metadata=NULL;
    drop_sprites(a->owner);
    for(unsigned k=0;k<MB_CG_CACHE;k++)
        if(cached[k].owner==a->owner)cached[k].owner=0;
    if(!a->sheet)return;
    for(uint32_t i=0;i<a->pages;i++){
        uint32_t t=a->sheet[i].tex;if(!t)continue;
        mb_cg_tex_release(t);a->sheet[i].tex=0;
    }
}
#ifdef ACTORS50
static void forget_cells70(Atlas *);
#endif
static void dispose(Atlas *a){
#ifdef BG_IDLE121
    if(a==warm121.atlas)drop121();
#endif
#ifdef FIRE76
    fire_dispose76(a);
#endif
#ifdef ACTORS50
    forget_cells70(a);
#endif
#if (defined(__vita__) && defined(__arm__)) || defined(MB_WARM44_TEST)
    discard44(a);
#endif
    unbind(a);
    if(a->owned)hle_heap_free(a->owned);
    if(a->file)pal_close(a->file);
    for(unsigned i=0;i<6;i++)if(a->blocks[i])hle_heap_free(a->blocks[i]);
    free(a->index36);free(a->win);free(a->sheet);free(a->tiles);memset(a,0,sizeof *a);
}
static unsigned char *reserve(Atlas *a,X86Guest *g,unsigned index,unsigned bytes){
    uint32_t p=hle_heap_alloc(bytes);
    if(!p)return NULL;
    a->blocks[index]=p;
    unsigned char *mem=mb_span(g,p,bytes);
    if(mem)memset(mem,0,bytes);
    return mem;
}
/* parse accepts only 8/16/32-pixel tiles on a 256-pixel sheet. A strip
 * index has consecutive page, X-cell and Y-cell fields. Keep the full
 * high field so a corrupt page still fails the bounds check in compose. */
static inline unsigned tile_shift56(unsigned tile){
    return tile==8?3u:tile==16?4u:5u;
}
static inline unsigned pack_strip56(unsigned page,unsigned x,unsigned y,unsigned shift){
    unsigned bits=8u-shift;
    return (page<<(2*bits))|((x>>shift)<<bits)|(y>>shift);
}
static inline unsigned unpack_strip56(unsigned pack,unsigned shift,unsigned *x,unsigned *y){
    unsigned bits=8u-shift,mask=(1u<<bits)-1;
    *x=((pack>>bits)&mask)<<shift;
    *y=(pack&mask)<<shift;
    return pack>>(2*bits);
}
/* Trailing byte uses Tile's existing padding. Only the registered Saber
 * CG carries these AIR additive ribbons and Strike Air gusts. The crest,
 * weapon, body and cinematics have their own material rules. */
static int wind_fx71(const Atlas *a,unsigned kind,const unsigned char *name){
    return a->wind66 && kind==2 &&
        (!memcmp(name,"sf060",5) || !memcmp(name,"sf07046_",8) ||
         !memcmp(name,"sf07050_",8) || !memcmp(name,"sf07070_",8));
}
static int parse(Atlas *a,X86Guest *g,const unsigned char *hdr,unsigned char *align,uint32_t total){
    uint32_t tile=le(hdr+0x2024),table=le(hdr+0x4f24),count=0;
    if((tile!=16 && tile!=32 && tile!=8) || a->pages==0 || a->pages>512 || !total || total>=65535)return 0;
    for(unsigned i=0;i<3000;i++)count+=le(hdr+0x2044+4*i)!=~0u;
    if(!count)return 0;
    a->tile=tile;a->rows=count;a->total=total;unsigned shift=tile_shift56(tile);
    a->sheet=calloc(a->pages,sizeof(Sheet));a->tiles=calloc(total+1,sizeof(Tile));
    if(!a->memory || a->file){
        for(a->ways37=5;a->ways37;a->ways37/=2){
            a->win=malloc(a->ways37*WINDOW);
            if(a->win)break;
        }
    }
    if(!a->sheet || !a->tiles || ((!a->memory || a->file) && !a->win))return 0;
    unsigned char *obj=reserve(a,g,0,0x330c),*rows=reserve(a,g,1,88*count);
    unsigned char *strips=reserve(a,g,2,12*total),*vec=reserve(a,g,3,20);
    unsigned char *slots=reserve(a,g,4,4*a->pages),*handles=reserve(a,g,5,80*a->pages);
    if(!obj || !rows || !strips || !vec || !slots || !handles)return 0;
    put32(obj,count);put32(obj+8,a->pages);put32(obj+12,~0u);
    memcpy(obj+16,hdr+20,1024);memset(obj+0x410,255,12000);
    put32(obj+0x32f0,tile);put32(obj+0x32f4,a->blocks[1]);put32(obj+0x32f8,a->blocks[2]);
    put32(obj+0x3304,a->blocks[3]);put32(vec,1);put32(vec+4,a->blocks[4]);put32(vec+8,4);
    put32(vec+16,a->pages);
    uint32_t used=0,no=0;
    for(unsigned i=0;i<3000;i++){
        uint32_t off=le(hdr+0x2044+4*i);if(off==~0u)continue;
        unsigned char *r=rows+88*no;
        if(off<0x4f30 || off>table || table-off<72)return 0;
        if(a->index36)memcpy(r,a->index36+72*no,72);
        else if(!fetch(a,off,r,72))return 0;
        put32(obj+0x410+4*i,no++);
        uint32_t kind=le(r+32),start=le(r+64),n=(uint16_t)sh(r+68),pos=off+72;
        if(start>total || n>total-start || n>total-used || (kind>5 && kind!=~0u))return 0;
        uint32_t pal=pos;pos+=kind==3?4u:(kind==2 || kind==4)?1024u:0u;
        int wind_fx=wind_fx71(a,kind,r);
        put32(r+72,~0u);put32(r+76,used);put32(r+80,n);put32(r+84,~0u);
        for(unsigned j=0;j<n;j++){
            unsigned char *q=align+24*(start+j),*s=strips+12*used++;
            unsigned w=le(q+8),h=le(q+12),x=(uint16_t)sh(q+16),y=(uint16_t)sh(q+18),p=(uint16_t)sh(q+20);
            if(p>=a->pages || (x|y|w|h)&(tile-1u) || !w || !h || w>256 || h>256 ||
                x+w>256 || y+h>256 || (w!=tile && h!=tile))return 0;
            put16(s,le(q)-128u);put16(s+2,le(q+4)-224u);
            put32(s+4,pack_strip56(p,x,y,shift));
            unsigned tw=w>>shift,th=h>>shift;
            s[8]=(uint8_t)(h>=w?(int)th:-(int)tw);s[9]=q[22];
            if(s[9] || kind==~0u || !le(r+44))continue;
            unsigned bytes=w*h*(kind==1?4:(kind>=4?2:1));
            if(pos>table || bytes>table-pos)return 0;
            uint32_t k=++a->used;Sheet *page=a->sheet+p;
            Tile *t=a->tiles+k;
            *t=(Tile){pos,pal,0,x,y,tw,th,kind,wind_fx};pos+=bytes;
            if(page->last)a->tiles[page->last].next=k;else page->first=k;
            page->last=k;
            if(kind && p<le(obj+12))put32(obj+12,p);
        }
    }
    /* Only the validated, source-backed tiles above write to a page.
       Prove full coverage on the 8/16/32 px grid once per atlas. Counting
       the tile areas alone would miss overlapping strips and leave stale
       pixels in sparse pages when the 16-entry cache reuses a slot. */
    unsigned side=256u>>shift,full=~0u>>(32-side);
    memset(a->covered60,0,sizeof a->covered60);
    memset(a->simple61,0,sizeof a->simple61);
    for(unsigned p=0;p<a->pages;p++){
        uint32_t rows[32]={0};unsigned simple=1,single=1;
        for(unsigned j=a->sheet[p].first;j;j=a->tiles[j].next){
            const Tile *t=a->tiles+j;
            unsigned bits=(~0u>>(32-t->w))<<(t->x>>shift);
            unsigned y=t->y>>shift;
            if(t->kind)simple=0;
            for(unsigned k=0;k<t->h;k++){
                if(rows[y+k]&bits)simple=single=0;
                rows[y+k]|=bits;
            }
        }
        if(single)a->single65[p>>5]|=1u<<(p&31);
        if(simple)a->simple61[p>>5]|=1u<<(p&31);
        unsigned y=0;
        while(y<side && rows[y]==full)y++;
        if(y==side)a->covered60[p>>5]|=1u<<(p&31);
    }
    a->owner=a->blocks[0];return 1;
}
/* PC stores tiny 72-byte rows among several megabytes of tile data.
   Read the identical rows contiguously once per atlas. Use normal fetch()
   on cache miss or checksum failure. Do not mark fighters as stage data. */
#if defined(__vita__) || defined(MB_INDEX36_TEST)
#ifdef __vita__
#include <psp2/io/fcntl.h>
#endif
static unsigned hash36(const unsigned char *p,unsigned n){
    unsigned h=2166136261u;
    while(n--)h=(h^*p++)*16777619u;
    return h;
}
static unsigned char *index36(Atlas *a,const unsigned char *hdr){
    unsigned num=0;
    for(unsigned i=0;i<3000;i++)num+=le(hdr+0x2044+4*i)!=~0u;
    if(!num)return NULL;
    unsigned char first[12],*out=NULL;
    unsigned info[128][5];
#ifdef __vita__
    int fd=sceIoOpen("app0:/cg36.bin",SCE_O_RDONLY,0);
    if(fd<=0)return NULL;
#define READ36(p,n) (sceIoRead(fd,(p),(n))==(int)(n))
#define SEEK36(pos) (sceIoLseek32(fd,(pos),SCE_SEEK_SET)==(int)(pos))
#else
    FILE *fp=fopen("build/cg36.bin","rb");if(!fp)return NULL;
#define READ36(p,n) (fread((p),1,(n),fp)==(n))
#define SEEK36(pos) (!fseek(fp,(pos),SEEK_SET))
#endif
    if(READ36(first,12) && !memcmp(first,"MCG36IDX",8)){
        unsigned count=le(first+8),key=hash36(hdr,0x4f30);
        if(count && count<=128 && READ36(info,count*20))for(unsigned i=0;i<count;i++){
            unsigned *e=info[i];
            if(e[0]!=a->size || e[1]!=key || e[3]!=num*72)continue;
            if(!SEEK36(e[2]))break;
            out=malloc(e[3]);
            if(out && (!READ36(out,e[3]) || hash36(out,e[3])!=e[4])){free(out);out=NULL;}
            break;
        }
    }
#ifdef __vita__
    sceIoClose(fd);
#else
    fclose(fp);
#endif
#undef READ36
#undef SEEK36
    return out;
}
#endif
static int load(Atlas *a,X86Guest *g,const char *path,int redirected63){
    a->wind66=redirected63 && !strcmp(path,"app0:/saber63/SABER.CG");
    a->file=pal_open(path,"rb");if(!a->file)return 0;
    int64_t len=pal_size(a->file);if(len<0x4f30 || len>128*1024*1024)return 0;
    a->size=len;unsigned char *hdr=malloc(0x4f30),*align=NULL;
    int ok=0;
    if(hdr && get(a,0,hdr,0x4f30) && !memcmp(hdr,"BMP Cutter3",11)){
        a->pages=le(hdr+0x2014)+1;
        uint32_t table=le(hdr+0x4f24);
        /* Ver.B actors append a 16 KiB name table after the final
           alignment record. It never contributes tiles or a cache key. */
        uint32_t end=a->size,declared=le(hdr+0x4f2c);
        if(declared>table && declared<end && end-declared==16384u &&
           (declared-table)%24u==0)end=declared;
        if(table>=0x4f30 && table<end && (end-table)%24==0 && end-table<65535*24){
            align=malloc(end-table);
            if(align && get(a,table,align,end-table)){
#if defined(__vita__) || defined(MB_INDEX36_TEST)
                /* The replacement owns its rows and pixels. Neither external
                   index hashes pixel content. Keep the per-atlas strip cache. */
                if(!redirected63 && end==a->size)a->index36=index36(a,hdr);
#ifdef PERF66
                if(redirected63 && end==a->size && !strcmp(path,"app0:/saber63/SABER.CG"))
                    a->index36=saber_rows66(a,hdr,align,table);
#endif
                fprintf(stderr,"[r65-index-cg] bytes=%u indexed=%d\n",a->size,!!a->index36);
#endif
#ifdef ACTORS50
                if(!redirected63 && end==a->size)key50(a,hdr,align,table);
#endif
                ok=parse(a,g,hdr,align,(end-table)/24);
                free(a->index36);a->index36=NULL;
            }
        }
    }
    free(hdr);free(align);return ok;
}

/* Keep immutable resources for this atlas generation only. Live PC stage
 * tracks, camera state, palette and per-frame draw commands are never cached. */
extern uint32_t hle_heap_size(uint32_t);
static unsigned region_bytes34(const Atlas *a,unsigned i){
    switch(i){
    case 0:return 0x330c;
    case 1:return 88*a->rows;
    case 2:return 12*a->total;
    case 3:return 20;
    case 4:return 4*a->pages;
    default:return 80*a->pages;
    }
}
static void remember_map34(Atlas *a,X86Guest *g){
    if(!a->memory)return;
    unsigned total=0;
    for(unsigned i=0;i<6;i++)total+=region_bytes34(a,i);
    unsigned char *dst=a->metadata=malloc(total);
    if(!dst)return;
    for(unsigned i=0;i<6;i++){
        unsigned n=region_bytes34(a,i);
        memcpy(dst,mb_span(g,a->blocks[i],n),n);dst+=n;
    }
}
static unsigned repairs34;
unsigned mb_map_check34(X86Guest *g,uint32_t owner){
    Atlas *a=lookup(owner);
    if(!a || !a->memory || !a->metadata)return 0;
    unsigned differences=0;
    unsigned char *src=a->metadata,*p[6];
    for(unsigned i=0;i<6;i++){
        unsigned n=region_bytes34(a,i);
        if(hle_heap_size(a->blocks[i])<n || !(p[i]=mb_span(g,a->blocks[i],n)))return 0;
    }
    for(unsigned i=0;i<6;i++){
        unsigned n=region_bytes34(a,i),skip=i?0:0x410;
        if(memcmp(p[i]+skip,src+skip,n-skip)){
            memcpy(p[i]+skip,src+skip,n-skip);differences |= 1u<<i;
        }
        src+=n;
    }
    if(differences && ++repairs34<=8)
        fprintf(stderr,"[r65-map-repair] owner=%08X parts=%02X count=%u\n",owner,differences,repairs34);
    return differences;
}


static int bind(Atlas *a,X86Guest *g,uint32_t pal,uint32_t mask){
    unsigned char *obj=mb_span(g,a->owner,0x330c);
    if(!obj)return 0;
    const unsigned char *colors=mb_span(g,pal,1024);
    a->external_rgb=colors!=NULL && !a->memory;
    if(colors)memcpy(obj+16,colors,1024);
    const unsigned char *select=mb_span(g,mask,a->pages);
    unbind(a);
    WR32(g,a->blocks[3]+12,a->pages);
    unsigned bound=0;
    for(unsigned i=0;i<a->pages;i++){
        uint32_t h=a->blocks[5]+80*i;
        WR32(g,a->blocks[4]+4*i,0);
        if(select && !select[i])continue;
        uint32_t tex=d9_tex_create(g,256,256);
        if(!tex){unbind(a);WR32(g,a->blocks[3]+12,0);return 0;}
        a->sheet[i].tex=tex;++bound;
        binding91[(tex>>7)&1023].slot=(unsigned)(a-atlases);
        binding91[(tex>>7)&1023].page=i;
        WR32(g,a->blocks[4]+4*i,h);WR32(g,h,h+8);
        WR32(g,h+8,256);WR32(g,h+12,256);WR32(g,h+16,tex);WR32(g,h+20,tex+64);
        WR32(g,h+48,256);WR32(g,h+52,256);WR32(g,h+64,0x3b800000);WR32(g,h+68,0x3b800000);
    }
    remember_map34(a,g);
    fprintf(stderr,"[r65-bind] owner=%08X mask=%08X bound=%u/%u\n",a->owner,mask,bound,a->pages);
    return 1;
}
/* PC 00403570 converts RGB entries to a locked A8R8G8B8 surface.
 * 00402FE0 uses the index as the key for P8. The fourth byte of a
 * palette entry is NOT the alpha in this format (V_SION 910..920).
 * 00403620 reads a separate alpha plane for the two-plane formats. */
static inline uint32_t palette_bgr46(uint32_t p){
    return (p&0xff00u)|((p&255u)<<16)|((p>>16)&255u);
}
/* Additive source art stores its intensity in RGB over black. Making
 * every nonzero index opaque also writes the black matte into a composited
 * battle layer. Split intensity into coverage and straight colour once per
 * palette. RGB * alpha retains the original additive energy (to 8 bits).
 * Both direct strips and the shared-page cache must use the same LUT. */
static uint32_t wind_color71(uint32_t c){
    unsigned r=c>>16,g=(c>>8)&255,b=c&255;
    unsigned a=r>g?r:g;
    if(b>a)a=b;
    if(!a)return 0;
    if(r==g && g==b)return (a<<24)|0xffffffu;
    unsigned scale=(255u<<16)/a;
    return (a<<24)|(((r*scale+32768u)>>16)<<16)|
           (((g*scale+32768u)>>16)<<8)|((b*scale+32768u)>>16);
}
/* A palette lasts only for this cel, since the guest can change fighter
   colours between draws. Reversing each RGBx word and shifting away the
   pad byte gives BGR0. Internal palettes may alias the destination. */
static void palette89(uint32_t *lut,const unsigned char *src,
                      unsigned swap,unsigned opaque,unsigned external){
    uint32_t alpha=opaque?0xff000000u:0;
    if(swap){
#if defined(__GNUC__) && __GNUC__ >= 8
#pragma GCC unroll 4
#endif
        for(unsigned z=0;z<256;z++){
            uint32_t c=le(src+4*z);
#if defined(__GNUC__)
            lut[z]=(__builtin_bswap32(c)>>8)|alpha;
#else
            lut[z]=palette_bgr46(c)|alpha;
#endif
        }
    }else{
#if defined(__GNUC__) && __GNUC__ >= 8
#pragma GCC unroll 4
#endif
        for(unsigned z=0;z<256;z++)lut[z]=le(src+4*z)|alpha;
    }
    lut[0]=external?0:lut[0]&0xffffffu;
}
/* Most disjoint strips are 16 indices wide. Expose the independent
   loads before writing adjacent pixels. The atlas, local table and new
   destination never overlap, even on the shared-page fallback. */
static inline void indexed89(uint32_t *restrict dst,const unsigned char *restrict v,
                             const uint32_t *restrict lut,unsigned w){
    if(w==16){
#if defined(__GNUC__) && __GNUC__ >= 8
#pragma GCC unroll 16
#endif
        for(unsigned i=0;i<16;i++)dst[i]=lut[v[i]];
        return;
    }
    unsigned x=0;
    for(;x+7<w;x+=8){
        uint32_t a=lut[v[x]],b=lut[v[x+1]],c=lut[v[x+2]],d=lut[v[x+3]];
        uint32_t e=lut[v[x+4]],f=lut[v[x+5]],g=lut[v[x+6]],h=lut[v[x+7]];
        dst[x]=a;dst[x+1]=b;dst[x+2]=c;dst[x+3]=d;
        dst[x+4]=e;dst[x+5]=f;dst[x+6]=g;dst[x+7]=h;
    }
    for(;x<w;x++)dst[x]=lut[v[x]];
}
static void private_lut71(uint32_t *lut,const Tile *t){
    if(t->kind==3){
        /* Type 3 passes only the base color to coverage72. */
        lut[0]=palette_bgr46(lut[0]) & 0xffffffu;
    }else if(t->wind_fx){
        lut[0]=0;
        for(unsigned z=1;z<256;z++)lut[z]=wind_color71(palette_bgr46(lut[z]));
    }else{
        palette89(lut,(const unsigned char*)lut,1,t->kind==2,0);
    }
}
/* Type 3 FX store one BGR value and a plane of eight-bit coverage.
   Interleave directly instead of looking up every alpha in a 256-entry
   palette. Preserve RGB even at zero coverage and handle clipped tails. */
#if defined(__arm__) && defined(__ARM_NEON)
#include <arm_neon.h>
#endif
static void coverage72(uint32_t *base,unsigned stride,const unsigned char *raw,
                       unsigned tw,unsigned w,unsigned h,uint32_t rgb){
    /* A single-color effect only varies in coverage. Keep the four
       interleaved source registers adjacent across an entire row. The
       compiler's vst4 intrinsic otherwise shuffles all four per 8 pixels. */
    for(unsigned y=0;y<h;y++){
        const unsigned char *v=raw+y*tw;
        uint32_t *dst=base+y*stride;
        unsigned x=0;
#if defined(__arm__) && defined(__ARM_NEON)
        if(w>=8){
            unsigned groups=w>>3;
            const unsigned char *in=v;
            uint32_t *out=dst;
            __asm__ volatile(
                "vdup.8 d0,%[blue]\n\t"
                "vdup.8 d1,%[green]\n\t"
                "vdup.8 d2,%[red]\n\t"
                "1: vld1.8 {d3},[%[in]]!\n\t"
                "subs %[count],%[count],#1\n\t"
                "vst4.8 {d0-d3},[%[out]]!\n\t"
                "bne 1b"
                : [in] "+&r"(in),[out] "+&r"(out),[count] "+&r"(groups)
                : [blue] "r"(rgb),[green] "r"(rgb>>8),[red] "r"(rgb>>16)
                : "d0","d1","d2","d3","cc","memory");
            x=w&~7u;
        }
#endif
        for(;x<w;x++)dst[x]=rgb|((unsigned)v[x]<<24);
    }
}
#ifdef ACTORS50
static void raw_column108(unsigned char *,const unsigned char *,unsigned,unsigned);
static void index_column108(uint32_t *,const unsigned char *,unsigned,unsigned,const uint32_t *);
#endif
static int paint(Atlas *a,X86Guest *g,unsigned page,uint32_t *dst){
    uint32_t lut[256];unsigned last=~0u;
    unsigned char scratch57[32768];
    if(!(a->covered60[page>>5]&(1u<<(page&31))))memset(dst,0,4*PAGE_N);
    for(unsigned j=a->sheet[page].first;j;j=a->tiles[j].next){
        Tile *t=a->tiles+j;unsigned w=a->tile*t->w,h=a->tile*t->h,n=w*h,k=t->kind;
        if(k==0 || k==5){
            if(last){const unsigned char *pal=mb_span(g,a->owner+16,1024);if(!pal)return 0;
                palette89(lut,pal,a->external_rgb || k==5,1,1);
                last=0;}
        }else if(k!=1 && last!=t->pal){
            if(!fetch(a,t->pal,lut,k==3?4:1024))return 0;
            private_lut71(lut,t);
            last=t->pal;
        }
        unsigned bytes=n*(k==1?4:(k>=4?2:1));
        if(bytes>sizeof scratch57)return 0;
        const unsigned char *raw=view57(a,t->off,scratch57,bytes);
        if(!raw)return 0;
        /* Dispatch by tile, never by pixel. Palettized actors account for
           most first-use misses. Keep the optional alpha plane independent. */
        uint32_t *base=dst+256*t->y+t->x;
#ifdef ACTORS50
        /* Use the direct cel kernels for 16-pixel columns on a cold
           sheet too. The destination is word-aligned and the source
           spans the whole tile. Preserve the original tile order. */
        if(w==16 && k<3){
            if(k==1)raw_column108((unsigned char *)base,raw,1024,h);
            else index_column108(base,raw,1024,h,lut);
            continue;
        }
#endif
        if(k==1){
            if(w==256){memcpy(base,raw,bytes);continue;}
            for(unsigned y=0;y<h;y++)memcpy(base+256*y,raw+4*y*w,4*w);
        }else if(k==3){
            coverage72(base,256,raw,w,w,h,lut[0]);
        }else if(k<4){
            for(unsigned y=0;y<h;y++){
                const unsigned char *px=raw+y*w;
                uint32_t *to=base+256*y;
                indexed89(to,px,lut,w);
            }
        }else{
            for(unsigned y=0;y<h;y++){
                const unsigned char *px=raw+y*w;
                uint32_t *to=base+256*y;
                for(unsigned x=0;x<w;x++)to[x]=(lut[px[x]]&0xffffffu)|((unsigned)px[x+n]<<24);
            }
        }
    }
    return 1;
}
/* The mask controls guest texture creation. Individual strips may still
 * reference other sheets, including shared tiles from earlier animations.
 * Key the CPU pages independently, invalidating them on every palette bind. */
static const unsigned char *page_pixels(Atlas *a,X86Guest *g,unsigned page){
    Resident *r=cached;
    for(unsigned i=0;i<MB_CG_CACHE;i++){
        Resident *q=cached+i;
        if(q->owner==a->owner && q->page==page){
            q->age=++epoch;return (const unsigned char *)q->pixels;
        }
        if(!q->owner || (r->owner && q->age<r->age))r=q;
    }
    if(!r->pixels)r->pixels=malloc(4*PAGE_N);
    r->owner=0;
    if(!r->pixels || !paint(a,g,page,r->pixels))return NULL;
    r->owner=a->owner;r->page=page;r->age=++epoch;
    return (const unsigned char *)r->pixels;
}
static const char *compose_error;
/* A vertical fighter strip is typically 16 BGRA pixels wide. Copy the
   64-byte row inline instead of making a libc call for every scanline.
   Clipped widths and the existing whole-page path keep normal memcpy. */
static inline void column60(unsigned char *dst,const unsigned char *src,unsigned stride,unsigned rows){
    for(unsigned y=0;y<rows;y++){
        const unsigned char *s=src+y*1024;
        unsigned char *d=dst+y*stride;
#if defined(__arm__) && defined(__ARM_NEON)
        uint8x16_t a=vld1q_u8(s),b=vld1q_u8(s+16),c=vld1q_u8(s+32),e=vld1q_u8(s+48);
        vst1q_u8(d,a);vst1q_u8(d+16,b);vst1q_u8(d+32,c);vst1q_u8(d+48,e);
#else
        memcpy(d,s,64);
#endif
    }
}
/* The original 00406750 assembles a BGRA surface for a single sprite.
   The consumer reads the wrapper, dimensions and reciprocal UV scale
   immediately. Pin every surface submitted in the current frame. */
extern int d9_frame_count;
/* Tall stages can have 55 layers before an actor or an effect is drawn.
 * Increase the number of small cells, keeping the same pixel budget. */
#define N_SPRITES 160
#define SPRITE_BUDGET (20u<<20)
typedef struct {
    uint32_t owner,index,handle,id,bytes,frame,age;
    unsigned char *pixels;
    uint32_t backing;
} Sprite;
static Sprite sprites[N_SPRITES];
static uint32_t sprite_age,sprite_bytes;
/* BG26's two ten-frame animation cycles plus the backdrop are 39.4 MiB.
 * CDRAM surfaces have no backing in the ordinary sprite heap. Charging
 * both pools against one LRU evicted every flame before its next use. */
static unsigned mappedPayload76;
/* Hints only. Check the full key after every hit. Rebind, sparse row
   collisions and D3D texture reuse therefore need no extra ownership. */
/* One-based indices keep empty buckets zero. Actor and background IDs
   can share a hash slot without forcing a walk over the entire cache. */
_Static_assert(N_SPRITES<=255 && N_SPRITES%32==0,"invalid sprite bitset capacity");
static uint8_t row49[1024],next91[N_SPRITES],texture49[1024];
static unsigned occupied91[(N_SPRITES+31)/32];
static inline unsigned row_hash49(uint32_t owner,uint32_t index){
    return ((owner*0x9e3779b1u>>22)+index)&1023;
}
/* The six static BG01 surfaces alone occupy 18,030,592 bytes. Avoid
   duplicating these in the user heap and the fenced upload arena.
   Only CDRAM mappings with a GXM-compatible stride can be borrowed.
   An independent table preserves the ABI and CPU software path. */
static struct {unsigned enabled,bytes;int uid[N_SPRITES];const unsigned char *pixel[1024];} bg47;
void mb_bg_enable47(void){bg47.enabled=1;}
int mb_bg_direct47(unsigned i,const unsigned char *p){
    return i<1024 && p && bg47.pixel[i]==p;
}
#if defined(__vita__) && defined(__arm__)
#include <psp2/gxm.h>
#endif
#if (defined(__vita__) && defined(__arm__)) || defined(MB_CG65_TEST)
static unsigned char *bg_surface47(unsigned size,int *uid){
    if(!bg47.enabled || size<(512u<<10))return NULL;
    unsigned bytes=(size+0x3ffffu)&~0x3ffffu;
    SceKernelFreeMemorySizeInfo info={sizeof info};
    if(bytes>(44u<<20)-bg47.bytes)return NULL;
    /* Use only genuinely spare blocks above the old stage cap. Never
       drop a packed actor (or the FX cache) for speculative residency. */
    int optional76=bg47.bytes+bytes>(24u<<20);
    int id=-1;
    do{
        if(sceKernelGetFreeMemorySize(&info)<0 || info.size_cdram<0)return NULL;
        if((unsigned)info.size_cdram>=bytes+(16u<<20))
            id=sceKernelAllocMemBlock("MBA_bg",SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW,bytes,NULL);
    }while(id<0 && !optional76 && (
#ifdef BG_IDLE121
       (warm121.bytes && drop121()) ||
#endif
       fire_shed76() || shed65()));
    if(id<0)return NULL;
    void *p=NULL;
    if(sceKernelGetMemBlockBase(id,&p)<0 || !p ||
       sceGxmMapMemory(p,bytes,SCE_GXM_MEMORY_ATTRIB_READ)<0){
        sceKernelFreeMemBlock(id);return NULL;
    }
    memset(p,0,size);*uid=id;bg47.bytes+=bytes;return p;
}
static void bg_release47(void *p,int uid,unsigned bytes){
    extern void mb_gpu_sync(void);
    mb_gpu_sync();
    if(sceGxmUnmapMemory(p)>=0){
        sceKernelFreeMemBlock(uid);
        bg47.bytes-=(bytes+0x3ffffu)&~0x3ffffu;
    }
}
#else
static unsigned char *bg_surface47(unsigned n,int *uid){return NULL;}
static void bg_release47(void *p,int uid,unsigned bytes){}
#endif
static void drop_sprite(Sprite *s){
    mb_cg_tex_release(s->id);
    unsigned k=(unsigned)(s-sprites);
    unsigned bucket=row_hash49(s->owner,s->index);
    uint8_t *link=row49+bucket;
    while(*link && *link!=k+1)link=next91+(*link-1);
    if(*link)*link=next91[k];
    next91[k]=0;
    occupied91[k>>5]&=~(1u<<(k&31));
    if(bg47.uid[k]){
        mappedPayload76-=s->bytes;
        bg47.pixel[(s->id>>7)&1023]=NULL;
        bg_release47(s->pixels,bg47.uid[k]-1,s->bytes);
        bg47.uid[k]=0;
    }else if(s->backing)hle_heap_free(s->backing);
    else free(s->pixels);
    hle_heap_free(s->handle);sprite_bytes-=s->bytes;
    memset(s,0,sizeof *s);
}
static void drop_sprites(uint32_t owner){
    if(owner)for(unsigned j=0;j<N_SPRITES;j++)if(sprites[j].owner==owner)drop_sprite(sprites+j);
}
/* A failed allocation can happen below the byte budget. Only free
   surfaces not referenced by this frame, including on a D9 slot retry. */
static int reclaim44(void){
    Sprite *old=NULL,*mapped51=NULL;
    for(unsigned i=0;i<N_SPRITES;i++){
        Sprite *s=sprites+i;
        if(!s->owner || s->frame==(unsigned)d9_frame_count)continue;
        /* A failed allocation used to evict the next visible layer
           from the previous frame, then rebuild it every single tick. */
        if(s->bytes>=(512u<<10) && (unsigned)d9_frame_count-s->frame<=1){
            Atlas *layer=lookup(s->owner);
            if(layer && layer->memory)continue;
        }
        /* The PC can hide an entire stage for many frames during an
           attack. A mapped layer is not competing for either heap.
           Evict an ordinary cold cel first instead of fencing, unmapping
           and rebuilding the multi-MiB layer as soon as the flash ends. */
        if(bg47.uid[i]){
            if(!mapped51 || s->age<mapped51->age)mapped51=s;
        }else if(!old || s->age<old->age)old=s;
    }
    if(!old)old=mapped51;
    if(!old)return 0;
    drop_sprite(old);
    return 1;
}
static Sprite *make_room(unsigned bytes){
    if(bytes>SPRITE_BUDGET)return NULL;
    for(;;){
        unsigned limit=SPRITE_BUDGET+mappedPayload76;
        if(sprite_bytes<=limit && bytes<=limit-sprite_bytes){
            for(unsigned j=N_SPRITES/32;j--;){
                unsigned free91=~occupied91[j];
                if(free91)return sprites+(j*32+31-__builtin_clz(free91));
            }
        }
        if(!reclaim44())return NULL;
    }
}
static uint32_t inv(unsigned n){
    float x=1.f/n;uint32_t v;memcpy(&v,&x,4);return v;
}
static void backing_log44(X86Guest *g,Atlas *a,unsigned index,const char *status,unsigned bytes){
#if defined(__vita__) && defined(__arm__)
    extern X86Guest *g_valid_guest;
    extern void mb_measure40(const char*,int);
    static unsigned reports;
    if(g!=g_valid_guest || reports>=24 || d9_frame_count<120)return;
    char text[156];
    int n=snprintf(text,sizeof text,"[r65-cgmem] frame=%u map=%u bg=%u index=%u bytes=%u live=%u status=%s\n",
        (unsigned)d9_frame_count,RD32(g,0x54ce90),a->memory!=NULL,index,bytes,sprite_bytes,status);
    if(n>0 && n<(int)sizeof text){++reports;mb_measure40(text,n);}
#endif
}
/* The normal palette cels often need one or two columns from an otherwise
 * cold 256x256 page. On resident actors decode those strips directly into the
 * destination, without expanding the entire sheet or evicting a hot FX sheet.
 * Private BGRA/alpha strips use the same checked range reader.
 * Shared pages with overlapping writes stay on the complete page path. */
#ifdef ACTORS50
/* Short runs of strips from the same fighter page used to walk the
   full linked list once per strip. Keep the four most recent disjoint
   pages as cell -> tile indices. This stores no borrowed pixel pointers or
   palette state and never changes overlapping-page draw order. */
typedef struct {const Atlas *owner;unsigned page;uint16_t cells[32*32];} CellMap70;
static CellMap70 cellMaps70[4];
static unsigned lastCell70;
static unsigned cell_tile70(const Atlas *a,unsigned page,unsigned sx,unsigned sy){
    unsigned shift=tile_shift56(a->tile),stride=256u>>shift;
    unsigned pos=(sy>>shift)*stride+(sx>>shift);
    for(unsigned i=0;i<4;i++){
        CellMap70 *m=cellMaps70+((lastCell70-i)&3u);
        if(m->owner==a && m->page==page)return m->cells[pos];
    }
    CellMap70 *m=cellMaps70+(++lastCell70&3u);
    memset(m->cells,0,sizeof(uint16_t)*stride*stride);
    for(unsigned j=a->sheet[page].first;j;j=a->tiles[j].next){
        const Tile *t=a->tiles+j;
        unsigned off=(t->y>>shift)*stride+(t->x>>shift);
        for(unsigned y=0;y<t->h;y++,off+=stride)
            for(unsigned x=0;x<t->w;x++)m->cells[off+x]=j;
    }
    m->owner=a;m->page=page;
    return m->cells[pos];
}
static void forget_cells70(Atlas *a){
    for(unsigned j=0;j<4;j++)if(cellMaps70[j].owner==a)cellMaps70[j].owner=NULL;
}
/* A cold fighter or effect often needs many 16-pixel columns. For raw
   BGRA the source and destination can both be unaligned. The caller has verified
   that the entire source column is contiguous and in bounds. */
static void raw_column108(unsigned char *dst,const unsigned char *src,
                          unsigned pitch,unsigned rows){
#if defined(__arm__) && defined(__ARM_NEON)
    if(!rows)return;
    /* Expand in C so the Thumb compiler sees the loop size when
       deciding whether surrounding branches fit a short encoding.
       Use the original single-row loop for clipped strips. */
#define RAW_ROW109 \
        "vld1.8 {d0-d3}, [%[in]]!\n\t" \
        "vld1.8 {d4-d7}, [%[in]]!\n\t" \
        "vst1.8 {d0-d3}, [%[out]]!\n\t" \
        "vst1.8 {d4-d7}, [%[out]], %[step]\n\t"
    __asm__ volatile(
        "tst %[rows],#7\n\t"
        "bne 2f\n\t"
        "1:\n\t"
        RAW_ROW109 RAW_ROW109 RAW_ROW109 RAW_ROW109
        RAW_ROW109 RAW_ROW109 RAW_ROW109 RAW_ROW109
        "subs %[rows],%[rows],#8\n\t"
        "bne 1b\n\t"
        "b 3f\n\t"
        "2:\n\t"
        RAW_ROW109
        "subs %[rows],%[rows],#1\n\t"
        "bne 2b\n\t"
        "3:"
        : [in] "+&r"(src),[out] "+&r"(dst),[rows] "+&r"(rows)
        : [step] "r"(pitch-32)
        : "d0","d1","d2","d3","d4","d5","d6","d7","cc","memory");
#undef RAW_ROW109
#else
    for(unsigned i=0;i<rows;i++)memcpy(dst+i*pitch,src+i*64,64);
#endif
}
/* Issue four independent lookups before each burst store. Read the
   original table even for index zero to preserve transparent matte RGB.
   STM requires a word-aligned destination. */
static void index_column108(uint32_t *dst,const unsigned char *src,
                            unsigned pitch,unsigned rows,const uint32_t *lut){
#if defined(__arm__) && defined(__thumb2__)
    if(!rows)return;
    __asm__ volatile(
        "1:\n\t"
        ".irp i,0,4,8,12\n\t"
        "ldrb r0, [%[in], #(\\i+0)]\n\t"
        "ldrb r1, [%[in], #(\\i+1)]\n\t"
        "ldrb r2, [%[in], #(\\i+2)]\n\t"
        "ldrb r3, [%[in], #(\\i+3)]\n\t"
        "ldr r0, [%[lut], r0, lsl #2]\n\t"
        "ldr r1, [%[lut], r1, lsl #2]\n\t"
        "ldr r2, [%[lut], r2, lsl #2]\n\t"
        "ldr r3, [%[lut], r3, lsl #2]\n\t"
        "stmia %[out]!, {r0-r3}\n\t"
        ".endr\n\t"
        "add %[in],%[in],#16\n\t"
        "add %[out],%[out],%[step]\n\t"
        "subs %[rows],%[rows],#1\n\t"
        "bne 1b"
        : [in] "+&r"(src),[out] "+&r"(dst),[rows] "+&r"(rows)
        : [step] "r"(pitch-64),[lut] "r"(lut)
        : "r0","r1","r2","r3","cc","memory");
#else
    for(unsigned y=0;y<rows;y++)indexed89(dst+y*(pitch/4),src+y*16,lut,16);
#endif
}
static int strip61(Atlas *a,X86Guest *g,unsigned page,unsigned sx,unsigned sy,
                   unsigned w,unsigned h,unsigned char *out,unsigned pitch,
                   uint32_t *lut,unsigned *prepared){
    unsigned bit=1u<<(page&31);
    if(!(a->single65[page>>5]&bit))return 0;
    /* P_ARC + WARC can leave the larger atlas file-backed. view57
       supplies the same checked bytes for raw and packed data. Decode
       only the requested rectangle on disjoint pages, including private
       palettes, instead of fetching other animations on a cold page. */
    unsigned j=cell_tile70(a,page,sx,sy);
    if(j){
        const Tile *t=a->tiles+j;
        unsigned x=sx-t->x,y=sy-t->y;
        if(x>=256 || y>=256)return 0;
        unsigned tw=t->w*a->tile,th=t->h*a->tile;
        if(x+w>tw || y+h>th)return 0;
        unsigned char scratch[32768];
        unsigned k=t->kind,n=tw*th;
        if(k==1){
            if(n>sizeof scratch/4)return 0;
            const unsigned char *src=view57(a,t->off,scratch,n*4);
            if(!src)return 0;
            /* The PC CG already stores this rectangle as BGRA. A raw
               special-effect cel need not paint a 256x256 staging sheet. */
            src+=4*(tw*y+x);
            if(w==tw && pitch==4*w)memcpy(out,src,4*w*h);
            else if(w==16 && tw==16)raw_column108(out,src,pitch,h);
            else for(unsigned row=0;row<h;row++){
                if(w==16)memcpy(out+row*pitch,src+row*tw*4,64);
                else memcpy(out+row*pitch,src+row*tw*4,w*4);
            }
            return 1;
        }
        if((!k || k==5) && *prepared!=k+1){
            const unsigned char *pal=mb_span(g,a->owner+16,1024);
            if(!pal)return 0;
            palette89(lut,pal,a->external_rgb || k==5,1,1);
            *prepared=k+1;
        }else if(k>=2 && k<=4 && *prepared!=t->pal){
            /* The palette precedes the row, well past the reserved keys
               0 (empty), 1 (P8) and 6 (external RGB plus alpha). */
            *prepared=0;
            if(!fetch(a,t->pal,lut,k==3?4:1024))return 0;
            private_lut71(lut,t);
            *prepared=t->pal;
        }
        unsigned bytes=k>=4?2*n:n;
        if(bytes>sizeof scratch)return 0;
        const unsigned char *raw=view57(a,t->off,scratch,bytes);
        if(!raw)return 0;
        raw+=tw*y+x;
        if(k==3){
            coverage72((uint32_t *)out,pitch/4,raw,tw,w,h,lut[0]);
            return 1;
        }
        if(k<3 && w==16 && tw==16 && !((uintptr_t)out&3u)){
            index_column108((uint32_t *)out,raw,pitch,h,lut);
            return 1;
        }
        for(unsigned row=0;row<h;row++){
            uint32_t *dst=(uint32_t*)(out+row*pitch);
            const unsigned char *v=raw+row*tw;
            if(k>=4){
#if defined(__GNUC__) && __GNUC__ >= 8
#pragma GCC unroll 4
#endif
                for(unsigned u=0;u<w;u++)dst[u]=(lut[v[u]]&0xffffffu)|((unsigned)v[u+n]<<24);
                continue;
            }
            indexed89(dst,v,lut,w);
        }
        return 1;
    }
    return 0;
}
#endif
/* P_ARC's large star effects fill every column except a transparent
   16-row footer. Prove each destination strip starts exactly where the
   previous one ended. A gap, overlap, reordered strip, clipped edge or
   partial column requires the usual full clear. The ordinary drawing
   loop still validates all source accesses and never publishes on error. */
static unsigned dense_prefix109(const unsigned char *s,unsigned count,
                                int32_t x0,int32_t y0,unsigned w,unsigned h){
    if(!s || (w&15u) || h<=16)return 0;
    unsigned x=0,y=0;
    for(unsigned i=0;i<count;i++,s+=12){
        unsigned len=s[8];
        if(!len || len>16 ||
           (unsigned)sh(s)+128u-(unsigned)x0!=x ||
           (unsigned)sh(s+2)+224u-(unsigned)y0!=y)return 0;
        y+=len*16;
        if(y==h-16){x+=16;y=0;}
        else if(y>h-16)return 0;
    }
    return x==w && !y ? w*(h-16)*4 : 0;
}

#ifdef AHEAD112
/* Disjoint P_ARC effects often touch 4-6 compressed blocks in one cel.
   In a short queue, a fixed two-block lead wastes both mailboxes on
   blocks the producer has already decoded. Plan at the cel boundary.
   Only the game thread reads guest metadata and borrowed memory. */
static unsigned cel_edge114(Atlas *a,const unsigned char *strip,int last){
    unsigned sx,sy;
    unsigned page=unpack_strip56(le(strip+4),4,&sx,&sy);
    if(page>=a->pages || sx>=256 || sy>=256 || !(a->single65[page>>5]&(1u<<(page&31))))return ~0u;
    unsigned tile=cell_tile70(a,page,sx,sy);
    if(!tile || tile>a->used)return ~0u;
    const Tile *t=a->tiles+tile;
    if(t->kind!=1)return ~0u;
    unsigned n=(unsigned)t->w*t->h*16*16*4;
    if(!n || t->off>a->size || n>a->size-t->off)return ~0u;
    return (t->off+(last?n-1:0))/WINDOW;
}
static void next_cel114(Atlas *a,X86Guest *g,unsigned actor,unsigned index){
    if(index>=3000)return;
    unsigned key=row_hash49(a->owner,index);
    for(unsigned i=row49[key];i;i=next91[i-1]){
        Sprite *sp=sprites+i-1;
        if(sp->owner==a->owner && sp->index==index)return;
    }
    unsigned compact=RD32(g,a->owner+0x410+4*index);
    if(compact>=a->rows)return;
    const unsigned char *row=mb_span(g,a->blocks[1]+88*compact,88);
    if(!row || le(row+32)!=1)return;
    unsigned from=le(row+76),count=le(row+80);
    if(!count || count>2048 || from>a->total || count>a->total-from)return;
    const unsigned char *s=mb_span(g,a->blocks[2]+12*from,12*count);
    if(!s)return;
    unsigned lo=cel_edge114(a,s,0),hi=cel_edge114(a,s+12*(count-1),1);
    Stream50 *st=stream50+actor;
    if(hi>=st->chunks || hi<lo || hi-lo>=DEPTH112 || !st->data)return;
    WarmBank44 *w=warm44+actor;
    unsigned ways=a->ways37+(w->windows45?w->n45:0),added=0;
    if(ways>48)return;
    for(unsigned k=lo;k<=hi && added<live112;k++){
        unsigned j=0;
        while(j<ways && (a->len37[j]!=WINDOW || a->off37[j]!=k*WINDOW))++j;
        if(j==ways)added+=queue112(st,k);
    }
    if(added){
        sceKernelSignalSema(bell112,1);
        mb_samples111.queued112+=added;
    }
}
#endif
/* Number of new large BGRA surfaces composed this frame. The existing
   fight summary samples this without timing individual sprites. */
unsigned mb_large109;
static uint32_t compose(Atlas *a,X86Guest *g,uint32_t index){
    compose_error="index";
    if(index>=3000)return 0;
    unsigned compact=RD32(g,a->owner+0x410+4*index);
    if(compact>=a->rows)return 0;
    unsigned key=row_hash49(a->owner,index);
    for(unsigned k=row49[key];k;k=next91[k-1]){
        Sprite *s=sprites+k-1;
        if(s->owner==a->owner && s->index==index){
            s->age=++sprite_age;s->frame=d9_frame_count;
            return s->handle;
        }
    }
#ifdef TRACK111
    unsigned begin112=mb_timing88?(unsigned)sceKernelGetProcessTimeLow():0;
#endif
    compose_error="row";
    unsigned char *row=mb_span(g,a->blocks[1]+88*compact,88);
    if(!row)return 0;
    int32_t x0=le(row+48),y0=le(row+52);
    int64_t width=1LL+(int32_t)le(row+56)-x0,height=1LL+(int32_t)le(row+60)-y0;
    unsigned from=le(row+76),count=le(row+80),tile=a->tile,shift=tile_shift56(tile);
    if(width<=0 || width>2048 || height<=0 || height>2048 ||
        (!count && (width!=1 || height!=1)) || from>a->total || count>a->total-from)return 0;
    unsigned w=width,h=height,bytes=w*h*4;
    compose_error="budget";
    Sprite *slot=make_room(bytes);
    if(!slot)return 0;
    compose_error="pixels";
    /* BG41 has two ~4 MiB layers live together. A fragmented native
       heap can reject the second even with room in the sprite cache.
       Use the checked, already reserved guest arena as a second source.
       Never bind address zero, which produces a solid modulation quad. */
    uint32_t backing=0;
    int block47=-1;
    int raw109=bytes>=(128u<<10) && !a->memory && tile==16 && le(row+32)==1;
    unsigned char *out=a->memory && !(w&7u)?bg_surface47(bytes,&block47):NULL;
    if(raw109)++mb_large109;
    if(!out)do {
        out=raw109?malloc(bytes):calloc(1,bytes);
        if(out)break;
        backing=hle_heap_alloc(bytes);
        if(backing){
            out=mb_span(g,backing,bytes);
            if(out){if(!raw109)memset(out,0,bytes);break;}
            hle_heap_free(backing);backing=0;
        }
    }while(reclaim44());
    if(!out)return 0;
    const unsigned char *src=NULL;
    unsigned prev=~0u,drawn=0;
#ifdef ACTORS50
    unsigned actor=(unsigned)(a-atlases),prepared=0;
#ifdef AHEAD112
    int predict114=raw109 && live112 && mb_timing88 && actor<MB_CG_SLOTS &&
                   a->tiles && a->sheet && stream50[actor].data && !stream50[actor].saber66 &&
                   (victims49.owners&(1u<<actor)) && princess112(stream50+actor);
    if(actor<MB_CG_SLOTS)stream50[actor].large112=!predict114 && bytes>=(96u<<10) && !a->memory && count>=6;
#endif
    /* Unpacked actors sharing the same live loan can also fetch a
       single disjoint strip. Avoid reading unrelated cels just to paint a
       whole page. A trimmed source with all displaced bytes saved is
       still fully resident. Lost prefixes retain the recovery path. */
    int direct=actor<MB_CG_SLOTS && stream50[actor].released51==stream50[actor].saved51 &&
        (stream50[actor].data || (pool50.loaded && (victims49.owners&(1u<<actor)) &&
                                  a->file && !a->memory));
#ifdef FIRE76
    if(a==fireCache76.atlas)direct=1;
#endif
    /* A file-backed effect or fighter without a resident loan still has
       checked read windows. On a cold disjoint sheet read only the tiles
       touched by this pose. Keep hot full pages, backgrounds, damaged
       loans and overlapping tile sheets on the original path. */
    int window104=!direct && actor<MB_CG_SLOTS && a->file && !a->memory &&
                  a->ways37 && !stream50[actor].released51;
#ifdef AHEAD112
    /* Losing the first packed pages need not invalidate the other 600+
       blocks. view57/inflate50 still check every split and fall back to
       the original file for an actual hole. Reuse hot assembled sheets. */
    if(!direct && actor<MB_CG_SLOTS && stream50[actor].released51 &&
       stream50[actor].data && (victims49.owners&(1u<<actor)) && a->ways37 &&
       a->file && !a->memory && princess112(stream50+actor))window104=1;
#endif
    unsigned cold104=~0u;
    uint32_t lut[256];
#endif
    compose_error="strip";
    /* One checked span per row. Try individual strips at a guest memory
     * boundary, preserving validity for non-contiguous guest banks. */
    const unsigned char *rowStrips=count?mb_span(g,a->blocks[2]+12*from,12*count):NULL;
    if(raw109){
        unsigned skip=dense_prefix109(rowStrips,count,x0,y0,w,h);
        memset(out+skip,0,bytes-skip);
    }
    for(unsigned j=0;j<count;j++){
        const unsigned char *s=rowStrips?rowStrips+j*12:mb_span(g,a->blocks[2]+12*(from+j),12);
        if(!s)goto fail;
        unsigned sx,sy;
        unsigned p=unpack_strip56(le(s+4),shift,&sx,&sy);
        int len=(int8_t)s[8];
        int sw=len<0?-len*(int)tile:(int)tile,shh=len>0?len*(int)tile:(int)tile;
        int64_t dx=(int64_t)sh(s)+128-x0,dy=(int64_t)sh(s+2)+224-y0;
        if(p>=a->pages || !len || sx+sw>256 || sy+shh>256)goto fail;
        if(dx>=width || dy>=height || dx+sw<=0 || dy+shh<=0)continue;
        if(dx<0){sx-=dx;sw+=dx;dx=0;}
        if(dy<0){sy-=dy;shh+=dy;dy=0;}
        if(dx+sw>width)sw=width-dx;
        if(dy+shh>height)shh=height-dy;
        unsigned char *d=out+4*((unsigned)dy*w+(unsigned)dx);
        drawn=1;
#ifdef ACTORS50
        if(p!=prev && (direct || window104)){
            if(window104 && p!=cold104 && (a->single65[p>>5]&(1u<<(p&31)))){
                unsigned i=0;
                while(i<MB_CG_CACHE && (cached[i].owner!=a->owner || cached[i].page!=p))++i;
                cold104=i==MB_CG_CACHE?p:~0u;
            }
            if((direct || p==cold104) &&
               strip61(a,g,p,sx,sy,sw,shh,d,w*4,lut,&prepared))continue;
            cold104=~0u;
        }
#endif
        if(p!=prev){
            src=page_pixels(a,g,p);prev=p;
            if(!src){compose_error="page";goto fail;}
            if(!a->sheet[p].tex){
                static unsigned recovered;
                if(++recovered<=8)fprintf(stderr,"[r65-page] owner=%08X index=%u page=%u recovered=1\n",a->owner,index,p);
            }
        }
        const unsigned char *v=src+4*(sy*256+sx);
        /* Use the SDK bulk copy for strided data. Whole aligned pages
           can be transferred in one call instead of one per row. */
        if(sw==16)column60(d,v,w*4,shh);
        else if(sw==256 && w==256)memcpy(d,v,1024*shh);
        else for(int k=0;k<shh;k++)memcpy(d+k*w*4,v+k*1024,sw*4);
    }
    /* A valid zero-strip 1x1 entry (V_SION 717) is a transparent cel.
       Keep the slot so that the last visible pose cannot bleed into it. */
    if(count && !drawn)goto fail;
#ifdef AHEAD112
    if(predict114)next_cel114(a,g,actor,index+1);
#endif
    compose_error="guest";
    uint32_t handle;
    do handle=hle_heap_alloc(80);while(!handle && reclaim44());
    unsigned char *ptr=handle?mb_span(g,handle,80):NULL;
    if(!ptr){if(handle)hle_heap_free(handle);goto fail;}
    compose_error="texture";
    uint32_t id;
    do id=d9_tex_create(g,w,h);while(!id && reclaim44());
    if(!id){hle_heap_free(handle);goto fail;}
    memset(ptr,0,80);
    put32(ptr,handle+8);put32(ptr+8,w);put32(ptr+12,h);
    put32(ptr+16,id);put32(ptr+20,id+64);
    put32(ptr+48,w);put32(ptr+52,h);put32(ptr+64,inv(w));put32(ptr+68,inv(h));
    *slot=(Sprite){a->owner,index,handle,id,bytes,(unsigned)d9_frame_count,++sprite_age,out,backing};
    unsigned slot91=(unsigned)(slot-sprites);
    occupied91[slot91>>5]|=1u<<(slot91&31);
    next91[slot91]=row49[key];row49[key]=(uint8_t)(slot91+1);
    texture49[(id>>7)&1023]=(uint8_t)(slot-sprites);
    if(block47>=0){
        mappedPayload76+=bytes;
        bg47.uid[slot-sprites]=block47+1;
        bg47.pixel[(id>>7)&1023]=out;
    }
    sprite_bytes+=bytes;
#ifdef TRACK111
    if(begin112){
        unsigned dt=(unsigned)sceKernelGetProcessTimeLow()-begin112;
        if(a->memory)mb_samples111.map_us112+=dt;
        else mb_samples111.actor_us112+=dt;
    }
#endif
#ifdef FIRE76
    if(a==fireCache76.atlas)fire_used76(a,index);
#endif
#ifdef BG_IDLE121
    if(a==warm121.atlas)warm121.drawn=1;
#endif
    if(backing || (a->memory && bytes>=(1u<<20)))backing_log44(g,a,index,block47>=0?"cdram_ok":backing?"guest_ok":"native_ok",bytes);
    if(sprite_age<5 || (sprite_age<256 && !a->memory && (index==1456 || index==1487 || index==1449 || index==1485)))fprintf(stderr,"[r65-sprite] owner=%08X index=%u size=%ux%u bytes=%u\n",a->owner,index,w,h,sprite_bytes);
    return handle;
fail:
    if(block47>=0)bg_release47(out,block47,bytes);
    else if(backing)hle_heap_free(backing);
    else free(out);
    return 0;
}

/* 004B69B0's program is the entire prefix before the embedded CG.
 * In maps such as BG19 it already includes a 7.25 MiB FX bank. Copying
 * the bank and then that prefix needs 15,200,588 additional bytes. The
 * PC does not check either allocation before memcpy: a null destination
 * overwrites the guest executable, scene, mode and stage number.
 *
 * Keep the validated DAT allocation live as before. The program reads the
 * leading track table, 00418420 reads the distinct bank at +fx, and the
 * atlas reads the trailing CG. The same layout applies to split DATs.
 * The PC clears each handle in the usual order. Only the atlas owns the
 * allocation after 004B6BB5, including across a restart of the round. */
static uint32_t borrowed,source,extent,fx55;
extern uint32_t hle_heap_size(uint32_t);
int mb_bg_memory(X86Guest *g,uint32_t target,uint32_t site){
    uint32_t sp=g->r[4],arg=RD32(g,sp+4);
    if(site==0x4b69cb && target==0x4e0230){
        borrowed=source=extent=0;
        uint32_t dat=RD32(g,0x767198),size=hle_heap_size(dat);
        unsigned char *b=mb_span(g,dat,size);
        if(!dat || !b || size<36 || memcmp(b,"bgmake",6))return 0;
        unsigned off=le(b+28),len=le(b+32);
        if(off<36 || off>size || len>size-off || len!=arg || len<0x4f30 ||
           memcmp(b+off,"BMP Cutter3",11))return 0;
        source=dat;extent=len;borrowed=dat+off;
        g->r[0]=borrowed;
    }else if(site==0x4b69f6 && target==0x4e0230 && source && borrowed &&
             source==RD32(g,0x767198)){
        unsigned off=RD32(g,source+20),prefix=borrowed-source;
        if(off<36 || off>prefix || arg>prefix-off || !arg || arg!=RD32(g,source+24))return 0;
        fx55=source+off;
        g->r[0]=fx55;
    }else if(site==0x4b6a3a && target==0x4e0230 && source && borrowed &&
             source==RD32(g,0x767198) && arg==borrowed-source){
        g->r[0]=source;
    }else if(target==0x4e63c0 && (site==0x4b69e3 || site==0x4b6a0e || site==0x4b6a4a)){
        /* Never let the flat-memory CRT interpret guest NULL as writable.
         * A separate, valid destination still takes the original path. */
        if(arg && arg!=RD32(g,sp+8))return 0;
        g->r[0]=arg;
    }else if(site==0x4b6fa1 && target==0x4e00d0 && borrowed && arg==borrowed){
        borrowed=0;g->r[0]=0;
    }else if(site==0x4b6bb5 && target==0x4e00d0 && source && arg==source){
        Atlas *a=lookup(RD32(g,0x74fea0));
        source=0;
        if(a && a->memory && !a->owned)a->owned=arg;
        /* If no atlas was built, the program at 00750830 owns the DAT
         * instead, and 004B68FF will release it through the normal CRT. */
        else if(RD32(g,0x750830)!=arg)return 0;
        g->r[0]=0;
    }else if((site==0x4b68ff || site==0x4b6a31) && target==0x4e00d0){
        Atlas *a=lookup(RD32(g,0x74fea0));
        if(!arg || !a || a->owned!=arg)return 0;
        g->r[0]=0;
    }else if(site==0x4b692f && target==0x4e00d0 && arg && arg==fx55){
        fx55=0;g->r[0]=0;
    }else return 0;
    g->r[4]=sp+4;return 1;
}
/* The small guest DAT carries the real header. All sheet rows, alignments,
   palette data and tile pixels are fetched from the same original DAT. */
static uint32_t map_atlas(X86Guest *g){
    unsigned char *b=mb_span(g,borrowed,extent);
    if(!b || extent<0x4f30)return 0;
    unsigned size=extent,at=le(b+0x4f24);
    const unsigned char *desc=NULL;
    if(extent==0x4f30){
        unsigned end=borrowed+extent+16384u;
        if(!source || end<source || end-source+332u>hle_heap_size(source))return 0;
        desc=mb_span(g,end,332);
        if(!desc || !desc[12] || desc[331])return 0;
        unsigned start=le(desc+4),kept=borrowed-source;
        if(le(desc)==0x3647424du){
            if(start<=kept || start-kept>50u*1024u*1024u ||
               RD32(g,source+20)>kept || RD32(g,source+24)!=kept-RD32(g,source+20))return 0;
        }else if(le(desc)!=0x3947424du || start!=kept)return 0;
        size=le(desc+8);
        if(size>(32u<<20) || start>(32u<<20)-size)return 0;
    }
    if(at<0x4f30 || at>=size || (size-at)%24 || size-at>=65535u*24)return 0;
    for(unsigned j=0;j<MB_CG_SLOTS;j++)if(!atlases[j].owner){
        Atlas *a=atlases+j;
        a->memory=b;a->size=size;a->pages=le(b+0x2014)+1;
        unsigned char *align=NULL;
        if(desc){
            a->file=pal_open((const char*)desc+12,"rb");
            a->file_off49=le(desc+4);
#ifdef FIRE76
            fire_attach76(a,source,desc);
#endif
#ifdef BG_IDLE121
            attach121(g,a,source);
#endif
            if(!a->file || pal_size(a->file)!=(int64_t)a->file_off49+size+16384 ||
               !(align=malloc(size-at)) || !get(a,at,align,size-at)){
                free(align);dispose(a);return 0;
            }
        }
        if(!parse(a,g,b,desc?align:b+at,(size-at)/24))dispose(a);
        free(align);
        fprintf(stderr,"[r65-bg] size=%u owner=%08X tile=%u rows=%u pages=%u stream=%u\n",size,a->owner,a->tile,a->rows,a->pages,desc!=NULL);
        return a->owner;
    }
    return 0;
}
/* The compact DAT keeps all FX metadata. During 00418420, the PC adds
 * the original sheet offset to the program base. This is now a logical
 * file address only. Never interpret the adjacent CG header as BGRA.
 * A negative result rejects the upload. Zero means ordinary guest data. */
int mb_stage_fx_read86(X86Guest *g,unsigned addr,unsigned char *dst,unsigned n){
    if(!source || RD32(g,0x767198)!=source || extent!=0x4f30)return 0;
    unsigned kept=RD32(g,source+28),bytes=hle_heap_size(source),tail=0x4f30+16384;
    if(kept>bytes || bytes-kept<tail+332)return -1;
    const unsigned char *desc=mb_span(g,source+kept+tail,332);
    if(!desc)return -1;
    if(le(desc)!=0x3647424du)return 0;
    unsigned start=le(desc+4),pos=addr-source;
    Atlas *a=lookup(RD32(g,0x74fea0));
    if(!a || !a->file || a->memory!=mb_span(g,source+kept,0x4f30) ||
       a->file_off49!=start || pos<kept || pos>=start || n>start-pos ||
       !dst || !n || pal_seek(a->file,pos,0)<0)return -1;
    while(n){
        size_t got=pal_read(dst,n,a->file);
        if(!got || got>n)return -1;
        dst+=got;n-=(unsigned)got;
    }
    return 1;
}
/* During Present, classify actual CG backing, independent of the
 * upload path. Cached atlas tiles and composed sprites can both be used
 * by the characters, shadows, hit sparks, and the stage. A texture ID
 * alone must never be enough: validate its current owner or live page. */
unsigned mb_world_sprite117(unsigned owner,unsigned id){
    if(!id)return 0;
    unsigned key=(id>>7)&1023;
    const Sprite *s=sprites+texture49[key];
    if(s->id==id && s->owner)return s->owner==owner?1u:2u;
    unsigned slot=binding91[key].slot,page=binding91[key].page;
    if(slot<MB_CG_SLOTS){
        const Atlas *a=atlases+slot;
        if(a->owner && a->sheet && page<a->pages && a->sheet[page].tex==id)
            return a->owner==owner?1u:2u;
    }
    return 0;
}

int mb_stage_sprite82(unsigned owner,unsigned id){
    if(!owner || !id)return 0;
    Sprite *s=sprites+texture49[(id>>7)&1023];
    return s->id==id && s->owner==owner;
}
const unsigned char *mb_cg_pixels(X86Guest *g,uint32_t id){
    if(!id)return NULL;
    unsigned key=(id>>7)&1023;
    Sprite *hot=sprites+texture49[key];
    if(hot->id==id)return hot->pixels;
    unsigned slot=binding91[key].slot,page=binding91[key].page;
    if(slot<MB_CG_SLOTS){
        Atlas *a=atlases+slot;
        if(a->owner && a->sheet && page<a->pages && a->sheet[page].tex==id)
            return page_pixels(a,g,page);
    }
    for(unsigned j=0;j<N_SPRITES;j++)if(sprites[j].id==id){
        texture49[key]=j;
        return sprites[j].pixels;
    }
    for(unsigned i=0;i<MB_CG_SLOTS;i++){
        Atlas *a=atlases+i;if(!a->owner)continue;
        for(unsigned j=0;j<a->pages;j++)if(a->sheet[j].tex==id)return page_pixels(a,g,j);
    }
    return NULL;
}
#include "wind67.inc"
int mb_cg_call(X86Guest *g,uint32_t target){
    uint32_t sp=g->r[4],arg=RD32(g,sp+4),ret=0;
    if(target==0x402970u){
        if(!borrowed || arg!=borrowed || RD32(g,0x74fecc)!=arg)return 0;
        ret=map_atlas(g);
        /* The compact header must reopen the original DAT. map_atlas
           disposes failed opens and partial allocations before returning. */
        if(!ret && extent==0x4f30)ret=map_atlas(g);
        if(!ret && extent!=0x4f30)return 0; /* Never pass a split header to the contiguous PC decoder. */
    }else if(target==0x406a00u){
        Atlas *a=lookup(RD32(g,0x74fea0));
        if(!a || !a->memory)return 0;
        fprintf(stderr,"[r65-bg] deferred rows=%u frame=%u\n",a->rows,d9_frame_count);
    }else if(target==0x406750u){
        unsigned char *q=mb_span(g,g->r[2],12);if(!q)return 0;
        Atlas *a=lookup(le(q));if(!a)return 0;
        ret=compose(a,g,le(q+4));
        if(!ret && le(q+4)<3000 && RD32(g,a->owner+0x410+4*le(q+4))<a->rows){
            static unsigned warnings;
            backing_log44(g,a,le(q+4),compose_error,0);
            if(++warnings<=6)fprintf(stderr,"[r65-sprite] unavailable owner=%08X index=%u bytes=%u reason=%s\n",a->owner,le(q+4),sprite_bytes,compose_error);
        }
    }else if(target==0x402db0u){
        unsigned scene=RD32(g,0x55d1d0);
        /* The title's CPU match loads its fighters in scene 13, before
         * scene 1. Use the same bounded atlas reader as the manual VS
         * loader (8). Keep non-actor calls on the original path. */
        if((scene!=8 && scene!=13 && scene!=1) || !RD32(g,sp+8))return 0;
        char name[96],path[280];unsigned n=0;
        for(unsigned i=0;i<256;i++){
            unsigned ch=RD8(g,arg+i);
            if(!ch)break;
            if(ch=='/' || ch=='\\'){n=0;continue;}
            if(n==95)return 0;
            name[n++]=(char)(ch>='a'&&ch<='z'?ch-32:ch);
        }
        name[n]=0;
        if(n<4 || memcmp(name+n-3,".CG",3))return 0;
        const char *source_path=NULL;
        int redirected63=0;
#if (defined(__vita__) && defined(__arm__)) || defined(MB_CG63_TEST)
        extern int mb_saber_file63(const char *,char *,size_t);
        redirected63=mb_saber_file63(name,path,sizeof path);
        if(redirected63)source_path=path;
#endif
#if defined(__vita__) && defined(__arm__)
        extern const char *mb_rare_file50(const char *);
        if(!source_path)source_path=mb_rare_file50(name);
#endif
        if(!source_path){
            int len=snprintf(path,sizeof(path),"%s/0002/%s",g_ext_root,name);
            if(len<=0 || len>=sizeof(path))return 0;
            source_path=path;
        }
        for(unsigned i=0;i<MB_CG_SLOTS;i++)if(!atlases[i].owner){
            Atlas *a=atlases+i;
            if(load(a,g,source_path,redirected63))ret=a->owner;
            fprintf(stderr,"[r65-cg] name=%s bytes=%u pages=%u strips=%u object=%08X\n",name,a->size,a->pages,a->used,ret);
            if(!ret)dispose(a);
            break;
        }
    }else if(target==0x4020e0u){
        Atlas *a=lookup(arg);if(!a)return 0;
        ret=bind(a,g,g->r[0],RD32(g,sp+8));
        fprintf(stderr,"[r65-cg] bind=%08X pages=%u ok=%u\n",arg,a->pages,ret);
    }else if(target==0x401e30u){
        Atlas *a=lookup(g->r[3]);if(!a)return 0;
        /* Direct teardown (without 004B68B0) must not leave aliases
         * pointing into a guest block that is about to be recycled. */
        if(a->owned){
            if(RD32(g,0x74fea0)==a->owner){
                WR32(g,0x74fea0,0);
                WR32(g,0x76e7b4,0);
            }
            if(RD32(g,0x750830)==a->owned)WR32(g,0x750830,0);
            if(fx55 && fx55==a->owned+RD32(g,a->owned+20)){
                if(RD32(g,0x767138)==fx55)WR32(g,0x767138,0);
                fx55=0;
            }
        }
        dispose(a);
    }else return 0;
    g->r[0]=ret;g->r[4]=sp+4;return 1;
}

