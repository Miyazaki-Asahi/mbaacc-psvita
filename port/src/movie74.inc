static void restore74(uint8_t *p,const uint8_t *a,unsigned n){
    /* In-place vertical accumulation must preserve forward order. */
    for(unsigned i=0;i<n;i+=16){
#ifdef __ARM_NEON
        vst1q_u8(p+i,vaddq_u8(vld1q_u8(p+i),vld1q_u8(a+i)));
#else
        for(unsigned j=i;j<i+16;j++)p[j]+=a[j];
#endif
    }
}
static int picture74(int idx,const uint8_t *p,unsigned n,uint8_t *raw,int worker,int fd){
    if(!packed74)return mb_unpack32(p,n,raw);
    if(n<=1 || *p>2 || !mb_unpack32(p+1,n-1,raw))return 0;
    Anchor74 *a=anchor74+worker;
    if(!*p){
        if(!vs_mode35 && idx%12==0 && a->ref && mb_hash58(raw)==title_checks[idx]){
            memcpy(a->ref,raw,TITLE_RAW);a->index=idx;
        }
        return 1;
    }
    if(*p==2){
        restore74(raw+640,raw,307200-640);
        restore74(raw+307200,raw+307200-320,153600);
        return 1;
    }
    if(vs_mode35 || idx%12==0)return 0;
    int at=idx-idx%12;
    if(a->index!=at){
        unsigned start=title_offsets[at],bytes=title_offsets[at+1]-start;
        if(bytes<=1 || bytes>TITLE_MAX)return 0;
        if(!a->ref && !(a->ref=malloc(TITLE_RAW)))return 0;
        /* The compressed block already decoded belongs to this thread.
           Title readers have separate scratch buffers of TITLE_MAX. */
        uint8_t *buf=(uint8_t *)p;
        a->index=-1;
#ifdef MB_PRIME62
        if(worker){
            if(sceIoPread(fd,buf,bytes,start)!=(int)bytes)return 0;
        }else
#endif
        {
            expected44=-1;
            if(fseek(stream32,start,SEEK_SET) || fread(buf,1,bytes,stream32)!=bytes)return 0;
        }
        if(*buf || !mb_unpack32(buf+1,bytes-1,a->ref) || mb_hash58(a->ref)!=title_checks[at])return 0;
        a->index=at;
    }
    restore74(raw,a->ref,TITLE_RAW);
    return 1;
}
