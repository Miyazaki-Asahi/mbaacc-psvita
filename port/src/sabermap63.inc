/* Only exact, packaged names. There is no global RIES redirect. Both
 * character projects can be opened concurrently, including a cold replay.
 * The six shared atlases add pixels only in unused cells. */
int mb_saber_file63(const char *base,char *out,size_t cap){
    if(!base || !out || !cap)return 0;
    static const char *const names[]={
#include "saberfiles63.inc"
        NULL
    };
    const char *b=base;
    for(const char *p=b;*p;p++)if(*p=='/' || *p=='\\')b=p+1;
    char key[72];
    unsigned i=0;
    for(;b[i];++i){
        if(i>=sizeof key-1)return 0;
        key[i]=(b[i]>='a'&&b[i]<='z')?b[i]-32:b[i];
    }
    key[i]=0;
    if(!strstr(key,"SABER") && !strstr(key,"21") && !strstr(key,"27") &&
       strncmp(key,"CSEL_",5) && strcmp(key,"CHARASELECT.TXT"))return 0;
#ifdef __vita__
    if(!strncmp(key,"CSEL_NAME00_",12) && i==17){
        extern int mb_language60(void);
        int language=mb_language60();
        if(language==1)memcpy(key+9,"CN",2);
        else if(language==2)memcpy(key+9,"EN",2);
    }
#endif
    /* The original win script lists several expressions. Its G666
     * pack supplies a single neutral win pose for either orientation. */
    if((i==18 && !memcmp(key,"WIN_CHARA_27",12)) ||
       (i==19 && !memcmp(key,"WIN_CHARAR_27",13))){
        unsigned k=i-6;
        if((key[k]=='0' || key[k]=='1') && key[k+1]>='0' && key[k+1]<='3' &&
           !strcmp(key+k+2,".PNG"))memcpy(key,"WIN_CHARA_2700.PNG",19);
    }
    for(unsigned j=0;names[j];j++)if(!strcmp(names[j],key))
        return (size_t)snprintf(out,cap,"app0:/saber63/%s",key)<cap;
    return 0;
}
