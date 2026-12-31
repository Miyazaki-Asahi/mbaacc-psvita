/* Read the virtual, byte-for-byte BMP Cutter3 stream represented by the
   external R82 strip cache plus the original atlas header and align table.
   A raw .CG still works, even with no matching strip cache. Headers and
   tables do not pay the decode cost. The existing resident strip and GPU
   paths stay ahead of this backstop; it runs only for actual file reads. */
#include "samples111.inc"
enum { CG_HEAD83=0x4f30, CG_STRIP83=98304, CG_MAX83=128*1024*1024 };
typedef struct {uint32_t size,header,table,off,bytes,hash;} CgKey83;
typedef struct {uint32_t off,hash;} CgSlice83;
typedef struct {
    char magic[8];
    CgKey83 key;
    uint32_t align,reserved,sourceSize,blocks,kind,prefix,sourceIndex,check;
} CgHeader83;
_Static_assert(sizeof(CgHeader83)==64 && sizeof(CgSlice83)==8,"CG83 index layout");
typedef struct {
    int index,bank;
    CgHeader83 h;
    CgSlice83 block[];
} CgFile83;
extern int mb_unpack_cg83(const unsigned char *,unsigned,unsigned char *,unsigned);
static unsigned cg_sig83(const void *data,unsigned n){
    const unsigned char *p=data;
    unsigned h=2166136261u;
    while(n--)h=(h^*p++)*16777619u;
    return h;
}
static unsigned cg_words83(const unsigned char *p,unsigned n){
    uint32_t h=n;
    while(n>=4){uint32_t v;memcpy(&v,p,4);h=(h^v)*16777619u;n-=4;p+=4;}
    while(n--)h=(h^*p++)*16777619u;
    return h;
}
static int cg_at83(int fd,unsigned pos,void *dst,unsigned n){
    if(sceIoLseek(fd,pos,SCE_SEEK_SET)!=pos)return 0;
    while(n){
        int got=sceIoRead(fd,dst,n);
        if(got<=0 || (unsigned)got>n)return 0;
        dst=(unsigned char *)dst+got;
        n-=(unsigned)got;
    }
    return 1;
}
/* One fixed scratch window for all open actors, independent of loaned GXM
   memory. No loader callback, cooperative yield, stdio, or allocation inside
   this critical section. The raw kernel read is at most one packed block.
   The cache key includes the open file and is invalidated before free. */
static struct {
    unsigned busy;
    const CgFile83 *owner;
    unsigned block;
    unsigned char packed[CG_STRIP83+512],plain[CG_STRIP83];
} cg_window83;
static void cg_take83(void){
    while(__atomic_exchange_n(&cg_window83.busy,1u,__ATOMIC_ACQUIRE))
        sceKernelDelayThread(100);
}
static void cg_give83(void){
    __atomic_store_n(&cg_window83.busy,0u,__ATOMIC_RELEASE);
}
static int cg_block83(const CgFile83 *f,unsigned k){
    if(cg_window83.owner==f && cg_window83.block==k)return 1;
    unsigned pos=f->block[k].off;
    unsigned end=k+1<f->h.blocks?f->block[k+1].off:f->h.key.bytes;
    unsigned bytes=end-pos-4,raw=f->h.key.size-k*CG_STRIP83;
    if(raw>CG_STRIP83)raw=CG_STRIP83;
    unsigned char *p=cg_window83.packed;
    cg_window83.owner=NULL;
#ifdef TRACK111
    unsigned begin=mb_timing88?(unsigned)sceKernelGetProcessTimeLow():0;
#endif
    if(!cg_at83(f->bank,f->h.key.off+pos+4,p,bytes))return 0;
#ifdef TRACK111
    if(begin)count111(&mb_samples111.disk,&mb_samples111.disk_us,&mb_samples111.disk_peak,begin);
#endif
    if(cg_words83(p,bytes)!=f->block[k].hash ||
       !mb_unpack_cg83(p,bytes,cg_window83.plain,raw))return 0;
    cg_window83.block=k;cg_window83.owner=f;
    return 1;
}
static size_t cg_read83(void *cookie,unsigned pos,void *dst,unsigned n){
    const CgFile83 *f=cookie;
    unsigned done=0;
    if(pos>=f->h.key.size)return 0;
    if(n>f->h.key.size-pos)n=f->h.key.size-pos;
    while(done<n){
        unsigned char *p=(unsigned char *)dst+done;
        unsigned take=n-done;
        if(pos>=f->h.align){
            if(!cg_at83(f->index,f->h.prefix+CG_HEAD83+(pos-f->h.align),p,take))break;
            if(pos==f->h.align && take==f->h.key.size-f->h.align &&
               cg_sig83(p,take)!=f->h.key.table)break;
        }else if(pos<CG_HEAD83 && take<=CG_HEAD83-pos){
            if(!cg_at83(f->index,f->h.prefix+pos,p,take))break;
            if(!pos && take==CG_HEAD83 && cg_sig83(p,take)!=f->h.key.header)break;
        }else{
            unsigned k=pos/CG_STRIP83,start=pos%CG_STRIP83;
            if(take>CG_STRIP83-start)take=CG_STRIP83-start;
            if(take>f->h.align-pos)take=f->h.align-pos;
            cg_take83();
            int ok=cg_block83(f,k);
            if(ok)memcpy(p,cg_window83.plain+start,take);
            cg_give83();
            if(!ok)break;
        }
        pos+=take;done+=take;
    }
    return done;
}
/* Opaque PAL handles can come from other backends. Only inspect a
   Vita descriptor while the CG83 backend has open streams. */
static unsigned cg_active108;
static void cg_close83(void *cookie){
    __atomic_fetch_sub(&cg_active108,1u,__ATOMIC_RELAXED);
    CgFile83 *f=cookie;
    cg_take83();
    if(cg_window83.owner==f)cg_window83.owner=NULL;
    cg_give83();
    sceIoClose(f->bank);
    free(f);
}
static int cg_path83(const char *path){
    size_t n=strlen(path);
    return n>3 && path[n-3]=='.' && (path[n-2]=='C'||path[n-2]=='c') &&
           (path[n-1]=='G'||path[n-1]=='g');
}
/* Query the already-open immutable descriptor. Seeking to EOF just to
   validate an index used to walk the 279 MiB strip bank once per actor.
   Keep the seek-based check for kernels without this stat operation. */
static int64_t cg_stat116(int fd){
#ifdef MB_PACK_STAT116
    SceIoStat st={0};
    if(sceIoGetstatByFd(fd,&st)==0 && st.st_size>0)return st.st_size;
#else
    (void)fd;
#endif
    return -1;
}
static int64_t cg_length116(int fd){
    int64_t n=cg_stat116(fd);
    return n>0?n:sceIoLseek(fd,0,SCE_SEEK_END);
}
static int cg_open83(Palm83 *p,const char *path,int fd){
    CgHeader83 h;
    /* R82 raw actors and small, non-actor or modded files must still go
       through the normal PAL path. Do not request the pack for them. */
    if(!cg_at83(fd,0,&h,8)){
        /* An I/O failure must not expose the physical index as a raw file.
           Only genuinely short legacy or empty files may use this branch. */
        int64_t size=sceIoLseek(fd,0,SCE_SEEK_END);
        return size>=0 && size<8 && sceIoLseek(fd,0,SCE_SEEK_SET)==0?0:-1;
    }
    if(memcmp(h.magic,"MCG83B01",8))
        return sceIoLseek(fd,0,SCE_SEEK_SET)==0?0:-1;
    if(!cg_at83(fd,8,(unsigned char *)&h+8,sizeof h-8))return -1;
    if(h.kind>1 || h.reserved || h.key.size>=CG_MAX83 ||
       h.align<CG_HEAD83 || h.align>=h.key.size ||
       h.blocks!=(h.align+CG_STRIP83-1)/CG_STRIP83 ||
       h.prefix!=sizeof h+h.blocks*sizeof(CgSlice83) ||
       h.sourceSize>0x7fffffffu || h.key.off>h.sourceSize ||
       h.key.bytes>h.sourceSize-h.key.off || h.key.bytes<5*h.blocks ||
       (h.kind?(h.sourceIndex!=8 || h.key.off<40):
        (h.sourceIndex<16 || (h.sourceIndex-16)%24 || h.sourceIndex>=16+128*24 ||
         h.key.off<16+128*24)) ||
       cg_length116(fd)!=h.prefix+CG_HEAD83+h.key.size-h.align)return -1;
    if(h.kind!=(unsigned)(strncmp(path,"app0:",5)==0))return -1;
    unsigned bytes=h.blocks*sizeof(CgSlice83);
    CgFile83 *f=malloc(sizeof(*f)+bytes);
    if(!f)return -1;
    f->index=fd;f->bank=-1;f->h=h;
    if(!cg_at83(fd,sizeof h,f->block,bytes) ||
       (cg_sig83(&h,sizeof h-4)^cg_sig83(f->block,bytes))!=h.check ||
       f->block[0].off)goto fail;
    for(unsigned i=0;i<h.blocks;i++){
        unsigned start=f->block[i].off;
        unsigned end=i+1<h.blocks?f->block[i+1].off:h.key.bytes;
        if(start>=end || end>h.key.bytes || end-start<5 || end-start>CG_STRIP83+516)goto fail;
    }
    f->bank=sceIoOpen(h.kind?"app0:/saber63/SABER.CG.lz4":"ux0:data/mbaacc/actors50.bin",SCE_O_RDONLY,0);
    CgKey83 key;
    if(f->bank<0 || cg_length116(f->bank)!=h.sourceSize ||
       !cg_at83(f->bank,h.sourceIndex,&key,sizeof key) || memcmp(&key,&h.key,sizeof key))goto fail;
    *p=(Palm83){.size=h.key.size,.state=f,.read=cg_read83,.close=cg_close83};
    __atomic_fetch_add(&cg_active108,1u,__ATOMIC_RELAXED);
    return 1;
fail:
    if(f->bank>=0)sceIoClose(f->bank);
    free(f);
    return -1;
}

#if defined(__vita__) && defined(__arm__)
int mb_cg_packed108(const pal_file *f){
    return __atomic_load_n(&cg_active108,__ATOMIC_RELAXED) && f && f->layer.read==cg_read83;
}
#endif
