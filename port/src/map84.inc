/* Ver.B arcade, MAP sheets in 00.p. Cache the static town before the moving cast.
 * The slide, route and shutter use a continuous wall clock in PC ticks. */
#include "mapinfo88.inc"
#ifdef MB_READER_TEST
#define MAPFILE84 "build/r84/map84.bin"
#else
#define MAPFILE84 "app0:/map84.bin"
#endif
typedef struct {
    uint16_t shade[640*128],city[640*128],mark[112*80],bar[384*64],
             stripe[640*116],numbers[64*240],names[256*896];
} Base84;
typedef struct {
    uint16_t face[144*112];
    union {
        uint16_t shadow[144*112];
        uint32_t half99[72*56];
    };
} Foe84;
/* Cleared rows never use their flash mask again. Average each 2x2 cell
 * once on loading, weighted by coverage, so transparent neighbours cannot
 * tint the edge. Store exact summed coverage (0..60) above straight RGB. */
static void reduceFace99(Foe84 *slot){
    for(int y=0;y<56;y++)for(int x=0;x<72;x++){
        const uint16_t *p=slot->face+288*y+2*x;
        unsigned a=0,r=0,g=0,b=0;
        for(int i=0;i<4;i++){
            unsigned c=p[(i>>1)*144+(i&1)],w=c>>12;
            a+=w;
            r+=((c>>8)&15)*w;
            g+=((c>>4)&15)*w;
            b+=(c&15)*w;
        }
        if(a){
            r=(r*17+a/2)/a;
            g=(g*17+a/2)/a;
            b=(b*17+a/2)/a;
        }
        slot->half99[y*72+x]=(a<<24)|(r<<16)|(g<<8)|b;
    }
}
typedef struct {uint16_t preview[224*128],title[336*48],caption[192*24],pan[1200*96];} Stage84;
typedef struct {Base84 art; Foe84 slot[10]; Stage84 stage; unsigned id[10],portrait85; uint32_t seam[32][3];} VerB84;
enum { facesOff84=8+640*480*2+sizeof(Base84),stageOff84=facesOff84+28*sizeof(Foe84),
       mapBytes84=stageOff84+33*sizeof(Stage84) };
_Static_assert(mapBytes84==14317576,"map84 layout");
static int readMapB84(FILE *f,VerB84 *m,const Session48 *s){
    if(!f || !m || !s->stage || s->stage>33 || s->table>=4 || s->route>=(s->kind==1?18:25) || s->round>=10 ||
       townOpponent56(s,s->round)!=s->enemy)return 0;
    ui48->bg=~0u;frameFaces82=0;
    if(!load48(f,8,ui48->scene,sizeof ui48->scene) ||
       !load48(f,8+sizeof ui48->scene,&m->art,sizeof m->art) ||
       !load48(f,stageOff84+(s->stage-1)*sizeof(Stage84),&m->stage,sizeof m->stage))return 0;
    for(int j=0;j<10;j++){
        unsigned id=townOpponent56(s,j);
        if(id==28)id=24; /* AC Kouma */
        if(s->kind==1 && id==24)id=2; /* Powered Ciel uses Ciel's AC plaque. */
        if(id>=28 || !load48(f,facesOff84+id*sizeof(Foe84),m->slot+j,sizeof(Foe84)))return 0;
        if((unsigned)j<s->round)reduceFace99(m->slot+j);
        m->id[j]=id;
    }
    back118(ui48->scene);
    /* The Ver.B map and city are static. Reuse the completed shade
       buffer for the lit cast. No new allocation or per-tick file reads. */
    clip57(m->art.shade,20+mid118(),235,640,128,640,256);
    clip57(m->art.city,20+mid118(),219,640,128,640,256);
    m->portrait85=0;
    FILE *sel=openSelect56();
    if(sel){
        const unsigned *v=verbFigures56[s->route];
        if(v[1]<=sizeof m->art.shade && load48(sel,v[0],m->art.shade,v[1]))
            m->portrait85=castPixels85(v,1,0,0,m->art.shade,60,0);
        closeBank81(sel);
    }
    if(plane118)store118();else townCache56();
    return 1;
}
static int slideB84(int t,int len,int dist){
    return t<0?dist:t>=len?0:dist*(len-t)*(len-t)/(len*len);
}
/* The Ver.B wipe follows the same kink as the top rail. Render rows
 * in scan order, keeping the two long runs contiguous on the Vita. */
static void slit86(int t){
    if(t>=39 && t<438)return;
    /* The two shutters have distinct envelopes. The leading line
       opens at tick 22. After the closing flash the frame stays
       black until the VS handoff rather than rewinding the line. */
    int entering=t<39,k=entering?t:470-t;
    int width=width118(),mid=mid118();
    int span=entering?width-slideB84(k-5,10,width):width;
    int gap=entering?(k<22?0:(k-22)*15):(k<16?0:(k-16)*16);
    int shine=entering?(k<10?0:k<14?3:k<18?5:k<=24?11:(39-k)*9/15)
                      :(k<16?0:k<=20?12:(32-k)*9/12);
    for(int y=0;y<480;y++){
        uint32_t *d=row118(y);
        if(y<224-gap-shine || y>256+gap+shine){
            for(int i=0;i<width;i++)d[i]=0xff000000u;
        }else if(y<=256-gap+shine || y>=224+gap-shine){
            for(int i=0;i<width;i++){
                int seam=i<272+mid?256:i>368+mid?224:256-(i-272-mid)/3;
                int dist=y>seam?y-seam:seam-y;
                if(dist>gap+shine)d[i]=0xff000000u;
                else if(dist>=gap && (shine || !gap)){
                    int x=entering?i:width-1-i;
                    d[i]=(x<span && shine)?0xfffff5deu:0xff000000u;
                }
            }
        }
    }
}
static void panorama86(VerB84 *m,int stage,int t,int opacity,int full){
    const Stage84 *b=&m->stage;
    /* 004133C3 and 004133FB advance the scan by one texel on
       even ticks. A longer loop must not change the pan velocity. */
    int pan=(t-157+2)/2;
    if(pan<0)pan=0;
    int width=width118();
    if(pan>1200-width)pan=1200-width;
    for(int v=0;v<96;v++){
        uint32_t *d=row118(384+v);
        /* MAP_BG01_M keeps the upper-left corner transparent.
           The three antialiased pixels need their original backdrop
           even when only the moving strip is refreshed. */
        int first=v<32?365+mid118()-3*v:0;
        if(first && full)memcpy(m->seam[v],d+first,sizeof m->seam[v]);
        if(stage>=29 && stage<=31){
            for(int u=first;u<width;u++)d[u]=0xff000000u|rgb57(b->preview[(v+16)*224+(u+pan)/6]);
        }else{
            const uint16_t *p=b->pan+v*1200+pan;
            for(int u=first;u<width;u++){
                unsigned c=p[u];d[u]=0xff000000u|((c&0xf800)<<8)|((c&0x7e0)<<5)|((c&31)<<3);
            }
        }
        if(opacity<256)for(int u=first;u<width;u++)d[u]=blend48(0,d[u],opacity);
        if(first){
            static const unsigned char k[3]={37,125,213};
            for(int u=0;u<3;u++)d[first+u]=blend48(m->seam[v][u],d[first+u],k[u]);
        }
    }
}
/* The same four locator events own the chevrons and SE060. Read
   elapsed ticks instead of counting paints, so dropped frames cannot
   swallow a pulse or queue all four at once after a blocking call. */
enum {pinStart87=42,pinEnd87=pinStart87+120};
static int pulse87(int prev,int t){
    return t>=pinStart87 && t<pinEnd87 &&
           (prev<pinStart87 || (t-pinStart87)/30!=(prev-pinStart87)/30);
}
static void pin87(const Base84 *a,int stage,int t){
    if(t<pinStart87 || t>=pinEnd87)return;
    /* mbacPC 00413DB0..00413F94 uses a 33-stage index and eleven
       pairs relative to the town layer at (20,235). */
    static const unsigned char node[34]={
        0,0,0,0,0,1,1,1,1,1,1,0,2,3,0,4,4,5,6,7,7,7,8,1,9,9,1,6,10,6,6,10,0,0};
    static const short xy[11][2]={{415,20},{438,0},{320,43},{227,56},
        {345,12},{265,15},{330,22},{508,61},{400,78},{285,79},{397,75}};
    int i=node[stage],x=20+mid118()+xy[i][0],y=235+xy[i][1];
    int k=(t-pinStart87+1)%30;
    for(int j=0;j<3;j++){
        int step=(k+10*j)%30;
        clip57(a->mark+64,x-24,y-48-24*j,48,48,112,(30-step)*255/30);
    }
    clip57(a->mark+48*112+64,x-16,y-16,32,32,112,256);
    /* Pulsing locator scales a 64px cell from 32 to 61 pixels. */
    int d=32+k,alpha=(30-k)*255/30;
    unsigned ix[64];
    for(int u=0;u<d;u++)ix[u]=(64*u+32)/d;
    for(int v=0;v<d;v++){
        const uint16_t *p=a->mark+(64*v+32)/d*112;
        uint32_t *dst=row118(y-d/2+v)+x-d/2;
        for(int u=0;u<d;u++){
            unsigned c=p[ix[u]];
            if(c>>12)dst[u]=blend48(dst[u],rgb57(c),(c>>12)*alpha/15);
        }
    }
}
static void drawMapB84(VerB84 *m,const Session48 *s,int t){
    const Base84 *a=&m->art;
    const Stage84 *b=&m->stage;
    int stage=s->stage;
    int mid=mid118(),right=mid*2,edge=width118(),preview=mid/2;
    if(plane118)restore118();else unpackScene54();
    /* 16257878, 7.13..7.97. The actor first enters from the right,
       then dissolves to its own shadow without a second stationary cast. */
    if(m->portrait85 && t>=28){
        const unsigned *v=verbFigures56[s->route];
        int dx=slideB84(t-28,22,515+right);
        int opacity=t<34?(t-28)*21:133;
        int shadow=t<60?0:t>=80?142:(t-60)*142/20;
        if(shadow<142)castPixels85(v,1,dx,opacity*(142-shadow)/142,a->shade,60,0);
        if(shadow)castPixels85(v,1,0,shadow,a->shade,60,1);
    }
    pin87(a,stage,t);
    /* The preview flashes warm at the centre, then opens above and
       below it. Keep this fade independent of the cast and the title. */
    if(t>=112 && t<443){
        int open=t-112<443-t?t-112:443-t;
        if(open>=16)clip57(b->preview,32+preview,170,224,128,224,256);
        else if(open){
            /* 00413B20 scales all 128 source lines into the opening.
               A straight crop made the stairwell appear to jump. */
            static const unsigned char heights[16]={0,13,25,37,49,60,71,81,91,99,106,113,118,122,126,127};
            int h=heights[open],top=170+(128-h)/2;
            for(int i=0;i<h;i++)
                clip57(b->preview+224*((128*i+64)/h),32+preview,top+i,224,1,224,256);
            box48(32+preview,top,224,h,0xffebc7,(16-open)*16);
        }
    }
    /* 128x16 location text just below the preview. */
    if(t>120 && t<443){
        int dt=t-120<443-t?t-120:443-t;
        unsigned a=dt>=12?256:dt*256/12;
        for(int i=offsets88[stage-1];i<offsets88[stage];i++){
            unsigned p=places88[i];
            uint32_t *d=row118(298+(p>>11))+preview+130+((p>>4)&127);
            *d=blend48(*d,0xffffffu,a*coverage88[p&15]/255);
        }
    }
    /* The seventh opponent overlaps the title rail on the PC. */
    int rail=t<157?0:t<187?(t-157)*256/30:t<=430?256:t>=447?0:(447-t)*256/17;
    if(rail<256){
        box48(0,0,edge,82,0,256);
        box48(0,82,272+mid,33,0,256);
        for(int i=272;i<368;i++)box48(i+mid,82,1,(368-i)/3,0,256);
    }
    if(rail){
        /* Widen only the unlettered straight rails. Preserve the 96px
           diagonal and sample each end once, without repeated stripes. */
        if(!mid)clip57(a->stripe,0,0,640,116,640,rail);
        else{
            static uint16_t col[848];
            if(!col[847])for(int x=0;x<848;x++)
                col[x]=x<376?x*272/376:x<472?x-104:368+(x-472)*272/376;
            for(int y=0;y<116;y++){
                const uint16_t *line=a->stripe+640*y;
                uint32_t *d=row118(y);
                for(int x=0;x<848;x++){
                    unsigned c=line[col[x]],alpha=c>>12;
                    if(alpha)d[x]=alpha==15 && rail==256?0xff000000|rgb57(c):
                        blend48(d[x],rgb57(c),(alpha*17*rail)>>8);
                }
            }
        }
        int drift=slideB84(t-157,30,304);
        clip57(b->title,drift/10,24,336,48,336,rail);
        if(drift<304)box48(336+drift,48,304+right-drift,2,0xf4eee4,rail);
    }
    int route=t<=424?256:t>=443?0:(443-t)*256/19;
    /* The first seven stages occupy fixed 40px diagonals. Only
       later rounds scroll the list and keep the live panel at row 6. */
    int scroll=s->round>6?(s->round-6)*40:0;
    if(scroll>0 && t<272+scroll/5)scroll=t<272?0:(t-272)*5;
    /* Draw the black steps behind revealed opponents. Overlap
       among silhouettes follows the original ascending stage order. */
    int known=s->round+(t>=278);
    /* The silver rule of the following row must never cut through
       a silhouette. Lay the complete staircase under the cast. */
    for(int pass=0;pass<3;pass++)for(int layer=0;layer<10;layer++){
        int j=layer<10-known?layer+known:9-layer;
        int dt=t-161-j*4;
        if(dt<0 || !route)continue;
        int pos=j-(int)s->round,dx=slideB84(dt,30,384);
        int shift=40*j-scroll;
        int xx=272+shift+dx,yy=320-shift;
        /* Cleared stages have already slid home. A new opponent's
           black step is the only one still waiting to come forward. */
        if(pos<0)xx=256+dx;
        if(!pos && t>=272){
            xx-=8*(t-272);
            if(xx<256)xx=256;
        }
        xx+=right;
        if(t>427)xx+=10*(t-427);
        int live=pos<0 || (!pos && t>=278);
        if(yy<80 || yy>320 || xx>=edge)continue;
        if(!pass){
            clip57(a->bar,xx,yy,384,64,384,route);
            continue;
        }
        int pop=t-202-j*3;
        if(pass==1 && (live || pop>=0)){
            int fade=live || pop>=16?256:pop*16;
            if(pos<0){
                /* Fit the completed portraits into a single 40px step
                   without covering the next fighter or its number. */
                for(int y=0;y<56;y++){
                    int x0=xx-4;
                    const uint32_t *row=m->slot[j].half99+72*y;
                    uint32_t *d=row118(yy-16+y)+x0;
                    for(int x=0;x<72 && x+x0<edge;x++){
                        unsigned c=row[x],a=c>>24;
                        if(a)d[x]=blend48(d[x],c&0xffffffu,a*route/60);
                    }
                }
            }else if(live)clip57(m->slot[j].face,xx,yy-72,144,112,144,fade*route/256);
            else{
                /* Cxx_M has the sharp silhouette. Cxx_S is only
                   the soft halo during the white reveal. */
                unsigned opacity=fade*route/256;
                int width=xx>edge-144?edge-xx:144;
                for(int y=0;y<112;y++){
                    const uint16_t *face=m->slot[j].face+144*y;
                    uint32_t *dst=row118(yy-72+y)+xx;
                    for(int x=0;x<width;x++){
                        unsigned cov=face[x]>>12;
                        if(cov)dst[x]=blend48(dst[x],0,cov*opacity/15);
                    }
                }
            }
            /* 11.20 s: the white silhouette appears first, then
               the lettering and colour fade in over one second. */
            if(!pos && t>=278 && t<338){
                const uint16_t *matte=m->slot[j].shadow;
                int shine=(338-t)*256/60;
                for(int y=yy<72?72-yy:0;y<112;y++)for(int x=0;x<144 && xx+x<edge;x++){
                    unsigned a=matte[144*y+x]>>12;
                    if(a){uint32_t *d=row118(yy-72+y)+xx+x;*d=blend48(*d,0xfffdf0,a*shine/15);}
                }
            }
        }
        if(pass==2 && live){
            int text=pos || t>=338?route:(t-278)*route/60;
            clip57(a->numbers+j*64*24,xx+(pos<0?60:32),yy+16,64,24,64,text);
            clip57(a->names+m->id[j]*256*32,xx+(pos<0?128:112),yy+8,256,32,256,text);
        }
    }
    if(rail){
        /* The rear silhouette overlaps the rail, below the English lettering. */
        clip57(b->caption,448+right,48,192,24,192,rail);
        panorama86(m,stage,t,rail,1);
    }else{
        /* Until the bottom panorama arrives the town is bounded by
           a second, parallel diagonal, not a horizontal black cut. */
        box48(0,416,edge,64,0,256);
        box48(368+mid,384,272+mid,32,0,256);
        for(int x=272;x<368;x++){
            int h=(x-272)/3;
            if(h)box48(x+mid,416-h,1,h,0,256);
        }
    }
    slit86(t);
}
/* show48 reads this buffer synchronously. During the two settled
 * intervals only the 640x96 strip changes. A jump into either interval
 * still paints a complete frame. No extra textures or route snapshots. */
static void stepMap86(VerB84 *m,const Session48 *s,int prev,int t){
    if((prev>=245 && prev<=t && t<272) || (prev>=338 && prev<=t && t<425)){
        if((prev-155)/2!=(t-155)/2)panorama86(m,s->stage,t,256,0);
    }else drawMapB84(m,s,t);
}
static int mapB84(const Session48 *s){
    FILE *f=openBank81(MAPFILE84,"MAPB0084",mapBytes84,mapBytes84);
    if(!f)return 0;
    unsigned loan=0;
    VerB84 *m=allocate51(sizeof *m,&loan);
    beginClassic118();plane118=classic118;
    int ok=readMapB84(f,m,s);
    closeBank81(f);
    if(ok){
        int cue;
#if defined(__vita__) || defined(TEST_MAP_CUE87)
        extern int mb_map_audio87(void);
        extern void mb_map_pulse87(void);
        ui48->track=65535;
        cue=0;
#ifdef __vita__
        if(!g_valid_guest || (!RD32(g_valid_guest,0x76dff8) && RD32(g_valid_guest,0x54c7a0)<=2))
#endif
            cue=mb_map_audio87();
#else
        cue=mapCue59();
#endif
        unsigned start=now48();int prev=-1;
        for(;;){
            unsigned frame=now48(),t=(frame-start)*3u/50000u;
            stepMap86(m,s,prev,t<470?t:470);
#if defined(__vita__) || defined(TEST_MAP_CUE87)
            if(cue && pulse87(prev,(int)t))mb_map_pulse87();
#endif
            show48();prev=(int)t;
            if(t>=470)break;
            do{if(edgeDue65(frame,16667)&(accept48|back48|SCE_CTRL_START))goto end;}
            while(now48()-frame<16667);
        }
end:
        if(cue)mb_music_stop34();
    }
    endClassic118();
    if(m)release51(m,&loan);
    ui48->bg=~0u;
    return ok;
}
