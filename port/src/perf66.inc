/* The VPK owns both the redirected CG and its optional acceleration file.
 * Never look it up in the external PC actor pack, whose index cannot tell
 * two atlases with equal geometry and different pixels apart. */
#if (defined(__vita__) && defined(__arm__)) || defined(MB_PERF66_TEST)
#define PERF66 1
#define SABER_PACK66 "app0:/saber63/SABER.CG.lz4"
#define FX_PACK66 "app0:/saber63/KOFX66.bin"
#ifndef MB_PERF66_TEST
#include <malloc.h>
#endif
static unsigned char *saber_rows66(Atlas *a,const unsigned char *hdr,const unsigned char *align,unsigned start){
    if(a<atlases || a>=atlases+MB_CG_SLOTS)return NULL;
    pal_file *f=pal_open(SABER_PACK66,"rb");
    if(!f)return NULL;
    unsigned char head[40],*rows=NULL;
    unsigned count=0;
    for(unsigned i=0;i<3000;i++)count+=le(hdr+0x2044+4*i)!=~0u;
    if(count && exact50(f,head,sizeof head) && !memcmp(head,"SCG66B01",8)){
        Key50 key;
        memcpy(&key,head+8,sizeof key);
        unsigned bytes=count*72,chunks=(start+WINDOW-1)/WINDOW;
        if(key.size==a->size && key.header==hash36(hdr,0x4f30) &&
           key.table==hash36(align,a->size-start) && le(head+32)==bytes &&
           key.off==sizeof head+bytes && key.bytes>=chunks*5 &&
           key.bytes<=(32u<<20) && key.off+key.bytes==pal_size(f)){
            rows=malloc(bytes);
            if(rows && pal_seek(f,sizeof head,0)>=0 && exact50(f,rows,bytes) && hash36(rows,bytes)==le(head+36)){
                Stream50 *s=stream50+(a-atlases);
                s->key=key;s->chunks=chunks;s->saber66=1;
            }else{free(rows);rows=NULL;}
        }
    }
    pal_close(f);
    return rows;
}
static pal_file *saber_pack66(unsigned *mask){
    Stream50 *first=NULL;
    for(unsigned i=0;i<MB_CG_SLOTS;i++)if((*mask&(1u<<i)) && stream50[i].saber66){
        if(!first)first=stream50+i;
        else *mask&=~(1u<<i);
    }
    if(!first)return NULL;
    pal_file *f=pal_open(SABER_PACK66,"rb");
    if(!f)return NULL;
    if(!pool50.bounce && !(pool50.bounce=malloc(WINDOW+512))){pal_close(f);return NULL;}
    mb_cg_hint50+=first->key.bytes;
    return f;
}
/* Mirrors retain independent palettes and texture handles. Re-resolve the
 * immutable packed data after each miss so either owner can be torn down. */
static Stream50 *source66(unsigned i){
    Stream50 *s=stream50+i;
    if(!s->data && s->saber66)for(unsigned j=0;j<MB_CG_SLOTS;j++){
        Stream50 *other=stream50+j;
        if(other->saber66 && other->data && !memcmp(&other->key,&s->key,sizeof(Key50)))return other;
    }
    return s;
}

/* Offline DXT4 decode uses the very same routine as the runtime fallback.
 * Prefer cached memory. A missing package,
 * pressure, a cancelled load or a rejected strip uses the original path. */
enum { FX_COUNT66=30, FX_HEAD66=16+4*(FX_COUNT66+1) };
static struct {unsigned char *data;unsigned bytes,hits,failed,block;} fx66;
/* In later matches the heap may no longer have a contiguous 2.7 MiB
 * available above its 32 MiB reserve. Only borrow spare unmapped CDRAM
 * after actor preload, retaining every stage layer and keep65's headroom.
 * A zero block tag denotes an ordinary heap allocation. */
#if defined(TILE_BANK48) && (!defined(MB_PERF66_TEST) || defined(MB_KOFX71_TEST))
#define FX_CDRAM71 1
static unsigned keep65(void);
#endif
static unsigned char *alloc_fx71(unsigned n,unsigned *block){
#ifndef MB_PERF66_TEST
    extern unsigned int _get_vita_heap_size(void);
    size_t cap=_get_vita_heap_size(),margin=n+(32u<<20);
    if(cap>=margin && (size_t)mallinfo().uordblks<=cap-margin){
        unsigned char *p=malloc(n);
        if(p)return p;
    }
#elif !defined(MB_KOFX71_TEST)
    return malloc(n);
#endif
#ifdef FX_CDRAM71
    SceKernelFreeMemorySizeInfo info={sizeof info};
    unsigned need=(n+0x3ffffu)&~0x3ffffu;
    if(sceKernelGetFreeMemorySize(&info)<0 || info.size_cdram<0 ||
       (unsigned)info.size_cdram<keep65()+need)return NULL;
    int id=sceKernelAllocMemBlock("MBA_kofx",SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW,need,NULL);
    if(id<0)return NULL;
    void *p=NULL;
    if(sceKernelGetMemBlockBase(id,&p)<0 || !p){sceKernelFreeMemBlock(id);return NULL;}
    *block=(unsigned)id+1;
    return p;
#else
    return NULL;
#endif
}
static void release_fx71(unsigned char *p,unsigned block){
#ifdef FX_CDRAM71
    if(block){sceKernelFreeMemBlock((int)(block-1));return;}
#endif
    free(p);
}
static void free_fx66(void){
    if(!fx66.data)return;
    char line[104];
    int n=snprintf(line,sizeof line,"[r66-fx] packed=%u hits=%u failed=%u cdram=%u\n",fx66.bytes,fx66.hits,fx66.failed,!!fx66.block);
    if(n>0 && n<(int)sizeof line)mb_measure40(line,n);
    release_fx71(fx66.data,fx66.block);memset(&fx66,0,sizeof fx66);
}
static unsigned fx_size66(unsigned k){
    return 4*(k<25?640*480:k<27?512*512:256*256);
}
static void warm_fx66(void){
    unsigned char *tail=victims49.base;
    if(!tail || fx66.data)return;
    pal_file *f=pal_open(FX_PACK66,"rb");
    if(!f)return;
    unsigned char *p=NULL;
    unsigned block=0;
    int64_t size=pal_size(f);
    if(size<=FX_HEAD66 || size>(4<<20))goto done;
    unsigned n=(unsigned)size;
    if(!(p=alloc_fx71(n,&block)))goto done;
    unsigned h=2166136261u;
    for(unsigned pos=0;pos<n;){
        unsigned amount=n-pos;
        if(amount>65536u)amount=65536u;
        unsigned char *buf=block && pool50.bounce?pool50.bounce:p+pos;
        if(!exact50(f,buf,amount) || victims49.base!=tail)goto done;
        for(unsigned j=pos?0:12;j<amount;j++)h=(h^buf[j])*16777619u;
        if(buf!=p+pos)memcpy(p+pos,buf,amount);
        pos+=amount;
        mb_io_yield44();
        if(victims49.base!=tail)goto done;
    }
    if(memcmp(p,"KOFX66B1",8) || h!=le(p+8) || !le(p+12) || le(p+12)>=65536 ||
       le(p+16)!=FX_HEAD66 || le(p+FX_HEAD66-4)!=n)goto done;
    for(unsigned i=0;i<FX_COUNT66;i++){
        unsigned pos=le(p+16+4*i),end=le(p+20+4*i);
        if(pos>=end || end>n)goto done;
        for(unsigned j=0;j<fx_size66(i);j+=WINDOW){
            if(end-pos<5)goto done;
            unsigned bytes=le(p+pos);
            if(!bytes || bytes>WINDOW+512 || bytes>end-pos-4)goto done;
            pos+=4+bytes;
        }
        if(pos!=end)goto done;
    }
    fx66.data=p;fx66.bytes=n;fx66.block=block;
    p=NULL;block=0;
done:
    release_fx71(p,block);pal_close(f);
}
static int decode50(const unsigned char *,unsigned,unsigned char *,unsigned);
unsigned mb_fx_pixels66(unsigned k,unsigned char *out,unsigned bytes){
    const unsigned char *src=fx66.data;
    if(!src || !out || k>=FX_COUNT66 || bytes!=fx_size66(k))return 0;
    unsigned pos=le(src+16+4*k),end=le(src+20+4*k);
    if(pos<FX_HEAD66 || pos>=end || end>fx66.bytes)goto bad;
    while(bytes){
        unsigned n=bytes>WINDOW?WINDOW:bytes;
        if(end-pos<5)goto bad;
        unsigned len=le(src+pos);
        if(!len || len>WINDOW+512 || len>end-pos-4)goto bad;
        const unsigned char *data=src+pos+4;
        if(fx66.block && pool50.bounce){
            memcpy(pool50.bounce,data,len);data=pool50.bounce;
        }
        if(!decode50(data,len,out,n))goto bad;
        pos+=4+len;out+=n;bytes-=n;
    }
    if(pos!=end)goto bad;
    ++fx66.hits;return k==29?le(src+12):1;
bad:
    ++fx66.failed;return 0;
}
#endif

