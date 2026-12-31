/* Shared by the translated AA draw hook and reader-owned BOSS maps.
 * x is the origin of the untrimmed MAP_C sheet. */
#ifndef MB_MAPSLIDE97
#define MB_MAPSLIDE97
static inline unsigned mapSlide97(float t,unsigned x,unsigned row,unsigned current,unsigned count){
    if(x>=640)return x;
    float p=row==current?(t-5.8f)/.36f:(t-4.38f-.05f*(count-1-row))/.48f;
    if(p>=1.f)return x;
    if(p<0.f)p=0.f;
    return x+(unsigned)((640-x)*(1.f-p)*(1.f-p)+.5f);
}
#endif
