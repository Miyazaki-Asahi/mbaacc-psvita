
/* A separate player for the multiplexed opening, never entered from the
 * title attract loop. Share the decoder arena only while the guest is idle. */
#if defined(__vita__) || defined(MB_OP_TEST)
#ifndef OP_PATH37
#define OP_PATH37 "ux0:data/mbaacc/gamedata/Movie/MBAA_OP.mpeg"
#endif
#ifdef __vita__
#include <psp2/ctrl.h>
#include <psp2/kernel/threadmgr.h>
static int skip_op37(void){
    SceCtrlData pad={0};
    return sceCtrlPeekBufferPositive(0,&pad,1)>0 &&
        (pad.buttons&(SCE_CTRL_START|SCE_CTRL_CROSS|SCE_CTRL_CIRCLE));
}
static void delay_op37(unsigned us){sceKernelDelayThread(us);}
#else
extern int skip_op37(void);
extern void delay_op37(unsigned);
#endif
extern int mb_op_frame37(unsigned char *,unsigned);
#if defined(__vita__) || defined(MB_SMALL54_TEST)
#ifndef OP_FAST54
#define OP_FAST54 "app0:/OP54.mpg"
#endif
extern int mb_op_frame39(unsigned char *,unsigned,unsigned,unsigned);
#endif
static int size54(unsigned w,unsigned h){
#if defined(__vita__) || defined(MB_SMALL54_TEST)
    if((w==384 && h==288) || (w==448 && h==336) || (w==592 && h==336))return 1;
#endif
    return w==640 && h==480;
}
static int display54(unsigned char *data,unsigned n,unsigned w,unsigned h){
#if defined(__vita__) || defined(MB_SMALL54_TEST)
    if((w==384 && h==288) || (w==448 && h==336) || (w==592 && h==336))return mb_op_frame39(data,n,w,h);
#endif
    return w==640 && h==480 && mb_op_frame37(data,n);
}
extern void mb_op_audio37(const int16_t *,unsigned);
static unsigned resample37(plm_samples_t *a,unsigned rate,unsigned *phase,int16_t *dst){
    unsigned i=0;
    for(unsigned j=0;j<a->count;j++){
        float y=(a->interleaved[2*j]+a->interleaved[2*j+1])*15000.f;
        int16_t v=(int16_t)(y>32767?32767:y< -32768?-32768:y);
        *phase+=48000;
        while(*phase>=rate){dst[i++]=v;*phase-=rate;}
    }
    return i;
}
/* The optional, independently-addressable cache is built on the host from
 * the original movie. Each picture is losslessly LZ4-coded after a 4:3 area
 * filter and per-picture precision selection. PCM follows the original clock.
 * Keep a two-picture lead for continuous audio and short card-read stalls. */
#if defined(__vita__) || defined(MB_OP_CACHE_TEST)
#ifndef MB_OP_CACHE39
#define MB_OP_CACHE39 "ux0:data/mbaacc/op39.bin"
#endif
extern int mb_op_frame39(unsigned char *,unsigned,unsigned,unsigned);
enum { OP_W39=480, OP_H39=360, OP_N39=1950, OP_PCM39=3122155,
       OP_Y39=OP_W39*OP_H39, OP_RAW39=OP_Y39*3/2, OP_MAX39=OP_RAW39+4096+8192,
       OP_AHEAD39=3 };
typedef struct {
    uint8_t magic[8];
    uint32_t w,h,n,pcm,off[OP_N39+1],check[OP_N39];
} OpHeader39;
typedef struct {
    uint8_t yuv[OP_RAW39];
    int16_t samples[4096];
    unsigned n;
} OpPicture39;
typedef struct {
    OpHeader39 hdr;
    OpPicture39 lead[OP_AHEAD39];
    uint8_t block[OP_MAX39],rgba[OP_Y39*4];
} OpQueue39;

static unsigned op_hash39(const uint8_t *s,unsigned n,unsigned v){
    while(n>=4){
        unsigned x;memcpy(&x,s,4);s+=4;n-=4;
        v=((v<<5)|(v>>27))^x;
    }
    if(n){
        unsigned x=0;memcpy(&x,s,n);
        v=((v<<5)|(v>>27))^x;
    }
    return v;
}
static int op_header39(FILE *fp,OpHeader39 *h){
    if(fread(h,1,sizeof(*h),fp)!=sizeof(*h) || memcmp(h->magic,"MB39OP01",8) ||
       h->w!=OP_W39 || h->h!=OP_H39 || h->n!=OP_N39 || h->pcm!=OP_PCM39 ||
       h->off[0]!=sizeof(*h))return 0;
    for(unsigned i=0;i<OP_N39;i++){
        unsigned size=h->off[i+1]-h->off[i];
        unsigned audio=2*(i+1==OP_N39?OP_PCM39-i*1600:1600);
        if(h->off[i+1]<=h->off[i] || size<=audio || size>OP_MAX39 ||
           size-audio>OP_RAW39+4096)return 0;
    }
    return !fseek(fp,0,SEEK_END) && ftell(fp)==(long)h->off[OP_N39] &&
           !fseek(fp,sizeof(*h),SEEK_SET);
}
static int op_read39(FILE *fp,OpQueue39 *q,unsigned i){
    if(i>=OP_N39)return 0;
    OpPicture39 *p=q->lead+i%OP_AHEAD39;
    p->n=i+1==OP_N39?OP_PCM39-i*1600:1600;
    unsigned bytes=q->hdr.off[i+1]-q->hdr.off[i],audio=2*p->n;
    if(fread(q->block,1,bytes,fp)!=bytes ||
       !mb_unpack39(q->block+audio,bytes-audio,p->yuv,OP_RAW39) ||
       op_hash39(q->block,audio,op_hash39(p->yuv,OP_RAW39,0))!=q->hdr.check[i])return 0;
    memcpy(p->samples,q->block,audio);
    return 1;
}
static int op_cached39(FILE *fp,OpQueue39 *q){
    unsigned shown=0,last=0,pcm=0,peak=0;
    int skip=skip_op37(),status=0;
    if(!op_header39(fp,&q->hdr))return -1;
    for(unsigned i=0;i<OP_AHEAD39;i++)if(!op_read39(fp,q,i))return -1;
    fprintf(stderr,"[r65-op] cache 480x360 fps=30 audio=48000 bytes=%u\n",q->hdr.off[OP_N39]);
    uint64_t origin=now_us();
    unsigned next=0;
    for(unsigned i=0;i<OP_N39;i++){
        uint64_t start=now_us();
        int key=skip_op37();
        if(key && !skip){status=1;break;}
        skip=key;
        if(start-origin>90000000ull){status=-6;break;}
        /* The first three are primed. Slot i-1 is free after presentation. */
        if(i && i+OP_AHEAD39-1<OP_N39 && !op_read39(fp,q,i+OP_AHEAD39-1)){
            fprintf(stderr,"[r65-op] bad cache packet %u\n",i+OP_AHEAD39-1);
            status=-1;break;
        }
        while(next<i+OP_AHEAD39 && next<OP_N39){
            OpPicture39 *s=q->lead+next%OP_AHEAD39;
            mb_op_audio37(s->samples,s->n);pcm+=s->n;next++;
        }
        uint64_t target=origin+(uint64_t)i*1000000/30;
        if(shown && i+1<OP_N39 && now_us()>target+33333 && i+1-last<3)continue;
        OpPicture39 *cur=q->lead+i%OP_AHEAD39;
        plm_frame_t f={0};
        f.width=OP_W39;f.height=OP_H39;
        f.y=(plm_plane_t){OP_W39,OP_H39,cur->yuv};
        f.cb=(plm_plane_t){OP_W39/2,OP_H39/2,cur->yuv+OP_Y39};
        f.cr=(plm_plane_t){OP_W39/2,OP_H39/2,cur->yuv+OP_Y39*5/4};
#ifdef __ARM_NEON
        mb_convert_bgra(&f,q->rgba,OP_W39*4);
#else
        plm_frame_to_bgra(&f,q->rgba,OP_W39*4);
        for(unsigned j=3;j<OP_Y39*4;j+=4)q->rgba[j]=255;
#endif
        uint64_t ready=now_us();
        if(ready-start>peak)peak=(unsigned)(ready-start);
        if(ready<target && target-ready<=34000)delay_op37((unsigned)(target-ready));
        if(!mb_op_frame39(q->rgba,i+1,OP_W39,OP_H39)){status=-5;break;}
        shown++;last=i+1;
    }
    if(!status){
        uint64_t until=origin+(uint64_t)OP_N39*1000000/30;
        while(now_us()<until&&!skip_op37())delay_op37(2000);
    }
    fprintf(stderr,"[r65-op] cached frames=%u shown=%u audio48=%u elapsed_ms=%u peak_ready_us=%u\n",
            last,shown,pcm,(unsigned)((now_us()-origin)/1000),peak);
    return status;
}
static int try_op39(void){
    FILE *fp=fopen(MB_OP_CACHE39,"rb");if(!fp)return -1;
    setvbuf(fp,(char *)read_cache,_IOFBF,sizeof read_cache);
    OpQueue39 *q=malloc(sizeof(*q));
    int status=q?op_cached39(fp,q):-1;
    fclose(fp);free(q);return status;
}
#endif


#ifndef OP_PATH48
#define OP_PATH48 "app0:/MBOP.mpg"
#endif

/* One owner for the demuxer, both decoders, FILE and the longjmp arena.
   A decoded PLM picture lives in rotating reference storage. Publish a copy,
   never the reference, to the game thread that owns the GPU and audio feed. */
#if defined(__vita__) || defined(MB_PIPE53_TEST)
extern void mb_measure40(const char *,int);
extern unsigned mb_op_pending53(void);
enum { OP_LEAD53=3, OP_Y53=640*480, OP_FRAME53=OP_Y53*3/2 };
typedef struct {
    uint8_t yuv[OP_FRAME53];
    int16_t audio[5120];
    unsigned n,w,h;
} OpSlot53;
typedef struct {
    unsigned in,out,cancel,done,limit,rate,decode_us,peak_us;
    int status;
    OpSlot53 slot[OP_LEAD53];
    uint8_t rgba[OP_Y53*4];
} OpPipe53;
static OpPipe53 *op_pipe53;
#define LOAD53(x) __atomic_load_n(&(x),__ATOMIC_ACQUIRE)
#define STORE53(x,y) __atomic_store_n(&(x),(y),__ATOMIC_RELEASE)
static int op_decode53(OpPipe53 *q){
    if(setjmp(exhausted))return -2;
    plm_t *p=plm_create_with_file(file,0);
    if(!p || !plm_has_headers(p) || !size54(plm_get_width(p),plm_get_height(p)) ||
       plm_get_framerate(p)!=30.0)return -3;
    unsigned rate=plm_get_samplerate(p);
    if(rate!=44100 && rate!=48000 && rate!=32000)return -4;
    q->rate=rate;
    unsigned pcm=0,phase=0;
    for(unsigned i=0;i<q->limit;i++){
        while(i-LOAD53(q->out)>=OP_LEAD53 && !LOAD53(q->cancel))
            sceKernelDelayThread(600);
        if(LOAD53(q->cancel))return 1;
        uint64_t before=now_us();
        OpSlot53 *s=q->slot+i%OP_LEAD53;
        s->n=0;
        while(pcm<i*1600+3200){
            plm_samples_t *a=plm_decode_audio(p);
            if(!a)break;
            if(a->count>PLM_AUDIO_SAMPLES_PER_FRAME ||
               s->n+(a->count*48000u+rate-1)/rate>5120)return -7;
            unsigned n=resample37(a,rate,&phase,s->audio+s->n);
            if(!n)return -7;
            s->n+=n;pcm+=n;
            if(LOAD53(q->cancel))return 1;
        }
        plm_frame_t *f=plm_decode_video(p);
        if(!f)return i?0:-3;
        unsigned w=f->width,h=f->height;
        if(!size54(w,h) || f->y.width!=w || f->cb.width!=w/2 ||
           f->cr.width!=w/2 || f->y.height<h ||
           f->cb.height<h/2 || f->cr.height<h/2)return -3;
        unsigned y=w*h;
        s->w=w;s->h=h;
        memcpy(s->yuv,f->y.data,y);
        memcpy(s->yuv+y,f->cb.data,y/4);
        memcpy(s->yuv+y*5/4,f->cr.data,y/4);
        unsigned cost=(unsigned)(now_us()-before);
        q->decode_us+=cost;
        if(cost>q->peak_us)q->peak_us=cost;
        STORE53(q->in,i+1);
    }
    return 0;
}
static int op_worker53(unsigned len,void *arg){
    (void)len;(void)arg;
    OpPipe53 *q=op_pipe53;
    q->status=op_decode53(q);
    STORE53(q->done,1);
    return 0;
}
/* -100 means no worker acquired the file. Leave the serial path available
   on small heaps or when a thread cannot be created. */
static int op_play53(const char *path,unsigned limit){
    uint64_t begin=now_us(),origin=0;
    int previous=skip_op37(),status=0;
    /* All three discs fit in the existing 5 MiB arena, including
       the three copied pictures. The allocator starts after the queue.
       If another stream exhausts the arena before frame one, retry it
       without the queue and allow the serial decoder the whole arena. */
    _Static_assert(sizeof(OpPipe53)<OP_POOL37,"OP queue does not fit");
    file=fopen(path,"rb");
    if(!file)return -1;
    op_arena37=1;pool=malloc(OP_POOL37);
    if(!pool)return -100;
    OpPipe53 *q=(OpPipe53 *)pool;
    taken=(sizeof(*q)+15u)&~15u;
    memset(q,0,(size_t)((uint8_t *)q->slot-pool));
    setvbuf(file,(char *)read_cache,_IOFBF,sizeof read_cache);
    q->limit=limit;
    op_pipe53=q;
    int id=sceKernelCreateThread("mb_mpeg",op_worker53,0x10000101,0x20000,0,0,NULL);
    if(id<0 || sceKernelStartThread(id,0,NULL)<0){
        if(id>=0)sceKernelDeleteThread(id);
        op_pipe53=NULL;return -100;
    }
    unsigned i=0,sent=0,pcm=0,waits=0,late=0,convert=0,present=0,primed=0;
    uint64_t first=0;
    for(;;){
        int key=skip_op37();
        if(key && !previous){status=1;break;}
        previous=key;
        uint64_t now=now_us();
        if(now-begin>(uint64_t)limit*1000000/30+10000000ull){status=-6;break;}
        unsigned done=LOAD53(q->done),end=LOAD53(q->in);
        if(done && i==end){status=q->status;break;}
        if(i==end || (!primed && !done && end<OP_LEAD53)){
            if(primed)waits++;
            delay_op37(1000);continue;
        }
        if(!primed){origin=now;first=now-begin;primed=1;}
        /* The first slot already carries two frames of audio. Stay at
           least two pictures ahead without ever overflowing the mixer. */
        while(sent<end && sent<i+2){
            OpSlot53 *a=q->slot+sent%OP_LEAD53;
            if(a->n)mb_op_audio37(a->audio,a->n);
            pcm+=a->n;sent++;
        }
        OpSlot53 *s=q->slot+i%OP_LEAD53;
        plm_frame_t f={0};
        /* Copy dimensions before releasing the slot to the producer. */
        unsigned w=s->w,h=s->h,y=w*h;
        f.width=w;f.height=h;
        f.y=(plm_plane_t){w,h,s->yuv};
        f.cb=(plm_plane_t){w/2,h/2,s->yuv+y};
        f.cr=(plm_plane_t){w/2,h/2,s->yuv+y*5/4};
#ifdef __ARM_NEON
        mb_convert_bgra(&f,q->rgba,w*4);
#else
        plm_frame_to_bgra(&f,q->rgba,w*4);
        for(unsigned j=3;j<y*4;j+=4)q->rgba[j]=255;
#endif
        /* RGBA is disjoint. Free the YUV slot before waiting for display. */
        STORE53(q->out,i+1);
        uint64_t ready=now_us();
        convert+=(unsigned)(ready-now);
        unsigned buffered=mb_op_pending53();
        if(buffered<=pcm && buffered && i){
            uint64_t heard=(uint64_t)(pcm-buffered)*1000000/48000;
            if(ready-origin>heard+18000)origin=ready-heard;
        }
        uint64_t target=origin+(uint64_t)i*1000000/30;
        if(ready>target+16667)++late;
        if(ready<target && target-ready<100000)delay_op37((unsigned)(target-ready));
        uint64_t draw=now_us();
        if(!display54(q->rgba,i+1,w,h)){status=-5;break;}
        present+=(unsigned)(now_us()-draw);
        i++;
    }
    STORE53(q->cancel,1);
    if(status)mb_op_audio37(NULL,0);
    /* A thread completion and acquire barrier precede every arena free. */
    while(!LOAD53(q->done))sceKernelDelayThread(500);
    sceKernelWaitThreadEnd(id,NULL,NULL);
    sceKernelDeleteThread(id);
    op_pipe53=NULL;
    if(!status && i){
        uint64_t end=origin+(uint64_t)i*1000000/30;
        while(now_us()<end && !skip_op37())delay_op37(2000);
    }
    const char *name=strrchr(path,'/');char log[292];
    unsigned n=LOAD53(q->in);
    int z=snprintf(log,sizeof log,
        "[r65-op] file=%s pipe=3 status=%d decoded=%u shown=%u audio48=%u prime_ms=%u wall_ms=%u decode_us=%u peak_us=%u convert_us=%u present_us=%u late16=%u wait_polls=%u pool=%u\n",
        name?name+1:path,status,n,i,pcm,(unsigned)(first/1000),(unsigned)((now_us()-begin)/1000),
        n?q->decode_us/n:0,q->peak_us,i?convert/i:0,i?present/i:0,late,waits,(unsigned)taken);
    if(z>0 && z<(int)sizeof log)mb_measure40(log,z);
    return status==-2 && !i ? -100 : status;
}
#undef STORE53
#undef LOAD53
#endif
static int opening_path48(const char *path,unsigned limit){
#if defined(__vita__) || defined(MB_PIPE53_TEST)
    int result=op_play53(path,limit);
    if(result!=-100)return result;
    mb_title_close();
    const char note[]="[r65-op] pipe unavailable, serial MPEG fallback\n";
    mb_measure40(note,sizeof note-1);
#endif
    unsigned shown=0,pcm=0,phase=0,skip=skip_op37(),frames=0;
    file=fopen(path,"rb");
    if(!file)return -1;
    setvbuf(file,(char *)read_cache,_IOFBF,sizeof read_cache);
    op_arena37=1;pool=malloc(OP_POOL37);
    if(!pool)return -2;
    if(setjmp(exhausted))return -2;
    plm_t *p=plm_create_with_file(file,0);
    if(!p || !plm_has_headers(p) || !size54(plm_get_width(p),plm_get_height(p)) ||
       plm_get_framerate(p)!=30.0)return -3;
    unsigned rate=plm_get_samplerate(p);
    if(rate!=44100 && rate!=48000 && rate!=32000)return -4;
    uint8_t *rgba=reserve(NULL,640*480*4);
    int16_t out[2*PLM_AUDIO_SAMPLES_PER_FRAME];
    uint64_t origin=now_us();
    fprintf(stderr,"[r65-op] begin %ux%u fps=30 rate=%u\n",plm_get_width(p),plm_get_height(p),rate);
    int stop=0;
    for(;frames<limit;){
        int key=skip_op37();
        if(!skip && key){stop=1;break;}
        skip=key;
        uint64_t elapsed=now_us()-origin;
        if(elapsed>(uint64_t)limit*1000000/30+10000000ull){stop=-6;break;}
        /* Base read-ahead on media position. Consume every audio packet,
           including when the decoder skips a disposable video picture. */
        while(pcm<frames*1600+3200){
            plm_samples_t *a=plm_decode_audio(p);
            if(!a)break;
            unsigned n=resample37(a,rate,&phase,out);
            if(!n){stop=-7;break;}
            mb_op_audio37(out,n);pcm+=n;
        }
        if(stop)break;
        int64_t left=(int64_t)frames*1000000/30-(int64_t)elapsed;
        /* Decode ahead of the deadline; wait only when pixels are ready. */
        if(left< -30000 && mb_skip_b(p->video_decoder)){++frames;continue;}
        plm_frame_t *f=plm_decode_video(p);
        if(!f)break;
        if(!size54(f->width,f->height)){stop=-3;break;}
        ++frames;
        if(left< -65000 && shown)continue;
#ifdef __ARM_NEON
        mb_convert_bgra(f,rgba,f->width*4);
#else
        plm_frame_to_bgra(f,rgba,f->width*4);
        for(unsigned i=3;i<f->width*f->height*4;i+=4)rgba[i]=255;
#endif
        int64_t wait=(int64_t)(origin+(frames-1)*1000000ull/30)-(int64_t)now_us();
        if(wait>0 && wait<=34000)delay_op37((unsigned)wait);
        if(!display54(rgba,frames,f->width,f->height)){stop=-5;break;}
        ++shown;
    }
    if(!stop && frames){
        uint64_t end=origin+frames*1000000ull/30;
        while(now_us()<end && !skip_op37())delay_op37(4000);
    }
    fprintf(stderr,"[r65-op] frames=%u shown=%u audio48=%u skipped_b=%u pool=%u\n",
            frames,shown,pcm,skipped_b,(unsigned)taken);
    return stop;
}
/* The full-screen versions are encoded from the original movie aperture.
 * Keep the existing cache, 4:3 movies and VPK paths available independently.
 * A skip or a display failure must not restart a second copy of the OP. */
static int opening_wide120(const char *path,unsigned limit){
#if defined(__vita__) || defined(MB_WIDE120_TEST)
    extern unsigned mb_fullscreen116(void);
    if(mb_fullscreen116()){
        int rc=opening_path48(path,limit);
        if(rc!=-1 && rc!=-2 && rc!=-3 && rc!=-4)return rc;
        mb_op_audio37(NULL,0);
        mb_title_close();
        op_arena37=0;
    }
#else
    (void)path;(void)limit;
#endif
    return -1;
}
static int opening37(void){
#if defined(__vita__) || defined(MB_SMALL54_TEST)
    int rc=opening_path48(OP_FAST54,2400);
    /* Never restart on a deliberate skip, late frame or display failure. */
    if(rc!=-1 && rc!=-3 && rc!=-4 && rc!=-2)return rc;
    mb_op_audio37(NULL,0);mb_title_close();op_arena37=0;
#endif
    return opening_path48(OP_PATH37,2400);
}
int mb_ver_b_op50(void){
    mb_title_close();
    int status=opening_wide120("ux0:data/mbaacc/op120/AC.mpg",1800);
    if(status==-1){
#if defined(__vita__) || defined(MB_SMALL54_TEST)
    status=opening_path48("app0:/MBAC56.mpg",1800);
    if(status==-1 || status==-2 || status==-3 || status==-4){
        mb_op_audio37(NULL,0);mb_title_close();op_arena37=0;
        status=opening_path48("ux0:data/mbaacc/extra50/MBAC_OP.mpg",1800);
    }
#else
    status=opening_path48("ux0:data/mbaacc/extra50/MBAC_OP.mpg",1800);
#endif
    }
    mb_op_audio37(NULL,0);mb_title_close();op_arena37=0;
    return status;
}
int mb_opening48(void){
    mb_title_close();
    int status=opening_wide120("ux0:data/mbaacc/op120/MB.mpg",3000);
    if(status==-1)status=opening_path48(OP_PATH48,3000);
    mb_op_audio37(NULL,0); mb_title_close();op_arena37=0;
    fprintf(stderr,"[r65-mb-op] exit=%d\n",status);
    return status;
}
void mb_opening37(void){
#if defined(__vita__) && defined(__arm__)
    /* Missing or redirected LOGO00 must not keep the startup window
       resident when the movie arena is requested. */
    extern void mb_cold_close53(void);
    mb_cold_close53();
#endif
    mb_title_close();
    int status=opening_wide120("ux0:data/mbaacc/op120/AACC.mpg",2400);
#if defined(__vita__) || defined(MB_OP_CACHE_TEST)
    if(status==-1)status=try_op39();
    if(status==-1)fprintf(stderr,"[r65-op] cache unavailable, using MPEG\n");
#endif
    if(status==-1)status=opening37();
    mb_op_audio37(NULL,0);
    mb_title_close();op_arena37=0;
    fprintf(stderr,"[r65-op] exit=%d\n",status);
}
#endif

