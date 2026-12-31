/* Screen-space layout. Move rigid clusters only after deciding the target.
 * UI and hitboxes stay in the original coordinate space until emission.
 * In particular two different seats can be in one GXM triangle batch. */
#if defined(__vita__) && defined(__arm__) && defined(MB_GXM)
#include "layout117.h"
unsigned mb_map117;
static inline int hud117(unsigned id){
    unsigned tag=skinSlot73[id];
    return (tag>=1 && tag<=7) || tag==13 || tag==14 ||
           (tag>=32 && tag<136) || mb_role117[id]==GAUGE117;
}
static inline int place117(int id){
    if(wideRadio53 || heatCapture82 || (current_surface>=0 && !final117() && !victory117(current_surface)))return 0;
    if(id>=NSLOTS-2 || stageLayer117(id))return 0;
    if(id<0 || scene117==5 || scene117==8)return 1;
    if(fight72)return hud117(id) || (mb_score117 && mb_fx117[id]>=SCORE117 && mb_fx117[id]<=ROLL117);
    return scene117==12 || scene117==25 || scene117==26 || scene117==20 ||
           scene117==100 || scene117==11 || scene117==2;
}
static __attribute__((noinline)) void anchor117(int id,const D9Vertex *s,float *scale,float *origin){
    float l=s[0].x,r=s[3].x,t=s[0].y,b=s[3].y;
    if(l>r){float tmp=l;l=r;r=tmp;}
    if(t>b){float tmp=t;t=b;b=tmp;}
    float w=r-l,h=b-t,mid=(l+r)*.5f;
    unsigned role=id<0?AUTO117:mb_role117[id];
    int side=0;
    /* Full-screen quads are already projected in fit117. Expand only
       flat horizontal rules and the highlight matte, never their text. */
    if(l<=1 && r>=639 && t<=1 && b>=479 && id>=0)return;
    if(scene117==8 && id>=0){
        /* 004B4400. Two pairs of 512px portraits cross at the
           centre. The mirrored UV, not the moving centre, identifies
           the right portrait. Later the skill groups slide across
           one another. Determine their side from the row for the
           entire slide, including the text, rules and moon disks. */
        if(w==512 && h==512 && t==0)side=s[0].u>s[3].u?1:-1;
        else if(w==512 && h==48 && (t==16 || t==416))side=t==16?-1:1;
        else if((w==512 && (h==8 || h==20)) || (w==128 && h==8) ||
                (w==80 && h==80) || (w==160 && h==24) ||
                ((w==16 || w==64) && h==16) || (w==256 && h==32)){
            if(t>=6 && t<=144)side=1;
            else if(t>=298 && t<=436)side=-1;
        }
        *origin+=side*(1760.f/17.f)*(*scale);
        return;
    }
    if(scene117==20 && id>=0 && l==0 && w==640 && t==224 && h==320){
        /* The lower shadow plate is a single full-width background. */
        *origin=0;
        *scale=current_surface>=0?(960.f/surfaces[current_surface].w)*(45.f/34.f):1.5f;
        return;
    }
    int winnerRule=scene117==5 && h>=7 && h<=9 &&
        ((t>=327 && t<=329)||(t>=455 && t<=457));
    if(l>=-1 && l<=1 && r>=639 && r<=641 && (id<0 || role==MENU117 || winnerRule)){
        *origin=0;
        *scale=current_surface>=0?(960.f/surfaces[current_surface].w)*(45.f/34.f):1.5f;
        return;
    }
    if(scene117==5 || (fight72 && mb_score117)){
        unsigned fx=id>=0?mb_fx117[id]:0;
        /* Only the horizontal wipes stretch. Both halves of each
           moving curtain need the identical transform, even while
           the trailing edge has entirely left the original viewport. */
        if((scene117==5 && t==324 && h==144 && (w==512 || w==640)) ||
           (scene117==5 && fx==WAVE117) ||
           /* 473068: at x=-64 a centred black matte left the first
              44.8 px visible. The wave travels flush against its edge. */
           (fight72 && (mb_score117&2) && t==0 && h==480 &&
             ((id<0 && w==640 && s[0].c==0xff000000u && s[3].c==s[0].c) ||
              (fx==ROLL117 && w==512))) ||
           (fight72 && (t==0 || t==320) && h==160 &&
             ((fx==ROLL117 && w==512) || (id<0 && w==640)))){
            *origin=0;
            *scale=current_surface<0?1.5f:(960.f/surfaces[current_surface].w)*(45.f/34.f);
            return;
        }
        if(scene117==5){
            /* WinnerDemo grows a central strip and two feathered edges
               around x=480. Their final widths (192/48) are reached only
               after the opening. Lock both passes to the sun from frame 1. */
            if(fx==SUN117 || (id<0 && t==0 && h==480 && l>=336 && r<=624 &&
               ((mid>=479 && mid<=481) || (w<=48 && (r<=480 || l>=480))))){
                *origin+=*scale*(880.f/17.f);return;
            }
            if((t==28 && h==32 && w==128) || (fx==WIN_L117 && h==48) ||
               (w==88 && l==0))side=-1;
            else if((t==298 && h==32 && w==256) || (fx==WIN_R117 && h==80) ||
               (w==88 && l==552) || (t==0 && l==374 && w==128 && h==32) ||
               (t==32 && ((l==448 && w==192 && h==32)||(l==300 && w==340 && h==3))))side=1;
            *origin+=side*(1760.f/17.f)*(*scale);
            return;
        }
        if(fx==SCORE_L117 || (fx==SCORE117 && t==48 && h==40) ||
           (id<0 && t==92 && w==320 && h==2))side=-1;
        else if(fx==SCORE_R117 || (fx==SCORE117 && t>=336 && h==16) ||
           (id<0 && t==424 && w==320 && h==2))side=1;
        if(side){*origin+=side*(1760.f/17.f)*(*scale);return;}
    }
    if(fight72){
        if(id<0){
            /* A streamed FC name without ST_WIN already has both
               widescreen offsets in story_face72. It is not a meter. */
            if(mb_dialog120 && t==462 && h==2 && w==154 && (l==-104 || r==744))return;
            /* HP and guard fills, moon stock backing and the lower meter.
               Don't move untagged stage geometry, masks or paused UI. */
            if(!((t>=37 && b<=85 && h<=28 && (r<=275 || l>=365)) ||
                 (t>=438 && b<=474 && h<=34 && (r<=246 || l>=394))))return;
        }
        /* Only the gauge rows can depend on the moving health bars. */
        if(t>=18.f && t<=81.f){
            const float margin=1760.f/17.f;
            unsigned right=mid>=320.f;
            float delta=hpDrift117[right],inward=right?-1.f:1.f;
            /* Treat the HP strip, damage delay and flat backing as a single
               continuous gauge. Both fills meet at the same coordinate at
               every HP value, including the intro slide. */
            if(t==40.f && b==50.f && (r<=274.f || l>=366.f)){
                float pivot=(right?367.f:273.f)+delta;
                float extra=(margin+inward*delta*(margin/320.f))/212.f;
                *origin+=*scale*(delta*(margin/320.f)-extra*pivot);*scale*=1.f+extra;
                return;
            }
            if(id>=0 && role==GAUGE117 && t==18.f && b==114.f && w<319.f)return;
            /* The guard meter and round wins belong to the inner section.
               Keep the portrait, colour sample and stocks on the outer one. */
            if((t>=57.f && b<=81.f && (r<=275.f || l>=365.f) && (right?r-delta<=485.f:l-delta>=155.f)) ||
               (t==76.f && b==108.f && w==32.f)){
                *origin+=*scale*delta*(margin/320.f);
                return;
            }
        }
        side=mid<280?-1:mid>360?1:0;
    }else if(scene117==20){
        if(role==GRID117 || role==BACK117)return;
        /* Extra roster slots can also come from an untagged atlas. */
        if(role!=STYLE117 && h>=63 && h<=65 &&
           ((w>=47 && w<=49)||(w>=63 && w<=65)) &&
           l>=120 && r<=526 && t>=30 && t<=316)return;
        float cy=(t+b)*.5f;
        /* Some original PC pages use anonymous atlas handles. Keep
           the moon disk, style ribbons and mini fighter in one column.
           Rotated disks keep a stable centre even at a quarter turn. */
        int disk=role==AUTO117 && cy>=366 && cy<=378 &&
            ((mid>=99 && mid<=117)||(mid>=523 && mid<=541)) &&
            w*w+h*h>326000.f && w*w+h*h<345000.f;
        int style=role==AUTO117 &&
            ((w==256 && h==32 && (mid<=178 || mid>=462)) ||
             (t==300 && h==32 && (w==112 || w==32)) ||
             (t==340 && h==64 && (w==272 || w==144)));
        int small=role==AUTO117 && t>=70 && b>=460 && b<=552 &&
            h>=90 && w<=384 && (mid<152 || mid>488);
        int plate=role==PALETTE117 && ((w==224 && h==64 && t==20) ||
           (w==104 && h==16 && t==44) || (w==96 && h==16 && t==270));
        int moon=role==PHASE117 && cy>=49 && cy<=51 &&
            ((mid>=150 && mid<=152)||(mid>=488 && mid<=490));
        if(id>=0 && (role==STYLE117 || role==SLEEVE117 || disk || style || small ||
                      plate || moon || (w==256 && h==480 && t==0)))
            side=mid<320?-1:1;
        /* 0048AFDE and 0048B03B draw 36 colour-strip shadows.
           The final swatch reaches x=226 (2P x=374) during the fan-out.
           0048B0CC can submit an untextured swatch. */
        else if(t>=288 && b<=404 && (mid<252 || mid>388) &&
                ((h==16 && w==304) || (h==14 && w==40)))side=mid<320?-1:1;
        else if(mb_map117 && id<0 && l==0 && t==224 && w==512 && h==24)side=-1;
        else if(mb_map117 && id<0 && t>=246 && b<=251 && h<=3){
            if(w>=520){
                *origin-=(*scale)*(1760.f/17.f)*(1.f+2.f*l/w);
                *scale*=1.f+(3520.f/17.f)/w;
                return;
            }
            side=mid<320?-1:1;
        }else if(mb_map117 && id>=0 && (role==LIST117 ||
                 (w>=248 && w<=264 && h<=33) ||
                 (h<=33 && l>=64 && r<=336 && t>24 && b<=458) ||
                 (w>=255 && w<=309 && h>=95 && h<=117 && mid>=486 && mid<=490))){
            /* 488E4D slides the right label from x=276 to 340.
               488ECE scales the preview around (488,300) up to 120%. */
            side=mid<320?-1:1;
        }else if((role==PHASE117 || role==PALETTE117) && w<=68 && h<=68 &&
                 l>=121 && r<=522 && t<356 &&
                 !(h<=18 && t>=288 && (r<=232 || l>=408)))return;
        else if(id>=0 && ((w>=450 && h>=440 && (mid<=192 || mid>=448)) ||
              (t>=262 && b<=458 && (r<=232 || l>=408)) ||
              (t>=390 && b<=464 && (r<=260 || l>=380)) ||
              (t<36 && h<=34 && (r<=220 || l>=420)))){
            side=mid<320?-1:1;
        }
    }else if(scene117==12 || scene117==25 || scene117==26 || scene117==100){
        if(role==BACK117 || w>=576 || h>=460)return;
        if(role==CAT117 || (scene117==12 && id>=0 && mid>=485 && h>=36 && b>=340))side=1;
        else if(role==MENU117)side=-1;
        else if(id>=0 && h<=35 && t>=0 && b<=480){
            /* The title and Information labels use x=32. Dialog choices
               stay centred, while the list and its values move in groups. */
            /* OPTION starts at y=56. Keep the first value and both
               arrows in its column, including their outline pixels. */
            if(t<(scene117==12?52:59) || t>=364){
                if(r<=287)side=-1;
                else if(l>=408)side=1;
            }else if(scene117==12){
                if(mid<262)side=-1;
                else if(mid>=284 && mid<=575 && (h<=19 || w>32))side=1;
            }else if(l<255 && mid<275)side=-1;
            else if(l>=408)side=1;
        }
    }else if(scene117==2 || scene117==11){
        if(id>=0 && h<=40 && (t<55 || t>=408))side=r<=230?-1:l>=410?1:0;
    }
    *origin+=side*(1760.f/17.f)*(*scale);
}
#else
static inline int place117(int id){(void)id;return 0;}
static inline void anchor117(int id,const D9Vertex *s,float *scale,float *origin){
    (void)id;(void)s;(void)scale;(void)origin;
}
#endif
