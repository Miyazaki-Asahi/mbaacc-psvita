/* MBAACC's 22 Winsock imports (reports/import_abi.csv). Only create a
   network endpoint when the guest requests one. Sockets are nonblocking,
   identified by guest tokens. No host descriptors or pointers cross the ABI. */
#include <psp2/sysmodule.h>
#include <psp2/net/net.h>
#include <psp2/kernel/processmgr.h>
typedef struct {
    int fd,open,watch,connecting,listening;
    unsigned hwnd,message,events,sent;
} MbSocket46;
static MbSocket46 peers46[16];
static int ep46=-1,net46,last46;
static void *pool46;
static int fail46(int error){last46=error;return -1;}
static int result46(int r){
    if(r>=0)return r;
    unsigned code=(unsigned)r;
    if(r==-1)code=(unsigned)*sceNetErrnoLoc();
    code&=255;
    if(code==36||code==37)code=35;
    return fail46(code>=1 && code<100?10000+(int)code:10050);
}
static int start46(void){
    if(net46)return 1;
    if(sceSysmoduleIsLoaded(SCE_SYSMODULE_NET)!=0 && sceSysmoduleLoadModule(SCE_SYSMODULE_NET)<0)return 0;
    void *data=malloc(256*1024);
    if(!data)return 0;
    SceNetInitParam init={data,256*1024,0};
    int r=sceNetInit(&init);
    if(r<0){
        free(data);
        if((r&255)!=SCE_NET_EBUSY && (r&255)!=SCE_NET_EALREADY && (r&255)!=SCE_NET_EEXIST)return 0;
    }else pool46=data;
    net46=1;
    ep46=sceNetEpollCreate("MBAACC",0);
    return 1;
}
static int take46(int fd){
    if(fd<0)return result46(fd);
    int one=1;
    int r=sceNetSetsockopt(fd,SCE_NET_SOL_SOCKET,SCE_NET_SO_NBIO,&one,sizeof one);
    if(r<0){sceNetSocketClose(fd);return result46(r);}
    for(int j=0;j<16;j++)if(!peers46[j].open){
        peers46[j]=(MbSocket46){.fd=fd,.open=1};return j+1;
    }
    sceNetSocketClose(fd);return fail46(10024);
}
static int close46(MbSocket46 *s){
    if(s->watch)sceNetEpollControl(ep46,SCE_NET_EPOLL_CTL_DEL,s->fd,NULL);
    int fd=s->fd;memset(s,0,sizeof *s);
    return result46(sceNetSocketClose(fd));
}
static int watch46(MbSocket46 *s){
    if(ep46<0)return fail46(10050);
    if(s->watch){sceNetEpollControl(ep46,SCE_NET_EPOLL_CTL_DEL,s->fd,NULL);s->watch=0;}
    if(!s->events)return 0;
    SceNetEpollEvent ev={0};
    ev.data.u32=(unsigned)(s-peers46)+1;
    ev.events=SCE_NET_EPOLLERR|SCE_NET_EPOLLHUP;
    if(s->events&(1|8|32))ev.events|=SCE_NET_EPOLLIN;
    if(s->events&(2|16))ev.events|=SCE_NET_EPOLLOUT;
    int r=sceNetEpollControl(ep46,SCE_NET_EPOLL_CTL_ADD,s->fd,&ev);
    if(r<0)return result46(r);
    s->watch=1;return 0;
}
static int poll46(X86Guest *g,unsigned p,unsigned filter,unsigned low,unsigned high,unsigned remove){
    if(ep46<0 || !p || !X86PTR(g,p,28))return 0;
    SceNetEpollEvent ready[16];
    int n=sceNetEpollWait(ep46,ready,16,0);
    for(int j=0;j<n && j<16;j++){
        unsigned token=ready[j].data.u32,flags=ready[j].events;
        if(!token||token>16)continue;
        MbSocket46 *s=peers46+token-1;
        if(!s->open || !s->watch || (filter && filter!=s->hwnd) ||
           ((low||high) && (s->message<low||s->message>high)))continue;
        unsigned pending=0;
        if(flags&SCE_NET_EPOLLIN)pending|=s->listening?8u:1u;
        if(flags&SCE_NET_EPOLLOUT)pending|=s->connecting?16u:2u;
        if(flags&(SCE_NET_EPOLLHUP|SCE_NET_EPOLLERR))pending|=s->connecting?16u:32u;
        pending&=s->events&~s->sent;
        if(!pending)continue;
        unsigned event=pending&-pending,error=0;
        if(event==16 || (flags&SCE_NET_EPOLLERR)){
            int code=0;unsigned size=sizeof code;
            if(sceNetGetsockopt(s->fd,SCE_NET_SOL_SOCKET,SCE_NET_SO_ERROR,&code,&size)<0)code=50;
            if(code)error=10000u+((unsigned)code&255);
        }
        memset(X86PTR(g,p,28),0,28);
        WR32(g,p,s->hwnd);WR32(g,p+4,s->message);WR32(g,p+8,token);
        WR32(g,p+12,event|(error<<16));WR32(g,p+16,sceKernelGetProcessTimeLow()/1000u);
        if(remove&1){s->sent|=event;if(event==16)s->connecting=0;}
        return 1;
    }
    return 0;
}
static int addr46(X86Guest*g,unsigned a,unsigned len,SceNetSockaddrIn *p){
    if(!a||len<16||!X86PTR(g,a,16)||RD16(g,a)!=2)return 0;
    memset(p,0,16);p->sin_len=16;p->sin_family=2;
    memcpy((unsigned char*)p+2,X86PTR(g,a+2,6),6);
    return 1;
}
/* Winsock hostent lives entirely in the emulated process. Keep its
   lifetime separate from inet_ntoa's temporary string. */
static int host46(X86Guest *g,unsigned id,unsigned a,unsigned b,unsigned c){
    static unsigned base46;
    extern uint32_t hle_heap_alloc(uint32_t);
    extern uint32_t hle_heap_size(uint32_t);
    char host[256]={0};SceNetInAddr ip={0};
    if(!a){fail46(10014);return 0;}
    if(id==199){
        for(unsigned j=0;j<255;j++){
            if(!X86PTR(g,a+j,1)){fail46(10014);return 0;}
            host[j]=(char)RD8(g,a+j);
            if(!host[j])break;
        }
        if(!host[0] || host[254]){fail46(11001);return 0;}
    }else{
        if(b!=4 || c!=2 || !X86PTR(g,a,4)){fail46(10014);return 0;}
        memcpy(&ip,X86PTR(g,a,4),4);
    }
    if(id==203 || sceNetInetPton(2,host,&ip)!=1){
        int rid=sceNetResolverCreate("MBAA DNS",NULL,0);
        if(rid<0){fail46(11001);return 0;}
        int r=(id==199)?sceNetResolverStartNtoa(rid,host,&ip,500000,1,0):
                         sceNetResolverStartAton(rid,&ip,host,sizeof host-1,500000,1,0);
        sceNetResolverDestroy(rid);
        if(r<0){fail46(11001);return 0;}
    }
    if(!base46 || hle_heap_size(base46)<288)base46=hle_heap_alloc(288);
    unsigned p=base46;
    if(!p || !X86PTR(g,p,288)){fail46(10055);return 0;}
    memset(X86PTR(g,p,288),0,288);
    WR32(g,p,p+32);WR32(g,p+4,p+16);WR16(g,p+8,2);WR16(g,p+10,4);
    WR32(g,p+12,p+20);WR32(g,p+20,p+28);
    memcpy(X86PTR(g,p+28,4),&ip,4);memcpy(X86PTR(g,p+32,256),host,256);
    return (int)p;
}
static int socket46(X86Guest *g,unsigned id){
    unsigned sp=g->r[4];
    if(!X86PTR(g,sp,32))return fail46(10014);
    unsigned a=RD32(g,sp+4),b=RD32(g,sp+8),c=RD32(g,sp+12),d=RD32(g,sp+16);
    unsigned e=RD32(g,sp+20),f=RD32(g,sp+24);
    void *buf;
    if(id==210){ /* WSAStartup. A menu visit alone does not initiate networking. */
        if(!b || !X86PTR(g,b,400))return 10014;
        memset(X86PTR(g,b,400),0,400);WR16(g,b,a);WR16(g,b+2,0x202);return 0;
    }
    if(id==211){for(int j=0;j<16;j++)if(peers46[j].open)close46(&peers46[j]);return 0;}
    if(id==202)return last46;
    if(id==194||id==206)return ((a&255)<<8)|((a>>8)&255);
    if(!start46()){fail46(10050);return (id==199||id==203||id==209)?0:-1;}
    if(id==199||id==203)return host46(g,id,a,b,c);
    if(id==200){
        uint32_t val;char *ip=(char*)X86PTR(g,a,16);
        if(!a || !ip || !memchr(ip,0,16) || sceNetInetPton(2,ip,&val)!=1)return fail46(10022);
        return (int)val;
    }
    if(id==209){
        static unsigned scratch46;
        extern uint32_t hle_heap_alloc(uint32_t);
        extern uint32_t hle_heap_size(uint32_t);
        if(!scratch46 || hle_heap_size(scratch46)<16)scratch46=hle_heap_alloc(16);
        if(!scratch46 || !X86PTR(g,scratch46,16))return 0;
        if(!sceNetInetNtop(2,&a,(char*)X86PTR(g,scratch46,16),16))return 0;
        return (int)scratch46;
    }
    if(id==213){
        if(a!=2 || (b!=1 && b!=2) || (c && c!=(b==1?6:17)))return fail46(10047);
        return take46(sceNetSocket("MBAACC",2,b,0));
    }
    if(!a || a>16 || !peers46[a-1].open)return fail46(10038);
    MbSocket46 *s=peers46+a-1;
    int fd=s->fd,r;
    SceNetSockaddrIn name={0};unsigned size=16;
    SceNetSockaddr *sa=(SceNetSockaddr*)&name;
    switch(id){
    case 201:return close46(s);
    case 212:return result46(sceNetShutdown(fd,b));
    case 204:
        s->hwnd=b;s->message=c;s->events=d;s->sent=0;
        return watch46(s);
    case 195:
        r=result46(sceNetListen(fd,b>16?16:b));if(!r)s->listening=1;return r;
    case 196:case 214:
        if(!addr46(g,b,c,&name))return fail46(10014);
        if(id==196)return result46(sceNetBind(fd,sa,size));
        s->sent&=~18u;
        r=result46(sceNetConnect(fd,sa,size));
        s->connecting=(r==0 || last46==10035);return r;
    case 198:case 208:{
        unsigned p=id==198?b:e,n=id==198?c:f;
        if(p&&(!n||!X86PTR(g,n,4)||RD32(g,n)<16||!X86PTR(g,p,16)))return fail46(10014);
        if(id==198){s->sent&=~8u;r=take46(sceNetAccept(fd,sa,&size));}
        else {
            if(!b||!(buf=X86PTR(g,b,c)))return fail46(10014);
            s->sent&=~1u;r=result46(sceNetRecvfrom(fd,buf,c,d&2,sa,&size));
        }
        if(r>=0 && p){memcpy(X86PTR(g,p,16),&name,16);WR16(g,p,2);WR32(g,n,16);}
        return r;
    }
    case 205:{
        if(!b || c!=1 || !d || !e || !X86PTR(g,b,8) || !X86PTR(g,d,4) || !X86PTR(g,e,4) || f || RD32(g,sp+28))return fail46(10045);
        unsigned p=RD32(g,b+4),len=RD32(g,b);
        if(!p || !(buf=X86PTR(g,p,len)))return fail46(10014);
        s->sent&=~1u;r=result46(sceNetRecv(fd,buf,len,RD32(g,e)&2));
        WR32(g,d,r<0?0:r);WR32(g,e,0);return r<0?-1:0;
    }
    case 193:case 197:case 207:
        if(!b || !(buf=X86PTR(g,b,c)))return fail46(10014);
        if(id==197){s->sent&=~1u;return result46(sceNetRecv(fd,buf,c,d&2));}
        if(id==207 && !addr46(g,e,f,&name))return fail46(10014);
        r=result46(id==193?sceNetSend(fd,buf,c,0):sceNetSendto(fd,buf,c,0,sa,16));
        if(r<0 && last46==10035)s->sent&=~2u;
        return r;
    default:return fail46(10045);
    }
}

