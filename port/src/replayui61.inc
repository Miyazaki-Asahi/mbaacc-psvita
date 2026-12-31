/* Reuse the six-entry EXTRA backdrop and font. Cache just the visible
 * headers and wait for a fresh controller edge between delete and OK. */
static void replayRow61(char row[48],unsigned id){
    char path[96];repPath61(path,id);
    FILE *f=fopen(path,"rb");
    unsigned char h[96];
    int ok=f && fread(h,1,sizeof h,f)==sizeof h && repValidHeader61(h);
    if(f)fclose(f);
    if(!ok){snprintf(row,48,"R%06u    --",id);return;}
    char p[2][17];
    for(int j=0;j<2;j++){
        unsigned who=word61(h+0x40+16*j),moon=word61(h+0x44+16*j);
        if(h[15]==0x53 && who==30)who=21;
        const char *name=who<COUNT50(repNames61)?repNames61[who]:NULL;
        char mark=moon>2 || who==32?'B':"CFH"[moon];
        if(name)snprintf(p[j],sizeof p[j],"%c-%.14s",mark,name);
        else snprintf(p[j],sizeof p[j],"%c-P%02u",mark,who);
    }
    snprintf(row,48,"R%06u  %s vs %s",id,p[0],p[1]);
}
/* The empty-row tint covers every source column. A reader edge sample
 * would duplicate that tint and its old backdrop across both margins.
 * Draw the notice from the clean EXTRA plate and native type masks. */
#if (defined(__vita__) && defined(__arm__)) || defined(TEST_REPLAY_WIDE117)
static unsigned replayNotice117;
static void paintReplayNotice117(ExtraCanvas60 v){
    const int mid=v.w/2,unit=v.w==960?724:v.w;
    uint16_t column[960];
    for(int x=0;x<v.w;x++)column[x]=(2*x+1)*640/(2*v.w);
    for(int y=0;y<v.h;y++){
        const uint16_t *src=ui48->scene+640*((2*y+1)*480/(2*v.h));
        uint32_t *dst=v.buf+y*v.pitch;
        for(int x=0;x<v.w;x++)dst[x]=expand117(src[column[x]]);
    }
    int lang=extraLanguage60(),base=28+8*lang;
    extraHeading60(v);
    extraText60(v,mid,(101*v.h+240)/480,base,0xffdfa5);
    int top=(221*v.h+240)/480,bottom=(271*v.h+240)/480;
    extraRule60(v,0,top,v.w,bottom-top,0x030924,72);
    extraText60(v,mid,(top+bottom)/2,base+replayNotice117,0xffdfa5);
    int inset=(82*unit+320)/640;
    extraRule60(v,inset,(418*v.h+240)/480,v.w-inset*2,1,0xe2c7ff,144);
    extraText60(v,mid,(446*v.h+240)/480,11+7*lang,0xfff3ff);
}
static void presentReplay117(int n){
    extern int mb_present_wide117(void);
    if(n>0 || !mb_present_wide117()){show48();return;}
    replayNotice117=n<0?7:2;
    galleryPaint82=paintReplayNotice117;
    pendingRoot60=(const unsigned char *)ui48->out;
    show48();
    pendingRoot60=NULL;
    galleryPaint82=NULL;
}
#else
#define presentReplay117(n) show48()
#endif
static void replayListUI61(void){
    enum { rows=5 };
    int *list=NULL,n=repList61(&list),cur=0,shown=-1,message=0;
    unsigned base=28+8*extraLanguage60();
    char labels[rows][48];
    ExtraCanvas60 v={ui48->out,640,480,640};
    while(ui48->missing!=2){
        int first=cur/rows*rows;
        if(first!=shown){
            for(int j=0;j<rows && first+j<n;j++)replayRow61(labels[j],list[first+j]);
            shown=first;
        }
        field51();
        extraText60(v,320,101,base,0xffdfa5);
        for(int j=0;j<rows && first+j<n;j++){
            int y=133+j*49,focus=first+j==cur;
            tab51(y,44,focus);
            center48(y+7,labels[j],focus?0xffffff:0xe9dfff);
        }
        if(n<=0){
            tab51(221,50,0);
            extraText60(v,320,246,base+(n<0?7:2),0xffdfa5);
        }else if(message){
            box48(76,376,488,38,0x190d2f,232);
            extraText60(v,320,395,base+message,0xffdfa5);
        }else{
            char page[32];
            snprintf(page,sizeof page,"<  %d / %d  >",first/rows+1,(n+rows-1)/rows);
            center48(381,page,0xffdfa5);
        }
        box48(82,418,476,1,0xe2c7ff,144);
        extraText60(v,320,446,n<=0?11+7*extraLanguage60():base+(message==3?4:1),0xfff3ff);
        presentReplay117(n);
        unsigned k;do{k=edge48();}while(!k);
        if(n<=0){if(k&(accept48|back48))break;continue;}
        if(message==3){
            if(k&back48){message=0;continue;}
            if(!(k&accept48))continue;
            if(!removeRep61(list[cur])){message=6;continue;}
            memmove(list+cur,list+cur+1,(n-cur-1)*sizeof(int));
            if(cur>=--n)cur=n?n-1:0;
            message=0;shown=-1;continue;
        }
        if(k&back48)break;
        message=0;
        if(k&SCE_CTRL_TRIANGLE)message=3;
        else if(k&accept48){
            if(repPrepare61(g_valid_guest,list[cur])){playReady61=1;break;}
            message=5;
        }else if(k&SCE_CTRL_UP)cur=cur?cur-1:n-1;
        else if(k&SCE_CTRL_DOWN)cur=(cur+1)%n;
        else if(k&SCE_CTRL_LEFT)cur=first?first-rows:(n-1)/rows*rows;
        else if(k&SCE_CTRL_RIGHT)cur=first+rows<n?first+rows:0;
    }
    free(list);
}
static int repBrowserHook61(X86Guest *g){
    mb_music_stop34();
    if(openView57(0,1)){
        if(!ui48->missing)replayListUI61();
        close48();
    }
    if(!repStart61(g)){
        WR32(g,0x55d1d0,25);WR8(g,0x55dec3,1);WR32(g,0x77bf2c,0);
    }
    g->r[0]=1;g->r[4]+=4;
    return 1;
}

