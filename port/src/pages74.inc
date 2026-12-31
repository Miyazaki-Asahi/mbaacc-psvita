/* Keep three texture pages contiguous. Only the current pair is resident.
 * Decode directly into the fenced texture slot, just like the movie. */
#include "scenebank74.inc"
static const unsigned char pageTag74=74;
static unsigned activePair74[2],activeTheme74;
static int read_page74(const unsigned *span,unsigned char *out,unsigned bytes){
    static FILE *pack;
    static unsigned char *buf;
    if(span[0]<8 || !span[1])return 0;
    if(!pack){
        char h[8];
        pack=fopen("app0:/scenes74.bin","rb");
        if(!pack)return 0;
        if(fread(h,1,8,pack)!=8 || memcmp(h,"MBVS0074",8)){
            fclose(pack);pack=NULL;return 0;
        }
    }
    if(!buf)buf=malloc(70000);
    if(!buf || fseek(pack,span[0],SEEK_SET))return 0;
    unsigned char *page=out;
    unsigned left=span[1];
    while(bytes){
        unsigned n,len=bytes<65536?bytes:65536;
        if(left<4 || fread(&n,1,4,pack)!=4 || !n || n>70000 || n>left-4 ||
            fread(buf,1,n,pack)!=n || !arc_decode67(buf,n,out,len))return 0;
        left-=4+n;out+=len;bytes-=len;
    }
    if(left)return 0;
    /* The Ver.B VS and HUD pack uses separate precomposed plates. */
    if(span==pair74[52+1] && out-page==640*512*4){
        for(unsigned y=253;y<=264;y++)
            memset(page+4*(640*y+172),0,4*(y<258?19:18));
    }else if((span==face74[104+2] || span==face74[104+3]) && out-page==256*128*4){
        unsigned x=span==face74[104+2]?91:144;
        for(unsigned y=59;y<=64;y++)
            memset(page+4*(256*y+x),0,4*(y<60?6:7));
        memset(page+4*(256*62+x-1),0,4);
        memset(page+4*(256*63+x-1),0,4);
    }
    return 1;
}
static int read_vs74(unsigned char *out){
    unsigned bank=activeTheme74-1;
    if(bank>1 || !read_page74(common74[bank],out,640*512*4))return 0;
    for(unsigned j=0;j<2;j++){
        unsigned who=activePair74[j];
        out+=640*512*4;
        if(j && who==activePair74[0])memcpy(out,out-640*512*4,640*512*4);
        else if(who>=52 || !read_page74(pair74[52*bank+who],out,640*512*4))return 0;
    }
    return 1;
}
