/* PC 004B9100 already advances the effect (HEAT and BLOOD HEAT,
   stop/pause, entry, sustained pulse and exit). Capture its actual
   004B92C0 -> 004C7A80 parameters before the unavailable D3DX effect.
   Never infer a release by matching a fighter or HUD sprite. */
#if defined(__vita__) && defined(__arm__)
static struct {
    int frame;
    unsigned owner;
    float x,y,power,value,adjust;
} blur82={-1};
void mb_capture_blur82(X86Guest *g){
    unsigned p=g->r[6];
    if(!p || RD32(g,0x55d1d0)!=1 || !mb_span(g,p,52) ||
       RD32(g,p) || RD32(g,p+4) || RD32(g,p+8)!=640 || RD32(g,p+12)!=480 ||
       RD32(g,p+48)!=11)return;
    float xy[4],adjust;
    memcpy(xy,mb_span(g,p+16,16),16);
    memcpy(&adjust,mb_span(g,p+40,4),4);
    if(!(xy[0]>270.f && xy[0]<370.f && xy[1]>190.f && xy[1]<290.f &&
         xy[2]>0.f && xy[2]<=.026f && xy[3]>=0.f && xy[3]<=1.01f))return;
    blur82.x=xy[0];blur82.y=xy[1];blur82.power=xy[2];blur82.value=xy[3]>1.f?1.f:xy[3];
    blur82.adjust=adjust>=-.9f && adjust<=1.f?adjust:0.f;
    blur82.frame=d9_frame_count;blur82.owner=RD32(g,0x74fea0);
}
extern int mb_stage_sprite82(unsigned,unsigned);
extern int mb_heat_start82(unsigned,unsigned);
extern void mb_heat_finish82(unsigned,float,float);
extern int mb_heat_draw82(float,float,float);
static unsigned prepareHeat82(X86Guest *g,unsigned scene,int dialog,unsigned slot,
                               const signed char *dest,int main,unsigned *end){
    if(scene!=1 || dialog || blur82.frame!=d9_frame_count || !blur82.owner ||
       blur82.owner!=RD32(g,0x74fea0) || slot>=4)return queued;
    /* Only the first continuous block of the original stage atlas is
       below PC layer 11. Preserve every overlay, foreground particle,
       actor, shadow, announcement and HUD packet after this boundary. */
    unsigned first=queued,last=0;
    for(unsigned i=0;i<queued;i++){
        DrawPass *p=passes+i;
        if(dest && dest[i]!=main){if(last)break;continue;}
        if(!p->n){if(last)break;continue;}
        if(p->id==-2)continue;
        if((unsigned)p->id>=D9_TEX_MAX || !mb_stage_sprite82(blur82.owner,p->tex)){
            if(last)break;
            if(p->id>=0)return queued;
            continue;
        }
        if(first==queued)first=i;
        last=i+1;
    }
    if(first==queued || !mb_heat_start82(slot,slot+1))return queued;
    for(unsigned i=first;i<last;i++){
        DrawPass *p=passes+i;
        if(p->id==-2)continue;
        battle_blend(add_pass[i]);
        unsigned nv=p->n;
        while(i+1<last && passes[i+1].id==p->id && add_pass[i]==add_pass[i+1] &&
              passes[i+1].start==p->start+nv)nv+=passes[++i].n;
        mb_gpu_draw(p->id,saved_v+p->start,nv/4);
    }
    battle_blend(0);
    mb_heat_finish82(slot,blur82.value,blur82.adjust);
    *end=last;
    return first;
}
static int drawHeat82(void){
    battle_blend(0);
    return mb_heat_draw82(blur82.x,blur82.y,blur82.power);
}
#else
#define prepareHeat82(g,scene,dialog,slot,dest,main,end) queued
#define drawHeat82() 0
#endif
