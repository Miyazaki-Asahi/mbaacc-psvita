#ifdef __vita__
/* Preserve the Japanese base files. A language change releases the old
 * directory, never a borrowed stream: every successful read belongs to
 * the caller. Neither translated bank enters the guest's filename cache. */
extern int mb_chinese50(void),mb_language60(void);
#ifndef IMAGE_PATH60
#define IMAGE_PATH60 "app0:/images60.bin"
#endif
static int enUiCandidate60(const char *s){
    /* Input has already been folded to uppercase by hle_extract_slurp. */
    return !strncmp(s,"VS_COM",6) || !strncmp(s,"ST_NAME",7) ||
           !strncmp(s,"CHR_STSEL_JP",12) || !strncmp(s,"MAP_CN",6) ||
           !strncmp(s,"COM_CNAME",9) || !strncmp(s,"SYS_COM",7) ||
           !strncmp(s,"_CL_",4) || !strncmp(s,"CSEL_STYLE",10) ||
           !strncmp(s,"_MAPSEL_N",9) || !strncmp(s,"LOADING00",9);
}
static unsigned char *picture50(const char *path,unsigned *len){
    static FILE *f;
    static unsigned count;
    static int openLang;
    static Record37 *list;
    int lang=mb_language60();
    if(!path || !len || (lang!=1 && lang!=2))return NULL;
    const char *name=path;
    for(const char *p=path;*p;++p)if(*p=='/' || *p=='\\')name=p+1;
    if(name-path<6 || memcmp(name-5,"000",3) || !strchr("378",name[-2]) || strlen(name)>46)return NULL;
    char key[52]={0};memcpy(key,name-5,4);key[4]='/';
    for(unsigned i=0;name[i];i++)key[i+5]=name[i]>='a' && name[i]<='z'?name[i]-32:name[i];
    if(lang==2 && !enUiCandidate60(key+5))return NULL;
    if(f && openLang!=lang){
        fclose(f);f=NULL;free(list);list=NULL;count=0;
    }
    if(!f){
        uint32_t head[3];
        f=fopen(lang==2?IMAGE_PATH60:"ux0:data/mbaacc/extra50/images50.bin","rb");
        if(!f)return NULL;
        if(fread(head,1,12,f)!=12 || memcmp(head,lang==2?"MBIMG060":"MBIMG050",8) ||
           !head[2] || head[2]>2000)goto fail;
        list=malloc(head[2]*sizeof(*list));
        if(!list || fread(list,sizeof(*list),head[2],f)!=head[2])goto fail;
        uint32_t first=12u+head[2]*sizeof(*list);
        for(unsigned i=0;i<head[2];i++){
            if(list[i].key[51] || list[i].pos<first || list[i].pos>256u<<20 ||
               !list[i].size || list[i].size>4u<<20 || (i && strcmp(list[i-1].key,list[i].key)>=0))goto fail;
        }
        count=head[2];openLang=lang;
    }
    unsigned lo=0,hi=count;
    while(lo<hi){
        unsigned mid=(lo+hi)/2;
        int cmp=strcmp(key,list[mid].key);
        if(cmp<0)hi=mid;
        else if(cmp>0)lo=mid+1;
        else{
            unsigned n=list[mid].size;
            unsigned char *p=malloc(n+16);
            if(!p)return NULL;
            if(fseek(f,list[mid].pos,SEEK_SET) || fread(p,1,n,f)!=n){free(p);return NULL;}
            *len=n;memset(p+n,0,16);return p;
        }
    }
    return NULL;
fail:
    free(list);list=NULL;count=0;fclose(f);f=NULL;return NULL;
}
#endif

