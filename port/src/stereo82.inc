/* One stereo second per legacy BGM block. Worker-only I/O, fixed storage,
 * same ring indices and acquire/release handoff as music34. No work on
 * the main thread, no allocations, and no speculative reads on seeks. */
typedef struct {
    unsigned magic,legacy,frames,rate;
    int lv,li,rv,ri;
    unsigned char left[24000],right[24000];
} Stereo82;
_Static_assert(sizeof(Stereo82)==48032,"stereo block");
static int side82[PERIOD];
static int sample82(const unsigned char *plane,unsigned i,int *v,int *k){
    return nibble75((plane[i>>1]>>((i&1)?0:4))&15,v,k);
}
static int stream82(Stereo82 *p,unsigned off,unsigned first,unsigned count){
    if(off<4096 || (off-4096)%12008 || off>73721208-12008 ||
       !count || first>=24000 || count>24000-first)return 0;
    long pos=(long)(off-4096)*4;
#ifdef __vita__
    static int fd=-1;
    if(fd<0)fd=sceIoOpen("ux0:data/mbaacc/stereo82.bin",SCE_O_RDONLY,0);
    if(fd<0)return 0;
    if(sceIoLseek32(fd,pos,SCE_SEEK_SET)!=pos)goto fail;
    for(unsigned done=0;done<sizeof(*p);){
        int n=sceIoRead(fd,(char*)p+done,sizeof(*p)-done);
        if(n<=0)goto fail;
        done+=n;
    }
#else
    static FILE *f;
    if(!f)f=fopen("build/r82/stereo82.bin","rb");
    if(!f)return 0;
    if(fseek(f,pos,SEEK_SET)||fread(p,1,sizeof(*p),f)!=sizeof(*p))return 0;
#endif
    if(p->magic!=0x32385453u || p->legacy!=off || p->rate!=48000 ||
       p->frames>48000 || p->frames<2*(first+count) ||
       (unsigned)p->li>88 || (unsigned)p->ri>88 ||
       (int16_t)p->lv!=p->lv || (int16_t)p->rv!=p->rv)return 0;
    for(unsigned i=0;i<2*first;i++){
        sample82(p->left,i,&p->lv,&p->li);sample82(p->right,i,&p->rv,&p->ri);
    }
    return 1;
#ifdef __vita__
fail:
    sceIoClose(fd);fd=-1;
    return 0;
#endif
}
