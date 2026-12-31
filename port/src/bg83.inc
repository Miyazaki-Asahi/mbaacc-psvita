/* Stage DATs keep their original names and logical offsets. Each independent
   block is either LZ4 or stored as-is. A short read (streamed stage atlas)
   inflates just the containing blocks. A full load decodes into its existing
   allocation, with no second stage-sized copy or allocation in the loop. */
enum { BG_BLOCK83=65536u, BG_LIMIT83=32u<<20 };
typedef struct { char magic[8]; uint32_t raw,bytes,count,check; } BgHeader83;
typedef struct { uint32_t end,check; } BgIndex83;
_Static_assert(sizeof(BgHeader83)==24 && sizeof(BgIndex83)==8,"BG83 index layout");
typedef struct {
    int fd;
    unsigned next110;
    BgHeader83 h;
    BgIndex83 block[];
} BgFile83;
static int bg_path83(const char *path){
    size_t n=strlen(path);
    if(n<8)return 0;
    const char *q=path+n-8;
    return (n==8 || q[-1]=='/' || q[-1]=='\\') &&
           (q[0]|32)=='b' && (q[1]|32)=='g' &&
           q[2]>='0' && q[2]<='9' && q[3]>='0' && q[3]<='9' &&
           q[4]=='.' && (q[5]|32)=='d' && (q[6]|32)=='a' && (q[7]|32)=='t';
}
/* One bounded cache shared across open stages. Never yield cooperatively,
   allocate memory or enter stdio with this lock held. */
static struct {
    unsigned busy;
    const BgFile83 *owner;
    unsigned block;
    unsigned char packed[BG_BLOCK83],plain[BG_BLOCK83];
} bg_window83;
static void bg_take83(void){
    while(__atomic_exchange_n(&bg_window83.busy,1u,__ATOMIC_ACQUIRE))
        sceKernelDelayThread(100);
}
static void bg_give83(void){
    __atomic_store_n(&bg_window83.busy,0u,__ATOMIC_RELEASE);
}
/* This descriptor is private to one logical stage stream. PAL seeks
   move the logical cursor only. Skip kernel seeks between consecutive
   compressed blocks and forget our physical position on any I/O error.
   Calls are serialized by bg_take83, including partial and cached reads. */
static int bg_payload110(BgFile83 *f,unsigned pos,unsigned char *out,unsigned n){
    unsigned next=f->next110;
    f->next110=~0u;
    if(next!=pos && sceIoLseek(f->fd,pos,SCE_SEEK_SET)!=pos)return 0;
    unsigned got=0;
    while(got<n){
        int k=sceIoRead(f->fd,out+got,n-got);
        if(k<=0 || (unsigned)k>n-got)return 0;
        got+=(unsigned)k;
    }
    f->next110=pos+n;
    return 1;
}
static int bg_block83(BgFile83 *f,unsigned k,unsigned offset,unsigned char *dst,unsigned n){
    unsigned char *cache=bg_window83.plain;
    if(bg_window83.owner==f && bg_window83.block==k){
        memcpy(dst,cache+offset,n);
        return 1;
    }
    unsigned pos=k?f->block[k-1].end:sizeof(f->h)+f->h.count*sizeof(BgIndex83);
    unsigned len=f->block[k].end-pos;
    unsigned raw=f->h.raw-k*BG_BLOCK83;
    if(raw>BG_BLOCK83)raw=BG_BLOCK83;
    int partial=n!=raw;
    unsigned char *out=partial?cache:dst;
    unsigned char *packed=len<raw?bg_window83.packed:out;
    if(partial)bg_window83.owner=NULL;
    if(!bg_payload110(f,pos,packed,len) ||
       cg_words83(packed,len)!=f->block[k].check ||
       (len<raw && !mb_unpack_cg83(packed,len,out,raw)))return 0;
    if(partial){
        bg_window83.owner=f;
        bg_window83.block=k;
        memcpy(dst,cache+offset,n);
    }
    return 1;
}
static size_t bg_read83(void *cookie,unsigned pos,void *dst,unsigned n){
    BgFile83 *f=cookie;
    if(pos>=f->h.raw)return 0;
    if(n>f->h.raw-pos)n=f->h.raw-pos;
    unsigned done=0;
    while(done<n){
        unsigned off=pos%BG_BLOCK83,take=n-done;
        if(take>BG_BLOCK83-off)take=BG_BLOCK83-off;
        bg_take83();
        int ok=bg_block83(f,pos/BG_BLOCK83,off,(unsigned char *)dst+done,take);
        bg_give83();
        if(!ok)break;
        pos+=take;done+=take;
    }
    return done;
}
static void bg_close83(void *cookie){
    bg_take83();
    if(bg_window83.owner==cookie)bg_window83.owner=NULL;
    bg_give83();
    free(cookie);
}
static int bg_open83(Palm83 *p,int fd){
    BgHeader83 h;
    if(!cg_at83(fd,0,&h,8)){
        /* An I/O failure must not expose the physical index as a raw file.
           Only genuinely short legacy or empty files may use this branch. */
        int64_t size=sceIoLseek(fd,0,SCE_SEEK_END);
        return size>=0 && size<8 && sceIoLseek(fd,0,SCE_SEEK_SET)==0?0:-1;
    }
    if(memcmp(h.magic,"MBG83LZ4",8))
        return sceIoLseek(fd,0,SCE_SEEK_SET)==0?0:-1;
    if(!cg_at83(fd,8,(unsigned char *)&h+8,sizeof h-8) ||
       h.raw>BG_LIMIT83 || h.raw<=h.bytes || h.bytes<=sizeof h ||
       h.count!=(h.raw+BG_BLOCK83-1)/BG_BLOCK83 ||
       sceIoLseek(fd,0,SCE_SEEK_END)!=h.bytes)return -1;
    unsigned bytes=h.count*sizeof(BgIndex83),pos=sizeof h+bytes;
    if(pos>=h.bytes)return -1;
    BgFile83 *f=malloc(sizeof(*f)+bytes);
    if(!f)return -1;
    f->fd=fd;f->h=h;
    if(!cg_at83(fd,sizeof h,f->block,bytes) ||
       h.check!=(cg_words83((const unsigned char *)&h,sizeof h-4)^
                 cg_words83((const unsigned char *)f->block,bytes)))goto fail;
    f->next110=pos; /* index read ended at the first payload byte */
    for(unsigned i=0;i<h.count;i++){
        unsigned end=f->block[i].end;
        if(end<=pos || end>h.bytes || end-pos>BG_BLOCK83 ||
           end-pos>h.raw-i*BG_BLOCK83)goto fail;
        pos=end;
    }
    if(pos!=h.bytes)goto fail;
    *p=(Palm83){.size=h.raw,.state=f,.read=bg_read83,.close=bg_close83};
    return 1;
fail:
    free(f);
    return -1;
}
