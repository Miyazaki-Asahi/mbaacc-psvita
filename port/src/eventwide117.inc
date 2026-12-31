/* Store only the 640 columns receiving ink. The extra 208 are clean
 * scenery and the horizontal panel rules, so they can be filled on upload.
 * Remapping before FC/WD/text lets every translucent pixel blend against
 * its actual backdrop, including on the partial WD and idle refreshes. */
#if (defined(__vita__) && defined(__arm__)) || defined(TEST_READER_WIDE117)
typedef struct {
    ReaderLayer117 layer;
    unsigned key,color,fade;
    int kind,height;
} TalkWide117;
enum { one117=1,pair117,boss117 };
static int talkKind117(const EventExtra50 *e){
    extern int mb_present_wide117(void);
    if(e->type>=2 || !mb_present_wide117())return 0;
    unsigned row=(unsigned)(e-pages50),key=ui48->bg;
    /* No stale paper, movie or menu cache. GB 00 is an explicit black
     * frame even when the previous stage still occupies scene[]. */
    if(key==~0u){
        if(e->bg!=60000)return 0;
    }else if(!(key<128 || (key>=10000 && key<10000+COUNT50(art50)) ||
              (key>=20000 && key<20000+COUNT50(mapScene54)) ||
              (key>=30000 && key<30000+COUNT50(backAt84)) ||
              (key>980000 && key<980064) || key==309700))return 0;
    if(row>=chapters50[bossScenes50[0]].first)return session48.kind==4?boss117:0;
    return session48.kind==3?((speakers56[row][2]&3)?pair117:one117):0;
}
static int splitTalk117(int kind,int y){
    /* The BOSS actors end at x299 and start at x394. The seam below
       the dialogue is always clear of their idle frames and shadows. */
    if(kind==boss117 && y>=winY55+134)return 320;
    if(kind==pair117 && y>=248)return 0;
    return 640;
}
static int backRow117(unsigned key,const uint16_t *col,int y){
    /* A full-screen cut-in is art, not a stage. Use the same scale on
       both axes. The XH 9700 face sits in the upper third of the CG. */
    if(key==309700)return 24+col[y];
    if(key>=10000 && key<20000)return 59+col[y];
    return y;
}
static void foldTalk117(const EventExtra50 *e,int start){
    int kind=talkKind117(e);
    if(!kind || ui48->bg==~0u)return;
    const uint16_t *col=readerColumns117();
    for(int y=start;y<480;y++){
        uint32_t *p=ui48->out+y*640;
        int mid=splitTalk117(kind,y);
        int row=backRow117(ui48->bg,col,y);
        if(row!=y){
            const uint16_t *bg=ui48->scene+row*640;
            for(int x=0;x<mid;x++)p[x]=expand117(bg[col[x]]);
            for(int x=mid;x<640;x++)p[x]=expand117(bg[col[x+208]]);
        }else{
            for(int x=mid-1;x>=0;x--)p[x]=p[col[x]];
            for(int x=mid;x<640;x++)p[x]=p[col[x+208]];
        }
    }
}
static void paintTalk117(const ReaderLayer117 *layer,unsigned char *out,unsigned stride){
    const TalkWide117 *t=(const TalkWide117 *)layer;
    const uint16_t *col=readerColumns117();
    int h=t->height,top=winY55+(winHeight55-h)/2,inset=h*8/winHeight55;
    unsigned fire=(now48()/66667u)%COUNT50(bossFire98);
    for(int y=0;y<480;y++){
        const uint32_t *src=ui48->out+640*y;
        const uint16_t *bg=ui48->scene+640*backRow117(t->key,col,y);
        uint32_t *dst=(uint32_t *)(out+y*stride);
        int mid=splitTalk117(t->kind,y);
        memcpy(dst,src,mid*4);
        memcpy(dst+mid+208,src+mid,(640-mid)*4);
        unsigned tint=0,weight=0;
        if(t->kind==boss117){
            if(h>=4 && y>=top && y<top+h){
                weight=138;
                if((unsigned)(y-top-inset)<2 || (unsigned)(y-top-h+inset+2)<2){
                    tint=0xffffff;weight=256;
                }
            }
        }else if(h){
            int row=y-(t->kind==pair117?(y>=248?248:32):144);
            if((unsigned)row<192){tint=11;weight=stripeAlpha84[row]*229/255;}
        }
        /* 250..393 of the fire lie wholly in the open centre. An
           incremental letter update never writes them over the actors. */
        if(t->key==980009u && y>=176 && y<210){
            const uint16_t *f=bossFire98[fire][y-176];
            for(int x=mid;x<mid+208;x++){
                unsigned u=col[x];
                dst[x]=expand117(u>=250 && u<394?f[u-250]:bg[u]);
            }
        }else if(t->key==~0u){
            memset(dst+mid,0,208*4);
        }else{
            for(int x=mid;x<mid+208;x++)dst[x]=expand117(bg[col[x]]);
        }
        if(weight)for(int x=mid;x<mid+208;x++)dst[x]=blend48(dst[x],tint,weight);
        if(t->fade)for(int x=mid;x<mid+208;x++)dst[x]=blend48(dst[x],t->color,t->fade);
    }
}
static void showTalk117(const EventExtra50 *e,int height,unsigned color,unsigned fade){
    int kind=talkKind117(e);
    if(e->type==2){showEnding119(1);return;}
    if(!kind){show48();return;}
    const TalkWide117 t={{paintTalk117},ui48->bg,color,fade,kind,height};
    readerLayer117=&t.layer;
    show48();
    readerLayer117=NULL;
}
#else
#define foldTalk117(e,y) ((void)0)
#define talkKind117(e) 0
#define showTalk117(e,h,c,a) show48()
#endif
