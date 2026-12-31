/* MB Story dialogue only. Translate a contact to one logical reader action,
   downstream of the physical O/X swap. No polling in combat or other modes. */
#if (defined(MB_VITA) && defined(__vita__) && !defined(MB_READER_TEST)) || defined(TEST_TOUCH123)
#ifndef TEST_TOUCH123
#include <psp2/touch.h>
#endif
enum { WaitUp123, Idle123, Down123 };
typedef struct {
    int active, started, state, id, x, y;
    unsigned begin;
} StoryTouch123;
static StoryTouch123 touch123;
static void touchBegin123(void){
    /* VitaSDK uses short enums. Reserve an aligned word for a platform
       that stores the sampling state as a full 32-bit result. */
    union { unsigned word; SceTouchSamplingState state; } prev={0};
    touch123=(StoryTouch123){0};
    if(sceTouchGetSamplingState(SCE_TOUCH_PORT_FRONT,&prev.state)<0)return;
    if(prev.state==SCE_TOUCH_SAMPLING_STATE_STOP){
        if(sceTouchSetSamplingState(SCE_TOUCH_PORT_FRONT,SCE_TOUCH_SAMPLING_STATE_START)<0)return;
        touch123.started=1;
    }
    touch123.active=1;
}
static void touchEnd123(void){
    if(touch123.started)sceTouchSetSamplingState(SCE_TOUCH_PORT_FRONT,SCE_TOUCH_SAMPLING_STATE_STOP);
    touch123=(StoryTouch123){0};
}
static void touchPage123(void){touch123.state=WaitUp123;}
static unsigned storyEdge123(void){
    unsigned key=edge48();
    StoryTouch123 *s=&touch123;
    if(!s->active)return key;
    /* Ignore contacts that span a key press, a page change, a popup or
       a lost sample. Never interpret those as a tap on the next page. */
    SceTouchData data={0};
    if(key || ui48->last || sceTouchPeek(SCE_TOUCH_PORT_FRONT,&data,1)!=1 || data.reportNum>1){
        touchPage123();
        return key;
    }
    if(!data.reportNum){
        int down=s->state==Down123;
        s->state=Idle123;
        return down && now48()-s->begin<=350000u ? accept48 : 0;
    }
    if(s->state==WaitUp123)return 0;
    SceTouchReport *p=&data.report[0];
    if(s->state==Idle123){
        s->id=p->id;s->x=p->x;s->y=p->y;
        s->begin=now48();s->state=Down123;
        return 0;
    }
    /* Front digitizer uses 1920 x 1088 units, independent of aspect ratio. */
    int dx=p->x-s->x,dy=p->y-s->y;
    /* Only a short stationary tap may advance. Cancel on movement even
       if the contact later returns to its starting point. */
    if(p->id!=s->id || dx>48 || dx< -48 || dy>48 || dy< -48 ||
       now48()-s->begin>350000u)touchPage123();
    return 0;
}
#else
static void touchBegin123(void){}
static void touchEnd123(void){}
static void touchPage123(void){}
static unsigned storyEdge123(void){return edge48();}
#endif
