/* The PC stores read flags at A46198 + scenario index (450150).
 * Hidden branches check the flags in 44FFB0, not the ending counter. */
static uint64_t visited52;
/* 4386EC+43871C initialize two retries. Keep R52's exact prefix and
   only append a retry record after a credit has been consumed. */
static unsigned retries53=2;
static uint64_t oldMarks52(unsigned ends){
    const unsigned char last[]={0,21,34,23,26,30,28,32};
    uint64_t bits=0;
    for(int i=1;i<=7;i++)if(ends&(1u<<i))bits|=1ULL<<last[i];
    return bits;
}
static void save48(int next){
    /* Preserve the 16-byte R48 prefix. An old binary can still load
       the normal checkpoint and the seven ending bits. */
    unsigned rec[10]={0x3853424d,(unsigned)next,endings48,0x48300000u^endings48^(unsigned)next,
                    0x3235424d,(unsigned)visited52,(unsigned)(visited52>>32),0};
    rec[7]=rec[3]^rec[4]^rec[5]^(rec[6]*0x9e3779b1u);
    unsigned bytes=32;
    if(retries53<2){rec[8]=0x33525400|retries53;rec[9]=rec[8]^rec[7];bytes=40;}
    FILE *f=fopen(MB_SAVE48,"wb");
    if(f){
        if(fwrite(rec,1,bytes,f)!=bytes)trace51("save short",next,endings48,0);
        fclose(f);
    }
}
static unsigned loadsave48(void){
    unsigned rec[10]={0};retries53=2;FILE *f=fopen(MB_SAVE48,"rb");
    endings48=0;visited52=0;
    unsigned n=f?fread(rec,1,sizeof rec,f):0;
    if(f)fclose(f);
    if(n<16 || rec[0]!=0x3853424d || (rec[1]>=59 && rec[1]!=255) ||
       rec[2]>255 || rec[3]!=(0x48300000u^rec[1]^rec[2]))return 255;
    endings48=rec[2];
    if(n>=32 && rec[4]==0x3235424d && rec[6]<(1u<<27) &&
       rec[7]==(rec[3]^rec[4]^rec[5]^(rec[6]*0x9e3779b1u)))
    {
        visited52=rec[5]|((uint64_t)rec[6]<<32);
        if(n==40 && (rec[8]&~1u)==0x33525400 && rec[9]==(rec[8]^rec[7]))
            retries53=rec[8]&1u;
    }
    else if(n==16){
        /* Only the old save has no read flags. Its checkpoint is where
           reading starts, not proof that the script reached ED. */
        visited52=oldMarks52(endings48);
        if(rec[1]<59 && !mbChapters48[rec[1]].ending)visited52|=1ULL<<rec[1];
    }else{
        /* Do not migrate a partial R52 record as an R48 clear. */
        endings48=0;
        return 255;
    }
    return rec[1];
}
static unsigned branch52(const MbChapter48 *c,unsigned winner,uint64_t flags){
    if(winner>1)return session48.chapter;
    if(winner==1)return c->lose;
    /* mbr.exe 0044FFD0 and 00450030 test script read bytes. The
       normal 15_2 and secret 15_4 both issue ED 2. Only 15_2 counts. */
    const uint64_t normal=(1ULL<<34)|(1ULL<<32)|(1ULL<<30)|
                          (1ULL<<28)|(1ULL<<26)|(1ULL<<23);
    if((c->extra==1 && (flags&normal)==normal) ||
       (c->extra==2 && (flags&(1ULL<<21))))return c->alt;
    return c->win;
}
#ifdef MB_READER_TEST
static unsigned nextchapter48(const MbChapter48 *c,unsigned winner,unsigned endings){
    return branch52(c,winner,oldMarks52(endings));
}
#endif
/* The original MS message contains its own prompt and all character
 * names. Render a cursor inside the dialogue, including after START. */
static int hero52(const MbChapter48 *c){
    const MbPage48 *p=mbPages48+c->first+c->count-1;
    if(!(p->flags&2) || !c->nchoice || c->nchoice>3)return -1;
    unsigned pick=0;
    for(;;){
        Line49 line;
        if(!compose49(p,&line))return -1;
        int y=line.y+line.pitch*(pick+1);
        reveal49(&line,line.len);
        icon78(line.left,y,2,0);presentBook117(p,127);
        unsigned key;do{key=edge48();}while(!key);
        if(key&back48)return -1;
        if(key&accept48)return pick;
        if(key&(prev48|next48))pick=(pick+(key&next48?1:c->nchoice-1))%c->nchoice;
    }
}
#include "flow53.inc"
static int chooseStory120(unsigned at){
    int resume=at<59;
    if(!visited52 && !resume)return 0;
    
    for(;;){
        int pick=menu53(at,resume);
        if(pick<0)return -1;
        if(resume && !pick)return at;
        if(pick==resume){retries53=2;return 0;}
        int chapter=routeIndex52(at);
        if(chapter>=0){retries53=2;return chapter;}
        if(ui48->missing==2)return -1;
    }
}

static int storyEntry52(unsigned at){
    if(!visited52 && at>=59)return 0;
    if(!openFlow53())return chooseStory120(at);
    chartBegin120();
    int pick=chooseStory120(at);
    endClassic118();
    hasMoon120=0;
    return pick;
}
