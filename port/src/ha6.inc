/* PC 0040ACD1-0040ADD4. The file bytes belong to the calling loader.
 * This memory reader is private to the synchronous 0040A720 calls. */
static uint32_t ha6_reader;
static unsigned ha6_error;
static __attribute__((noinline)) int ha6_slow80(X86Guest *g,unsigned target){
    unsigned f=ha6_reader;
    if(!f)return 0;
    unsigned sp=g->r[4],out=RD32(g,sp+4),n=g->r[7],cap=g->r[3];
    if(target==0x4083a0u){
        if(g->r[6]!=f)return 0;
        n=cap=4;out=sp-4;
    }else if(target!=0x413e70u || g->r[0]!=f || !out || !cap)return 0;
    unsigned pos=RD32(g,f+16),total=RD32(g,f+40),base=RD32(g,f+4);
    if(!n || n>cap)n=cap;
    if(pos>total || n>total-pos){
        if(ha6_error++==0)fprintf(stderr,"[r65-ha6] truncated pos=%u size=%u n=%u at=%08X\n",pos,total,n,g_x86_insn);
        /* The tag loop ends at PEND even for an incomplete input. */
        if(n==4 && mb_span(g,out,4))WR32(g,out,0x444e4550u);
        WR32(g,f+16,total);
    }else{
        unsigned char *dst=mb_span(g,out,n),*src=mb_span(g,base+pos,n);
        if(!dst || !src)return 0;
        /* Packed fields are often unaligned. Constant-sized copies
           emit inline loads and stores even with Vitasdk libc. */
        if(n==4)memcpy(dst,src,4);
        else if(n==8)memcpy(dst,src,8);
        else if(n==1)*dst=*src;
        else if(n==2)memcpy(dst,src,2);
        else memcpy(dst,src,n);
        WR32(g,f+16,pos+n);
    }
    WR32(g,f+32,n);WR32(g,f+36,n);WR32(g,f+44,0);
    WR32(g,f+48,out);WR32(g,f+52,cap);WR32(g,f+56,out);WR32(g,f+72,1);
    if(target==0x4083a0u){
        g->r[0]=g->r[1]=RD32(g,out);g->r[4]=sp+4;
    }else{
        g->r[0]=1;g->r[1]=out;g->r[4]=sp+8;
    }
    op_test_sz(g,1,1,4);return 1;
}
/* Every normal HA6 reader lives on the loader's primary guest stack.
 * Resolve the contiguous 76-byte descriptor once. Keep the original
 * accessor for unusual layouts, aliases with the watched COM word, and
 * malformed reads (which must still insert the PEND terminator).
 * The reader address is validated per call, never cached past a yield. */
static unsigned ha6_get80(const unsigned char *src){
    unsigned x;memcpy(&x,src,4);return x;
}
static void ha6_put80(unsigned char *dst,unsigned n){memcpy(dst,&n,4);}
static __attribute__((noinline,optimize("no-tree-vectorize"))) int ha6_read(X86Guest *g,unsigned target){
    unsigned f=ha6_reader;
    if(!f)return 0;
    if(!g->mem || g->mem_size<76 || f-g->mem_base>g->mem_size-76 ||
       f>0xffffffffu-75u || 0x03d00200u-f<76u)
        return ha6_slow80(g,target);
    unsigned sp=g->r[4],out,n,cap;
    if(target==0x4083a0u){
        if(g->r[6]!=f)return 0;
        n=cap=4;out=sp-4;
    }else{
        if(target!=0x413e70u || g->r[0]!=f || !g->r[3])return 0;
        out=RD32(g,sp+4);
        if(!out)return 0;
        n=g->r[7];cap=g->r[3];
        if(!n || n>cap)n=cap;
    }
    unsigned char *r=g->mem+(f-g->mem_base);
    unsigned pos=ha6_get80(r+16),total=ha6_get80(r+40),base=ha6_get80(r+4);
    if(pos>total || n>total-pos || base>0xffffffffu-pos)return ha6_slow80(g,target);
    unsigned char *dst=mb_span(g,out,n),*src=mb_span(g,base+pos,n);
    if(!dst || !src)return 0;
    if(n==4)memcpy(dst,src,4);
    else if(n==8)memcpy(dst,src,8);
    else if(n==1)*dst=*src;
    else if(n==2)memcpy(dst,src,2);
    else memcpy(dst,src,n);
    /* Match guest store order, including the case where output overlaps
       the reader. The tag value is fetched after writing reader fields. */
    ha6_put80(r+16,pos+n);ha6_put80(r+32,n);ha6_put80(r+36,n);ha6_put80(r+44,0);
    ha6_put80(r+48,out);ha6_put80(r+52,cap);ha6_put80(r+56,out);ha6_put80(r+72,1);
    if(target==0x4083a0u){
        g->r[0]=g->r[1]=ha6_get80(dst);g->r[4]=sp+4;
    }else{
        g->r[0]=1;g->r[1]=out;g->r[4]=sp+8;
    }
    op_test_sz(g,1,1,4);return 1;
}
unsigned mb_ha6_decode(X86Guest *g,uint32_t data,uint32_t size,uint32_t project){
    const unsigned char *p=mb_span(g,data,size);
    unsigned sp=g->r[4],reader=sp-96u;
    unsigned char *f=mb_span(g,reader,96u);
    if(!f || !p || size<44 || !project || !mb_span(g,project,8) || ha6_reader ||
       memcmp(p,"Hantei6DataFile",16) || RD32(g,data+32)!=0x5254535fu ||
       RD32(g,data+size-4)!=0x444e455fu){
        fprintf(stderr,"[r65-ha6] invalid data=%08X size=%u project=%08X\n",data,size,project);
        return 0;
    }
    const unsigned slots=RD32(g,data+36);
    if(!slots || slots>65536u)return 0;
    memset(f,0,96);WR32(g,reader+4,data);WR32(g,reader+28,2);WR32(g,reader+40,size);
    ha6_reader=reader;ha6_error=0;
    unsigned pos=40,records=0,empty=0,ended=0;
    while(pos<=size-4 && !ha6_error){
        unsigned tag=RD32(g,data+pos);pos+=4;
        if(tag==0x444e455fu){ended=1;break;}
        if(tag!=0x52545350u)continue;
        if(pos>size-8)break;
        unsigned id=RD32(g,data+pos);pos+=4;
        ++records;
        /* The PC constructs then discards a temporary action for empty rows. */
        if(RD32(g,data+pos)==0x444e4550u){++empty;pos+=4;continue;}
        WR32(g,reader+16,pos);
        WR32(g,reader-4,id);WR32(g,reader-8,project);WR32(g,reader-12,reader);
        WR32(g,reader-16,0x40adc4u);
        g->r[4]=reader-16;g->r[0]=id;g->r[2]=project;g->r[3]=4;g->r[6]=reader;g->r[7]=4;
        g_x86_insn=0x40adbfu;
        x86_call(g,0x40a720u);
        unsigned after=RD32(g,reader+16);
        if(g->r[4]!=reader-12 || after<=pos || after>size){ha6_error=1;break;}
        pos=after;
    }
    g->r[4]=sp;ha6_reader=0;
    unsigned ok=ended && !ha6_error;
    fprintf(stderr,"[r65-ha6] project=%08X size=%u rows=%u nonempty=%u pos=%u ok=%u\n",
        project,size,records,records-empty,pos,ok);
    return ok;
}
/* 0046D430 immediately tests EAX. Iterate the same command restrictions
 * without guest dispatch per unrelated row. Let 0046D080 test each hit. */
static unsigned req_scans,req_rows,req_hit;
static int mb_command_rule(X86Guest *g){
    uint32_t sp=g->r[4],actor=g->r[3];
    if(RD32(g,sp)!=0x46d46au || !mb_span(g,actor,0x340) || !mb_span(g,sp-32,40))return 0;
    uint32_t obj=RD32(g,actor+0x33c);
    if(!mb_span(g,obj,104))return 0;
    uint32_t count=RD32(g,obj+96),array=RD32(g,obj+100);
    if(!count || count>16384)return 0;
    const unsigned char *p=mb_span(g,array,28u*count);
    if(!p)return 0;
    uint32_t id=RD32(g,sp+4),result=1,save[4]={g->r[1],g->r[5],g->r[6],g->r[7]};
    ++req_scans;req_rows+=count;
    for(unsigned i=0;i<count;++i){
        uint32_t key;memcpy(&key,p+28*i,4);
        if(key!=id)continue;
        ++req_hit;
        WR32(g,sp-4,save[0]);WR32(g,sp-8,save[1]);WR32(g,sp-12,save[2]);WR32(g,sp-16,save[3]);
        WR32(g,sp-20,array+28*i);WR32(g,sp-24,0x46d403u);
        g->r[0]=result;g->r[1]=obj;g->r[2]=actor;g->r[4]=sp-24;
        g->r[5]=id;g->r[6]=array+28*i;g->r[7]=i;
        g_x86_insn=0x46d3fe;
        x86_call(g,0x46d080u);
        result=g->r[0];
        if(!result)break;
    }
    g->r[0]=result;g->r[1]=save[0];g->r[3]=actor;g->r[4]=sp+4;
    g->r[5]=save[1];g->r[6]=save[2];g->r[7]=save[3];
    return 1;
}
void mb_round_stack(X86Guest *g,uint32_t pc,uint32_t expected){
    static unsigned reports;
    if(reports++<12 || reports%240==0)
        fprintf(stderr,"[r65-stack] call=%08X actual=%08X expected=%08X delta=%d\n",
                pc,g->r[4],expected,(int)(g->r[4]-expected));
    g->r[4]=expected;
}
/* Record the animation and actual sprite request, separately from HUD/backdrop. */
/* PC afterimage history, four actors with 120 records of 32 bytes.
 * 0041B73E uses a forward overlapping REP MOVSD to seed every record
 * from the new pose. A memmove there shifts stale poses from the previous
 * effect instead. 0041B770 does the opposite: 119 backward copies are
 * exactly one overlapping memmove, then replace only the newest pose. */
static int mb_trail52(X86Guest *g,unsigned target){
    const unsigned init=target==0x41b6c0u,sp=g->r[4];
    if(!mb_span(g,sp,init?4:8) || RD32(g,sp)!=(init?0x46e355u:0x46dceau))return 0;
    unsigned slot=g->r[init?0:2],actor=init?g->r[1]:RD32(g,sp+4);
    if(slot>=4 || !actor || !mb_span(g,actor,0x320))return 0;
    unsigned f=RD32(g,actor+0x31c);
    if(!f || !mb_span(g,f,0x3c))return 0;
    unsigned offset=slot*0xf00u,h=0x5595c8u+offset;
    unsigned char *bank=mb_span(g,h,0xf00);
    if(!bank)return 0;
    if(!init)memmove(bank+32,bank,119*32);
    WR32(g,h,RD32(g,actor+0x104));WR32(g,h+4,RD32(g,actor+0x108));
    WR8(g,h+8,RD8(g,actor+0xc));WR8(g,h+9,RD8(g,actor+0x10));
    WR32(g,h+12,RD32(g,actor+0x14));WR32(g,h+16,RD32(g,actor+0x18));
    WR8(g,h+20,RD8(g,actor+0x310));WR32(g,h+24,f);
    unsigned desc=RD32(g,f+0x38);
    WR32(g,h+28,desc);
    if(init){
        /* Copy the full record including the PC's untouched padding. */
        for(unsigned n=32;n<0xf00;n*=2){
            unsigned take=n<0xf00-n?n:0xf00-n;
            memcpy(bank+n,bank,take);
        }
        op_imul32(g,&slot,0xf00u);
        g->r[0]=offset;g->r[1]=0;g->r[2]=desc;
    }else{
        op_test_sz(g,~0u,~0u,4);
        g->r[0]=desc;g->r[1]=RD8(g,h+20);g->r[2]=offset;
    }
    g->r[4]=sp+4;
    return 1;
}
/* 00469170 has a five-entry jump table at 00469348. The lifted unit
 * ended at JMP [EAX*4+469348], before *all* its local targets. Dispatching
 * back into that incomplete unit recursed and ultimately reported a false
 * edge collision. In Sion 434 this selects frame 3 of a three-frame effect;
 * 0045F470 then falls back to the owner's visible idle action indefinitely.
 *
 * Reproduce PC 469183/4691CB/469244/4692BA, including the zoomed viewport,
 * strict inequalities, and optional floor vs bottom-screen clipping.
 * 004F49F0 converts through double, truncating toward zero. */
static unsigned mb_clip_int54(double value){
    if(value>=2147483648.0 || value<=-2147483648.0)return 0x80000000u;
    return (unsigned)(int32_t)value;
}
static int mb_clip_fx54(X86Guest *g){
    static const unsigned retpc[]={0x46af22u,0x46af98u,0x46b00eu,0x46b088u};
    static const int span[]={-40960,40960,-54272,7168};
    unsigned k=g->r[0],sp=g->r[4];
    if(k>=4u || !mb_span(g,sp,28) || RD32(g,sp)!=retpc[k])return 0;
    unsigned xout=RD32(g,sp+16),yout=RD32(g,sp+20);
    if(!xout || !yout || !mb_span(g,xout,4) || !mb_span(g,yout,4))return 0;
    unsigned axis=k>=2,limit=0;
    if(k!=3 || RD32(g,sp+24)==3u){
        unsigned bits=RD32(g,0x54eb74);
        float zoom;memcpy(&zoom,&bits,4);
        unsigned extent=!(bits&0x7fffffffu) ? 0x80000000u :
            (bits&0x7f800000u)==0x7f800000u ? (bits&0x7fffffu?(unsigned)span[k]:0u) :
            mb_clip_int54((1.0/(double)zoom)*(double)span[k]);
        unsigned camera=RD32(g,axis?0x55dec8:0x55dec4);
        limit=camera+extent+(k==0?2048u:k==1?0u-2048u:0u);
        if(k==1)g->r[2]=camera;
    }
    unsigned pos=axis?RD32(g,sp+4):g->r[3];
    int hit=(k&1)?(int32_t)pos>(int32_t)limit:(int32_t)pos<(int32_t)limit;
    if(hit){
        int32_t along=(int32_t)RD32(g,sp+(axis?12:8));
        unsigned cross=0u-RD32(g,sp+(axis?8:12));
        unsigned offset=along?mb_clip_int54(((double)(int32_t)(pos-limit)/along)*(int32_t)cross):0x80000000u;
        if(k==1 || k==2){
            WR32(g,axis?yout:xout,limit-pos);WR32(g,axis?xout:yout,offset);
        }else{
            WR32(g,axis?xout:yout,offset);WR32(g,axis?yout:xout,limit-pos);
        }
        g->r[1]=cross;g->r[2]=(k&1)?xout:yout;
    }
    /* All four callers immediately discard the six arguments and test EAX. */
    g->r[0]=hit;g->r[4]=sp+4;
    return 1;
}
/* PC 45410A draws the effect pool, not the fighters. HA6 uses ordinary
 * character cells for invisible sound and hit controllers. E.g. Sion
 * actions 433/434/436 point at her idle animation with AFAL(1,0).
 * Resolve visibility from the current HA6 pose before any attachment,
 * trail, palette or blend overrides. 419C00 takes the interpolation
 * selector from +1D. Keep that path and all opaque/visible poses intact.
 * 406B58 rejects zero alpha only for nonzero blend: blend zero really
 * is opaque, even though most of those cels store a zero alpha byte. */
static int mb_transparent_fx54(X86Guest *g){
    unsigned p=g->r[0],sp=g->r[4];
    if(p<0x67bdecu || p-0x67bdecu>=1000u*0x33cu || (p-0x67bdecu)%0x33cu ||
       !mb_span(g,p-4,0x33c) || !RD8(g,p-4) || !mb_span(g,sp,4) ||
       RD32(g,sp)!=0x45410fu || RD32(g,0x55d1d0)!=1)return 0;
    unsigned f=RD32(g,p+0x31c);
    if(!f || !mb_span(g,f,32) || RD16(g,f)!=0u || RD16(g,f+2)>=3000u ||
       RD8(g,f+27)-1u>=3u || RD8(g,f+28) || RD8(g,f+29))return 0;
    /* No simulation work here. 45410F overwrites ECX, then EAX before use. */
    g->r[0]=1;g->r[4]=sp+4;
    return 1;
}
static unsigned actor_quads[2],actor_id[2],actor_obj[2];
#ifdef __vita__
/* Count requests for this present separately from the 120-tick debug log.
   Character and effect packets may use the same sheet. Record both the
   first and the last request and whether the HA6 cel was seen at all. */
typedef struct {unsigned n,first,last,hit;} PoseSample42;
static PoseSample42 requests42[2];
void mb_pose_sample42(X86Guest *g,unsigned age,unsigned play){
    extern X86Guest *g_valid_guest;
    extern int d9_frame_count;
    extern void mb_measure40(const char*,int);
    static unsigned visits;
    if(g!=g_valid_guest || g==vs_loader38)return;
    if(!age && visits<3)++visits;
    if(visits>0 && visits<=2 &&
       ((age>=52 && age<84 && !(age&1)) ||
        (play>=1 && play<=31 && (play&1)) ||
        (play>=125 && play<=155 && (play&1)))){
        char msg[256];
        unsigned p[2][7];
        for(unsigned i=0;i<2;i++){
            PoseSample42 *r=requests42+i;
            unsigned b=0x555134+i*0xafc,f=RD32(g,b+0x31c);
            p[i][0]=RD32(g,b+12);p[i][1]=RD32(g,b+16);
            p[i][2]=f && mb_span(g,f,4)?RD16(g,f+2):65535u;
            p[i][3]=r->n;p[i][4]=r->first;p[i][5]=r->last;p[i][6]=r->hit;
        }
        int len=snprintf(msg,sizeof msg,
            "[r65-pose-view] frame=%d age=%u play=%u p1=%u,%u,%u,%u,%u,%u,%u p2=%u,%u,%u,%u,%u,%u,%u\n",
            d9_frame_count,age,play,
            p[0][0],p[0][1],p[0][2],p[0][3],p[0][4],p[0][5],p[0][6],
            p[1][0],p[1][1],p[1][2],p[1][3],p[1][4],p[1][5],p[1][6]);
        if(len>0 && len<(int)sizeof msg)mb_measure40(msg,len);
    }
    memset(requests42,0,sizeof requests42);
}
#endif
static void mb_actor_request(X86Guest *g,uint32_t cmd){
    if(!mb_span(g,cmd,68))return;
    uint32_t owner=RD32(g,cmd+64);
    if(!owner)return;
    for(unsigned i=0;i<2;i++){
        unsigned a=0x555130+i*0xafc,resource=RD32(g,a+0x330);
        if(!mb_span(g,resource,12) || RD32(g,resource+4)!=owner)continue;
        actor_quads[i]++;actor_id[i]=RD32(g,cmd+56);actor_obj[i]=owner;
#ifdef __vita__
        if(g!=vs_loader38){
            PoseSample42 *r=requests42+i;
            unsigned f=RD32(g,a+0x320);
            if(!r->n++)r->first=actor_id[i];
            r->last=actor_id[i];
            if(f && mb_span(g,f,4) && RD16(g,f+2)==actor_id[i])r->hit=1;
        }
#endif
    }
}
static void mb_actor_report(X86Guest *g){
    for(unsigned i=0;i<2;i++){
        unsigned a=0x555134+i*0xafc;
        fprintf(stderr,"[r65-actor] side=%u act=%u frame=%u action_ptr=%08X frame_ptr=%08X xy=%d,%d obj=%08X cg=%08X requests=%u sprite=%u gate=%u\n",
                i,RD32(g,a+12),RD32(g,a+16),RD32(g,a+0x318),RD32(g,a+0x31c),
                (int)RD32(g,a+0x104)/128,(int)RD32(g,a+0x108)/128,RD32(g,a+0x32c),actor_obj[i],actor_quads[i],actor_id[i],RD8(g,0x55d20b));
        actor_quads[i]=0;
    }
    fprintf(stderr,"[r65-rules] scans=%u rows=%u tested=%u\n",req_scans,req_rows,req_hit);
    req_scans=req_rows=req_hit=0;
}

