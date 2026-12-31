/* Title movie layer for the PC release's 640x480 MPEG-1 elementary stream.
 * No image data is compiled in. Decode only during scene 2, once per frame. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <setjmp.h>
#ifdef __ARM_NEON
#include <arm_neon.h>
#endif
#ifdef __vita__
#include <psp2/kernel/processmgr.h>
#include <malloc.h>
#endif
#ifndef MB_TITLE_PATH
#define MB_TITLE_PATH "ux0:data/mbaacc/gamedata/dat/dat_m_ttl.d"
#endif
#define OP_POOL37 (5u*1024u*1024u)
static unsigned op_arena37;
#define MOV_POOL (1700u*1024u)
#ifndef MB_VS_CACHE
#define MB_VS_CACHE "app0:/vs36.bin"
#endif
#ifndef MB_VS_SOURCE
#define MB_VS_SOURCE "app0:/vs35.m1v"
#endif
static int vs_mode35;
/* Use the same timestamp that drives the original PC overlay controller.
   Do not start a second movie timer when the first GPU upload happens. */
static unsigned vs_us40,vs_locked40;
int mb_vs_picture41(void){
    return vs_mode35 && vs_locked40?(int)(((uint64_t)vs_us40*30u)/1000000u):-1;
}
void mb_vs_time40(unsigned us){
    if(vs_mode35){vs_us40=us;vs_locked40=1;}
}
static uint8_t *pool;
static size_t taken;
static jmp_buf exhausted;
static void *reserve(void *p,size_t n) {
    size_t limit=op_arena37?OP_POOL37:MOV_POOL;
    if(n>limit-16u || !pool) longjmp(exhausted,1);
    n=(n+15u)&~15u;
    /* The multiplexed OP can put a larger block of video ahead of
       its audio. Track the actual allocation, not the requested capacity. */
    if(op_arena37){
        if(n+16>limit-taken)longjmp(exhausted,1);
        size_t *head=(size_t *)(pool+taken);
        *head=n;taken+=n+16;
        void *out=(char *)head+16;
        if(p){
            if((uint8_t*)p<pool+16 || (uint8_t*)p>=(uint8_t*)head)longjmp(exhausted,1);
            size_t old=*(size_t *)((char *)p-16);
            if(old>(size_t)((char *)head-(char *)p))longjmp(exhausted,1);
            memcpy(out,p,old<n?old:n);
        }
        return out;
    }
    if(p) {
        /* The only resizable allocation is the input byte buffer. */
        if((uint8_t *)p<pool || (uint8_t *)p>=pool+taken) longjmp(exhausted,1);
        longjmp(exhausted,1);
    }
    if(taken>limit-n) longjmp(exhausted,1);
    void *out=pool+taken;
    taken+=n;
    return out;
}
#define PLM_MALLOC(sz) reserve(NULL,(sz))
#define PLM_FREE(p) ((void)0)
#define PLM_REALLOC(p,sz) reserve((p),(sz))
#if (defined(__vita__) || defined(MB_SMALL54_TEST)) && !defined(MB_NOFAST103)
#define MB_OP103 1
#endif
#define PL_MPEG_IMPLEMENTATION
#include "../third_party/pl_mpeg.h"
static FILE *file;
static plm_video_t *video;
static plm_frame_t *current;
static int titleHeld71;
static int last=-1, failed, displayed, slow;
static uint64_t start_us;
static double fps;
static unsigned loops;
static uint64_t decode_cost;
static unsigned skipped_b;
static unsigned decoded;

/* Drop only late non-reference pictures. Keep all I/P references in their
 * original order, leave the next start code ready, advance the video PTS.
 * Never discard the final picture or an incomplete packet. */
static int mb_skip_b(plm_video_t *v) {
    if(!v || !v->has_reference_frame || v->assume_no_b_frames)return 0;
    if(v->start_code!=PLM_START_PICTURE)
        v->start_code=plm_buffer_find_start_code(v->buffer,PLM_START_PICTURE);
    if(v->start_code!=PLM_START_PICTURE || !plm_buffer_has(v->buffer,13))return 0;
    size_t bit=v->buffer->bit_index;
    int type=plm_buffer_read(v->buffer,13)&7;
    v->buffer->bit_index=bit;
    if(type!=PLM_VIDEO_PICTURE_TYPE_B ||
       plm_buffer_has_start_code(v->buffer,PLM_START_PICTURE)<0)return 0;
    v->start_code=plm_buffer_find_start_code(v->buffer,PLM_START_PICTURE);
    v->frames_decoded++;
    v->time=(double)v->frames_decoded/v->framerate;
    ++skipped_b;
    return 1;
}
static uint8_t read_cache[65536];
uint32_t mb_title_consume_us(void){
    uint64_t us=decode_cost;decode_cost=0;return (uint32_t)us;
}
static uint64_t now_us(void) {
#ifdef __vita__
    return sceKernelGetProcessTimeWide();
#else
    extern uint64_t test_clock_us;
    return test_clock_us;
#endif
}

/* The PC title is 420 frames of 640x480 YUV420. The desktop builder
 * stores independent lossless LZ4 blocks for random access by timestamp.
 * Retain the original MPEG reader for absent or damaged caches. */
#if defined(__vita__) || defined(MB_TITLE_CACHE)
#ifndef MB_TITLE_CACHE
#define MB_TITLE_CACHE "app0:title32.bin"
#endif
enum { TITLE_N=420, TITLE_RAW=460800, TITLE_MAX=TITLE_RAW+4096 };
static uint32_t title_offsets[TITLE_N+1],title_checks[TITLE_N];
static plm_frame_t title_frame;
static FILE *stream32;
static uint8_t *mem32;
/* Version two pictures retain the original YUV hash. Vertical deltas
 * never cross a seek. For a grouped picture read only its absolute
 * anchor, independently on the worker and the foreground reader. */
static int packed74;
typedef struct {int index;uint8_t *ref;} Anchor74;
static Anchor74 anchor74[2];
static void clear_anchor74(void){
    for(int i=0;i<2;i++){free(anchor74[i].ref);anchor74[i]=(Anchor74){-1,NULL};}
    packed74=0;
}
static int blocked32,prev32=-1;
static uint64_t origin32;
/* Reuse the 40 packed pictures in the extended VS animation. Never
   evict battle data to allocate the cache. Fallback is standard file I/O. */
#if defined(__vita__) && defined(__arm__)
#include <psp2/kernel/sysmem.h>
static int bank44=-1;
static unsigned char *loop44;
static unsigned char valid44[40];
static void mb_loop_cache44(void){
    if(!vs_mode35)return;
    unsigned n=title_offsets[199]-title_offsets[159];
    if(!n || n>(12u<<20))return;
    SceKernelFreeMemorySizeInfo m={sizeof m};
    if(sceKernelGetFreeMemorySize(&m)<0)return;
    if(m.size_user<(int)(n+(9u<<20))){
        /* Extra kernel blocks could not be allocated in the 4 MiB run.
           The libc arena is already reserved separately by the runtime.
           Use it only if a large margin remains for battle startup. */
#if defined(__vita__) || defined(MB_TEST_ARENA46)
        extern unsigned int _get_vita_heap_size(void);
        unsigned cap=_get_vita_heap_size();
        size_t used=mallinfo().uordblks;
        if(cap>=n+(32u<<20) && used<=cap-n-(32u<<20)){
            loop44=malloc(n);
            if(loop44){bank44=-2;memset(valid44,0,sizeof valid44);}
        }
#endif
        return;
    }
    int b=sceKernelAllocMemBlock("MBA_loop",SCE_KERNEL_MEMBLOCK_TYPE_USER_RW,(n+4095u)&~4095u,NULL);
    if(b<0)return;
    void *p=NULL;
    if(sceKernelGetMemBlockBase(b,&p)<0 || !p){sceKernelFreeMemBlock(b);return;}
    bank44=b;loop44=p;memset(valid44,0,sizeof valid44);
}
#endif
#if (defined(__vita__) && defined(__arm__) && defined(MB_VITA)) || defined(MB_PRIME_TEST62)
#define MB_PRIME62
static void stop_prime62(void);
static int parked72;
#endif
static long expected44;
static void mb_drop_stream(void){
#ifdef MB_PRIME62
    parked72=0;stop_prime62();
#endif
#if defined(__vita__) && defined(__arm__)
    if(loop44){if(bank44==-2)free(loop44);else sceKernelFreeMemBlock(bank44);loop44=NULL;bank44=-1;}
#endif
    clear_anchor74();
    expected44=-1;
    if(stream32)fclose(stream32);
    if(current==&title_frame){current=NULL;last=-1;}
    free(mem32);mem32=NULL;stream32=NULL;prev32=-1;
}
static int mb_unpack39(const uint8_t *block,unsigned size,uint8_t *out,unsigned expect){
    if(!block || !out || !size || size>TITLE_MAX || expect>TITLE_RAW)return 0;
    unsigned src=0,dst=0;
    while(src<size){
        unsigned token=block[src++],n=token>>4;
        /* VS mostly emits tiny literals followed by 4-8 byte matches.
         * Copy a full lane only in the interior. A non-extended token
         * reads at most 14+2 source bytes and writes at most 14+18.
         * Only the exact lengths are committed. Later matches never
         * reference the speculative tail. Each match copy is <= distance
         * so adjacent copies still expand a repeating run in order. */
        if(n<15 && (token&15)<15 && size-src>=16 && expect-dst>=32){
            unsigned offset=block[src+n]|(block[src+n+1]<<8);
            if(offset>=8 && offset<=dst+n){
                memcpy(out+dst,block+src,16);
                src+=n+2;dst+=n;
                unsigned m=4+(token&15);
                uint8_t *p=out+dst;
                memcpy(p,p-offset,8);
                if(m>8){
                    memcpy(p+8,p+8-offset,8);
                    if(m>16)memcpy(p+16,p+16-offset,2);
                }
                dst+=m;
                continue;
            }
        }
        if(n==15){
            unsigned x;
            do{if(src>=size)return 0;x=block[src++];n+=x;}while(x==255);
        }
        if(n>size-src || n>expect-dst)return 0;
        if(n)memcpy(out+dst,block+src,n);
        src+=n;dst+=n;
        if(src==size)return dst==expect;
        if(size-src<2)return 0;
        unsigned distance=block[src]|(block[src+1]<<8);src+=2;
        if(!distance || distance>dst)return 0;
        n=(token&15)+4;
        if(n==19){
            unsigned x;
            do{if(src>=size)return 0;x=block[src++];n+=x;}while(x==255);
        }
        if(n>expect-dst)return 0;
        if(distance>=8 && n<=8 && expect-dst>=8){
            memcpy(out+dst,out+dst-distance,8);dst+=n;
        }else if(distance==1){memset(out+dst,out[dst-1],n);dst+=n;}
        else{
            while(n>=8 && distance>=8){
                memcpy(out+dst,out+dst-distance,8);dst+=8;n-=8;
            }
            while(n--){out[dst]=out[dst-distance];dst++;}
        }
    }
    return 0;
}
static int mb_unpack32(const uint8_t *block,unsigned size,uint8_t *out){
    return mb_unpack39(block,size,out,TITLE_RAW);
}
/* h = rol32(h,5) ^ word. Exactly 32 rotations cancel, so all stripes
 * contribute with identical bit positions. Reduce the 128-byte stripes
 * first, then perform just 32 dependent rotations. Both new and cached
 * pictures still verify every output byte before presentation. */
static uint32_t mb_hash58(const uint8_t *data){
    _Static_assert(TITLE_RAW%128==0,"integral hash stripes");
    uint32_t words[32];
#ifdef __ARM_NEON
    uint8x16_t acc[8];
    for(unsigned j=0;j<8;j++)acc[j]=vld1q_u8(data+16*j);
    for(unsigned i=128;i<TITLE_RAW;i+=128)
        for(unsigned j=0;j<8;j++)acc[j]=veorq_u8(acc[j],vld1q_u8(data+i+16*j));
    for(unsigned j=0;j<8;j++)vst1q_u8((uint8_t*)words+16*j,acc[j]);
#else
    memcpy(words,data,sizeof words);
    for(unsigned i=128;i<TITLE_RAW;i+=128){
        uint32_t row[32];
        memcpy(row,data+i,sizeof row);
        for(unsigned j=0;j<32;j++)words[j]^=row[j];
    }
#endif
    uint32_t hash=0;
    for(unsigned j=0;j<32;j++)hash=((hash<<5)|(hash>>27))^words[j];
    return hash;
}
#if defined(MB_PRIME62) && !defined(MB_PRIME_TEST62)
#include <psp2/io/fcntl.h>
#endif
#include "movie74.inc"
#ifdef MB_PRIME62
static void frame_bgra67(plm_frame_t *,uint8_t *,int);
#include "prime62.inc"
#endif
static int mb_stream_frame(int frame,uint64_t now){
    const int limit=vs_mode35?300:TITLE_N;
    if(blocked32)return 0;
#ifdef MB_PRIME62
    if(parked72){
        origin32=now;
        parked72=0;
    }
#endif
    if(!stream32){
        char magic[8];
        stream32=fopen(vs_mode35?MB_VS_CACHE:MB_TITLE_CACHE,"rb");
#ifdef __vita__
        if(!stream32 && !vs_mode35)stream32=fopen("app0:/title32.bin","rb");
#endif
        if(!stream32)goto invalid;
        setvbuf(stream32,NULL,_IONBF,0);
        if(fread(magic,1,8,stream32)!=8 || memcmp(magic,vs_mode35?"MB36YUV":"MB32YUV",7) || (magic[7]!='1' && magic[7]!='2') ||
           fread(title_offsets,sizeof(*title_offsets),limit+1,stream32)!=limit+1 ||
           fread(title_checks,sizeof(*title_checks),limit,stream32)!=limit ||
           title_offsets[0]!=8+4*(2*limit+1))goto invalid;
        clear_anchor74();
        packed74=magic[7]=='2';
        for(int i=0;i<limit;i++){
            if(title_offsets[i]>=title_offsets[i+1] || title_offsets[i+1]-title_offsets[i]>TITLE_MAX)goto invalid;
        }
        if(fseek(stream32,0,SEEK_END) || ftell(stream32)!=(long)title_offsets[limit])goto invalid;
        mem32=malloc(TITLE_RAW+TITLE_MAX);
        if(!mem32)goto invalid;
        title_frame.width=640;title_frame.height=480;
        title_frame.y=(plm_plane_t){640,480,mem32};
        title_frame.cb=(plm_plane_t){320,240,mem32+307200};
        title_frame.cr=(plm_plane_t){320,240,mem32+384000};
        expected44=-1;
#if defined(__vita__) && defined(__arm__)
        mb_loop_cache44();
#endif
#ifdef MB_PRIME62
        start_prime62();
#endif
        origin32=now;fps=30;
        fprintf(stderr,"[r65-title] indexed frames=%u bytes=%u\n",limit,title_offsets[limit]);
    }
    uint64_t ticks=(vs_mode35 && vs_locked40?(uint64_t)vs_us40:now-origin32)*30u/1000000u;
    int idx=ticks>=limit ? (int)limit-1:(int)ticks;
    if(idx!=prev32){
#ifdef MB_PRIME62
        int cached72=ready_prime62(idx);
        /* Start the next read before the foreground fallback, rather
           than making the two readers chase the same timestamp. */
        if(!vs_mode35)ask_prime62(idx,prev32);
        if(!cached72)
#endif
        {
        unsigned n=title_offsets[idx+1]-title_offsets[idx];
        uint8_t *packed=mem32+TITLE_RAW;
        int hit=0;
#if defined(__vita__) && defined(__arm__)
        if(loop44 && idx>=159 && idx<199){
            hit=__atomic_load_n(&valid44[idx-159],__ATOMIC_ACQUIRE)==1;
            if(hit)packed=loop44+(title_offsets[idx]-title_offsets[159]);
        }
#endif
        if(!hit){
            if(expected44!=(long)title_offsets[idx] && fseek(stream32,(long)title_offsets[idx],SEEK_SET))goto invalid;
            if(fread(packed,1,n,stream32)!=n)goto invalid;
            expected44=(long)title_offsets[idx+1];
        }
        if(!picture74(idx,packed,n,mem32,0,-1))goto invalid;
        if(mb_hash58(mem32)!=title_checks[idx])goto invalid;
#ifdef MB_PRIME62
        if(vs_mode35 && !hit)cacheLoop117(idx,packed,n);
#endif
        }
#ifdef MB_PRIME62
        if(vs_mode35)ask_prime62(idx,prev32);
#endif
        if(prev32>=0 && idx<prev32)++loops;
        prev32=idx;displayed=idx+1;decoded++;title_frame.time=idx/30.;
    }
    current=&title_frame;last=frame;return 1;
invalid:
    fprintf(stderr,"[r65-title] cache unavailable, decoding original MPEG\n");
    mb_drop_stream();blocked32=1;displayed=0;return 0;
}
#endif


int mb_vs_active35(void){return vs_mode35;}
void mb_title_close(void) {
    vs_mode35=0;vs_locked40=vs_us40=titleHeld71=0;
    if(file) fclose(file);
    if(current) fprintf(stderr,"[r65-movie] closed frames=%d loops=%u decoded=%u skipped_b=%u\n",displayed,loops,decoded,skipped_b);
    #if defined(__vita__) || defined(MB_TITLE_CACHE)
    mb_drop_stream();blocked32=0;
#endif
    free(pool);pool=NULL;taken=0;file=NULL;
    current=NULL;video=NULL;last=-1;failed=displayed=slow=0;loops=decoded=skipped_b=0;
}
#ifdef MB_PRIME62
/* On a direct title -> menu visit keep only the indexed reader that
   already passed its integrity checks. Release on leaving the menu for
   any other scene, including a modal library or Re.ACT visit. No open,
   malloc or thread startup on RETURN TITLE. No advance of the movie. */
void mb_park_title72(void){
    if(parked72)return;
    if(vs_mode35 || file || !stream32 || !prime62.ram || current!=&title_frame){
        if(vs_mode35 || current || file || mem32 || pool || failed)mb_title_close();
        return;
    }
    if(prime62.held67){
        int k=prime62.held67-1;
        __atomic_store_n(&prime62.tag[k%NLOOK62],k,__ATOMIC_RELEASE);
        prime62.held67=0;
    }
    last=prev32=-1;current=NULL;titleHeld71=0;
    loops=decoded=skipped_b=displayed=0;parked72=1;
    __atomic_store_n(&prime62.request,1024,__ATOMIC_RELEASE);
    sceKernelSignalSema(prime62.sem,1);
}
#endif
void mb_vs_begin35(void){
    mb_title_close();
    vs_mode35=1;
}
static int stop_movie(const char *why) {
    fprintf(stderr,"[r65-movie] unavailable %s\n",why);
    mb_title_close();failed=1;
    return 0;
}
static int advance(int frame) {
    if(failed) return 0;
    if((titleHeld71 || last==frame) && current) return 1;
    uint64_t begin=now_us();
#if defined(__vita__) || defined(MB_TITLE_CACHE)
    if(mb_stream_frame(frame,begin)){decode_cost+=now_us()-begin;return 1;}
#endif
    if(setjmp(exhausted)) return stop_movie("buffer limit");
    if(!video) {
        uint8_t hdr[8];
        file=fopen(vs_mode35?MB_VS_SOURCE:MB_TITLE_PATH,"rb");
        if(!file) return stop_movie(vs_mode35?"vs35.m1v":"dat_m_ttl.d");
        setvbuf(file,(char *)read_cache,_IOFBF,sizeof read_cache);
        if(fread(hdr,1,8,file)!=8 || memcmp(hdr,"\x00\x00\x01\xb3\x28\x01\xe0",7))
            return stop_movie("invalid MPEG sequence");
        rewind(file);
        pool=(uint8_t *)malloc(MOV_POOL);
        if(!pool) return stop_movie("memory");
        video=plm_video_create_with_buffer(plm_buffer_create_with_file(file,0),1);
        if(!video || plm_video_get_width(video)!=640 || plm_video_get_height(video)!=480)
            return stop_movie("unexpected dimensions");
        fps=plm_video_get_framerate(video);
        if(!(fps>1 && fps<=60)) return stop_movie("invalid rate");
        start_us=now_us();
        fprintf(stderr,"[r65-movie] open 640x480 fps1000=%u pool=%u\n",(unsigned)(fps*1000),(unsigned)taken);
    }
    /* Bound catch-up to protect controller polling during long frames.
       Use the displayed frame's PTS for the guest logo transitions. */
    uint64_t us=now_us();
    int count=current ? (int)((us-start_us)*fps*0.000001)+1-displayed : 1;
    if(count>3) {
        count=3;
        if(++slow==4) fprintf(stderr,"[r65-movie] limited catch-up\n");
        start_us=us-(uint64_t)((displayed+count-1)*1000000.0/fps);
    }
    for(int i=0;i<count;i++) {
        if(i+1<count && mb_skip_b(video)){++displayed;continue;}
        plm_frame_t *previous=current;
        current=plm_video_decode(video);
        ++decoded;
        if(!current && plm_video_has_ended(video)) {
            if(!vs_mode35 && previous){
                current=previous;titleHeld71=1;break;
            }
            plm_video_rewind(video);
            start_us=us; displayed=0; ++loops;
            current=plm_video_decode(video);
        }
        if(!current || current->width!=640 || current->height!=480)
            return stop_movie("decode");
        ++displayed;
        /* Each display can consume multiple late disposable B pictures but
           only decode one picture. Leave every reference in stream order. */
        break;
    }
    decode_cost+=now_us()-begin;
    last=frame;
    return 1;
}
double mb_title_seconds(int frame) {
    return advance(frame) ? current->time : 10.0;
}
int mb_title_rgb(int frame,uint8_t *out) {
    if(!out || !advance(frame)) return 0;
    plm_frame_to_rgb(current,out,640*3);
    if(displayed==1 || displayed%90==0)
        fprintf(stderr,"[r65-movie] frame=%d picture=%d\n",frame,displayed);
    return 1;
}




#ifdef __ARM_NEON
/* Keep all shifts identical to PL_MPEG. Split the full-range coefficients
 * into multiples of 65536 plus a signed 16-bit residual. */
static inline int16x4_t mb_mulhi(int16x4_t v,int16_t m){
    return vshrn_n_s32(vmull_n_s16(v,m),16);
}
static inline int16x4_t mb_luma4(int16x4_t y){
    return vadd_s16(y,mb_mulhi(y,10773));
}
static inline void mb_bgra8(uint8_t *d,const uint8_t *src,int16x4x2_t b,int16x4x2_t g,int16x4x2_t r){
    int16x8_t w=vreinterpretq_s16_u16(vsubl_u8(vld1_u8(src),vdup_n_u8(16)));
    int16x4_t y0=mb_luma4(vget_low_s16(w)),y1=mb_luma4(vget_high_s16(w));
    uint8x8x4_t rgba={{
        vqmovun_s16(vcombine_s16(vadd_s16(y0,b.val[0]),vadd_s16(y1,b.val[1]))),
        vqmovun_s16(vcombine_s16(vsub_s16(y0,g.val[0]),vsub_s16(y1,g.val[1]))),
        vqmovun_s16(vcombine_s16(vadd_s16(y0,r.val[0]),vadd_s16(y1,r.val[1]))),
        vdup_n_u8(255)}};
    vst4_u8(d,rgba);
}
__attribute__((noinline,optimize("O2"))) void mb_convert_bgra(const plm_frame_t *f,uint8_t *out,int pitch){
    for(unsigned y=0;y<f->height;y+=2){
        const uint8_t *l=f->y.data+y*f->y.width;
        const uint8_t *u=f->cb.data+(y/2)*f->cb.width;
        const uint8_t *v=f->cr.data+(y/2)*f->cr.width;
        uint8_t *d=out+y*pitch;
        for(unsigned x=0;x<f->width;x+=8){
            uint32_t uu,vv;
            memcpy(&uu,u+x/2,4);
            memcpy(&vv,v+x/2,4);
            uint8x8_t chroma=vcreate_u8(((uint64_t)vv<<32)|uu);
            int16x8_t w=vreinterpretq_s16_u16(vsubl_u8(chroma,vdup_n_u8(128)));
            int16x4_t cb=vget_low_s16(w),cr=vget_high_s16(w);
            int16x4_t r=vadd_s16(vadd_s16(cr,cr),mb_mulhi(cr,-26475));
            int16x4_t b=vadd_s16(vadd_s16(cb,cb),mb_mulhi(cb,1129));
            int16x4_t g=vadd_s16(cr,vshrn_n_s32(vmlsl_n_s16(vmull_n_s16(cb,25674),cr,12258),16));
            int16x4x2_t bb=vzip_s16(b,b),gg=vzip_s16(g,g),rr=vzip_s16(r,r);
            mb_bgra8(d+4*x,l+x,bb,gg,rr);
            mb_bgra8(d+pitch+4*x,l+f->y.width+x,bb,gg,rr);
        }
    }
}
#endif


/* The device first draws into the PC render target, normally 1024x512.
 * PL_MPEG writes only the three color channels, so supply opaque alpha.
 * Keep the target pitch and never touch the unused right and bottom margins. */
static void frame_bgra67(plm_frame_t *picture,uint8_t *out,int pitch){
#ifdef __ARM_NEON
    mb_convert_bgra(picture,out,pitch);
#else
    plm_frame_to_bgra(picture,out,pitch);
    for(int y=0;y<480;y++){
        uint8_t *p=out+(size_t)y*pitch+3;
        for(int x=0;x<640;x++)p[4*x]=255;
    }
#endif
}
int mb_title_bgra(int frame,uint8_t *out,int pitch) {
    if(!out || pitch<640*4 || !advance(frame)) return 0;
#ifdef MB_PRIME62
    /* An acquired lane cannot be reclaimed while this exact picture is
       copied. Never hand a GXM target or a guest address to the worker. */
    if(current==&title_frame && ready_bgra67(prev32,out,pitch))return 1;
#endif
    frame_bgra67(current,out,pitch);
    return 1;
}

#include "op37.inc"
#include "radio50.inc"
