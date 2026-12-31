/* Re.ACT and Act Cadenza have different atlas coordinates and route IDs.
 * Retain only this menu's small layers. A cutout is staged in ui48->scene,
 * then replaced by the settled RGB565 frame, never read every input tick. */
#include "selectdata56.inc"
#include "ui84.inc"
#ifdef MB_READER_TEST
#define SELECT56_FILE "build/select56.bin"
static unsigned colorMB56,moonMB57;
#else
#define SELECT56_FILE "app0:/select56.bin"
#endif
static int pane56,focusX56,focusY56,wild84;
static FILE *bank57;
static uint16_t *layers57;
static unsigned base57,entry57,changed57;
static unsigned selectLoan57;
static int actor57,variant57,settled57,moon57=-1;

static FILE *openSelect56(void){
    FILE *f=openBank81(SELECT56_FILE,"SEL_MB57",selectSize56,verbBgm56);char sig[8];
    if(!f)return NULL;
    if(!load48(f,0,sig,8) || memcmp(sig,"SEL_MB57",8)){closeBank81(f);return NULL;}
    ui48->bg=~0u;
    return f;
}
static void releaseSelect57(void){
    endClassic118();
    if(bank57)closeBank81(bank57);
    bank57=NULL;
    release51(layers57,&selectLoan57);layers57=NULL;
    moon57=-1;settled57=0;
}
static uint16_t *layer57(unsigned off){return layers57+(off-base57)/2;}
static void strip56(const uint16_t *pixels,int x,int y,int w,int h,int alpha);
#include "verb57.inc"
static int acquireSelect57(int verb){
    unsigned pos=verb?verbBase56:mbIcons56;
    if(bank57 && base57==pos)return 1;
    releaseSelect57();
    unsigned bytes=(verb?verbEnd56:mbNames56)-pos;
    bank57=openSelect56();
    layers57=allocate51(bytes+(verb?tailWords57*2+idleBytes57:256*48*2),&selectLoan57);
    if(!layers57 || !load48(bank57,pos,layers57,bytes)){
        releaseSelect57();return 0;
    }
    actor57=-1;variant57=-1;base57=pos;
    beginClassic118();
    entry57=now48();nextConfirm57=6079;
    return 1;
}
static void tick56(unsigned k){
#ifndef MB_READER_TEST
    if(!k)return;
    extern int mb_se_events(const unsigned char *);
    static const unsigned char confirm[1500]={[151]=1},move[1500]={[150]=1};
    static const unsigned char cancel[1500]={[152]=1};
    mb_se_events((k&back48)?cancel:(k&(accept48|SCE_CTRL_SQUARE|SCE_CTRL_TRIANGLE))?confirm:move);
#else
    (void)k;
#endif
}
/* Decode bounded RLE runs directly from the current record. Clip the left
 * edge while the 1P portrait slides in, preserving the original pitch. */
static int castPixels85(const unsigned *p,int verb,int dx,unsigned opacity,
                         const uint16_t *pixels,unsigned dy,int shadow){
    unsigned y=verb?p[7]:48,w=verb?p[2]:640,end=verb?y+p[3]:160;
    unsigned body=verb,x=0;
    int left=verb?(int)p[6]+dx:0;
    if(!w || w>640 || y>=end || end>480 || p[1]>sizeof ui48->scene || (p[1]&3))return 0;
    for(unsigned k=0;k<p[1]/2;k+=2){
        unsigned c=pixels[k],run=pixels[k+1];
        unsigned rgb=0xff000000u|(((c&3840)<<8)|((c&240)<<4)|(c&15))*17;
        unsigned a=((c>>12)*17*opacity)>>8;
        while(run){
            if(y==end){
                if(body++)return 0;
                left=(int)p[2]+dx;y=p[3];w=p[4];end=y+p[5];
                if(!w || p[2]+w>640 || !p[5] || end>480)return 0;
            }
            unsigned span=run>w-x?w-x:run;
            int l=left+(int)x,r=l+(int)span;
            if(l<0)l=0;
            if(r>width118())r=width118();
            if(a && l<r && y+dy<480){
                if(shadow)rgb=0xff080a15;
                uint32_t *d=row118(y+dy);
                if(a==255)for(int i=l;i<r;i++)d[i]=rgb;
                else for(int i=l;i<r;i++)d[i]=blend48(d[i],rgb,a);
            }
            run-=span;x+=span;
            if(x==w){x=0;y++;}
        }
    }
    return body && y==end && !x;
}
static int cutout57(const unsigned *p,int verb,int dx,unsigned opacity){
    return castPixels85(p,verb,dx,opacity,ui48->scene,0,0);
}
static void strip56(const uint16_t *pixels,int x,int y,int w,int h,int alpha){
    int l=x<0?-x:0,r=x+w>width118()?width118()-x:w;
    if(l>=r || y<0 || y+h>480)return;
    for(int j=0;j<h;j++)paintStamp54(pixels+j*w+l,x+l,y+j,r-l,1,alpha);
}
static void remember57(void){
    store118();
    settled57=1;ui48->bg=~0u;
}
/* Re.ACT 004042E0 advances abs(phase) by 0.90*p - .02 per 60Hz tick.
 * 00404755 and 004048F6 use 512 and 256 pixel travel respectively. */
static unsigned phase57(unsigned elapsed){
    unsigned n=elapsed/16667,p=65536;
    while(n-- && p)p=p>1456?(p*9/10-1310):0;
    return p>>8;
}
static int selectionLayer85(unsigned now,int grid){
    plane118=classic118;
    if(settled57){restore118();return 1;}
    int mid=mid118(),width=width118();
    unsigned amount=phase57(now-changed57);
    if(!pane56){
        uint32_t *dst=image118();
        for(int i=0;i<width*480;i++)dst[i]=0xff993f46;
        box48(0,48,width,112,0,256);box48(0,320,width,112,0,256);
        if(!cutout57(mbFigures56[actor57*4+variant57],0,-2*(int)amount,256-amount))return 0;
        paintStamp54(layer57(mbLeft56),0,410,512,24,256);
        paintStamp54(layer57(mbRight56),128+2*mid,58,512,24,256);
        paintStamp54(layer57(mbHeader56),232+mid,100,176,24,256);
        paintStamp54(layer57(mbColors56),0,452,96,16,256);
        paintStamp54(layer57(mbColors56)+96*16*(1+variant57),88,452,96,16,256);
        strip56(layer57(mbNames56),-(int)amount,400,256,48,256-amount);
        if(grid)for(int i=0;i<18;i++)
            paintStamp54(layer57(mbIcons56)+4096*i,mbSlots56[i][0]+mid,mbSlots56[i][1],64,64,256);
    }else{
        const uint16_t *bg=layer57(verbBase56);
        back118(bg);
        paintStamp54(layer57(verbPoem56),64+mid,208,512,48,173);
        if(actor57!=99 && !cutout57(verbFigures56[actor57],1,-(int)amount,256-amount))return 0;
    }
    if(!amount)remember57();
    return 1;
}
static int backdrop57(unsigned now){return selectionLayer85(now,1);}
/* Re.ACT dismisses the grid before its white-out. Reload the actor RLE
 * once because the settled selector now occupies the same buffer.
 * Ver.B leaves on black. Time both by real elapsed time, including upload. */
static void fadePick118(int mb){
#if !defined(MB_READER_TEST) || defined(TEST_PICK85)
    if(!bank57)return;
    if(mb){
        if(pane56 || (unsigned)actor57>=18 || (unsigned)variant57>=4)return;
        const unsigned *v=mbFigures56[actor57*4+variant57];
        if(v[1]>sizeof ui48->scene || !load48(bank57,v[0],ui48->scene,v[1]))return;
        settled57=0;
        if(!selectionLayer85(changed57+500000u,0))return;
    }else {plane118=classic118;remember57();}
    unsigned start=now48(),duration=mb?475000u:300000u;
    for(;;){
        unsigned frame=now48(),t=frame-start;
        unsigned a=t>=duration?256:t*256/duration;
        restore118();
        box48(0,0,width118(),480,mb?0xffffff:0,(a*a*(768-2*a)+32768)>>16);
        show48();
        if(a==256)return;
        do{if(edgeUI65(frame)&(accept48|back48|SCE_CTRL_START))return;}
        while(now48()-frame<16667);
    }
#else
    (void)mb;
#endif
}
static void commitPick85(int mb){
    fadePick118(mb);
    plane118=NULL;
}
static int drawMB56(int pick,int color){
    if((unsigned)pick>=18 || (unsigned)color>=4 || !acquireSelect57(0))return 0;
    static int en88=-1;
    int english=englishPick88(),nameChanged=pick!=actor57 || english!=en88;
    if(!nameChanged && color==variant57)return 1;
    const unsigned *p=mbFigures56[pick*4+color];
    if(p[1]>sizeof ui48->scene || !load48(bank57,p[0],ui48->scene,p[1]) ||
        (nameChanged && !load48(bank57,mbNames56+256*48*2*pick,layer57(mbNames56),256*48*2)))return 0;
    if(nameChanged && english)pickName88(layer57(mbNames56),32+pick);
    en88=english;
    focusX56=mbSlots56[pick][0]+4;focusY56=mbSlots56[pick][1]-4;
    pane56=0;settled57=0;
    changed57=now48()-(pick==actor57?400000u:0u);
    actor57=pick;variant57=color;
    return 1;
}
/* As in 00403C10 and 00405353, 20 independently timed rays pass through
 * the two bands and the field. A fixed seed keeps repeats deterministic. */
static void rays57(unsigned t){
    const uint16_t *ray=layer57(mbMotion56);
    int stride=width118();
    for(unsigned i=0;i<20;i++){
        unsigned seed=0x9e3779b9u*(i+1);
        seed^=seed>>16;seed*=0x85ebca6bu;seed^=seed>>13;
        int speed=10+((seed>>9)%10),vertical=i&1;
        int length=vertical?888:stride+408;
        int a=(int)((t*speed+(seed>>8))%length)-408;
        if(i&2)a=length-816-a;
        int b=(seed>>12)%(vertical?stride-32:448);
        for(int u=0;u<408;u++){
            int p=a+u;
            if(p<0 || p>=(vertical?480:stride))continue;
            uint32_t *dest=image118()+(vertical?p*stride+b:b*stride+p);
            for(int j=0;j<32;j++){
                unsigned c=ray[j*408+u];
                if(c>>12){
                    uint32_t *d=dest+(vertical?j:j*stride);
                    /* Re.ACT's crossing streaks invert on the two black
                     * bands. Accept both native and cached RGB565 reds. */
                    int line=vertical?p:b+j;
                    int dark=(line>=48 && line<160) || (line>=320 && line<432);
                    if(dark?*d==0xff000000u:(*d==0xff983c40u || *d==0xff993f46u))
                        *d=blend48(*d,dark?0xba0615:0,(c>>12)*17);
                }
            }
        }
    }
}
/* Keep the selection hints inside Re.ACT's original left window. */
static void moonDisc65(int x,int y,int style,int active,unsigned color){
    int r=active?16:13;
    for(int v=-r;v<=r;v++)for(int u=-r;u<=r;u++){
        int d=u*u+v*v;
        if(d>r*r || (!style && (u-6)*(u-6)+(v+4)*(v+4)<(r-1)*(r-1)) ||
           (style==2 && u<0))continue;
        uint32_t *p=row118(y+v)+x+u;
        *p=blend48(*p,color,d>(r-1)*(r-1)?164:256);
    }
}
static void moonLabel65(int i,int x,int y,unsigned ink){
    static const char *names[]={"CRESCENT","FULL","HALF"};
    if(!bookLabel60(25+i,x,y-9,ink))label48(x-(int)strlen(names[i])*13/2,y-15,names[i],ink);
}
#if !defined(MB_READER_TEST) || defined(EXTRA_TEST50)
static void captionCN84(int x,int y,unsigned id){
    static const unsigned char *const labels[]={caption084,caption184,caption284,caption384,caption484};
    for(unsigned j=0;j<20;j++)for(unsigned i=0;i<128;i++){
        unsigned pair=labels[id][64*j+i/2],a=i&1?pair&15:pair>>4;
        if(!a)continue;
        uint32_t *p=row118(y+j)+x+i;
        *p=blend48(*p,0xffffff,17*a);
    }
}
#endif
/* Combat IDs are crescent=0, full=1, half=2. Only the Re.ACT
 * carousel orders the choices by phase. Never renumber a replay. */
static unsigned moonWhen85;
static int moonWas85=-1,moonDir85;
static int turn85(int style,int step){return (style+3-step)%3;}
static void moonCaption85(int style,int x,unsigned a){
    const uint16_t *title[]={moon084,moon184,moon284};
    strip56(title[style],x,195,160,48,a);
}
static void moonPanel57(int selected,int color,unsigned pulse){
    if(!pane56){
        /* Re.ACT 07 SELECT gives the window a 176 px tall mask. Keep
         * its focus text and arrow art, but choose an actual AACC moon
         * style underneath instead of promising an unsupported rule set. */
        unsigned elapsed=(now48()-moonWhen85)/1000u;
        int u=elapsed<166?(166-elapsed)*(166-elapsed)*256/(166*166):0;
        int offset=moonWas85<0?-228*u/256:0;
        for(int x=0;x<256+offset;x++){
            unsigned a=x-offset<88?179:(256+offset-x)*179/168;
            box48(x,160,1,172,0,a);
            box48(x,190,1,4,0xffffff,a*256/179);
            box48(x,330,1,2,0xffffff,a*256/179);
        }
        strip56(mbMode84,16+offset,160,112,32,256);
        int dx=moonWas85<0?offset:moonDir85*u*64/256;
        if(u && moonWas85>=0)moonCaption85(moonWas85,24+dx-64*moonDir85,u);
        moonCaption85(selected,24+dx,moonWas85<0?256:256-u);
        if(offset<0)return;
        int n=pulse/125;
        for(int i=0;i<16;i++){
            paintStamp54(mbArrows84+32*i,10-n,211+i,16,1,256);
            paintStamp54(mbArrows84+32*i+16,187+n,211+i,16,1,256);
        }
#if !defined(MB_READER_TEST) || defined(EXTRA_TEST50)
        if(mb_chinese50()){
            captionCN84(26,256,0);
            captionCN84(104,256,1+selected);
            captionCN84(26,291,4);
            return;
        }
#endif
        if(!bookLabel60(45,93,253,0xd7d9e5))
            label48(29,247,"MOON STYLE",0xd7d9e5);
        moonDisc65(37,294,selected,0,0xf7faff);
        moonLabel65(selected,112,294,0xf7faff);
        (void)color;
        return;
    }
    /* The center of the Full Moon column is the screen center.
       Draw this last, separately from the palette and scrolling logo. */
    int center=width118()/2,top=(480-108)/2;
    box48(center-192,top,384,108,0x001733,238);
    box48(center-192,top,384,2,0xe5fbff,256);
    box48(center-192,top+106,384,2,0xe5fbff,256);
    label48(center-64,top+2,"MOON STYLE",0x149dca);
    label48(center-65,top+1,"MOON STYLE",0xe1feff);
    for(int i=0;i<3;i++){
        int x=center+(i-1)*128,active=i==selected;
        unsigned ink=active?0xffffff:0x9fc6eb;
        box48(x-62,top+33,124,70,active?0x1267ae:0x001125,active?171+pulse/7:190);
        if(active){
            box48(x-62,top+33,124,2,0x7cf6ff,256);
            box48(x-62,top+100,124,3,0xf44891,256);
            for(int k=0;k<6;k++){
                box48(x-7+k,top+34+k,14-2*k,1,0xff6b9f,256);
                box48(x-62+k,top+27+k,1,1,0xd5fbff,256);
                box48(x+61-k,top+27+k,1,1,0xd5fbff,256);
            }
        }
        moonDisc65(x,top+58,i,active,ink);
        moonLabel65(i,x,top+87,ink);
    }
}
static void front56(unsigned now){
    int mid=mid118(),fx=focusX56+mid;
    unsigned ms=(now-entry57)/1000;
    int pulse=ms%960;
    if(pulse>=480)pulse=959-pulse;
    if(!pane56){
        rays57((now-entry57)/16667);
        paintStamp54(mbFocus84,fx,focusY56,56,72,216+pulse/12);
    }else{
        overlayB57(now);
        {
            int active=actor57==99?25:actor57;
            for(int i=0;i<26;i++){
                if(i==active || i==22 || i==23 || (i==10 && active>=21 && active<=23) ||
                   (i==21 && (active<21 || active>23)))continue;
                const unsigned *s=verbSlots56[i];
                int off=ms/2-(s[1]==300?(s[0]-100)/4:(532-s[0])/4);
                if(off<=0)continue;
                int shift=off<80?((80-off)*(80-off))/16:0;
                int y=s[1]-shift;
                if(y>=0)paintStamp54(layer57(verbNormal56)+3840*i,s[0]+mid,y,48,80,off<80?off*3:256);
            }
            /* Ver.B marks the cell with the 1P corners only. */
            paintStamp54(layer57(verbActive56)+3840*active,fx,focusY56,48,80,256);
            paintStamp54(layer57(moon57>=0?verbCursorAlt56:verbCursor56),fx,focusY56,48,80,224+pulse/16);
            if(actor57==22){
                box48(fx+4,focusY56+51,40,26,0x390526,235);
                label48(fx+9,focusY56+48,"EX",0xffdd81);
            }
        }
        if(pane56==2)colorPanel84(pulse);
    }
    if(showRoute55 && now-routeWhen55<1200000){
        char msg[24];snprintf(msg,sizeof msg,"ROUTE %d",showRoute55);
        if(bookLabel60(29,553+2*mid,424,0xffffff))label48(593+2*mid,418,msg+6,0xffffff);
        else label48(518+2*mid,418,msg,0xffffff);
    }
    if(moon57>=0)moonPanel57(moon57,variant57,pulse);
}
static unsigned wait56(void){
    unsigned k=0;
#if !defined(MB_READER_TEST) || defined(TEST_CAST54)
    for(;;){
        unsigned frame=now48();
        if(!backdrop57(frame)){k=SCE_CTRL_CROSS;break;}
        front56(frame);show48();
        do{k=edgeUI65(frame);}while(!k && now48()-frame<16667);
        if(pane56)k=timedKeyB57(1+ticksB57(now48()-entry57),k);
        if(k)break;
    }
#else
    if(!backdrop57(now48())){plane118=NULL;return SCE_CTRL_CROSS;}
    front56(now48());show48();do{k=edge48();}while(!k);
#endif
    plane118=NULL;
    tick56(k);return k;
}
static int pickMoon57(unsigned *style){
    moon57=*style%3;moonWhen85=now48();moonWas85=-1;
    for(;;){
        unsigned k=wait56();
        if(k&back48){moon57=-1;return 0;}
        if(k&accept48){*style=moon57;moon57=-1;return 1;}
        if(k&(prev48|next48)){
            moonWas85=moon57;moonDir85=k&prev48?-1:1;moonWhen85=now48();
            moon57=turn85(moon57,pane56?-moonDir85:moonDir85);
        }
    }
}
static int chooseMoonFallback57(unsigned *style){
    int choice=*style%3;moonWas85=-1;moonWhen85=now48()-200000;
    for(;;){
        paper48(127);moonPanel57(choice,0,0);show48();
        unsigned k;do{k=edge48();}while(!k);
        if(k&back48)return 0;
        if(k&accept48){*style=choice;return 1;}
        if(k&(prev48|next48))choice=turn85(choice,k&prev48?-1:1);
    }
}
static int selectMB56(void){
    int pick=0,table=0,color=0,result=-1;
    scriptStart55=now48();showRoute55=0;colorMB56=moonMB57=0;
    releaseSelect57();
#ifndef MB_READER_TEST
    extern void mb_track52(unsigned,unsigned,unsigned,unsigned);
    /* Re.ACT selector only. The music room still plays the full master.
       Same [start,end) as seam88[0], verified by tests/loops88.py. */
    mb_track52(mbBgm56,1375594u,865424u,5);
#endif
    for(;;){
        if(!drawMB56(pick,color)){result=-2;break;}
        unsigned k=wait56();
        if(k&back48)break;
        if(k&accept48){
            if(!pickMoon57(&moonMB57))continue;
            commitPick85(1);colorMB56=color;session48.table=table;result=pick;break;
        }
        if(k&(SCE_CTRL_LTRIGGER|SCE_CTRL_RTRIGGER)){
            table=(table+(k&SCE_CTRL_LTRIGGER?3:1))%4;
            showRoute55=table+1;routeWhen55=now48();
        }else if(k&SCE_CTRL_TRIANGLE)color=(color+1)%4;
        else if(k&(prev48|next48)){
            int link=k&SCE_CTRL_UP?2:k&SCE_CTRL_DOWN?3:k&SCE_CTRL_LEFT?4:5;
            pick=mbSlots56[pick][link];
        }
    }
    releaseSelect57();mb_music_stop34();return result;
}
