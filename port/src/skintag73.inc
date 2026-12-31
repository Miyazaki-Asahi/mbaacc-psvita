#if defined(__vita__) && defined(__arm__)
static unsigned skin_id73(const char *path){
    static const char *const names[]={"GAUGE00","GAUGE09","GAUGE05","GAUGE06","GAUGE08",
        "GAUGE02","GAUGE03","WIN_LINE00","WIN_PLAYER00","WIN_MARK00","VS_STYLE00","VSFRAME","GAUGE01","GAUGE04"};
    if(!path)return 0;
    const char *p=path;
    for(;*p;p++)if(*p=='/' || *p=='\\')path=p+1;
    if((*path|32)!='f' && (*path|32)!='g' && (*path|32)!='v' && (*path|32)!='w')return 0;
    char base[15];unsigned n=0;
    while(n<sizeof(base)-1 && path[n] && path[n]!='.'){
        unsigned c=(unsigned char)path[n];base[n++]=c>='a' && c<='z'?c-32:c;
    }
    base[n]=0;
    if(n==9 && !memcmp(base,"FACE",4) && base[4]>='0' && base[4]<='5' &&
       base[5]>='0' && base[5]<='9' && base[6]=='_' && base[7]=='0' &&
       (base[8]=='0' || base[8]=='1')){
        unsigned who=(base[4]-'0')*10+base[5]-'0';
        if(who<52)return 32+who*2+base[8]-'0';
    }
    for(unsigned j=0;j<sizeof(names)/sizeof(*names);j++)
        if(!strcmp(base,names[j]))return j+1;
    return 0;
}
static void skin_select73(unsigned scene){
    extern int mb_system73(void);
    unsigned v=(scene==1 || scene==5 || scene==8)?mb_system73():0;
    if(v==skinMode73)return;
    for(unsigned i=0;i<D9_TEX_MAX;i++)if(skinSlot73[i])mb_gpu_dirty(i);
    mb_gpu_dirty(D9_TEX_MAX);
    skinMode73=v;
}
#endif

