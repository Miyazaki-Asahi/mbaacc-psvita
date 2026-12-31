/* Linked only into the optional DATA build. Preserve logical app0 names
 * through the CG reader, playlist lookup and language selectors. Switch
 * paths only when an immutable asset reaches the filesystem. */
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#ifndef ASSET117_HOST
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <psp2/io/dirent.h>
#else
typedef int SceUID;
typedef unsigned SceMode;
typedef struct { int spare; } SceIoStat;
#define SCE_O_RDONLY 1
#define SCE_O_ACCMODE 3
#endif

enum { Path117 = 256 };
static const char root117[]="ux0:data/mbaacc/assets117/";
static const char *asset117(const char *path,char out[Path117]){
    if(!path || path[0]!='a' || strncmp(path,"app0:",5))return path;
    const char *name=path+5;
    if(*name=='/')name++;
    if(!*name || !strncmp(name,"sce_sys/",8) || !strcmp(name,"sce_sys") ||
       !strcmp(name,"eboot.bin") || *name=='/' || strchr(name,'\\') ||
       strchr(name,':') || strstr(name,".."))return path;
    size_t n=strlen(name);
    if(n>Path117-sizeof root117)return path;
    memcpy(out,root117,sizeof root117-1);
    memcpy(out+sizeof root117-1,name,n+1);
    return out;
}
extern FILE *__real_fopen(const char *,const char *);
extern SceUID __real_sceIoOpen(const char *,int,SceMode);
extern int __real_sceIoGetstat(const char *,SceIoStat *);
extern SceUID __real_sceIoDopen(const char *);
FILE *__wrap_fopen(const char *path,const char *mode){
    char out[Path117];
    if(mode && mode[0]=='r' && !strchr(mode,'+'))path=asset117(path,out);
    return __real_fopen(path,mode);
}
SceUID __wrap_sceIoOpen(const char *path,int flags,SceMode mode){
    char out[Path117];
    if((flags&3)==SCE_O_RDONLY)path=asset117(path,out);
    return __real_sceIoOpen(path,flags,mode);
}
int __wrap_sceIoGetstat(const char *path,SceIoStat *st){
    char out[Path117];
    return __real_sceIoGetstat(asset117(path,out),st);
}
SceUID __wrap_sceIoDopen(const char *path){
    char out[Path117];
    return __real_sceIoDopen(asset117(path,out));
}
