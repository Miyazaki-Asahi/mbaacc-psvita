/* PC time still owns the load barrier. 159..198 can run in either
 * direction while the stage streams. Do not fade before it has finished. */
static unsigned vsA74,vsB74,vsCPU74,vsReady74;
static unsigned vs_cast74(unsigned a){
    switch(a){
        case 53:case 58:case 59:case 72:case 73:case 85:return a-50;
        case 16:return 3;
        default:return a;
    }
}
static void cast74(X86Guest *g){
    vsA74=vs_cast74(RD32(g,0x74d840));vsB74=vs_cast74(RD32(g,0x74d86c));
    vsCPU74=RD32(g,0x562a74)!=1;
    vsReady74=0;
}
static int ratio74(int a,int n){return a<=0?0:a>=n?255:255*a/n;}
static int vcount74;
/* The 17/15 display scale exposes 103.53 guest pixels on each side.
 * Extend only the canvas, never the portrait or lettering scale. */
static int marginVS117;
/* Transparent rows above each SEL sheet, with one pixel of padding. */
static int castRise88[2],titleWidth88[2];
static void position88(unsigned a,unsigned b){
    static const unsigned char pad[52]={
        37,18,0,43,33,31,49,67,113,0,0,30,0,0,31,36,
        0,50,100,0,246,64,18,92,0,254,0,0,98,90,63,67,
        44,88,98,83,[51]=53};
    /* Native NAME mask widths packed into the spare CUT slots. */
    static const unsigned short width[52]={
        448,768,384,576,960,512,768,512,704,960,832,576,960,768,960,768,
        0,768,384,0,512,0,512,576,0,640,832,960,640};
    titleWidth88[0]=a<52?width[a]:0;
    titleWidth88[1]=b<52?width[b]:0;
    castRise88[0]=a>=52?0:pad[a]<24?pad[a]:24;
    castRise88[1]=b>=52?0:pad[b]<10?pad[b]:10;
}
/* A fixed scratch batch, zero allocations and no off-screen framebuffer.
 * GXM breaks it on tint changes. Text ticks and shutter highlights share draws. */
static D9Vertex quads75[4*32];
static int qid75,qcount75;
static void finish75(void){
    if(qcount75)mb_gpu_draw(qid75,quads75,qcount75);
    qcount75=0;
}
static void send75(int id,D9Vertex *q){
    if(qcount75==32 || id!=qid75)finish75();
    qid75=id;
    memcpy(quads75+qcount75*4,q,sizeof(*q)*4);
    qcount75++;vcount74++;
}
static void region74(int x,int y,int w,int h,int s,int t,int u,int v,unsigned color){
    int left=-marginVS117,right=640+marginVS117;
    /* Full-width shutters and horizontal light beams cover the extra
       columns. Solid screen fades are already expanded by the renderer. */
    if(!u && x==0 && w==640 && h<480){x=left;w=right-left;}
    if(!(color>>24) || x>=right || y>=480 || x+w<=left || y+h<=0)return;
    int l=x<left?left:x,top=y<0?0:y,r=x+w>right?right:x+w,b=y+h>480?480:y+h;
    if(l>=r || top>=b)return;
    float x0=(s+(float)(l-x)*u/w)/640.f,x1=(s+(float)(r-x)*u/w)/640.f;
    float y0=(t+(float)(top-y)*v/h)/1536.f,y1=(t+(float)(b-y)*v/h)/1536.f;
    /* The VS bank is linearly filtered on Vita. Protect the outside
       texels of packed names, eye strips, noise phases and effects.
       Never inset a shared portrait or scrolling caption seam. */
    if(u){
        const float px=0.49f/640.f,py=0.49f/1536.f;
        int row=t&511;
        int split=t>=512 && (u==512 || u==-512);
        if(top==y && !(split && row==320))y0+=v>0?py:-py;
        if(b==y+h && !(split && row==0 && v==320))y1-=v>0?py:-py;
        if(t>=512 || t<352 || s==512 || (t==384 && u==208) || s==632){
            if(l==x && !(s==608 && u==-32))x0+=u>0?px:-px;
            if(r==x+w && !(s==576 && u==32))x1-=u>0?px:-px;
        }
    }
    D9Vertex q[4]={{l,top,0,1,color,0,x0,y0},{r,top,0,1,color,0,x1,y0},
                   {l,b,0,1,color,0,x0,y1},{r,b,0,1,color,0,x1,y1}};
    send75(u?(int)D9_TEX_MAX:-1,q);
}
static unsigned tint74(int alpha){return ((unsigned)alpha<<24)|0xffffffu;}
/* Preserve the PC loading barrier, but never run the moving lettering
 * backwards in the 159..198 loading loop. Repeated paints do not advance. */
static int scroll75(int k){
    static int prev,ticks;
    int step=k-prev;
    if(k<159 || prev<159 || step>60 || step< -60)ticks=k;
    else ticks+=step<0?-step:step;
    prev=k;
    return ticks;
}
/* 90 degree text, clipped to the stage before applying the texture UVs.
 * A rotated, negative extent is used for the reflected background words. */
static void column75(int x,int y,int w,int h,int s,int t,int u,int v,unsigned color){
    int left=-marginVS117,right=640+marginVS117;
    int l=x<left?left:x,r=x+w>right?right:x+w,a=y<0?0:y,b=y+h>480?480:y+h;
    if(!(color>>24) || r<=l || b<=a)return;
    float u0=(s+(float)(a-y)*u/h)/640.f,u1=(s+(float)(b-y)*u/h)/640.f;
    float v0=(t+(float)(r-x)*v/w)/1536.f,v1=(t+(float)(l-x)*v/w)/1536.f;
    if(t>=512){
        const float px=0.49f/640.f,py=0.49f/1536.f;
        if(a==y)u0+=u>0?px:-px;
        if(b==y+h)u1-=u>0?px:-px;
        /* Rotated eye highlights share the base strip's interior. */
        if(l==x && (u!=64 || !(t&511)))v1+=v>0?py:-py;
        if(r==x+w && (u!=64 || ((t+v)&511)==320))v0-=v>0?py:-py;
    }
    D9Vertex q[4]={{l,a,0,1,color,0,u0,v1},{r,a,0,1,color,0,u0,v0},
                   {l,b,0,1,color,0,u1,v1},{r,b,0,1,color,0,u1,v0}};
    send75(D9_TEX_MAX,q);
}
/* R76. Re.ACT uses the slanted eye artwork from SEL_x_NAME_0,
 * not crops of the large walking portraits. The stencil and lettering
 * remain independently animated while the two casts cross off screen. */
/* Re.ACT's opening prism and crossing motion track the 51 Hz
 * presentation samples. k is the script (30 Hz), fine is in 1/17ths
 * of a script frame, with the load hold pinned before the cast exit. */
static void react76(int k,int tick,int fine){
    if(marginVS117){
        /* Re.ACT's own LINETEX, below the two moving SEL sheets.
           A square crop preserves the native texture aspect. */
        int span=640+2*marginVS117;
        region74(-marginVS117,(480-span)/2,span,span,512,0,128,128,0x30405278u);
    }
    int lamp=ratio74(fine,51)*ratio74(306-fine,153)/255;
    if(lamp){
        int r=125+ratio74(fine,306)*15/255;
        region74(320-r,240-r,r*2,r*2,0,0,128,128,tint74(lamp*2/3));
        int width=ratio74(fine,4*17)*(320+marginVS117)/255;
        int half=ratio74(11*17-fine,9*17)*6/255;
        region74(320-width,239-half,2*width,2+2*half,0,0,0,0,tint74(lamp));

    }
    int open=ratio74(fine-15*17,6*17),reveal=ratio74(fine-31*17,18*17);
    int eyes=open*ratio74(44*17-fine,12*17)/255;
    /* The first 120 camera frames are stationary. The faces
       cross at constant velocity (about 84 px per 30 Hz frame). */
    int transition=fine>119*17+9?fine-119*17-9:0;
    int alpha=open*ratio74(128*17-fine,3*17)/255;
    int name=ratio74(k-14,6)*ratio74(108-k,6)/255;
    /* The slanted VSSCREEN backing stays behind both portraits
       after the eyes dissolve, then exits with the name plates. */
    int strip=ratio74(fine-23*17,14*17)*ratio74(108*17-fine,6*17)/255;
    if(strip){
        int dx=ratio74(fine-102*17,6*17)*304/255;
        /* The eye cut dissolves to LINETEX. The native diagonal
           matte is already in the atlas, below the two casts. */
        int phase=(fine/10)&3;
        region74(-48-marginVS117+dx,320,320,96,512,128+96*phase,128,96,tint74(strip));
        region74(384+marginVS117-dx,64,320,96,512,128+96*(phase^2),128,96,tint74(strip));
    }
    for(int side=0;side<2;side++){
        int t=512+512*side,m=side?-1:1;
        /* Art is edge-cut at both shoulders. Move both opaque passes
           and their ghosts from the same side, including the cross. */
        int x=(side?228:-100)-m*(marginVS117+(255-open)/2);
        int rise=castRise88[side];
        int strength=(255-reveal)*open/255;
        if(strength){
            int ghost=ratio74(24*17-fine,6*17);
            region74(x-m*55,-rise,512,480+rise,side?640:512,t+320,m*128,160,
                     (unsigned)(strength*ghost/510)<<24|0xa8565b);
            region74(x,-rise,512,480+rise,side?640:512,t+320,m*128,160,
                     (unsigned)strength<<24|0xc3445d);
        }
        int moving=transition*5+transition*marginVS117/68;
        if(transition && alpha){
            for(int j=2;j>0;j--){
                int trail=moving>j*38?moving-j*38:0;
                region74(x+m*trail,-rise,512,480+rise,side?512:0,t,512*m,480,
                         ((unsigned)(alpha/(j+1))<<24)|0xd0bdc0);
            }
        }
        /* Keep faces at native scale. Extend only the lower garment
           to reach the bottom when the cast rises. */
        unsigned lit=transition ? ((unsigned)(alpha*2/3)<<24)|0xffb4aa : tint74(reveal*alpha/255);
        region74(x+m*moving,-rise,512,320,side?512:0,t,512*m,320,lit);
        region74(x+m*moving,320-rise,512,160+rise,side?512:0,t+320,512*m,160,lit);
    }
    for(int side=0;side<2;side++){
        int t=512+side*512,m=side?-1:1;
        int x=(side?384:-48)-m*(marginVS117+(255-open)/2),y=side?64:320;
        if(eyes){
            /* Native left and right SEL_NAME strips have different
               diagonal masks. The light crosses the eyes inwards. */
            int axis=(fine-16*17)*14/17;
            int hot=side?320-axis:axis;
            int uv=512+64*side;
            column75(x,y,320,96,uv,t,64,320,((unsigned)eyes<<24)|0x464149);
            for(int j=-3;j<=3;j++){
                int l=hot+j*22-11,r=l+22;
                if(l<0)l=0;
                if(r>320)r=320;
                if(l<r)column75(x+l,y,r-l,96,uv,t+l,64,r-l,tint74(eyes*(12-j*j)/13));
            }
        }
        int slide=ratio74(fine-102*17,6*17);
        int drift=m*(slide*slide*620/65025-(255-open)*140/255);
        int nx=(side?320:0)-m*marginVS117+drift,ny=side?30:411;
        if(drift){
            region74(nx-drift/2,ny,320,32,0,t+480,320,32,tint74(name/3));
            region74(nx-drift/4,ny,320,32,0,t+480,320,32,tint74(name/2));
        }
        region74(nx+1,ny+2,320,32,0,t+480,320,32,(unsigned)name<<24);
        region74(nx,ny,320,32,0,t+480,320,32,tint74(name));
    }
    int ink=ratio74(k-29,7)*ratio74(98-k,9)/255;
    int edge=ratio74(k-89,9),d=(255-ink)*48/255;
    region74(64-d,173-d/3-edge/3,512+2*d,60+d/3,0,224,512,60,tint74(ink));
    ink=ratio74(k-42,11)*ratio74(107-k,9)/255;
    d=(255-ink)*48/255;
    region74(64-d,259+ratio74(k-98,9)/3,512+2*d,68+d/3,0,284,512,68,tint74(ink));
    /* The three atlas rows form one travelling line, including the
       word split across 511/512. Mirror the same source spans below it.
       The opening sweep settles at the left edge, then travels at
       reading speed while the cast and shadows resolve independently. */
    int alive=ratio74(k,15)*ratio74(149-k,15)/255;
    if(alive){
        int sweep=255-ratio74(fine,15*17);
        int origin=(562+2*marginVS117)*sweep*sweep/65025;
        if(fine>=15*17)origin=-(fine-15*17)*11/34;
        /* The two caption rows must never part during a load hold. */
        int shift=(tick-k)%96;
        origin-=marginVS117+(shift<48?shift:96-shift);
        for(int row=0;row<3;row++){
            int w=row<2?512:197;
            int x=origin+512*row,v=352+32*row;
            region74(x,217,w,32,0,v,w,32,((unsigned)alive<<24)|0xeee2d5);
            region74(x,240,w,32,0,v+32,w,-32,((unsigned)(alive/2)<<24)|0xded5cb);
        }
    }
    if(k<14)region74(0,0,640,480,0,0,0,0,tint74(ratio74(14*17-fine,14*17)));
}
/* MBAC. VSD_BG21 and its own rings precede the two CUT_ portraits.
 * Fade them into VSD_BG00, then expose CUT_FACE via the white shutters.
 * Stage load holds the already-open move panels and only scrolls the text. */
static void ac_back76(int k,int tick){
    if(k<32){
        /* The Ver.B smile already extends beyond the window on
           its first frame. Preserve the native 4:3 zoom centre. */
        int grow=(marginVS117?104:100)+k*8;
        region74(-grow,-grow*3/4,640+grow*2,480+grow*3/2,256,0,384,256,
                  tint74(ratio74(32-k,13)));
    }
    if(k<50){
        static const short ring[5][3]={{87,375,2},{565,46,6},{81,6,10},{306,456,9},{474,237,17}};
        for(int i=0;i<5;i++){
            int n=k-ring[i][2];
            if(n<1 || n>31)continue;
            int a=ratio74(n,7)*ratio74(31-n,11)/255;
            a=a*ratio74((i==4?36:32)-k,5)/255;
            for(int j=0;j<2;j++){
                int radius=58+n*(i==2?14:10)-j*13;
                region74(ring[i][0]-radius,ring[i][1]-radius,2*radius,2*radius,448,256,128,128,
                         ((unsigned)a<<24)|0xff2225);
            }
        }
    }
    int show=ratio74(k-44,16);
    /* Carry VSD_BG00 under the aperture between the two backdrops. */
    if(marginVS117 && k>=19 && show<255){
        int a=ratio74(k-19,13)*(255-show)/255;
        region74(-marginVS117,0,640+2*marginVS117,480,632,256,8,128,tint74(a/5));
    }
    if(!show)return;
    /* Wrap the PC gradient without a light-to-dark jump. */
    /* 16257878: the dark trough moves down the canvas, by
       1.5 texture rows per 30 Hz frame from phase 53. */
    int phase=(53-tick*15/17)&127;
    int s=phase,h=480-s*480/128;
    region74(-marginVS117,0,640+2*marginVS117,h,632,256+s,8,128-s,tint74(show*9/10));
    if(s)region74(-marginVS117,h,640+2*marginVS117,480-h,632,256,8,s,tint74(show*9/10));
    for(int j=0;j<6;j++){
        int x=-(tick*(1+j%2)*10/17+j*311)%1024;
        if(x> -marginVS117)x-=1024;
        int y=j*81+(j&1?7:2),flip=j&1;
        for(int m=0;m<2;m++)region74(x+1024*m,y,1024,24,flip?640:0,416+j%4*18+(flip?18:0),
                                      flip?-640:640,flip?-18:18,(unsigned)(show*7/10)<<24|0xc13636);
    }
    for(int j=0;j<5;j++){
        int y=-(tick*(1+j%2)*10/17+j*200)%900;
        for(int m=0;m<2;m++)column75(20+133*j+(j-2)*marginVS117/2,y+m*900,24,900,j&1?640:0,416+18*(j%4),
                                        j&1?-640:640,18,(unsigned)(show*5/9)<<24|0xc03034);
    }
}
/* EF02 and EF03 share the final eight columns with VSD_BG00.
   Reflect each intact left half so the disc and the flash stay round
   and no vertical seam from the gradient can cross a portrait. */
static void disc88(int x,int y,int rx,int ry,int row,unsigned ink){
    if(rx<=0 || ry<=0)return;
    region74(x-rx,y-ry,rx,ry*2,576,row,32,64,ink);
    region74(x,y-ry,rx,ry*2,608,row,-32,64,ink);
}
/* Read SEL at one texel per canvas pixel. Strip A contains rows
   [0,264), strip B [216,480). Both include the same 48 centre rows.
   A feather always fits in one strip. Only a flat span needs a split. */
static void selBand90(int side,int y,int b,int a,int end){
    if(b<=0 || y>=480 || b<=y || (!a && !end))return;
    if(y<0){a+=(end-a)*(-y)/(b-y);y=0;}
    if(b>480){end=a+(end-a)*(480-y)/(b-y);b=480;}
    int second=y>=216;
    if(!second && b>264){
        selBand90(side,y,240,a,a);
        selBand90(side,240,b,a,a);
        return;
    }
    int t=512+512*side+240-(second?216:0);
    int x=side?388+marginVS117:128-marginVS117,s=second?513:385;
    float u=(s+(side?124:0))/640.f,v=(s+(side?0:124))/640.f;
    /* A ramp may start on B's first row (216) or end directly
       after A's final row (264). Guard those endpoints as well as
       0 and 480; the 240 split itself has 24 intact texels either side. */
    float top=(t+y+(y==(second?216:0)?0.49f:0.f))/1536.f;
    float bottom=(t+b-(b==(second?480:264)?0.49f:0.f))/1536.f;
    unsigned ca=tint74(a),cb=tint74(end);
    D9Vertex q[4]={{x,y,0,1,ca,0,u,top},{x+124,y,0,1,ca,0,v,top},
                   {x,b,0,1,cb,0,u,bottom},{x+124,b,0,1,cb,0,v,bottom}};
    send75(D9_TEX_MAX,q);
}
static void selSweep90(int side,int light,int strength,int dark){
    int dim=strength*dark/895;
    if(dim){
        /* The dim backing only extends to the side of the aperture. */
        for(int i=0;i<4;i++){
            int x=side?512+marginVS117:-marginVS117,y=i*120;
            int t=512+512*side+504,s=385+i*64;
            float u=(s+(side?62:0))/640.f,v=(s+(side?0:62))/640.f;
            float top=(t+0.5f)/1536.f,bottom=(t+7.5f)/1536.f;
            unsigned c=tint74(dim);
            D9Vertex q[4]={{x,y,0,1,c,0,u,top},{x+128,y,0,1,c,0,v,top},
                           {x,y+120,0,1,c,0,u,bottom},{x+128,y+120,0,1,c,0,v,bottom}};
            send75(D9_TEX_MAX,q);
        }
        selBand90(side,0,480,dim,dim);
    }
    /* Same sweep centre, peak opacity and duration as R89. Smooth
       the two 48 px edges via the VS-only GXM texture gradient. */
    int peak=strength*247/255;
    selBand90(side,light-126,light-78,0,peak);
    selBand90(side,light-78,light+78,peak,peak);
    selBand90(side,light+78,light+126,peak,0);
}
static void cadenza76(int k,int tick,int fine,int travel86){
    ac_back76(k,travel86);
    /* The SELs cross in 512 px sheets. Their colours then appear
       through opposing vertical sweeps, fixed at x=-100 and x=228.
       Tracking the pupils in 16257878 (16.20 .. 16.53) shows that
       it is the illuminated window, not the faces, that travels. */
    if(k>=35 && k<71){
        int a=ratio74(fine-35*17,4*17)*ratio74(71*17-fine,6*17)/255;
        int shift=fine-53*17+12;
        int dark=ratio74(47*17-fine,10*17);
        for(int j=0;j<2;j++)selSweep90(j,(240+(j?shift:-shift))&~1,a,dark);
    }
    if(k<69){
        for(int side=0;side<2;side++){
            int src=512+side*512+240;
            int h=titleWidth88[side];
            if(h){
                /* The two NAME masks are separate from CUT_NAME.
                   At 15.70 s their centres are y=124 and y=364.
                   Both scroll 18 pixels per 30 Hz reference frame. */
                int y=(side?956:-468)+(side?-1:1)*(18*fine/17)-h/2;
                int a=ratio74(k-20,4)*ratio74(67-k,10)/255;
                int edge=a*ratio74(36-k,10)/255;
                /* The side letters recede as the central portraits appear. */
                a=a*(255-ratio74(k-39,11)*70/255)/255;
                for(int j=3;j>0 && edge;j--)
                    column75(side?512+marginVS117:-marginVS117,y+(side?18:-18)*j,128,h,side?192:384,
                             src+32+(side?32:0),side?192:-192,side?-32:32,tint74(edge));
                column75(side?512+marginVS117:-marginVS117,y,128,h,side?0:384,src+160+(side?112:0),
                         side?384:-384,side?-112:112,tint74(a));
                continue;
            }
            for(int j=3;j>=0;j--){
                int dy=fine-17*(j+25);
                int top=(side?688-dy:dy-24)-960;
                unsigned a=ratio74(k-20,5)*ratio74(67-k,10)/255;
                unsigned c=j?((a/3)<<24)|0xf05f44:tint74(a);
                column75(side?510+marginVS117-j*4:-10-marginVS117+j*4,top,140,1920,side?0:384,side?src+32:src,side?384:-384,side?-32:32,c);
            }
        }
        /* Akiha and Len approach from opposite edges as pale
           silhouettes before crossing and resolving in full colour.
           The mask passes over the side letters and behind the disc. */
        if(k>=30 && k<40){
            int opacity=ratio74(fine-30*17,2*17)*ratio74(39*17-fine,4*17)/255;
            int distance=(fine-36*17)*85/17;
            for(int j=0;j<2;j++){
                int x=64+(j?distance:-distance);
                region74(x,0,512,512,j?384:192,512+j*512+304,j?-192:192,96,
                         ((unsigned)(opacity*3/5)<<24)|0xffede2);
            }
        }
        /* The flash first widens as an ellipse, then becomes the disc
           behind VS. The horizontal beam collapses independently. */
        if(k>=29 && k<38){
            int glow=ratio74(fine-29*17,2*17)*ratio74(38*17-fine,5*17)/255;
            int h=50+ratio74(35*17-fine,5*17)*148/255;
            disc88(320,240,480,h,320,((unsigned)glow<<24)|0xffefd5);
            disc88(320,240,350,h,320,tint74(glow));
        }
        int light=ratio74(fine-30*17,2*17)*ratio74(50*17-fine,13*17)/255;
        int r=ratio74(fine-30*17,58)*224/255;
        if(r && light){
            disc88(320,240,r,r,256,((unsigned)light<<24)|0xffebde);
            if(k<36)disc88(320,240,r*2,r*2,320,tint74(light*ratio74(36-k,6)/255));

        }
        int vs=ratio74(fine-30*17,3*17)*ratio74(62-k,12)/255;
        region74(226,177,192,128,256,256,192,128,(unsigned)(vs*ratio74(fine-33*17,2*17)/1300)<<24);
        region74(224,176,192,128,256,256,192,128,tint74(vs));
        if(k>=30 && k<42){
            int beam=ratio74(42*17-fine,3*17);
            int width=ratio74(40*17-fine,7*17);
            int thick=width*width*18/65025;
            int haze=beam*width/255;
            region74(0,232-thick,640,16+2*thick,0,0,0,0,((unsigned)(haze/6)<<24)|0xffefe0);
            region74(0,236-thick,640,8+2*thick,0,0,0,0,((unsigned)(haze/3)<<24)|0xffefe0);
            region74(0,239-thick,640,2+2*thick,0,0,0,0,((unsigned)beam<<24)|0xfff9ef);
        }
    }
    if(k<42)return;
    int label=ratio74(k-44,6)*ratio74(160-k,10)/255;
    int open=ratio74(fine-71*17,8*17),leave=ratio74(fine-138*17,7*17);
    int height=(128*open*(255-leave)+32512)/65025;
    int show=ratio74(k-70,5)*ratio74(145-k,7)/255;
    for(int side=0;side<2;side++){
        int y=side?320:32,t=512+side*512,m=side?-1:1;
        /* Upper art enters from the right, lower from the left. The
           shot at 17.0 s shows their leading edges in opposite slots. */
        int top=side?y+128-height:y;
        int dx=(255-open)*(255-open)*670/65025-leave*510/255;
        if(height && show){
            region74(0,top,640,height,0,0,0,0,(unsigned)(show*9/10)<<24);
            region74((side?128:-134)+m*(dx-marginVS117),top,640,height,side?640:0,t+118-height/2,
                       m*640,height,tint74(show));
            int command=(255-open)*64/255+leave*112/255;
            /* The command list occupies the inner 96 px. Keep
               the outer 32 px clear for the player ribbon and name. */
            int ch=(height*3+2)/4;
            region74((side?16:376)+m*(command+marginVS117),side?top:top+height-ch,224,ch,
                       0,t+336-height/2,192,height,tint74(show));
        }
        /* 1P begins below 2P. Cross both ribbons and move the light
         * towards the two outer corners before opening the cutouts. */
        int sideOffset=ratio74(fine-46*17,14*17);
        int ty=(side?34:452)-m*(418*sideOffset/255);
        int start=(travel86*10/17)%104;
        int first=side?start-208:-start;
        if(first> -marginVS117)first-=208;
        for(int p=first;p<640+marginVS117;p+=208)
            region74(p,ty,208,28,208*(side && vsCPU74?2:side),384,208,32,tint74(label));
        int name=ratio74(k-70,7)*ratio74(153-k,7)/255;
        int nx=(side?-24:294)+m*(255-name+marginVS117),ny=side?424:13;
        region74(nx+1,ny+1,384,32,0,t+240,384,32,(unsigned)name<<24);
        region74(nx,ny,384,32,0,t+240,384,32,tint74(name));
        if(k>=53 && k<75){
            int flare=ratio74(k-53,3)*ratio74(68-k,5)/255;
            int light=(fine-54*17)*60/17;
            light+=light*marginVS117/320-marginVS117;
            if(!side)light=640-light;
            int line=side?384:96;
            int end=marginVS117+(side?light:640-light);
            if(end>640+marginVS117*2)end=640+marginVS117*2;
            if(end>0)region74(side?-marginVS117:640+marginVS117-end,line,end,2,0,0,0,0,tint74(flare));
            disc88(light,line,105,105,320,tint74(flare));
        }
    }
    if(k>=66 && k<144){
        /* The highlight advances across ACTLOGO00..02, it never holds
           on the blown-out 'Act' frame at the end of the first sheet.
           Use the monotonic clock even when the loader reverses. */
        int cell=tick<69?0:tick<73?1:tick<82?2:tick<87?3:tick<93?4:
                 tick<104?5:tick<115?6:tick<120?7:tick<130?6:tick<140?7:0;
        int a=ratio74(fine-66*17,6*17)*ratio74(144*17-fine,4*17)/255;
        int h=cell==7?64:60;
        region74(160,242-h/2,320,h,0,cell*48,256,48,tint74(a));
    }
}
static void vs_layout74(unsigned theme,int k){
#if defined(__vita__) && defined(__arm__)
    extern int mb_present_wide117(void);
    marginVS117=mb_present_wide117()?104:0;
#else
    marginVS117=0;
#endif
    vcount74=0;battle_blend(0);
    int tick=scroll75(k);
    /* Guest VS is 9.5 s long. The classic cuts are about 5.6 s.
     * dispatch_all applies the same scale to its presentation clock. */
    int elapsed=k*10/17;
    int fine=k*10;
    if(theme==1){
        /* Only pause the cast when the loader actually reverses its
           time. The old unconditional 159..198 plateau held every
           Re.ACT montage still for an extra 0.76 seconds. */
        static int last;
        if(k>=159 && k<=198 && last>k && last<=198)k=last;
        last=k;
        react76(k*10/17,tick*10/17,k*10);
    }else cadenza76(elapsed,tick*10/17,fine,tick);
    int fade=ratio74(k-(theme==2?266:253),theme==2?10:23);
    if(fade)region74(0,0,640,480,0,0,0,0,(unsigned)fade<<24);
    finish75();
}
int mb_classic_ready117(void){return vsReady74 && skinMode73;}
static int vs_present74(X86Guest *g,int pic){
    extern int mb_gpu_scene74(unsigned,unsigned,unsigned);
    if(!skinMode73 || pic<0)return 0;
    /* The board can clear the guest character IDs while finishing the
       loader. Pin both choices from the first successful VS submission. */
    if(!vsReady74 || picture41<0 || pic<=2)cast74(g);
    mb_gpu_prepare();
    if(!mb_gpu_scene74(skinMode73,vsA74,vsB74))return 0;
    position88(vsA74,vsB74);
    vsReady74=1;picture41=pic;
    mb_gpu_begin(0xff000000u);
    vs_layout74(skinMode73,pic);
    mb_gpu_end(d9_frame_count+1,vcount74);
    return 1;
}
