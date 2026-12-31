/* The two legacy WIN and ROUND atlases are built from the user's
 * original PC colour/mask pairs. All quads use the regular Vita
 * compositor and the guest's existing layer queues. */
extern int mb_system73(void);
extern unsigned mb_arc_demo74(unsigned *,unsigned *,unsigned *,unsigned *);
extern void mb_arc_ready74(void);
static UiSheet title74;
static unsigned titleMode74,attempt74,suppressed74;
static void releaseTitle74(void){
    tex_bind(&title74.tex,0);
    title74.h=0;
    titleMode74=attempt74=suppressed74=0;
}
static unsigned sheet74(X86Guest *g,unsigned mode){
    if(!mode || mode>3)return 0;
    if(titleMode74==mode && title74.h && tex_find(title74.tex))return title74.h;
    if(titleMode74==mode && (unsigned)d9_frame_count-attempt74<30)return 0;
    releaseTitle74();
    titleMode74=mode;attempt74=(unsigned)d9_frame_count;
    FILE *f=fopen("app0:/win74.bin","rb");
    if(!f)return 0;
    unsigned char sig[8],*buf=NULL,*rgba=NULL;
    int w=0,h=0,block=0;
    unsigned n=0;
    if(fread(sig,1,8,f)==8 && !memcmp(sig,"MBWIN074",8)){
        for(unsigned k=1;k<=mode;k++){
            if(fread(&n,4,1,f)!=1 || n<64 || n>300000)break;
            if(k==mode){
                buf=malloc(n);
                if(buf && fread(buf,1,n,f)!=n){free(buf);buf=NULL;}
            }else if(fseek(f,n,SEEK_CUR))break;
        }
    }
    fclose(f);
    if(!buf)return 0;
    unsigned width=mode==2?1024:512,height=mode==3?256:512;
    int ok=!memcmp(buf,"\211PNG\r\n\032\n",8) && !buf[16] && !buf[17] && !buf[20] && !buf[21] &&
        buf[18]*256u+buf[19]==width && buf[22]*256u+buf[23]==height &&
        portrait_png52(buf,n,&rgba,&w,&h,&block);
    free(buf);
    if(!ok || w!=(int)width || h!=(int)height || !winner_visible47(rgba,w,h)){
        portrait_free52(rgba,block);return 0;
    }
    unsigned id=d9_tex_create(g,w,h);
    d9_tex *t=id?tex_find(id):NULL;
    if(!t){portrait_free52(rgba,block);return 0;}
    unsigned proxy=winner_proxy47(g,&title74,t);
    if(!proxy){tex_release(t);portrait_free52(rgba,block);return 0;}
    for(unsigned i=0;i<width*height*4;i+=4){
        unsigned char tmp=rgba[i+2];rgba[i+2]=rgba[i];rgba[i]=tmp;
    }
    map_native46[t-g_tex]=rgba;portrait_blocks52[t-g_tex]=block;
    detail_mark64(t->va,2);mb_gpu_dirty(t-g_tex);
    title74.tex=id;title74.h=proxy;
    return proxy;
}
static void stamp74(X86Guest *g,unsigned handle,int x,int y,int w,int h,int sx,int sy,int sw,int sh,unsigned tint,unsigned layer){
    extern void f_00415580(X86Guest *);
    X86Guest prev=*g;
    unsigned ip=g_x86_insn,fn=g_x86_cur,p=g->r[4]-52;
    unsigned call[13]={ip+5,0,handle,x,y,h,sx,sy,sw,sh,tint,0,layer};
    void *dst=mb_span(g,p,sizeof call);
    if(!dst || !(tint>>24) || w<=0 || h<=0)return;
    memcpy(dst,call,sizeof call);g->r[4]=p;g->r[2]=w;
    if(!mb_hud53(g))f_00415580(g);
    *g=prev;g_x86_cur=fn;g_x86_insn=ip;
}
static void solid74(X86Guest *g,int x,int y,int w,int h,unsigned color,unsigned layer){
    stamp74(g,0,x,y,w,h,0,0,0,0,color,layer);
}
/* The classic result art is queued directly, with independent
 * handle lifetimes from the PC score atlas. Anchor each group at
 * submission, leaving text advances and all gameplay values intact. */
static inline int resultEdge118(void){
#if (defined(__vita__) && defined(__arm__)) || defined(TEST_CLASSIC118)
    extern int mb_present_wide117(void);
    return mb_present_wide117()?104:0;
#else
    return 0;
#endif
}
static void legacyWinner74(X86Guest *g,unsigned art,unsigned side,unsigned actor,unsigned mode,unsigned cpu,unsigned timer,unsigned portrait,unsigned shadow){
    unsigned age=RD32(g,0x774bac);
    if(age>3600)age=3600;
    unsigned full=0xffffffffu,fade=age>=16?full:((age*255/16)<<24)|0xffffffu;
    int dx=(age>=18?0:(int)(18-age)*(int)(18-age)/2);
    int edge=resultEdge118(),cx=mode==1?-edge:64;
    solid74(g,0,0,640,480,mode==1?0x5c000517u:0x3908010bu,0x232);
    if(mode==2){
        /* WIN_F00/01/02. The second ribbon distinguishes player II
           from CPU. Opposite scroll directions, native 640x480 space. */
        int left=age%384,right=age%448;
        for(int y=left-384;y<480;y+=384)
            stamp74(g,art,0,y,88,384,512,0,64,384,0x908991ff,0x233);
        if(cpu){
            for(int y=-(int)(age%288);y<480;y+=288)
                stamp74(g,art,552,y,88,288,656,192,80,288,0x908991ff,0x233);
        }else{
            int src=side?736:576;
            for(int y=-right;y<480;y+=448){
                stamp74(g,art,552,y,88,320,src,0,80,480,0x908991ff,0x233);
                stamp74(g,art,552,y+320,88,128,src+80,0,80,192,0x908991ff,0x233);
            }
        }
    }
    if(shadow && dx)stamp74(g,shadow,(int)cx+dx,-32,512,512,0,0,512,512,0x90ffffff,0x235);
    stamp74(g,portrait,(int)cx-dx,-32,512,512,0,0,512,512,fade,0x236);
    if(mode==1){
        unsigned name=actor==19 || actor==24?23:actor==21?20:actor-(actor>21);
        solid74(g,300,32,340,3,0xdce7efff,0x238);
        solid74(g,0,462,640,4,0xc5e7efff,0x238);
        stamp74(g,art,374,0,128,32,384,224,128,32,fade,0x239);
        stamp74(g,art,448,32,192,32,192*(name/16),32*(name%16),192,32,fade,0x239);
        if(!timer)stamp74(g,art,45-edge,290,550+2*edge,170,432,256,80,160,fade,0x23a);
    }else{
        stamp74(g,art,40-edge,303,560+2*edge,152,896,0,128,160,fade,0x23a);
    }

    if(!timer)return;
    if(mode==1){
        /* Re.ACT removes the message before drawing the countdown. */
        unsigned digit=(timer-1)/100;
        solid74(g,0,0,640,480,0x37020012,0x30a);
        stamp74(g,art,185,216,232,48,192,384,232,48,full,0x30b);
        stamp74(g,art,421,216,32,48,192+digit*32,432,32,48,full,0x30b);
    }else{
        int x=24;
        unsigned q=timer-1;
        for(unsigned i=0;i<9;i++,x+=46)
            stamp74(g,art,x,184,48,112,64*(i%8),112*(i/8),64,112,full,0x30b);
        for(unsigned i=0;i<2;i++,x+=52){
            unsigned cell=(i?q/100%10:q/1000)+1;
            stamp74(g,art,x,184,52,112,64*(cell%8),112+112*(cell/8),64,112,full,0x30b);
        }
        stamp74(g,art,x,257,16,32,208,304,32,32,full,0x30b);
        stamp74(g,art,x+16,232,28,64,32*(q/10%10),336,32,64,full,0x30b);
        stamp74(g,art,x+44,232,28,64,32*(q%10),336,32,64,full,0x30b);
    }
}
static int drawClassic74(X86Guest *g,const unsigned active[2]){
    unsigned actor,side,cpu,timer;
    suppressed74=0;
    unsigned mode=mb_arc_demo74(&actor,&side,&cpu,&timer);
    if(!mode || !active[0] || side!=RD8(g,0x55d200))return 0;
    unsigned layer=sheet74(g,mode);
    if(!layer)return 0;
    WR8(g,0x564b02,1);WR8(g,0x56447f,2);
    legacyWinner74(g,layer,side,actor,mode,cpu,timer,active[0],active[1]);
    WR8(g,0x56447f,1);
    mb_arc_ready74();
    extern void mb_arc_cue75(X86Guest *);
    mb_arc_cue75(g);
    suppressed74=timer && mode==1;
    g->r[0]=1;g->r[4]+=4;
    return 1;
}
/* 4831E0 is callee-cleanup (ret 4). Only skip when the Re.ACT
 * countdown has actually replaced this side's caption. */
int mb_classic_text74(X86Guest *g){
    if(!suppressed74 || !title74.h || RD32(g,0x55d1d0)!=5)return 0;
    g->r[0]=1;g->r[4]+=8;
    return 1;
}
static void drawResultMB74(X86Guest *g,unsigned atlas,unsigned result,unsigned tint){
    /* On a loss Re.ACT stays on the victorious CPU's field animation
       until WinnerDemo. It has no Act Cadenza YOU LOSE banner. */
    if(result==0x110)return;
    int edge=resultEdge118();
    solid74(g,400+edge,298,240,142,((tint>>25)<<24)|0x060610u,0x322);
    static const unsigned values[3]={0x74e87c,0x74e884,0x74e88c};
    for(unsigned i=0;i<3;i++){
        int y=320+32*i;
        stamp74(g,atlas,409+edge,y,106,20,384,76+32*i,106,20,tint,0x323);
        unsigned score=RD32(g,values[i]);
        int x=618+edge;
        do{
            unsigned d=score%10;
            stamp74(g,atlas,x,y,13,20,384+16*(d%8),172+32*(d/8),16,20,tint,0x323);
            x-=13;score/=10;
        }while(score && x>502+edge);
    }
    solid74(g,412+edge,380,216,1,tint,0x323);
}
/* The 4B0E10 result routine also raises sound events and advances
 * the game state. Swap only its 415580 display calls. Keep the map,
 * character effects, round timing and all scoring calculations live. */
int mb_score74(X86Guest *g){
    static unsigned drawn,valid;
    if(RD32(g,0x55d1d0)!=1 || !mb_span(g,g->r[4],52) || RD32(g,g->r[4]+4))return 0;
    unsigned result=RD32(g,0x74e874);
    if(result!=1 && result!=0x10 && result!=0x110)return 0;
    unsigned mode=mb_system73();
    if(mode!=1 && mode!=2)return 0;
    unsigned atlas=sheet74(g,mode==1?1:3);
    if(!atlas)return 0;
    unsigned frame=(unsigned)d9_frame_count;
    if(!valid || drawn!=frame){
        unsigned state=RD8(g,0x56447f),blend=RD8(g,0x564b02);
        WR8(g,0x56447f,2);WR8(g,0x564b02,1);
        float t;unsigned raw=RD32(g,0x74ea30);
        memcpy(&t,&raw,4);
        unsigned alpha=t>0 && t<0.18f?(unsigned)(t*1416.f):255;
        unsigned tint=(alpha<<24)|0xffffff;
        if(mode==2){
            int lose=result==0x110;
            stamp74(g,atlas,16-resultEdge118(),124,lose?312:256,80,0,lose?0:80,lose?312:256,80,tint,0x323);
        }else{
            drawResultMB74(g,atlas,result,tint);
        }
        WR8(g,0x56447f,state);WR8(g,0x564b02,blend);
        drawn=frame;valid=1;
    }
    g->r[0]=1;g->r[4]+=4;
    return 1;
}

