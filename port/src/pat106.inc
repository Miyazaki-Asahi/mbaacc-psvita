/* G_AKIHA has no CG body. The PC probe and the full PAT read both
 * allocate the whole file (even for the 32 byte header). Read only the
 * pose table and one page header. 404580 still builds the PC wrapper and
 * 403A70 still chooses the final guest/native texture for every page. */
#include "pal.h"
#include <string.h>
extern const char *g_ext_root;
extern void hle_heap_free(uint32_t);
extern int mb_pat_page106(X86Guest *,unsigned,pal_file *);

static void pat_call106(X86Guest *g,unsigned target,unsigned ret,unsigned sp){
    g->r[4]=sp;
    WR32(g,sp,ret);
    g_x86_insn=ret-5;
    x86_call(g,target);
}
/* This specific table expands to 1,102 poses and 77 parts. Their PC
   constructors assume small allocations always succeed. Verify room for
   the measured 350 KiB of nodes before calling them. Probe in short blocks
   so a fragmented heap need not have a single contiguous region. */
static int pat_room106(void){
    unsigned blocks[44],n=0;
    while(n<44 && (blocks[n]=hle_heap_alloc(8192))!=0)n++;
    int ok=n==44;
    while(n)hle_heap_free(blocks[--n]);
    return ok;
}
static int pat_decode106(X86Guest *g,pal_file *file,unsigned addr,unsigned f,unsigned obj){
    enum { META=156340 };
    const unsigned char order[]={5,6,7,8,9,15,16,17};
    unsigned sp=g->r[4],pos=36;
    unsigned char *b=mb_span(g,addr,META);
    /* The fixed page format is specific to the shipped file. Check the
       entire pose table before feeding its variable lengths to the PC. */
    if(!b || pal_read(b,META,file)!=META)return 0;
    uint32_t h=2166136261u;
    for(unsigned i=0;i<META;i++)h=(h^b[i])*16777619u;
    if(h!=0x1f1b8fffu)return -1;
    if(!pat_room106())return 0;
    g->r[6]=obj;
    pat_call106(g,0x403860,0x404bf0,sp-4);
    if(!RD32(g,obj) || !RD32(g,obj+0xfa4))return 0;
    WR32(g,f+4,addr);WR32(g,f+28,2);WR32(g,f+40,META);
    while(pos<META){
        if(META-pos<8)return 0;
        unsigned tag=RD32(g,addr+pos);
        WR32(g,f+16,pos+4);
        g->r[6]=f;
        if(tag==0x54535f50u){ /* P_ST */
            g->r[0]=f;g->r[2]=obj;
            WR32(g,sp-4,RD32(g,obj));
            pat_call106(g,0x403de0,0x404c79,sp-8);
        }else if(tag==0x54535050u){ /* PPST */
            g->r[1]=obj;
            WR32(g,sp-4,obj);
            pat_call106(g,0x404220,0x404c5f,sp-8);
        }else return 0;
        unsigned next=RD32(g,f+16);
        if(next<=pos+4 || next>META)return 0;
        pos=next;
    }
    /* Reuse the discarded input table. Each compact PGST record ends in
       PGED immediately after its 16-byte PGTX descriptor. The 1 MiB payload
       goes directly from PAL to the texture during 403A70. */
    for(unsigned i=0;i<sizeof order;i++){
        if(pal_read(b,68,file)!=68 || memcmp(b,"PGST",4) || RD32(g,addr+4)!=order[i] ||
           memcmp(b+8,"PGNM",4) || memcmp(b+44,"PGTP",4) || RD32(g,addr+48)!=512 ||
           memcmp(b+52,"PGTX",4) || RD32(g,addr+56)!=512 ||
           RD32(g,addr+60)!=512 || RD32(g,addr+64)!=32)return 0;
        memcpy(b+68,"PGED",4);
        WR32(g,f+16,4);WR32(g,f+40,72);
        g->r[6]=f;g->r[0]=RD32(g,obj+0xfa4);
        g->r[4]=sp-12;WR32(g,sp-12,0x404c50u);WR32(g,sp-8,f);WR32(g,sp-4,1);
        g_x86_insn=0x404c4bu;
        /* Don't let a 1 MiB guest texture occupy the last bytes needed
           by the remaining page wrappers. R102 can use native backing. */
        unsigned guard=hle_heap_alloc(512u*(sizeof order-i));
        if(!guard)return 0;
        int copied=mb_pat_page106(g,f,file);
        hle_heap_free(guard);
        if(!copied || RD32(g,f+16)!=72 ||
           pal_read(b,4,file)!=4 || memcmp(b,"PGED",4))return 0;
    }
    return pal_read(b,4,file)==4 && !memcmp(b,"_END",4);
}
static int pat_load106(X86Guest *g){
    unsigned sp=g->r[4],s=g->r[1];
    if(!s || sp<0x1000 || !mb_span(g,sp-0x1000,0x1008) ||
       RD32(g,sp)!=0x40b7bcu || RD32(g,sp+4)!=1)return 0;
    unsigned base=s,j=0;
    for(;j<256;j++){
        if(!mb_span(g,s+j,1))return 0;
        unsigned c=RD8(g,s+j);
        if(!c)break;
        if(c=='/' || c=='\\')base=s+j+1;
    }
    const char *name="G_AKIHA.PAT";
    if(j==256 || s+j-base!=11)return 0;
    for(unsigned i=0;i<11;i++){
        unsigned c=RD8(g,base+i);
        if((c>='a' && c<='z'?c-32:c)!=(unsigned)name[i])return 0;
    }
    char path[280];
    int n=snprintf(path,sizeof path,"%s/0002/%s",g_ext_root,name);
    if(n<1 || n>=(int)sizeof path)return 0;
    pal_file *file=pal_open(path,"rb");
    if(!file)return 0;
    if(pal_size(file)!=8545528){pal_close(file);return 0;}
    X86Guest saved=*g;
    unsigned ip=g_x86_insn,cur=g_x86_cur;
    unsigned buf=hle_heap_alloc(156340+96),obj=buf?hle_heap_alloc(0xfa8):0;
    int result=0;
    if(obj){
        memset(mb_span(g,obj,0xfa8),0,0xfa8);
        memset(mb_span(g,buf,96),0,96);
        result=pat_decode106(g,file,buf+96,buf,obj);
        if(result!=1){
            if(RD32(g,obj) || RD32(g,obj+0xfa4)){
                WR32(g,sp-4,obj);
                pat_call106(g,0x4038e0,0x404ca7,sp-8);
            }else hle_heap_free(obj);
            obj=0;
        }
    }
    if(buf)hle_heap_free(buf);
    pal_close(file);
    *g=saved;g_x86_cur=cur;g_x86_insn=ip;
    if(result<0)return 0; /* Unrecognized pose layout belongs to the PC loader. */
    g->r[0]=obj;g->r[4]=sp+4;
    return 1;
}
