/* Keep the R50 text setting readable and independent of the music index. */
#ifndef LANG_PATH50
#define LANG_PATH50 "ux0:data/mbaacc/language50.cfg"
#endif
#ifndef MENU_PATH60
#define MENU_PATH60 "ux0:data/mbaacc/menumusic60.cfg"
#endif
#ifndef SABER_PATH71
#define SABER_PATH71 "ux0:data/mbaacc/saberslot71.cfg"
#endif
/* Zero is the original roster. Missing, interrupted and older settings
 * never disable a previously available fighter. */
static unsigned hideSaber71;
#ifndef SYSTEM_PATH73
#define SYSTEM_PATH73 "ux0:data/mbaacc/system73.cfg"
#endif
#ifndef CONFIRM_PATH109
#define CONFIRM_PATH109 "ux0:data/mbaacc/confirm109.cfg"
#endif
#ifndef DISPLAY_PATH116
#define DISPLAY_PATH116 "ux0:data/mbaacc/display116.cfg"
#endif
#ifndef VOICE_PATH117
#define VOICE_PATH117 "ux0:data/mbaacc/voice117.cfg"
#endif
/* The original mix is unity at 10. Keep the PC SE slider independent. */
static unsigned voice117=10;
unsigned mb_voice_level117(void){return voice117;}
/* The Vita presentation mode is independent of the PC graphics config.
   Existing installations default to the original framed layout. */
static unsigned fullscreen116;
unsigned mb_fullscreen116(void){return fullscreen116;}
static unsigned cross109;
unsigned mb_cross109(void){return cross109;}
static unsigned systemPref73;
int mb_pref_system73(void){return systemPref73;}
int mb_hidden73(void){return !hideSaber71;}
unsigned mb_hide_saber71(void){return hideSaber71;}
static int lang50,track60;
static const char *const namesLang60[]={"Japanese","Chinese","English"};
int mb_chinese50(void){return lang50==1;}
int mb_language60(void){return lang50;}
int mb_song60(void){return track60;}
extern int mb_menu_count60(void);
extern void mb_menu_sync60(int,int);
void mb_load_language50(void){
    FILE *f=fopen(LANG_PATH50,"rb");
    char v[12]={0};
    lang50=f?0:1;track60=0;hideSaber71=systemPref73=0;
    if(f){
        size_t n=fread(v,1,11,f);
        for(int j=0;j<3;j++)if(n==strlen(namesLang60[j]) && !memcmp(v,namesLang60[j],n))lang50=j;
        fclose(f);
    }
#ifdef MB_VITA
    f=fopen(MENU_PATH60,"rb");
    if(f){
        unsigned a[2];
        if(fread(a,1,8,f)==8 && a[0]<(unsigned)mb_menu_count60() && (a[0]^a[1])==0x60304742u)track60=(int)a[0];
        fclose(f);
    }
    voice117=10;
    f=fopen(VOICE_PATH117,"rb");
    if(f){
        unsigned v[3];
        if(fread(v,1,9,f)==8 && v[0]<=20 && (v[0]^v[1])==0x564f4331u)voice117=v[0];
        fclose(f);
    }
    fullscreen116=0;
    f=fopen(DISPLAY_PATH116,"rb");
    if(f){
        unsigned v[3];
        if(fread(v,1,9,f)==8 && v[0]<2 && (v[0]^v[1])==0x56534431u)fullscreen116=v[0];
        fclose(f);
    }
    cross109=0;
    f=fopen(CONFIRM_PATH109,"rb");
    if(f){
        unsigned v[3];
        if(fread(v,1,9,f)==8 && v[0]<2 && (v[0]^v[1])==0x43464d31u)cross109=v[0];
        fclose(f);
    }
    f=fopen(SYSTEM_PATH73,"rb");
    if(f){
        unsigned v[3];
        if(fread(v,1,9,f)==8 && v[0]<3 && (v[0]^v[1])==0x734d4253u)systemPref73=v[0];
        fclose(f);
    }
    f=fopen(SABER_PATH71,"rb");
    if(f){
        unsigned v[3];
        if(fread(v,1,9,f)==8 && v[0]<2 && (v[0]^v[1])==0x71534252u)hideSaber71=v[0];
        fclose(f);
    }
#endif
}
static int writePref60(const char *path,const void *v,size_t n){
    FILE *f=fopen(path,"wb");if(!f)return 0;
    int ok=fwrite(v,1,n,f)==n;
    return !fclose(f) && ok;
}
int mb_save_voice117(unsigned level){
    if(level>20)return 0;
    if(level==voice117)return 1;
    unsigned v[2]={level,level^0x564f4331u};
    if(!writePref60(VOICE_PATH117,v,sizeof v))return 0;
    voice117=level;
    return 1;
}
int mb_save_screen116(unsigned full){
    if(full>1)return 0;
    if(full==fullscreen116)return 1;
    unsigned v[2]={full,full^0x56534431u};
    if(!writePref60(DISPLAY_PATH116,v,sizeof v))return 0;
    fullscreen116=full;
    return 1;
}
int mb_save_confirm109(unsigned useCross){
    if(useCross>1)return 0;
    if(useCross==cross109)return 1;
    unsigned v[2]={useCross,useCross^0x43464d31u};
    if(!writePref60(CONFIRM_PATH109,v,sizeof v))return 0;
    cross109=useCross;
    return 1;
}
int mb_save_system73(unsigned s){
    if(s>=3)return 0;
    if(s==systemPref73)return 1;
    unsigned v[2]={s,s^0x734d4253u};
    if(!writePref60(SYSTEM_PATH73,v,sizeof v))return 0;
    systemPref73=s;
    return 1;
}
int mb_save_saber71(unsigned hide){
    if(hide>1)return 0;
    if(hide==hideSaber71)return 1;
    unsigned v[2]={hide,hide^0x71534252u};
    if(!writePref60(SABER_PATH71,v,sizeof v))return 0;
    hideSaber71=hide;
    return 1;
}
int mb_save_options60(int language,int music){
    if((unsigned)language>=3)return 0;
#ifdef MB_VITA
    if((unsigned)music>=(unsigned)mb_menu_count60())return 0;
    if(music!=track60){
        unsigned v[2]={(unsigned)music,music^0x60304742u};
        if(!writePref60(MENU_PATH60,v,sizeof v))return 0;
        track60=music;
    }
#endif
    if(language!=lang50){
        const char *name=namesLang60[language];
        if(!writePref60(LANG_PATH50,name,strlen(name)))return 0;
        lang50=language;
    }
    return 1;
}
int mb_switch_language50(void){return mb_save_options60(lang50?0:1,track60);}
