/* SFF registered layers follow the animation element through the original
 * 00406AE0 draw. Keep both the sprite cache and the simulation immutable.
 * Helper 10000 carries the blade. 20000 is the separate Excalibur light.
 * Their independent origins, tint, screen reflection and camera all use
 * the same transformations as the body. */
#include "windmap67.inc"
typedef struct {
    unsigned owner,frame,begin,release;
    int on,fade,slot;
} WindState67;
static WindState67 wind67[2];

static void layer67(X86Guest *g,unsigned cmd,const X86Guest *before,
                    void (*draw)(X86Guest *),unsigned row,unsigned mode,
                    unsigned color,unsigned opacity){
    if(!row || !opacity)return;
    *g=*before;
    WR32(g,cmd+56,row);
    WR8(g,cmd+8,mode);
    WR32(g,cmd+12,(color&0xffffffu)|(opacity<<24));
    draw(g);
}
/* Rendering has its own frame counter. No drive-state writes, no changes
 * to the actor's action frame or to the game tick when an overlay ends. */
int mb_wind67(X86Guest *g,unsigned cmd,void (*draw)(X86Guest *)){
    if(!cmd || !mb_span(g,cmd,68))return 0;
    unsigned id=RD32(g,cmd+56);
    if(id>=1300 || !windtiles67[id].light)return 0;
    unsigned owner=RD32(g,cmd+64);
    Atlas *a=lookup(owner);
    if(!a || !a->wind66 || RD32(g,0x55d1d0)!=1)return 0;
    unsigned side,b=0;
    for(side=0;side<2;side++){
        b=0x555130u+side*0xafcu;
        unsigned resource=RD32(g,b+0x330);
        if(resource && mb_span(g,resource,12) && RD32(g,resource+4)==owner)break;
    }
    if(side==2)return 0;
    const struct WindTile67 *tile=windtiles67+id;
    unsigned phase=RD8(g,b+0xe8),action=RD32(g,b+16);
    /* Strike Air, Excalibur, the counter after contact, and Last Arc.
       The 3000 picture group contains the unsheathed core itself. */
    int on=phase==1 || phase==3 || action==606 || action==610 ||
           (action>=399 && action<=401) || action==495 || action==498 ||
           action==499 || tile->source==3000 || (tile->source==3100 && tile->cel>=9);
    WindState67 *s=wind67+side;
    unsigned now=(unsigned)d9_frame_count;
    if(s->owner!=owner || now-s->frame>2 || s->slot!=(int)(a-atlases)){
        *s=(WindState67){owner,now,now,0,0,0,(int)(a-atlases)};
    }
    if(s->on!=on){
        s->begin=s->release=now;
        s->fade=!on;
        s->on=on;
    }
    s->frame=now;
    unsigned beat=(now-s->begin)&63;
    unsigned pulse=2*(beat<32?beat:64-beat);
    unsigned elapsed=now-s->release;
    if(s->fade && elapsed>=64)s->fade=0;
    unsigned glow=on?128+pulse:s->fade?192-3*elapsed:0;
    unsigned mode=RD8(g,cmd+8),color=RD32(g,cmd+12);
    unsigned parent=mode?color>>24:255;
    if(!parent)return 0;
    X86Guest before=*g;
    /* The guest links equal-priority draws at the list head. Submit the
       frontmost light first, then the blade. Body executes last, returning
       its own register state and painting first on both display paths. */
    layer67(g,cmd,&before,draw,tile->light,2,color,(glow*parent+127)/255);
    if(tile->blade){
        if(on)layer67(g,cmd,&before,draw,tile->blade,1,color,parent);
        else if(s->fade && elapsed<32){
            /* Original Conduit: 256-6*t source, 8*t destination.
               A normal pass plus a small additive pass recreates the
               independent coefficients on the Vita blend modes. */
            layer67(g,cmd,&before,draw,tile->blade,2,color,(2*elapsed*parent+128)>>8);
            layer67(g,cmd,&before,draw,tile->blade,1,color,((256-8*elapsed)*parent+128)>>8);
        }else layer67(g,cmd,&before,draw,tile->blade,2,color,((64+pulse)*parent+127)/255);
    }
    *g=before;
    WR32(g,cmd+56,id);WR8(g,cmd+8,mode);WR32(g,cmd+12,color);
    draw(g);
    return 1;
}

