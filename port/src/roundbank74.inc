extern int mb_gpu_upload(unsigned,const unsigned char*,unsigned,unsigned,unsigned);
/* Decode straight into the dedicated ROUND entry in the fenced arena.
 * Menu masks and story text can stay bound throughout the same frame. */
static const unsigned char announceTag74[2]={1,2};
static unsigned char *announceBlob74;
static unsigned announceSize74,announceMode74;
int mb_round_bank74(unsigned mode){
    if(mode!=1 && mode!=2)return 0;
    if(announceMode74==mode)return 1;
    FILE *f=fopen("app0:/round74.bin","rb");
    if(!f)return 0;
    unsigned header[4];
    int ok=fread(header,1,sizeof header,f)==sizeof header &&
        !memcmp(header,"MBRO0074",8) && header[2] && header[2]<=524288 &&
        header[3] && header[3]<=524288;
    if(ok && mode==2 && fseek(f,header[2],SEEK_CUR))ok=0;
    if(ok){
        unsigned n=header[mode+1];
        unsigned char *data=realloc(announceBlob74,n);
        if(!data)ok=0;
        else{
            announceBlob74=data;announceSize74=n;announceMode74=0;
            if(fread(data,1,n,f)!=n)ok=0;
            if(ok)announceMode74=mode;
        }
    }
    fclose(f);
    return ok;
}
static int decode_round74(unsigned char *out,unsigned size){
    unsigned pos=0;
    for(;size>=262144;size-=262144){
        if(pos+4>announceSize74)return 0;
        unsigned n;
        memcpy(&n,announceBlob74+pos,4);pos+=4;
        if(!n || n>announceSize74-pos || n>131072 ||
           !arc_decode67(announceBlob74+pos,n,out,262144))return 0;
        pos+=n;out+=262144;
    }
    return !size && pos==announceSize74;
}
int mb_round_upload74(unsigned mode){
    if(!mode || mode!=announceMode74)return 0;
    unsigned w=mode==1?512:1024;
    return mb_gpu_upload(ROUND_SLOT77,announceTag74+mode-1,w,w,w*4);
}
