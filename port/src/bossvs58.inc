/* The PC VS demo (4B2730, 4B31D0, 4B3AD0) formats file names using
 * the actual Eclipse ID. The base archive only carries normal portraits
 * and move lists. Match just these PNG names, never change a fighter. */
#ifdef __vita__
/* Match data and commands always keep their real ID. Only alias
 * missing presentation files. Boss Rush KO and WIN labels are identical
 * to the ordinary sheets, and the original 255 lines use the same cue
 * IDs. Keep the language selected by the normal roster's text loader. */
#include "winalias100.inc"
static int boss_names73(const char *name,char *out,size_t cap){
    char key[32];unsigned n=0;
    for(;n<sizeof key;n++){
        char c=name[n];key[n]=c>='a' && c<='z'?c-32:c;
        if(!c)break;
    }
    if(n<11 || n==sizeof key)return 0;
    const char *win=victoryKey100(key);
    if(win!=key)return exh_find_index58(win,out,cap);
    unsigned k;
    if(n==13 && !memcmp(key,"KO_NAME",7) && !strcmp(key+9,".BMP"))k=7;
    else if(n==15 && !memcmp(key,"COM_CNAME",9) && !strcmp(key+11,".BMP"))k=9;
    else if(n==14 && !memcmp(key,"WIN_NAME",8) && !strcmp(key+10,".DDS"))k=8;
    else if(n==18 && !memcmp(key,"WIN_CHARA_16",12) && !strcmp(key+14,".PNG"))k=10;
    else if(n==19 && !memcmp(key,"WIN_CHARAR_16",13) && !strcmp(key+15,".PNG"))k=11;
    else return 0;
    if(key[k]<'0'||key[k]>'9'||key[k+1]<'0'||key[k+1]>'9')return 0;
    unsigned who=10*(key[k]-'0')+(key[k+1]-'0');
    if(who==16){
        key[k]='0';key[k+1]='3';
        if(n>=18)key[k+2]=key[k+3]='0';
    }else if(who==53 || who==58 || who==59 || who==72 || who==73 || who==85)
        key[k]-=5;
    else return 0;
    return exh_find_index58(key,out,cap);
}
/* 4B31D0 requests CSEL_C as well as VS_FL and VS_NAME00. The MOD's
 * additional portraits, palettes and pose sheets below are byte-for-byte
 * identical to the corresponding stock PNGs. Prefer any exact entry and
 * only alias the poses present in the supplied Boss Rush content. */
static int boss_art59(const char *nm,char *out,size_t cap){
    static const struct { unsigned char id,cut,win; } poses[]={
        {53,2,3},{58,2,2},{59,2,2},{72,3,3},{73,2,5},{85,5,4}
    };
    char key[20];
    unsigned n=0;
    while(n<sizeof key){
        char c=nm[n];
        key[n]=(c>='a' && c<='z') ? c-32 : c;
        if(!c)break;
        n++;
    }
    if(n<12 || n>=sizeof key || strcmp(key+n-4,".PNG"))return 0;
    unsigned pos,pose=0,kind=0;
    if(n==12 && !memcmp(key,"CSEL_C",6))pos=6;
    else if(n==13 && !memcmp(key,"COLOR_C",7))pos=7;
    else if(n==13 && !memcmp(key,"FACE",4) && !memcmp(key+6,"_0",2) &&
            (key[8]=='0' || key[8]=='1'))pos=4;
    else {
        if(n==12 && !memcmp(key,"CUT_",4)){pos=4;kind=1;}
        else if(n==18 && !memcmp(key,"WIN_CHARA_",10)){pos=10;kind=2;}
        else if(n==19 && !memcmp(key,"WIN_CHARAR_",11)){pos=11;kind=2;}
        else return 0;
        if(key[pos+2]!='0')return 0;
        pose=(unsigned)(key[pos+3]-'0');
    }
    if(key[pos]<'5' || key[pos]>'8' || key[pos+1]<'0' || key[pos+1]>'9')return 0;
    unsigned id=10u*(key[pos]-'0')+key[pos+1]-'0';
    for(unsigned i=0;i<sizeof poses/sizeof poses[0];i++){
        if(id!=poses[i].id)continue;
        if((kind==1 && pose>=poses[i].cut) || (kind==2 && pose>=poses[i].win))return 0;
        key[pos]-=5;
        return exh_find_index58(key,out,cap);
    }
    return 0;
}
#endif
static int exh_find_raw(const char *nm, char *out, size_t outsz)
{
#ifdef MB_VITA
    if(mb_saber_file63(nm,out,outsz))return 1;
#endif
#ifdef __vita__
    if ((nm[0]|32)=='v' && (nm[1]|32)=='s' && nm[2]=='_') {
        static const char *const family[]={
            "VS_CUT", "VS_FL", "VS_CHCOLOR", "VS_NAME00_", "VS_NAME01_",
            "VS_PRF1P_", "VS_PRF2P_", "VS_COM"
        };
        char key[20];
        size_t n=strlen(nm);
        if (n>=11 && n<sizeof key) {
            unsigned i=0;
            do {
                char c=nm[i];
                key[i++]=(c>='a' && c<='z') ? c-32 : c;
            } while (i<sizeof key && key[i-1]);
            if (!strcmp(key+n-4,".PNG")) {
                unsigned command=n==14 && !memcmp(key,"VS_COM",6) &&
                    key[8]=='_' && key[9]>='0' && key[9]<='3';
                unsigned prefix=n-(command?8:6);
                /* VS_COMxx_x.PNG is fourteen characters including the dot. */
                for (unsigned f=0;f<8;f++) {
                    if (prefix!=strlen(family[f]) || memcmp(key,family[f],prefix) ||
                        (f==7)!=command) continue;
                    char *digits=key+prefix;
                    if (digits[0]<'0' || digits[0]>'9' ||
                        digits[1]<'0' || digits[1]>'9') break;
                    unsigned id=(digits[0]-'0')*10u+digits[1]-'0';
                    unsigned basic=id;
                    switch(id) {
                    case 53: case 58: case 59: case 72: case 73: case 85:
                        basic=id-50;
                        break;
                    case 66:
                        if (f!=0) goto stock58;
                        basic=16;
                        break;
                    case 16:
                        if (f!=1 && f!=2 && !command) goto stock58;
                        break;
                    case 32:
                        if (!command) goto stock58;
                        break;
                    default: goto stock58;
                    }
                    if (!command) {
                        if (id==66) digits[0]='1';
                        if ((size_t)snprintf(out,outsz,"app0:/bossvs58/%s",key)>=outsz) return 0;
                        /* Check the immutable overlay once per asset. An older
                         * or incomplete package can still use the PC copy. */
                        static signed char present[86][7];
                        if (!present[id][f]) {
                            pal_file *file=pal_open(out,"rb");
                            if (file) { pal_close(file); present[id][f]=1; }
                        }
                        if (present[id][f]) return 1;
                    } else if (exh_find_index58(key,out,outsz)) return 1;
                    digits[0]='0'+basic/10;
                    digits[1]='0'+basic%10;
                    if (exh_find_index58(key,out,outsz)) return 1;
                    /* #16 and #32 only have sheet 0. #35 has 0..2 but
                     * Eclipse requests sheet 3. Prefer the exact sheet. */
                    if (command && digits[3]!='0') {
                        digits[3]='0';
                        return exh_find_index58(key,out,outsz);
                    }
                    return 0;
                }
            }
        }
    }
stock58:
    if (exh_find_index58(nm,out,outsz))return 1;
    unsigned first=nm[0]|32;
    if((first=='b' || first=='g' || first=='c' || first=='k' || first=='w') &&
        boss_names73(nm,out,outsz))return 1;
    return (first=='c' || first=='f' || first=='w') && boss_art59(nm,out,outsz);
#else
    return exh_find_index58(nm,out,outsz);
#endif
}
