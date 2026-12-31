/* Only the game thread consumes CG pages after handoff. Reads on loading
 * workers must not make a battle appear to have missed a deadline. */
#if defined(__arm__) && defined(__vita__) && defined(MB_VITA)
#include <psp2/kernel/processmgr.h>
typedef struct {
    unsigned disk,disk_us,disk_peak,decoded,decode_us,decode_peak,restored;
    unsigned peak_resident,peak_windows,lost;
    unsigned phase_us,submit_us,gap,draw,read,decode;
    /* Monotonic cold compose time; worker results are counted on the
       game thread. A lane count is a gauge rather than a running total. */
    unsigned actor_us112,map_us112,ahead112,queued112,lanes112;
    unsigned cdram115,floor115,kept115;
} BattleSamples111;
extern BattleSamples111 mb_samples111;
extern unsigned mb_timing88;
static inline void count111(unsigned *n,unsigned *sum,unsigned *peak,unsigned start){
    unsigned dt=(unsigned)sceKernelGetProcessTimeLow()-start;
    ++*n;*sum+=dt;
    if(dt>*peak)*peak=dt;
}
#define TRACK111 1
#define TRACK113 1
void mb_cg_status113(unsigned out[5]);
#endif
