/* The stock data index and translated script banks share these uppercase
 * keys. Resolve before querying either one. Do not strip a generic B_
 * prefix: B_ARC has a separate script and is not an alias for ARC. */
#ifndef MB_WIN_ALIAS100
#define MB_WIN_ALIAS100
static const char *victoryKey100(const char *key){
    if(*key!='B' && *key!='G')return key;
    size_t n=strlen(key);
    if(n<10 || strcmp(key+n-8,"_WIN.TXT"))return key;
    n-=8;
    /* The PC formatter may request <stem>Ex_win for the extra route. */
    if(n>2 && key[n-2]=='E' && key[n-1]=='X')n-=2;
    static const struct {const char *from,*to;} names[]={
        {"B_WARAKIA","WARAKIA_WIN.TXT"}, {"B_MIYAKO","MIYAKO_WIN.TXT"},
        {"B_WLEN","WLEN_WIN.TXT"}, {"B_AOKO","AOKO_WIN.TXT"},
        {"B_MECH_AND_KOHAKU","MECH_AND_KOHAKU_WIN.TXT"},
        {"B_KOHAKU_M","MECH_AND_KOHAKU_WIN.TXT"},
        {"B_HERMES","HERMES_WIN.TXT"}, {"B_AKIHA","AKIHA_WIN.TXT"},
        {"G_AKIHA","AKIHA_WIN.TXT"}, {"GAKIHA","AKIHA_WIN.TXT"}
    };
    for(unsigned i=0;i<sizeof names/sizeof *names;i++)
        if(strlen(names[i].from)==n && !memcmp(key,names[i].from,n))return names[i].to;
    return key;
}
#endif
