/* Latch presentation mode once per frame. The guest, the camera and
   intermediate render targets always keep their original coordinates. */
#ifndef MB_VIEWPORT116
#define MB_VIEWPORT116
typedef struct { float x,w,h,sx,sy,kx,ky; } View116;
static const View116 views116[2]={
    {118,724,543,181.f/160.f,181.f/160.f,1,1},
    {352.f/3.f,2176.f/3.f,544,17.f/15.f,17.f/15.f,544.f/543.f,544.f/543.f}
};
static unsigned full116;
#define view116 (views116[full116])
static inline float px116(float x){return full116?view116.x+(x-118.f)*view116.kx:x;}
static inline float py116(float y){return y*view116.ky;}
#endif
