
/* The system opens optional arcade prologues and per-opponent scripts.
   A one-byte dummy is not a script: 004C2970 loops at NUL. Keep the PC
   parser and EP/ED effects; substitute ED only at missing optional files. */
static int story_key37(const char *path,char *key,size_t cap){
    char p[512];size_t n=strlen(path);
    if(n>=sizeof p)return 0;
    for(size_t i=0;i<=n;++i){
        unsigned c=(unsigned char)path[i];
        p[i]=c=='\\'?'/':(c>='a'&&c<='z'?c-32:c);
    }
    if(!strstr(p,"/STORY/BATTLE/") && strncmp(p,"STORY/BATTLE/",13))return 0;
    const char *s=strrchr(p,'/');if(!s)return 0;
    ++s;n=strlen(s);
    if(n>=cap || n<=4 || strcmp(s+n-4,".TXT"))return 0;
    memcpy(key,s,n+1);
    if(!strcmp(s,"P_ARC09A.TXT") || !strcmp(s,"SHIKI_BOSS_END.TXT"))return 2;
    if(n>10 && !strcmp(s+n-10,"_START.TXT"))return 2;
    if(n>11 && !strcmp(s+n-11,"_ENDING.TXT"))return 2;
    n-=4;
    if(n>2 && s[n-2]=='_' && s[n-1]>='0' && s[n-1]<='9')n-=2;
    if(n>=3 && s[n-1]>='0' && s[n-1]<='9' && s[n-2]>='0' && s[n-2]<='9')return 2;
    return 1;
}
#ifdef __vita__
#include "winalias100.inc"
extern unsigned char *mb_cn_script50(const char *,unsigned *);
static uint32_t story_open37(const char *path){
    char key[96],exact[512];
    int kind=story_key37(path,key,sizeof key);
    if(!kind)return 0;
    static unsigned count;
    uint32_t h=0;
    unsigned bytes50=0;
    /* Boss Rush uses Current Code on both sides. A localized miss on a
     * B_ filename used to reach the Japanese raw-file alias directly. */
    const char *script=victoryKey100(key);
    unsigned char *cn50=mb_cn_script50(script,&bytes50);
    if(cn50){
        h=memfile_new(cn50,bytes50,1);
        if(h)return h;
        free(cn50);
    }
    if(exh_find_raw(script,exact,sizeof exact)){
        for(char *p=exact;*p;p++)if(*p=='\\')*p='/';
        if(strstr(exact,"/0007/") || strstr(exact,"/0008/"))h=memfile_open_path(exact);
    }
    if(!h)h=memfile_open_path(path);
    if(!h && kind==2){
        static unsigned char ed[]="ED\r\n";
        h=memfile_new(ed,sizeof ed-1,0);
        fprintf(stderr,"[r65-story] no optional %s, ED=%08X\n",key,h);
    }else if(count++<48)fprintf(stderr,"[r65-story] script=%s handle=%08X\n",key,h);
    return h;
}
#endif

