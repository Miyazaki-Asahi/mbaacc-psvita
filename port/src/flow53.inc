/* PC chapter IDs and row ordering, not a second progression table.
   Draw edges from the active script. Keep game-over branches attached
   to their own fights, including both 08A rematches. */
#include "flowdata53.inc"
#ifdef MB_READER_TEST
#define FLOW53_FILE "build/flow53.bin"
#else
#define FLOW53_FILE "app0:/flow53.bin"
#endif
/* FL53 stores two 4-bit pixels per byte. Swap the two button glyph
   columns once in the loaded page, leaving the file and captions intact.
   Each language has its own spacing (first X, second X, width in pixels). */
static void swapFlow120(unsigned char *data,unsigned size){
    static const unsigned keys[]={mask53_keys,mask53_choose,mask53_over,mask53_open};
    static const unsigned short spans[3][4][3]={
        {{214,290,16},{0,72,16},{148,224,18},{0,74,18}},
        {{238,304,18},{2,74,16},{150,222,16},{2,76,16}},
        {{218,296,14},{0,64,12},{164,224,14},{4,64,14}}
    };
    unsigned lang=ui48->bookEnd60?ui48->bookLanguage60:1;
    if(lang>2)return;
    for(unsigned i=0;i<4;i++){
        Mask53 m=masks53[keys[i]];
        const unsigned short *s=spans[lang][i];
        if(s[1]+s[2]>m.width || m.off+m.height*m.width/2>size)continue;
        unsigned char *p=data+m.off;
        for(unsigned y=0;y<m.height;y++,p+=m.width/2){
            for(unsigned j=0;j<s[2]/2;j++){
                unsigned char t=p[s[0]/2+j];
                p[s[0]/2+j]=p[s[1]/2+j];
                p[s[1]/2+j]=t;
            }
        }
    }
}
static void flowButtons109(void){swapFlow120((unsigned char*)ui48->scene,bank53bytes);}
static int openFlow53(void){
    if(ui48->bg==~1u)return 1;
    FILE *f=ui48->bookEnd60?ui48->book:fopen(FLOW53_FILE,"rb");
    int ok=load48(f,ui48->bookEnd60,ui48->scene,bank53bytes) && !memcmp(ui48->scene,"FL53",4);
    if(f && f!=ui48->book)fclose(f);
    if(ok && crossReader109())flowButtons109();
    ui48->bg=ok?~1u:~0u;return ok;
}
static void stampFlow120(const unsigned char *data,unsigned k,int x,int y,unsigned ink){
    if(k>=sizeof masks53/sizeof *masks53)return;
    Mask53 m=masks53[k];
    if(x<0)x=-x-m.width/2;
    if(x<0 || x+m.width>width118() || y<0 || y+m.height>480)return;
    const unsigned char *p=data+m.off;
    if(m.off+m.width*m.height/2>bank53bytes)return;
    for(int j=0;j<m.height;j++){
        unsigned *q=row118(y+j)+x;
        for(unsigned i=0;i<m.width;i+=2){
            unsigned a=*p++;
            if(a&240)q[i]=blend48(q[i],ink,(a>>4)*17);
            if(a&15)q[i+1]=blend48(q[i+1],ink,(a&15)*17);
        }
    }
}
static void stamp53(unsigned k,int x,int y,unsigned ink){
    stampFlow120((const unsigned char*)ui48->scene,k,x,y,ink);
}
static const unsigned char done53[]={21,23,26,28,30,32,34,36};
static int read53(unsigned ch){return ch<59 && !!(visited52&(1ULL<<ch));}
/* CONTINUE owns the saved checkpoint. An unlocked route on the chart
 * tells the player which fight to replay, without granting chapter skips. */
static int shown53(unsigned ch,unsigned checkpoint){
    (void)checkpoint;
    return ch==0 || read53(ch);
}
static int open72(unsigned id){
    const MbChapter48 *c=mbChapters48+id;
    return c->extra && branch52(c,0,visited52)==c->alt;
}
static int visible72(unsigned ch){
    if(read53(ch))return 1;
    if(ch>=18 && ch<=21)return open72(8);
    if(ch==35 || ch==36)return open72(33);
    return 1;
}
static void endingKey72(unsigned id,int x,int y,unsigned ink){
    if(visible72(id))stamp53(mask53_key0+id,x,y,ink);
    else label48(x,y-5,"?",0x7795af);
}
static void clear53(void){
    for(unsigned y=0;y<480;y++){
        unsigned glow=(480-y)/20;
        unsigned col=0xff0b0b19u+glow*0x020101u;
        for(unsigned x=0;x<640;x++)ui48->out[y*640+x]=col;
    }
    box48(0,0,640,39,0x640c28,224);
    box48(0,39,640,1,0xffcfbb,190);
    box48(0,435,640,1,0xffcfbb,152);
}
static unsigned count53(void){
    unsigned n=0;
    for(unsigned i=0;i<8;i++)n+=read53(done53[i]);
    return n;
}
static unsigned input53(void){
    unsigned k;do{k=edge48();}while(!k);return k;
}
/* This reader has already loaded the original Re.ACT art bank. Cache
   the moon in the unused tail of the 4-bit label sheet for one visit.
   Never reload on cursor changes or retain a loan during playback. */
enum {moonStart120=112000,moonSpan120=400};
_Static_assert(moonStart120*2>=bank53bytes && moonStart120+moonSpan120*480<=640*480,"chart canvas");
static int hasMoon120;
static void chartBegin120(void){
    beginClassic118();
    plane118=classic118;
    unsigned off=ui48->offsets[11];
    hasMoon120=off && load48(ui48->art,off,ui48->out,640*480*2);
    if(hasMoon120)for(int i=0;i<480;i++)
        memcpy(ui48->scene+moonStart120+i*moonSpan120,
               (unsigned char*)ui48->out+(i*640+120)*2,moonSpan120*2);
}
static void chartPaper120(int cx,unsigned lum){
    int w=width118();
    for(int y=0;y<480;y++){
        unsigned *d=row118(y);
        unsigned tint=(480-y)/24;
        unsigned rgb=0xff030616u+tint*0x000102u;
        for(int x=0;x<w;x++)d[x]=rgb;
        if(!hasMoon120 || y<12 || y>=372)continue;
        int v=(y-12)*4/3;
        const uint16_t *strip=ui48->scene+moonStart120+v*moonSpan120;
        int a=y<52?y-12:y>332?372-y:40;
        for(int i=0;i<300;i++){
            int x=cx-150+i;
            if((unsigned)x>=(unsigned)w)continue;
            int b=i<40?i:i>260?300-i:40;
            unsigned alpha=lum*(a<b?a:b)/40;
            d[x]=blend48(rgb,rgb565_118(strip[i*4/3]),alpha);
        }
    }
    /* A hairline horizon and the red tick are shared by all three pages. */
    box48(0,0,w,42,0x010313,174);
    box48(0,41,w,1,0x93cee7,145);
    box48(20,40,58,2,0xed3549,256);
    box48(0,434,w,1,0x8fbdda,135);
    box48(0,435,w,45,0x01030c,140);
}
/* Use the book's own Latin glyph edges and the boxed first O. */
static void brand120(int x,int y){
    static const char name[]="MELTY BLOOD";
    for(int i=0;i<11;i++,x+=15){
        if(i==8){
            box48(x-1,y+3,17,25,0xccedff,178);
            box48(x,y+4,15,23,0x000316,256);
        }
        const uint8_t *g=ui48->glyphs+16*(name[i]-32);
        for(int j=0;j<30;j++){
            unsigned *q=row118(y+j)+x;
            unsigned ink=j<14?0xd8f6ff:blend48(0xd8f6ff,0xff4555,(j-14)*16);
            for(int k=0;k<16;k++)if(g[j*1536+k])
                q[k]=blend48(q[k],ink,g[j*1536+k]);
        }
    }
}
static void selectBar120(int x,int y,int span,int h){
    for(int i=0;i<span;i+=4){
        int n=span-i>=4?4:span-i;
        unsigned light=216-200*i/span;
        box48(x+i,y,n,h,0x15558d,light);
        box48(x+i,y,n,1,0xb9efff,light);
        box48(x+i,y+h-1,n,1,0x629bc3,light);
    }
    box48(x,y,3,h,0xff4955,256);
}
static int records53(unsigned cur){
    int pick=0;
    for(int i=0;i<8;i++)if(done53[i]==cur)pick=i;
    for(;;){
        int w=width118();
        chartPaper120(w-155,89);
        stamp53(mask53_ending,20,8,0xffffff);
        brand120(w-188,5);
        for(int j=0;j<8;j++){
            unsigned id=done53[j],y=57+j*46;
            if(pick==j)selectBar120(20,y,w-40,40);
            else box48(24,y+39,w-48,1,0x5e8fa8,60);
            endingKey72(id,40,y+10,pick==j?0xffffd2:0x91d4ec);
            if(read53(id))stamp53(mask53_title0+id,112,y+7,0xffffff);
            else stamp53(mask53_locked,112,y+9,pick==j?0xc4e3fa:0x8399b6);
        }
        stamp53(mask53_open,-w/2,446,0xe2f4ff);show48();
        unsigned k=input53();
        if(k&(back48|SCE_CTRL_TRIANGLE))return -1;
        if(k&accept48 && read53(done53[pick]))return done53[pick];
        if(k&(prev48|next48))pick=(pick+(k&prev48?7:1))%8;
    }
}
typedef struct {short x,y;} Point53;
static const Point53 flowPos53[59]={
    {32,203},{96,203},{160,133},{160,273},{224,90},{224,174},{224,248},{224,324},
    {288,69},{288,110},{288,150},{352,140},{288,229},{288,190},{288,268},
    {288,313},{352,313},{416,313},{352,60},{416,60},{480,60},{544,60},
    {416,101},{544,101},{416,151},{480,151},{544,151},{416,229},{544,229},
    {416,190},{544,190},{416,268},{544,268},{480,313},{544,313},{544,351},{608,351},
    [57]={352,171}
};
static int playable53(unsigned n){return n<59 && flowPos53[n].x;}
static int parent53(unsigned n){
    for(int j=0;j<59;j++)if(playable53(j)){
        const MbChapter48 *c=mbChapters48+j;
        if(c->win==n || c->lose==n || (c->extra && c->alt==n))return j;
    }
    return -1;
}
/* In the empty space above the opening chapters, identify the winning
 * fight and the now reachable chapter using the existing localized masks. */
static void hint72(unsigned src,int y){
    if(!open72(src))return;
    unsigned dst=mbChapters48[src].alt;
    box48(19,y+5,1,13,0xf9bd76,219);
    stamp53(mask53_key0+src,26,y+2,0xffce63);
    stamp53(mask53_win,59,y+2,0xffce63);
    box48(95,y+12,14,2,0xffce63,256);
    for(int i=0;i<5;i++)box48(105+i,y+8+i,1,10-2*i,0xffce63,256);
    stamp53(mask53_key0+dst,114,y+2,0xffce63);
    stamp53(read53(dst)?mask53_seen:mask53_locked,156,y+2,0xffe8d9);
}

/* Re.ACT labels a chapter by its leading decimal number. 05A & 05B are
 * both E, and both 08A rematches (including slot 57) belong to H.
 * Keep the exact script key in the footer for selecting subchapters. */
static unsigned letter97(unsigned id){
    const char *key=mbChapters48[id].key;
    if(key[0]<'0' || key[0]>'1' || key[1]<'0' || key[1]>'9')return 0;
    unsigned n=10*(key[0]-'0')+key[1]-'0';
    return n>=1 && n<=15?'A'+n-1:0;
}
#include "routecaps120.inc"
static void card97(unsigned id,Point53 p,int hot,int seen){
    unsigned letter=letter97(id);
    unsigned ink=hot || seen?0x09121c:0x152e48;
    unsigned face=hot?0xffefc6:seen?0xd7f1fb:0x88a8c3;
    unsigned rim=hot?0xffba65:open72(id)?0xf2d18c:seen?0xf7fdff:0xaccfe5;
    if(hot){
        for(int k=6;k>0;k--)
            box48(p.x-32-k,p.y-22-k,64+2*k,44+2*k,0xfd9e44,13);
    }
    for(int i=-22;i<22;i++){
        int a=i<0?i+22:21-i;
        int r=a==0?3:a==1?1:0;
        box48(p.x-32+r,p.y+i,64-r*2,1,rim,256);
        if(a>=1){
            unsigned tone=i<0?blend48(face,0xffffff,(-i)*3):blend48(face,0x4b82a6,i*2);
            int q=a==1?3:a==2?2:1;
            box48(p.x-32+q,p.y+i,64-q*2,1,tone,256);
        }
    }
    if(hot){
        box48(p.x-30,p.y+19,60,3,0xdd3347,256);
        for(int k=0;k<6;k++)box48(p.x-5+k,p.y-30+k,11-k*2,1,0xffedbf,256);
    }
    if(!letter){
        stamp53(mask53_key0+id,-p.x,p.y-11,ink);
        return;
    }
    const unsigned char *glyph=caps120[letter-'A'];
    for(int y=0;y<24;y++){
        unsigned *d=row118(p.y-12+y)+p.x-11;
        for(int i=0;i<22;i+=2){
            unsigned a=*glyph++,l=a>>4,r=a&15;
            if(l)d[i]=l==15?ink|0xff000000u:blend48(d[i],ink,l*17);
            if(r)d[i+1]=r==15?ink|0xff000000u:blend48(d[i+1],ink,r*17);
        }
    }
}
static unsigned group97(unsigned id){
    unsigned letter=letter97(id);
    return letter?letter-'A'+1:0;
}
/* Leave all 38 controller targets and the save format alone. Only the
 * displayed cards are grouped. The selected stack opens above the footer. */
static const Point53 deck97[]={
    {50,202}, {132,202}, {239,169},{239,235},
    {346,136},{346,202},{346,268},
    {460,106},{460,170},{460,234},{460,298},
    {574,75},{574,139},{574,202},{574,265},{574,329}
};
static Point53 position120(unsigned id){
    Point53 p=deck97[id];
    /* Increase the space between columns, never the glyph width. */
    p.x+=((p.x-50)*(width118()-640)+262)/524;
    return p;
}
static void path97(unsigned from,unsigned dest,int loss,unsigned cur,unsigned paths[16]){
    if(!playable53(dest) || !visible72(dest))return;
    unsigned src=group97(from),dst=group97(dest);
    if(src==dst || (paths[src]&(1u<<dst)))return;
    paths[src]|=1u<<dst;
    Point53 a=position120(src),b=position120(dst);
    int special=open72(from) && mbChapters48[from].alt==dest;
    unsigned ink=special?0xffcf7b:loss?0xf795a7:0xc1ebff;
    unsigned opacity=special || src==cur || dst==cur?250:read53(dest)?188:102;
    if(b.x<=a.x)return;
    int slope=(b.y-a.y)*65536/(b.x-a.x);
    for(int x=a.x,y=a.y*65536;x<b.x;x++,y+=slope){
        int iy=y>>16;
        unsigned f=(y>>8)&255;
        box48(x,iy-2,1,1,ink,opacity*(256-f)>>8);
        box48(x,iy-1,1,3,ink,opacity);
        box48(x,iy+2,1,1,ink,opacity*f>>8);
    }
}
static void cards97(unsigned cur,unsigned cp){
    unsigned paths[16]={0},size[16]={0},seen[16]={0},top[16]={0};
    unsigned active=group97(cur);
    int x=20;
    for(unsigned j=0;j<59;j++)if(playable53(j) && visible72(j)){
        const MbChapter48 *c=mbChapters48+j;
        unsigned g=group97(j),w=branch52(c,0,visited52);
        path97(j,w,0,active,paths);
        if(w!=c->lose)path97(j,c->lose,1,active,paths);
        if(!size[g] || open72(j))top[g]=j;
        size[g]++;
        seen[g]|=shown53(j,cp);
    }
    top[active]=cur;
    for(unsigned g=0;g<16;g++)if(size[g]){
        Point53 p=position120(g);
        if(size[g]>1){
            box48(p.x-25,p.y-15,64,44,0x6b9dae,190);
            box48(p.x-26,p.y-16,64,44,0x496880,256);
            box48(p.x-25,p.y+27,62,1,0x87b3c4,160);
        }
        card97(top[g],p,g==active,seen[g]);
    }
    /* Keep slot 57 (08A_3) next to the two other 08A branches. */
    for(unsigned i=0;i<=37;i++){
        unsigned j=i<12?i:i==12?57:i-1;
        if(!visible72(j) || group97(j)!=active)continue;
        unsigned loss=mbChapters48[j].lose;
        if(size[active]==1){
            if(loss<59 && !playable53(loss))
                box48(position120(active).x+21,deck97[active].y+12,7,5,0xff627b,read53(loss)?256:90);
            continue;
        }
        box48(x,329,61,28,j==cur?0xffedbf:0x193047,256);
        box48(x,356,61,2,j==cur?0xe53843:0x527490,256);
        stamp53(mask53_key0+j,-(x+30),332,j==cur?0x111823:shown53(j,cp)?0xffffff:0x9bacbb);
        if(loss<59 && !playable53(loss))box48(x+55,330,5,5,0xff627b,read53(loss)?256:90);
        x+=65;
    }
}
static void graph53(unsigned cur,unsigned cp){
    int w=width118();
    chartPaper120(145+mid118()/2,78);
    stamp53(mask53_head,18,7,0xe3f8ff);
    box48(w/2-75,20,20,3,0xc1ebff,245);
    stamp53(mask53_win,w/2-48,10,0xb5eaff);
    box48(w/2+7,20,20,3,0xf795a7,245);
    stamp53(mask53_loss,w/2+34,10,0xffacb5);
    stamp53(mask53_record,w-170,8,0xe2efff);
    char num[12];snprintf(num,sizeof num,"%d / 8",count53());label48(w-88,4,num,0xffffff);
    hint72(8,53);hint72(33,80);
    brand120(22,277);
    cards97(cur,cp);
    int ok=shown53(cur,cp);unsigned loss=mbChapters48[cur].lose;
    box48(20,375,w-40,2,0x7cabc5,160);
    box48(20,375,58,2,0xf13e59,256);
    stamp53(mask53_key0+cur,24,394,0xffdb9b);
    unsigned mask=ok?mask53_title0+cur:cur==18?mask53_secret:cur==35?mask53_last:mask53_cold;
    stamp53(mask,92,391,ok?0xf2fcff:0xabc2d5);
    if(!playable53(loss) && read53(loss))stamp53(mask53_page,w-108,393,0xffa7b1);
    stamp53(mask53_keys,-w/2,445,0xe6f2ff);show48();
}
static int routeIndex52(unsigned at){
    unsigned cur=playable53(at) && visible72(at)?at:0;
    if(!openFlow53())return -1;
    if(!playable53(at))for(int i=0;i<59;i++)if(read53(i) && playable53(i)){cur=i;break;}
    for(;;){
        graph53(cur,at);
        unsigned key=input53();
        if(key&back48)return -1;
        if((key&accept48) && shown53(cur,at))return cur;
        if(key&SCE_CTRL_TRIANGLE){int dst=records53(cur);if(dst>=0)return dst;continue;}
        unsigned loss=mbChapters48[cur].lose;
        if((key&SCE_CTRL_SQUARE) && !playable53(loss) && read53(loss))return loss;
        if(key&(SCE_CTRL_LTRIGGER|SCE_CTRL_RTRIGGER)){
            unsigned j=cur;
            do{j=(j+((key&SCE_CTRL_LTRIGGER)?58:1))%59;}while(!playable53(j) || !shown53(j,at));
            cur=j;continue;
        }
        if(!(key&(prev48|next48)))continue;
        if((key&SCE_CTRL_RIGHT) && open72(cur)){cur=mbChapters48[cur].alt;continue;}
        Point53 a=flowPos53[cur];
        unsigned best=~0u,sel=cur;
        for(unsigned i=0;i<59;i++)if(playable53(i) && visible72(i) && i!=cur){
            Point53 b=flowPos53[i];int dx=b.x-a.x,dy=b.y-a.y;
            int vert=key&(SCE_CTRL_UP|SCE_CTRL_DOWN);
            int d=vert?(key&SCE_CTRL_UP?-dy:dy):(key&SCE_CTRL_LEFT?-dx:dx);
            if(d<=0)continue;
            unsigned cost=d+(vert?abs(dx)*3:abs(dy)*2);
            if(!vert && (parent53(i)==(int)cur || parent53(cur)==(int)i))cost=cost/6;
            if(cost<best){best=cost;sel=i;}
        }
        cur=sel;
    }
}

/* Use the PC TITLE01 Start / Continue labels and OPTION03 completion
   order. The eighth ending has no unique ED number in the old save. */
/* The 11_4 ending caption is wider than the 4:3 list column. Fit the
 * actual ending mask instead of substituting the 11_1 chapter title. */
static void endTitle122(unsigned key,int x,int y,unsigned ink){
    Mask53 m=masks53[key];
    int room=width118()-x-16;
    if(m.width<=room){stamp53(key,x,y,ink);return;}
    if(room<1)return;
    int h=(m.height*room+m.width/2)/m.width;
    if(h<1)return;
    const unsigned char *src=(const unsigned char*)ui48->scene+m.off;
    for(int j=0;j<h;j++){
        const unsigned char *r=src+((2*j+1)*m.height/(2*h))*(m.width/2);
        unsigned *dst=row118(y+(m.height-h)/2+j)+x;
        for(int i=0;i<room;i++){
            int ix=(2*i+1)*m.width/(2*room);
            unsigned v=(ix&1)?r[ix/2]&15:r[ix/2]>>4;
            if(v)dst[i]=blend48(dst[i],ink,v*17);
        }
    }
}
static int menu53(unsigned at,int resume){
    const char *fallback[]={"CONTINUE","NEW GAME","STORY MAP"};
    if(!openFlow53())return prompt48("STORY",fallback+!resume,2+resume);
    unsigned i=0;
    for(;;){
        int w=width118(),left=22+mid118()/3,split=227+mid118();
        chartPaper120(split/2+4,134);
        stamp53(mask53_head,18,7,0xe6f8ff);
        brand120(w-188,5);
        unsigned displayed=0;
        for(int j=0;j<8;j++)if(read53(done53[j]))displayed=done53[j];
        unsigned cur=resume?at:displayed;
        stamp53(mask53_key0+cur,30,71,0xffd897);
        stamp53(mask53_title0+cur,102,69,0xffffff);
        for(unsigned j=0;j<2+resume;j++){
            int y=155+55*j+(!resume?27:0);
            if(i==j){
                selectBar120(left,y-4,split-left-8,41);
                stamp53(mask53_pause8,left+6,y,0xffdfaa);
            }
            stamp53(mask53_start0+j+!resume,-(left+split)/2,y+(j==1+resume?4:0),i==j?0xffffff:0xb0cce5);
        }
        stamp53(mask53_badge,split+14,124,0xc0eaff);
        char text[12];snprintf(text,sizeof text,"%u / 8",count53());label48(w-94,119,text,0xffdfaf);
        box48(split+8,157,w-split-34,1,0x90bedf,160);
        for(unsigned j=0;j<8;j++){
            unsigned k=done53[j],row=168+j*30;
            endingKey72(k,split+16,row,read53(k)?0x9ee5ff:0x738ca8);
            endTitle122(read53(k)?mask53_title0+k:mask53_locked,split+77,row-2,read53(k)?0xf5fbff:0x8095ae);
        }
        stamp53(mask53_choose,-w/2,445,0xe4f2ff);show48();
        unsigned key=input53();
        if(key&back48)return -1;
        if(key&SCE_CTRL_TRIANGLE)return 1+resume;
        if(key&accept48)return (int)i;
        if(key&(prev48|next48))i=(i+(key&next48?1:1+resume))%(2+resume);
    }
}
/* Reading a whole flow sheet into scene would replace the clean image
 * used to fill the wide margins. The portrait decoder is idle from now
 * until compose49() rebuilds the page. Its scratch holds just the prefix
 * through the final pause hint. */
static int exitMasks120(void){
    const unsigned bytes=masks53[mask53_back].off;
    if(bytes>sizeof ui48->portrait50)return 0;
    FILE *f=ui48->bookEnd60?ui48->book:fopen(FLOW53_FILE,"rb");
    unsigned char *data=(unsigned char*)ui48->portrait50;
    int ok=load48(f,ui48->bookEnd60,data,bytes) && !memcmp(data,"FL53",4);
    if(f && f!=ui48->book)fclose(f);
    if(ok && crossReader109())swapFlow120(data,bytes);
    return ok;
}
static void pauseInk120(unsigned key,int y,unsigned color){
#if (defined(MB_VITA) && defined(__arm__)) || defined(TEST_MB_EXIT120)
    /* Match the AACC type and button legend on the Chinese track.
     * The two translated books and legacy fallback keep their own masks. */
    extern int mb_caption80(uint32_t *,int,const char *,unsigned);
    static const char *const caption[]={"ZH MB SKIP","ZH MB SUSPEND","RETURN TITLE",
        "ZH MB UNREAD","ZH MB CONFIRM","ZH MB TITLE"};
    const char *label=key<=mask53_pause5?caption[key]:key==mask53_open?
        (crossReader109()?"ZH MB CROSS":"ZH MB CIRCLE"):key==mask53_suspended?"ZH MB RESUME":NULL;
    if(key==mask53_back)label="ZH MB CLEAR";
    if(label && mb_caption80(ui48->out,y-15-(key==mask53_pause4?32:0),label,color)){
        if(key==mask53_pause4){
            mb_caption80(ui48->out,y-15,"ZH MB RESUME",0xdce7ff);
            mb_caption80(ui48->out,y+17,"ZH MB RESET",0xdce7ff);
        }
        return;
    }
#endif
    if(key==mask53_back)key=mask53_pause5;
    const unsigned char *data=(const unsigned char*)ui48->portrait50;
    Mask53 m=masks53[key];
    if(m.off+m.width*m.height/2>masks53[mask53_back].off)return;
    /* The PC Chinese strip reserves space after short labels. Centre the
     * actual ink, retaining every antialiased pixel at its native size. */
    int left=m.width,right=0;
    for(int j=0;j<m.height;j++){
        const unsigned char *line=data+m.off+j*m.width/2;
        for(int i=0;i<m.width;i+=2)if(line[i/2]){
            if(i<left)left=i;
            if(i+2>right)right=i+2;
        }
    }
    stampFlow120(data,key,320-(left+right)/2,y-m.height/2,color);
}
static int pause53(unsigned id){
    if(!exitMasks120())return resumeMB120();
    unsigned choice=0;
    for(;;){
        int y=exitPlate120(3,choice);
        promptLabel60(y-15,"PAUSE",0xffffff);
        for(unsigned j=0;j<3;j++)
            pauseInk120(mask53_pause0+j,y+46*(j+1),!j && !read53(id)?0xa9b2cb:choice==j?0xffffff:0xdce7ff);
        unsigned help=choice==1?mask53_suspended:choice==2?mask53_back:
                      read53(id)?mask53_open:mask53_pause3;
        pauseInk120(help,y+184,0xc6d9f0);
        show48();unsigned k=input53();
        if(k&back48)return 0;
        if(k&(prev48|next48))choice=(choice+(k&prev48?2:1))%3;
        if(k&accept48){
            if(!choice)return read53(id)?1:0;
            y=exitPlate120(3,-1);
            pauseInk120(mask53_pause0+choice,y,0xffffff);
            pauseInk120(choice==1?mask53_pause4:mask53_pause5,y+92,0xf8faff);
            pauseInk120(mask53_open,y+184,0xc6d9f0);
            show48();
            do{k=input53();}while(!(k&(accept48|back48)));
            if(k&back48)continue;
            save48(choice==1?id:255);
            return -1;
        }
    }
}
static int retry53(int retry){
    if(!openFlow53()){
        const char *opts[]={"RETURN TO MENU","RETRY CHAPTER"};
        return prompt48("GAME OVER",opts,1+!!retry)==1;
    }
    clear53();
    stamp53(mask53_pause7,-320,157,0xffffff);
    if(retry){
        stamp53(mask53_pause6,-320,208,0xffffff);
        char digit[4]={(char)('0'+retry),0};label48(371,208,digit,0xffcc8a);
    }
    stamp53(mask53_open,-320,445,0xffffff);
    show48();unsigned k;
    do{k=input53();}while(!(k&(accept48|back48)));
    return retry && (k&accept48) && !(k&back48);
}
