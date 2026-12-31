/* Heroine12's turn resolver dispatches *case_<selection history>.
 * Keep the original script paths and one-shot command masks. */
#include "arenadata50.inc"
typedef struct {
    FILE *fp;
    uint32_t meta[22][5];
    const ArenaRound50 *r;
    int hp[7],foe;
    unsigned unit,enemy,mask,path,returned,turn,over,shown,used,preview;
    unsigned film,frame,queued;
} ArenaState50;
#ifdef COUNT50
static int openHero55(ArenaState50 *a);
static void beginHeroCache117(void);
static void endHeroCache117(void);
static void renderHero55(ArenaState50 *a,unsigned frame,int mode);
static void playHero55(ArenaState50 *a,unsigned ip);
static void choicesHero55(ArenaState50 *a,const int *ids,int count,int pos);
#endif
static void arenaLayer50(ArenaState50 *a,unsigned id){
    if(!a->fp || !id || id>13)return;
    uint32_t *v=a->meta[id];
    unsigned off=v[0],x=v[1],y=v[2],w=v[3],h=v[4];
    if(!off || !w || w>640 || !h || h>480 || x>640-w || y>480-h)return;
    /* Keep both complete portraits outside the command column. During
     * attacks use the original stage coordinates and unscaled sprites. */
    unsigned dw=w,dh=h;
    if(a->preview){
        dw=w>172?172:w;dh=h*dw/w;
        if(dh>262){dh=262;dw=w*dh/h;}
        if(!dw || !dh)return;
        x=(id>6?462u:0u)+(178u-dw)/2;y=320-dh;
    }
    for(unsigned row=0;row<h;){
        unsigned n=(sizeof(ui48->tile)/2)/w;
        if(n>h-row)n=h-row;
        if(!n || !load48(a->fp,off,ui48->tile,n*w*2))return;
        for(unsigned j=0;j<n;j++){
            unsigned ty=row+j;
            if(a->preview){
                if((ty+1)*dh/h==ty*dh/h)continue;
                ty=ty*dh/h;
            }
            uint32_t *dst=ui48->out+(y+ty)*640+x;
            for(unsigned i=0;i<dw;i++){
                unsigned sx=a->preview?i*w/dw:i;
                unsigned c=ui48->tile[j*w+sx],alpha=c>>12;
                if(!alpha)continue;
                unsigned rgb=(((c&0xf00)<<8)|((c&0xf0)<<4)|(c&15))*17;
                dst[i]=alpha==15?0xff000000|rgb:blend48(dst[i],rgb,alpha*17);
            }
        }
        row+=n;off+=n*w*2;
    }
}
static const int baseHp54[]={0,60,150,150,1200,1000,500000};
static void arenaDraw50(ArenaState50 *a){
    char tmp[48];
    unsigned state=256*a->enemy+a->unit;
    if(state!=a->shown){
        for(unsigned i=0;i<640*480;i++){
            unsigned c=ui48->scene[i];
            ui48->out[i]=0xff000000|((c&0xf800)<<8)|((c&0x7e0)<<5)|((c&31)<<3);
        }
        arenaLayer50(a,a->enemy);arenaLayer50(a,a->unit);
        a->shown=state;
    }
    for(int n=0;n<2;n++){
        int x=n?356:0;
        box48(x,0,284,38,0x100d1b,256);
        box48(x,38,284,2,n?0xe76950:0x8ccff0,256);
        if(!n && !a->unit){
            snprintf(tmp,sizeof tmp,"STAGE %02u",a->r->chapter);
            label48(16,4,tmp,0xffedca);
        }else{
            int v=n?a->foe:a->hp[a->unit];
            snprintf(tmp,sizeof tmp,"HP %d",v);
            text50(x+10,7,arena50+(n?a->r->enemy:a->unit));
            label48(x+118,4,tmp,0xffffff);
            int cap=n?a->r->hp:baseHp54[a->unit];
            int width=v>=cap?284:v>0?(int)((uint64_t)v*284/cap):0;
            box48(x,38,284,6,0x30243b,256);
            box48(x+(n?284-width:0),38,width,6,n?0xf27454:0x70d7f2,256);
        }
    }
    box48(284,0,72,44,0x221730,256);
    snprintf(tmp,sizeof tmp,"T%02u",a->turn);
    label48(301,5,tmp,0xffd882);
    box48(0,346,640,134,0x0c0b1a,256);
    box48(0,346,640,2,0xe6b490,256);
}
static unsigned arenaKeys50(void){
    unsigned b;do{b=edge48();}while(!(b&(prev48|next48|back48|accept48|SCE_CTRL_START)));
    return b;
}
/* The reader emits logical edges. Undo the face swap for live turn
   commands only. Pause, retry and dialogue keep the menu convention. */
static unsigned arenaFightKey109(unsigned edge){
#if defined(MB_VITA) && !defined(MB_READER_TEST)
    extern unsigned mb_ui_keys109(unsigned);
    if(ui48->missing!=2)return mb_ui_keys109(edge);
#endif
    return edge;
}
/* Directional selection deliberately starts unarmed on every turn.
 * Dialogue fast-forward, repeated confirm and a held direction cannot
 * submit an attack until a new D-pad edge, then a separate confirm. */
#ifdef COUNT50
static int arenaArtDraw54(unsigned art,int x,int y);
#else
static int arenaArtDraw54(unsigned art,int x,int y){return 0;}
#endif
static int arenaMenu50(ArenaState50 *a,int mode){
    int ids[5],count=0,pos=mode?0:-1;
    if(!mode){for(int i=1;i<=5;i++)if(a->mask&(1u<<(i-1)))ids[count++]=i;}
    else{
        if(mode==1)ids[count++]=14;
        if(mode==3)ids[count++]=19;
        ids[count++]=15;ids[count++]=16;
    }
    if(!count)return 0;
    for(;;){
        if(!mode){
#ifdef COUNT50
            if(a->film)choicesHero55(a,ids,count,pos);
            else
#endif
            {
            /* Render a preview without changing the active scripted fighter. */
            unsigned prev=a->unit;
            a->unit=pos<0?0:ids[pos];a->shown=~0u;
            a->preview=1;arenaDraw50(a);a->preview=0;a->unit=prev;
            int top=194-26*count;
            for(int i=0;i<count;i++){
                int y=top+52*i;
                if(i==pos){
                    box48(182,y+5,19,38,0xffc865,252);
                    box48(439,y+5,19,38,0xffc865,252);
                }
                if(!arenaArtDraw54(2*(ids[i]-1)+(i==pos),189,y)){
                    box48(189,y,262,48,i==pos?0x8d263f:0x241b38,255);
                    text50(238,y+13,arena50+ids[i]);
                }
            }
            if(!arenaArtDraw54(pos<0?10:11,12,354)){
                text50(20,357,arena50);
                label48(20,390,"D-PAD SELECT    O ATTACK    START PAUSE",0xffe9b9);
            }
            int n=0;
            for(int i=1;i<=5;i++)if(a->used&(1u<<(i-1)))n++;
            if(n){
                int x=320-n*58;
                for(int i=1;i<=5;i++)if(a->used&(1u<<(i-1))){
                    box48(x,429,112,34,0x392c48,255);
                    text50(x+10,435,arena50+i);box48(x+6,445,100,2,0xe86657,235);x+=116;
                }
            }
            }
        }else{
#ifdef COUNT50
            if(a->film)renderHero55(a,a->frame,1);
            else
#endif
            {a->shown=~0u;arenaDraw50(a);}
#ifdef COUNT50
            arenaModal117(mode,ids,count,pos);
#else
            if(mode==3)label48(20,355,"PAUSE",0xffebc0);
            else text50(20,357,arena50+(mode==1?17:18));
            for(int i=0;i<count;i++){
                int x=16+204*i,y=404;
                if(i==pos){box48(x,y,196,42,0x8d263f,256);box48(x,y,3,42,0xffcd93,256);}
                text50(x+15,y+10,arena50+ids[i]);
            }
#endif
        }
        show48();
        unsigned k;
        do{
            k=a->queued?a->queued:arenaKeys50();
            if(!mode && !a->queued)k=arenaFightKey109(k);
            a->queued=0;
        }while(pos<0 && !(k&(prev48|next48|back48|SCE_CTRL_START)));
        if(ui48->missing==2)return 0;
        if(!mode && (k&SCE_CTRL_START)){
            int cmd=arenaMenu50(a,3);
            if(cmd==19)continue;
            return cmd==15?15:0;
        }
        if(k&back48)return mode==3?19:0;
        if(k&(prev48|next48)){
            int d=(k&prev48)?-1:1;
            pos=pos<0?(d>0?0:count-1):(pos+d+count)%count;
            continue;
        }
        if(pos>=0 && (k&accept48)){
            a->shown=~0u;
#ifdef COUNT50
            if(!mode){
                mb_speech52(87);
                trace51("hero choose stage/turn/unit",a->r->chapter,a->turn,ids[pos]);
            }
#endif
            return ids[pos];
        }
    }
}
static unsigned arenaCase50(ArenaState50 *a){
    const ArenaRound50 *r=a->r;
    unsigned path=a->path;
    if(a->returned && path==((2*6+4)*6+1)*36+3*6+5)path+=32768;
    for(unsigned i=r->first;i<r->first+r->count;i++)
        if(arenaCases50[i].path==path)return arenaCases50[i].ip;
    return ~0u;
}
static int arenaLine50(ArenaState50 *a,unsigned id){
    for(;;){
#ifdef COUNT50
        if(a->film){
            renderHero55(a,a->frame,id==20);
            if(id==20)text50(24,362,arena50+id);
        }else
#endif
        {arenaDraw50(a);text50(20,359,arena50+id);}
        show48();
        unsigned key=a->queued?a->queued:arenaKeys50();a->queued=0;
        if(key&back48)return 0;
        if(key&SCE_CTRL_START){
            int cmd=arenaMenu50(a,3);
            if(cmd==19)continue;
            return cmd==15?2:0;
        }
        if(key&(accept48|SCE_CTRL_RIGHT))return 1;
    }
}
static void arenaHit54(ArenaState50 *a,int target,int amount){
#ifdef COUNT50
    if(a->film || !a->fp || ui48->missing==2)return;
    char hit[28];snprintf(hit,sizeof hit,"%+d",amount);
    int x=target?366:18;
    /* Keep artwork in the shared canvas. A hit occupies a bounded number
     * of uploads and cannot consume the next turn's input edge. */
    a->shown=~0u;arenaDraw50(a);
    unsigned ink=amount<0?0xff9273:amount>0?0x8eeab4:0xeeeeff;
    mb_speech52(amount<0?63:72);
    box48(x,69,244,217,ink,55);
    box48(x+32,135,178,42,0x130b22,236);
    label48(x+51,141,hit,ink);
    show48();
#ifndef MB_READER_TEST
    for(int n=0;n<6;n++){rest48();ui48->last=poll48();}
#endif
    a->shown=~0u;
#else
    (void)a;(void)target;(void)amount;
#endif
}
static int arenaStep50(ArenaState50 *a){
    unsigned ip=arenaCase50(a);
    if(ip==~0u){a->over=2;return 1;}
    for(;ip<sizeof(arenaOps50)/sizeof(*arenaOps50);ip++){
        const ArenaOp50 *d=arenaOps50+ip;
        int n=d->n;
#ifdef COUNT50
        playHero55(a,ip);
#endif
        switch(d->op){
        case 0:return 1;
        case 1:{int rc=arenaLine50(a,n);if(rc!=1)return rc;break;}
        case 2:if(n>6)a->enemy=n;else a->unit=n;break;
        case 3:if(n)a->enemy=0;else a->unit=0;break;
        case 4:a->over=1;return 1;
        case 5:a->over=2;return 1;
        case 6:a->foe=n;break;
        case 7:a->hp[a->unit?a->unit:1]=n;break;
        case 8:{
            int old=a->foe;
            a->foe-=n;if(a->foe<0)a->foe=0;
            arenaHit54(a,1,a->foe-old);break;
        }
        case 9:{
            unsigned u=a->unit?a->unit:1;
            int old=a->hp[u];
            a->hp[u]-=n;if(a->hp[u]<0)a->hp[u]=0;
            arenaHit54(a,0,a->hp[u]-old);break;
        }
        case 10:a->path=0;a->returned|=n;break;
        case 11:a->mask=16;break;
        case 12:
            if(a->film)break;
            /* The original effect command flashes once. Invalidate the cached
             * actors afterwards so the white overlay never persists. */
            arenaDraw50(a);box48(0,0,640,480,0xffffff,198);show48();
            a->shown=~0u;break;
        }
    }
    return 0;
}
static int arenaPlay50(ArenaState50 *a){
    const ArenaRound50 *r=a->r;
    for(;;){
        memcpy(a->hp,baseHp54,sizeof baseHp54);a->used=0;
        if(r->chapter==13 && r->part==2)a->hp[1]=1;
        a->unit=a->enemy=a->path=a->returned=a->over=0;
        a->shown=~0u;a->foe=r->hp;a->mask=r->mask;a->turn=1;
#ifdef COUNT50
        a->queued=0;
        /* Arena bank ids follow the ordered extra50 sound manifest. */
        unsigned theme=r->chapter==13?40:69;
        mb_track52(sound50[theme].offset,sound50[theme].samples,0,2);
        a->film=openHero55(a);
#endif
        int rc=arenaStep50(a);
        if(!rc)return 0;
        if(rc==2)continue;
        while(!a->over && a->mask){
            int who=arenaMenu50(a,0);
            if(!who)return 0;
            if(who==15){rc=2;break;}
            a->used|=1u<<(who-1);
            a->mask&=~(1u<<(who-1));a->path=a->path*6+who;
            rc=arenaStep50(a);
            if(!rc)return 0;
            if(rc==2)break;
            if(a->foe<=0 && !a->over)a->over=1;
            if(!a->over && r->chapter==1 && a->turn==1 && (a->mask&16)){
                rc=arenaLine50(a,20);
                if(!rc)return 0;
                if(rc==2)break;
                a->mask&=15;
            }
            a->turn++;
        }
        if(rc==2)continue;
        /* Nonretryable story losses are intentional and resume the script. */
        if(!r->retry)return 1;
#ifdef COUNT50
        soundExtra50(a->over==1?70:42);
#endif
        int choice=arenaMenu50(a,a->over==1?1:2);
        if(choice!=15)return choice==14;
    }
}
static int sanctuary50(unsigned chapter,unsigned part){
    ArenaState50 a={0};
    for(unsigned i=0;i<sizeof(arenaRounds50)/sizeof(*arenaRounds50);i++){
        const ArenaRound50 *r=arenaRounds50+i;
        if(r->chapter==chapter && r->part==part)a.r=r;
    }
    if(!a.r)return 0;
#ifndef ARENA50_FILE
#define ARENA50_FILE "ux0:data/mbaacc/extra50/arena50.bin"
#endif
    a.fp=fopen(ARENA50_FILE,"rb");
    unsigned sig=0;
    if(!load48(a.fp,0,&sig,4) || sig!=0x35304152 ||
       !load48(a.fp,4,a.meta,sizeof a.meta) ||
       !load48(a.fp,a.meta[a.r->bg][0],ui48->scene,sizeof ui48->scene)){
        if(a.fp)fclose(a.fp);
        a.fp=NULL;paper48(127);
    }
#ifdef COUNT50
    if(a.fp)beginHeroCache117();
    trace51("hero battle stage/part/mask",chapter,part,a.r->mask);
#endif
#ifdef COUNT50
    /* The emergency missing-bank reader is a separate 640-wide UI. */
    uint32_t *palacePlane118=plane118;
    if(!a.fp)plane118=NULL;
#endif
    int rc=arenaPlay50(&a);
#ifdef COUNT50
    plane118=palacePlane118;
    endHeroCache117();
    trace51("hero battle end stage/over/rc",chapter,a.over,rc);
#endif
    if(a.fp)fclose(a.fp);
    ui48->bg=~0u;
    return rc;
}

