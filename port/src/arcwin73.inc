/* Original Windows Ver.B WinnerDemo data. Pick one WMT row, including
 * its opponent restriction, before assigning both font and voice. */
#include "arcmeta73.inc"
#ifndef MB_ARC_PATH73
#define MB_ARC_PATH73 "ux0:data/mbaacc/audio83/arc73.bin"
#endif
extern int mb_system73(void);
extern void mb_ac_line73(unsigned);
typedef struct {
    uint8_t opponent,divisor;
    uint16_t voice;
    unsigned pos[2],hash[2];
} ArcRow73;
#include "arcitems73.inc"
#include "arcglyph74.inc"
#if defined(MB_VITA) || defined(TEST_WIN84)
#include "wintext84.inc"
#endif

#include "arcart73.inc"
#ifndef ARC_ART_PATH73
#define ARC_ART_PATH73 "app0:/arcart73.bin"
#endif
static unsigned arcArtSheet73;
_Static_assert(sizeof acPoses73==sizeof arcRows73/sizeof *arcRows73,"MBAC WMT art table");
/* The 00439BD8/00439C5B caption selection precedes 00439EEC's
 * WIN_CHARA load. Feed both original layers to the guest PNG decoder
 * ahead of the basename cache, without changing its owner or sprite size.
 * Leave foreign actors, other scenes, missing files and unsupported
 * formats to the existing fallback path. */
unsigned char *mb_arc_portrait73(const char *base,unsigned *bytes){
    if(!arcHasLine64 || arcArtSheet73>=sizeof arcArt73/sizeof *arcArt73 ||
       strncmp(base,"WIN_CHARA",9))return NULL;
    unsigned red=base[9]=='R';
    const char *p=base+9+red;
    if(*p++!='_' || strlen(p)!=8 || strcmp(p+4,".PNG"))return NULL;
    for(unsigned j=0;j<4;j++)if(p[j]<'0' || p[j]>'9')return NULL;
    const unsigned *layer=arcArt73[arcArtSheet73][red];
    unsigned pos=layer[0],n=layer[1];
    if(n<57 || n>1200000 || pos<8 || pos>ARCART_BYTES73-n)return NULL;
    FILE *f=fopen(ARC_ART_PATH73,"rb");
    if(!f)return NULL;
    unsigned char tag[8],*data=NULL;
    if(load48(f,0,tag,8) && !memcmp(tag,"MBART073",8) &&
       !fseek(f,0,SEEK_END) && ftell(f)==ARCART_BYTES73){
        data=malloc(n+16);
        if(data && (!load48(f,pos,data,n) ||
           memcmp(data,"\211PNG\r\n\032\n",8) ||
           memcmp(data+16,"\0\0\2\0\0\0\2\0\10\6",10) ||
           memcmp(data+n-8,"IEND",4))){free(data);data=NULL;}
    }
    fclose(f);
    if(data){memset(data+n,0,16);if(bytes)*bytes=n;}
    return data;
}

unsigned mb_arc_stage73(void){
    unsigned kind=session48.kind;
    if(kind==2){
        /* Fourth argument of each Re.ACT STORY BT command. Keep it
           independent of both the background and its AACC substitute. */
        static const unsigned char song78[59]={
            [1]=3,[2]=10,[3]=1,[4]=8,[5]=8,[6]=12,[7]=2,[8]=11,[9]=11,
            [10]=91,[11]=11,[12]=11,[13]=11,[14]=4,[15]=12,[16]=5,
            [17]=9,[18]=6,[19]=13,[20]=7,[22]=13,[24]=13,[25]=88,
            [27]=6,[29]=11,[31]=85,[33]=14,[35]=15,[57]=11
        };
        unsigned n=session48.chapter;
        return n<sizeof song78 && song78[n]?(0x100u|song78[n]):0;
    }
    if(session48.stage>=34 || (kind!=1 && kind!=3))return 0;
    return ((kind==1?1u:2u)<<8)|session48.stage;
}
static const ArcRow73 *arcChoose73(unsigned actor,unsigned other,unsigned seed){
    if(actor>=sizeof actorSpan73/sizeof *actorSpan73)return NULL;
    const uint16_t *span=actorSpan73[actor];
    const ArcRow73 *rows=arcRows73+span[0];
    unsigned n=span[1],total=0,w[20];
    if(!n || n>20 || span[0]+n>sizeof arcRows73/sizeof *arcRows73)return NULL;
    for(unsigned pass=0;pass<2 && !total;pass++){
        /* CHARASELECT.CT uses 24 for Kishima. His battle slot
           in this build is 28. All other WMT IDs are unchanged. */
        unsigned target=pass?255:other==28?24:other;
        for(unsigned j=0;j<n;j++){
            unsigned d=rows[j].divisor;
            w[j]=rows[j].opponent==target?30/(d?d:1):0;
            total+=w[j];
        }
    }
    if(!total)return NULL;
    seed%=total;
    for(unsigned j=0;j<n;j++){
        if(seed<w[j])return rows+j;
        seed-=w[j];
    }
    return NULL;
}
static unsigned arcHash73(unsigned h,const unsigned char *p,unsigned bytes){
    while(bytes--)h=(h^*p++)*16777619u;
    return h;
}
static int arcAC73(X86Guest *g,const ArcRow73 *row){
    if(!row || row->voice>=ARC_VOICES73)return 0;
    unsigned lang=!!mb_chinese50(),pos=row->pos[lang];
    FILE *f=fopen(MB_ARC_PATH73,"rb");
    if(!f)return 0;
    unsigned meta[4],n=0;
    unsigned char cols[4];
    int ok=load48(f,0,meta,sizeof meta) && !memcmp(meta,"MBARC073",8) &&
        meta[2]==ARC_VOICES73 && meta[3]==ARC_BYTES73 &&
        pos<ARC_BYTES73-4 && load48(f,pos,cols,4);
    if(ok)for(unsigned j=0;j<4;j++){
        if(cols[j]>24 || (j && !cols[j-1] && cols[j]))ok=0;
        n+=cols[j];
    }
    if(!ok || !n || pos+4+n*2>ARC_BYTES73){fclose(f);return 0;}
    if(!arcFont64)arcFont64=hle_heap_alloc_noreuse(arcFont64Size+arcText64Size);
    unsigned char *font=arcFont64?mb_span(g,arcFont64,arcFont64Size+arcText64Size):NULL;
    uint16_t code[96];
    ok=font && load48(f,pos+4,code,2*n);
    fclose(f);
    for(unsigned j=0;ok && j<n;j++){
        if(code[j]>=sizeof arcGlyphs74/sizeof *arcGlyphs74)return 0;
        memcpy(font+arcFontData64+288*j,arcGlyphs74[code[j]],288);
    }
    if(!ok || arcHash73(arcHash73(2166136261u,cols,4),font+arcFontData64,n*288)!=row->hash[lang])return 0;
    uint16_t hdr[4]={n,24,24,0x0402};
    memcpy(font,hdr,8);
    memset(font+8,255,0xfdfe);
    unsigned char *text=font+arcFont64Size;
    memset(text,0,arcText64Size);
    unsigned index=0;
    for(unsigned y=0;y<4 && cols[y];y++){
        if(y){*text++=0x81;*text++=0xa1;}
        for(unsigned x=0;x<cols[y];x++,index++){
            unsigned key=0x8890+index;
            unsigned off=8+2*(key-0x8100);
            font[off]=index;font[off+1]=0;
            *text++=key>>8;*text++=key;
        }
    }
    arcVoice64=row->voice;
    arcArtSheet73=acPoses73[row-arcRows73];
#if defined(MB_VITA) || defined(TEST_WIN84)
    if(index==n)winCaption84(font,acText84+(row-arcRows73));
#endif
    return index==n;
}

