/* Only touched on cache fill. Decompress directly into the fenced GXM
 * arena. No guest pixels or character data change on a system switch. */
#include "skinbank73.inc"
extern unsigned char skinSlot73[1024];
extern unsigned skinMode73;
static int legacy_texture73(unsigned i,int vs,unsigned char *out,unsigned size){
    static FILE *bank;
    static unsigned char *scratch;
    unsigned id=vs?12:i<1024?skinSlot73[i]:0;
    if(!skinMode73 || skinMode73>2)return 0;
    if(id>=32 && id<136 && size==256u*128*4)
        return read_page74(face74[(skinMode73-1)*104+id-32],out,size);
    if(!id || id>14)return 0;
    const unsigned *row=skinBank73[14*(skinMode73-1)+id-1];
    if(row[2]!=size)return 0;
    if(!bank){
        char header[8];
        bank=fopen("app0:/ui73.bin","rb");
        if(!bank)return 0;
        if(fread(header,1,8,bank)!=8 || memcmp(header,"MBUI0073",8)){
            fclose(bank);bank=NULL;return 0;
        }
    }
    if(!scratch)scratch=malloc(131072);
    if(!scratch || fseek(bank,row[0],SEEK_SET))return 0;
    unsigned left=row[1];
    while(size){
        unsigned n,bytes=size<262144?size:262144;
        if(left<4 || fread(&n,1,4,bank)!=4 || !n || n>131072 || n>left-4 ||
           fread(scratch,1,n,bank)!=n || !arc_decode67(scratch,n,out,bytes))return 0;
        left-=n+4;size-=bytes;out+=bytes;
    }
    return !left;
}
/* Retiring a queued texture can replay the last battle strips on the CPU
 * before the result crossfade. Sample the identical classic upload there.
 * Borrow a valid warm slot for one draw only. A discarded slot is decoded
 * into temporary RAM without evicting unrelated GXM surfaces. */
const unsigned char *mb_sw_skin76(unsigned i,const unsigned char *src,unsigned w,
                                  unsigned h,unsigned pitch,unsigned char **tmp){
    if(!skinMode73 || skinMode73>2 || i>=1024 || !src || !w || !h ||
        w>1024 || h>512 || pitch!=w*4)return src;
    unsigned id=skinSlot73[i],size=pitch*h;
    if(id>=32 && id<136){
        if(w!=256 || h!=128)return src;
    }else if(!id || id>14 || id==12 || skinBank73[(skinMode73-1)*14+id-1][2]!=size)return src;
    const Cached *slot=cache+i;
    if(arena && slot->pixels==src && slot->width==w && slot->height==h &&
       slot->bytes>=size && slot->offset<=capacity && size<=capacity-slot->offset){
        extern void mb_gpu_sync(void);
        mb_gpu_sync();
        return arena+slot->offset;
    }
    *tmp=malloc(size);
    return *tmp && legacy_texture73(i,0,*tmp,size)?*tmp:src;
}
