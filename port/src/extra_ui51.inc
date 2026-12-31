/* EXTRA has a private 640x480 backing sheet. Generate it only on menu
 * entry. No card access, render targets, or allocations on cursor movement. */
static void spot51(int x,int y,unsigned rgb,unsigned a){
    if((unsigned)x>=640 || (unsigned)y>=480)return;
    uint32_t *p=ui48->out+y*640+x;*p=blend48(*p,rgb,a);
}
/* Decode the existing, opaque PC menu plate once on entry. Reuse the
 * reader's tile scratch and 565 cache. No extra file in app0. */
static unsigned join85(unsigned a,unsigned b,unsigned n,unsigned d){
    return ((((a>>11)*n+(b>>11)*(d-n))/d)<<11) |
           (((((a>>5)&63)*n+((b>>5)&63)*(d-n))/d)<<5) |
           (((a&31)*n+(b&31)*(d-n))/d);
}
static int menuPlate85(void){
#ifdef MB_READER_TEST
    FILE *f=fopen("F:/vita_build/ext/0003/MENU_BG.DDS","rb");
#else
    FILE *f=fopen("ux0:data/mbaacc/ext/0003/MENU_BG.DDS","rb");
#endif
    if(!f)return 0;
    unsigned h[32];
    int ok=fread(h,1,sizeof h,f)==sizeof h && h[0]==0x20534444 && h[3]==480 &&
           h[4]==640 && h[21]==0x31545844;
    for(int y=0;ok && y<480;y+=80){
        if(fread(ui48->tile,1,25600,f)!=25600){ok=0;break;}
        const uint16_t *p=ui48->tile;
        for(int j=0;j<80;j+=4)for(int i=0;i<640;i+=4,p+=4){
            unsigned a=p[0],b=p[1],m=p[2]|((unsigned)p[3]<<16);
            uint16_t pal[]={a,b,join85(a,b,a>b?2:1,a>b?3:2),a>b?join85(a,b,1,3):0};
            uint16_t *d=ui48->scene+(y+j)*640+i;
            for(int r=0;r<4;r++,d+=640)for(int k=0;k<4;k++,m>>=2)d[k]=pal[m&3];
        }
    }
    fclose(f);return ok;
}
static void field51(void){
    pendingRoot60=NULL;frameFaces82=0;
    if(ui48->bg!=0x786351 && menuPlate85())ui48->bg=0x786351;
    if(ui48->bg!=0x786351){
        for(int y=0;y<480;y++)for(int x=0;x<640;x++){
            int u=x-320,v=y-210,d=u*u+v*v;
            int t=220-d/545;
            if(t<0)t=0;
            unsigned rgb=blend48(0x0a061a,0x482270,t);
            int q=(y-72)*(y-72)+u*u;
            if(q<59000)rgb=blend48(rgb,0xb084ff,85-q/710);
            if((x+y)%84==0 || (x-y)%84==0)rgb=blend48(rgb,0xb994e6,13);
            ui48->out[y*640+x]=rgb;
        }
        unsigned r=29611;
        for(int i=0;i<460;i++){
            r=r*1664525u+1013904223u;int x=(r>>8)%640;
            r=r*1664525u+1013904223u;int y=(r>>8)%480;
            spot51(x,y,0xf3dcff,64+(r>>25));
            if(i%23==0)for(int j=-3;j<=3;j++){
                spot51(x,y+j,0xe9cdfc,176-j*j*16);spot51(x+j,y,0xe9cdfc,132-j*j*12);
            }
        }
        extraChains60();
        for(int i=0;i<640*480;i++){
            unsigned c=ui48->out[i];ui48->scene[i]=((c>>8)&0xf800)|((c>>5)&0x7e0)|((c>>3)&31);
        }
        ui48->bg=0x786351;
    }
    for(int i=0;i<640*480;i++){
        unsigned c=ui48->scene[i];
        ui48->out[i]=0xff000000|((c&0xf800)<<8)|((c&0x7e0)<<5)|((c&31)<<3);
    }
    extraHeading60((ExtraCanvas60){ui48->out,640,480,640});
}
static void tab51(int y,int h,int active){
    box48(0,y,640,h,0x030924,active?112:72);
    if(active)for(int i=0;i<160;i++)
        box48(4*i,y+6,4,h-12,0xe10010,220-i);
}
static void bottom51(const char *s){
    box48(118,404,404,1,0xd8afff,118);
    center48(415,s,0xf0ddff);
}
