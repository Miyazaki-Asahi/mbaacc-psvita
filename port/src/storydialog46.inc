#include "storylayout55.inc"
/* PC 004C35A0 uses the active holder through the end of its display,
 * independent of the input wait at 7676A0. The text and ruby masks come
 * from the same FONTL and FONTS files as 0041E10A. */
typedef struct {uint16_t sjis;unsigned char mask[200];} StoryGlyph46;
static const StoryGlyph46 alphabet46[]={
#include "storyglyph46.inc"
};
typedef struct {unsigned hash;int16_t index,dx;unsigned char bits[8];} StoryRuby47;
static const StoryRuby47 ruby47[]={
#include "storyruby47.inc"
};
/* At native scale a 20px PC cell covers 22.625 display pixels.
   Keep the 24px language-bank glyphs through the last GXM sample. */
#if defined(MB_VITA) || defined(MB_CN_TEST)
#define STORY_HI86 1
static unsigned story_pixels46[672*120];
#else
static unsigned story_pixels46[576*96];
#endif
static const StoryGlyph46 *story_glyph46(unsigned key){
    unsigned l=0,h=sizeof alphabet46/sizeof alphabet46[0];
    while(l<h){
        unsigned i=(l+h)/2;
        if(alphabet46[i].sjis==key)return alphabet46+i;
        if(alphabet46[i].sjis<key)l=i+1;else h=i;
    }
    return NULL;
}
typedef struct {int slot,w,h;float u,v;} StoryArt51;
typedef struct {
    int y,x,w,h,srcw,right;
    unsigned opacity,with_face,ending;
    StoryArt51 actor,name,frame,mark,listener,listener_name;
    unsigned side,unison,full86;
    int last_x,last_y,finished,rows,mark_x;
} StoryPanel46;
static unsigned ink47(const StoryGlyph46 *gl,unsigned k){
    return (gl->mask[k>>1]>>(4-4*(k&1)))&15;
}
static void story_letters47(const StoryGlyph46 *gl,unsigned *dst,unsigned cell){
    /* Resample each cell before submission. Scaling the whole string
       through GXM's point sampler used to erase thin vertical strokes. */
    for(unsigned y=0;y<20;y++,dst+=576){
        unsigned at=y*20;
        if(cell==20){
            for(unsigned x=0;x<20;x++){
                unsigned a=ink47(gl,at+x);
                if(a)dst[x]=0xffffffu|((a*17u)<<24);
            }
        }else{
            unsigned pos=0;
            for(unsigned x=0;x<cell;x++){
                unsigned sum=0,end=(x+1)*20;
                while(pos<end){
                    unsigned j=pos/cell,next=(j+1)*cell;
                    if(next>end)next=end;
                    sum+=ink47(gl,at+j)*(next-pos);pos=next;
                }
                if(sum)dst[x]=0xffffffu|(((sum*17u+10)/20)<<24);
            }
        }
    }
}
static int story_prepare46(X86Guest *g,StoryPanel46 *panel){
    unsigned scene=RD32(g,0x55d1d0);
    if((scene!=1 && scene!=9 && scene!=10) || RD32(g,0x562a74)!=0x10 || !RD32(g,0x76e7f0))return 0;
    unsigned i=RD32(g,0x768b54);
    /* Scene 9 is shared. 004C6CF2 marks a loaded arcade START script
       with FF. Its MD/MG holders need the same window as battle dialogue.
       Staff roll still ignores stale faces while waiting for XM holder 4. */
    if(i>=5)return 0;
    if(scene==9 && i!=4 && RD32(g,0x5585fc)!=0xffu){
#ifdef MB_VITA
        extern int mb_story_review86(void);
        if(!mb_story_review86())return 0;
#else
        return 0;
#endif
    }
    unsigned rec=0x767738+i*0x58;
    if(!RD32(g,rec))return 0;
    unsigned total=RD32(g,rec+36),visible=RD32(g,rec+20),ptr=RD32(g,rec+84);
    if(!ptr || !total || total>255)return 0;
    if(visible>total)visible=total;
    const unsigned char *text=mb_span(g,ptr,2*total);
    if(!text)return 0;
    unsigned rows=1,maxw=0,x=0,hash=2166136261u;
    for(unsigned j=0;j<total;j++){
        unsigned key=256u*text[2*j]+text[2*j+1];
        hash=(hash^text[2*j])*16777619u;hash=(hash^text[2*j+1])*16777619u;
        if(key==0xd0a){rows++;x=0;continue;}
        x++;if(x>maxw)maxw=x;
    }
    if(!maxw || maxw>28 || rows>4)return 0;
    unsigned l=0,h=sizeof ruby47/sizeof ruby47[0],count=h;
    while(l<h){
        unsigned m=(l+h)/2;
        if(ruby47[m].hash<hash)l=m+1;else h=m;
    }
    unsigned cn=0;
#if defined(__vita__) || defined(MB_CN_TEST)
    extern int mb_chinese50(void);
    extern const unsigned char *mb_cn_glyph50(unsigned);
#ifdef MB_VITA
    extern int mb_language60(void);
    cn=mb_language60();
    if(cn && !mb_cn_glyph50(0x8140))cn=0;
#else
    cn=mb_chinese50() && mb_cn_glyph50(0x8140)!=NULL;
#endif
#endif
    if(cn)l=count;
    static unsigned last_total,last_shown,last_cell,last_cn50,last_full86;
    static unsigned char last[512];
    int same=cn==last_cn50 && total==last_total && speakCell55(maxw)==last_cell && !memcmp(text,last,2*total);
    unsigned full=0;
#ifdef STORY_HI86
    /* Missing glyph? Keep the PC fallback for this whole line, and its
       ruby coordinates, rather than switching metrics during a reveal. */
    if(same)full=last_full86;
    else if(cn){
        full=1;
        for(unsigned j=0;j<total;j++){
            unsigned key=256u*text[2*j]+text[2*j+1];
            if(key!=0xd0a && !mb_cn_glyph50(key)){full=0;break;}
        }
    }
#endif
    int annotated=l<count && ruby47[l].hash==hash;
    /* The PC initializes MG holders at (64,54), not beside the face.
       XM holder 4 is the ending caption, initialized at (64,346). */
    unsigned with_face=i<4 && (RD32(g,rec+72)!=0 || RD32(g,rec+64)!=0);
    int left=speakX55,right=left+speakSpan55(maxw);
    unsigned cell=speakCell55(maxw),width=maxw*cell,pitch=rows==4?24:32;
    unsigned text_h=rows*pitch;
    unsigned phase=RD32(g,0x54c948),opacity=255;
    if(phase==0xc350 || phase==0xc351)opacity=RD32(g,0x76765c);
    else if(RD32(g,0x768b20) && RD32(g,0x767660))opacity=RD32(g,0x767660);
    if(opacity>255)opacity=255;
    *panel=(StoryPanel46){.y=i==4?324:winY55,.x=left,.w=width,.h=text_h,.srcw=width,.right=right,
        .opacity=opacity,.with_face=with_face,.rows=rows,.ending=i==4,
        .side=i&1,.unison=i<4 && RD32(g,rec+72)==2,
        .last_x=left+x*cell,.last_y=speakTop55(rows)+(rows-1)*speakPitch55(rows),
        .finished=visible==total,.mark_x=440+24*((RD32(g,0x768b18)>>3)%3)};
    panel->full86=full;
    if(full){panel->srcw=24*maxw;panel->h=rows*(rows==4?30:40);}
    int reset=!same || visible<last_shown;
    if(reset || visible!=last_shown){
        if(reset || !full)memset(story_pixels46,0,full?672*120*4:576*96*4);
        unsigned row=0,col=0;
        for(unsigned j=0;j<visible;j++){
            unsigned key=256u*text[2*j]+text[2*j+1];
            if(key==0xd0a){row++;col=0;continue;}
#ifdef STORY_HI86
            if(full){
                if(reset || j>=last_shown){
                    unsigned step=rows==4?30:40;
                    unsigned *dst=story_pixels46+(row*step+(step-24)/2)*672+24*col;
                    const unsigned char *in=mb_cn_glyph50(key);
                    for(unsigned a=0;a<24;a++,dst+=672){
                        for(unsigned b=0;b<24;b+=2){
                            unsigned k=*in++;
                            dst[b]=0xffffffu|((k>>4)*0x11000000u);
                            dst[b+1]=0xffffffu|((k&15)*0x11000000u);
                        }
                    }
                }
                col++;continue;
            }
#endif
            const StoryGlyph46 *gl=story_glyph46(key);
#if defined(__vita__) || defined(MB_CN_TEST)
            StoryGlyph46 local;
            const unsigned char *raw=cn?mb_cn_glyph50(key):NULL;
            if(raw){
                /* 24 px source -> 20 px story mask. Sample at pixel centers. */
                for(unsigned a=0;a<20;a++)for(unsigned b=0;b<20;b+=2){
                    unsigned idx=24*((a*6+3)/5),x=idx+(b*6+3)/5,z=idx+(b*6+9)/5;
                    unsigned high=raw[x/2]>>(x&1?0:4),low=raw[z/2]>>(z&1?0:4);
                    local.mask[10*a+b/2]=(high<<4)|(low&15);
                }
                gl=&local;
            }
#endif
            unsigned y=row*pitch;
            unsigned *dst=story_pixels46+(y+(annotated&&pitch==32?10:(pitch-20)/2))*576+col*cell;
            if(gl)story_letters47(gl,dst,cell);
            while(l<count && ruby47[l].hash==hash && ruby47[l].index==(int)j){
                const StoryRuby47 *r=&ruby47[l++];
                int rx=(int)(col*cell+cell/2)-4+r->dx;
                if(pitch<32 || rx<0 || rx+8>(int)width)continue;
                for(unsigned a=0;a<8;a++)for(unsigned b=0;b<8;b++)
                    if(r->bits[a]&(128u>>b))story_pixels46[(y+a)*576+rx+b]=0xffffffffu;
            }
            col++;
        }
        last_full86=full;
        memcpy(last,text,2*total);last_total=total;last_shown=visible;last_cell=cell;last_cn50=cn;
        mb_gpu_dirty(D9_TEX_MAX+1);
    }
    if(mb_gpu_upload(D9_TEX_MAX+1,(const unsigned char*)story_pixels46,full?672:576,full?120:96,full?2688:2304))return 1;
#if defined(__vita__) && defined(MB_GXM) || defined(MB_DIALOG72_TEST)
    /* Large stages can leave too little streaming space for the 216 KiB
       mask. Use a separately bound mask before falling back to PC packets. */
#if defined(MB_VITA)
    if(full){
        extern int mb_story_upload86(const unsigned char *);
        return mb_story_upload86((const unsigned char*)story_pixels46);
    }
#endif
    extern int mb_story_upload72(const unsigned char *);
    return mb_story_upload72((const unsigned char*)story_pixels46);
#else
    return 0;
#endif
}
static void story_box46(int id,float x,float y,float w,float h,float u,float v,unsigned tint){
    const D9Vertex q[4]={{x,y,0,1,tint,0,0,0},{x+w,y,0,1,tint,0,u,0},
        {x,y+h,0,1,tint,0,0,v},{x+w,y+h,0,1,tint,0,u,v}};
    mb_gpu_draw(id,q,1);
}
static unsigned story_tint51(unsigned argb,unsigned fade){
    return (argb&0xffffffu)|((((argb>>24)*fade+127)/255)<<24);
}
/* Panel and fallback rules share the renderer's frame-latched width. */
static inline int storyInset117(void){
#if (defined(__vita__) && defined(__arm__)) || defined(MB_STORY_WIDE117_TEST)
    extern int mb_present_wide117(void);
    return mb_present_wide117()?104:0;
#else
    return 0;
#endif
}
/* Clip translated faces at the visible edge, preserving mirrored UVs. */
static void story_slice55(const StoryArt51 *a,int x,int y,int w,int h,
                          int sx,int sy,int sw,int sh,unsigned tint,int edge){
    if(!a->w || !a->h || w<=0 || h<=0)return;
    float u=a->u/a->w,v=a->v/a->h;
    float l=sx*u,t=sy*v,r=(sx+sw)*u,b=(sy+sh)*v;
    if(x>=640+edge || y>=480 || x+w<=-edge || y+h<=0)return;
    if(x< -edge){l+=(r-l)*(-edge-x)/w;w+=x+edge;x= -edge;}
    if(x+w>640+edge){r=l+(r-l)*(640+edge-x)/w;w=640+edge-x;}
    if(y<0){t+=(b-t)*(-y)/h;h+=y;y=0;}
    if(y+h>480){b=t+(b-t)*(480-y)/h;h=480-y;}
    D9Vertex q[4]={{x,y,0,1,tint,0,l,t},{x+w,y,0,1,tint,0,r,t},
        {x,y+h,0,1,tint,0,l,b},{x+w,y+h,0,1,tint,0,r,b}};
    mb_gpu_draw(a->slot,q,1);
}
/* 004C3D4C anchors the original canvas, not a fixed 256px square.
 * Nero and a few wide expressions use 512x256. Mirror only the face
 * and the fading rule. Lettering on the right must still read normally. */
static void story_face72(const StoryPanel46 *p,const StoryArt51 *face,
                         const StoryArt51 *label,unsigned side,unsigned dim,int edge){
    unsigned ink=story_tint51(dim?0xff606060u:0xffffffffu,p->opacity);
    int offset=dim?16:0,dx=side?edge:-edge;
    if(face->w>=64 && face->w<=512 && face->h>=64 && face->h<=256){
        int cx=dx+(side?544+offset:96-offset);
        story_slice55(face,cx-face->w/2,480-face->h+offset,face->w,face->h,
                      side?face->w:0,0,side?-face->w:face->w,face->h,ink,edge);
    }
    if(!label->w)return;
    story_slice55(label,dx+(side?640-nameX55-128:nameX55),nameY55,128,32,0,0,label->w,label->h,ink,edge);
    if(p->frame.w)story_slice55(&p->frame,dx+(side?384:0),lineY55,256,2,side?128:0,208,side?-128:128,2,ink,edge);
    else story_box46(-1,dx+(side?486:0),lineY55,154,2,0,0,ink);
}
static void rule_quad72(D9Vertex *q,int x,int y,int w,int end,int bottom,int h,unsigned c){
    q[0]=(D9Vertex){x,y,0,1,c,0,0,0};q[1]=(D9Vertex){x+w,y,0,1,c,0,0,0};
    q[2]=(D9Vertex){end,y+h,0,1,c,0,0,0};q[3]=(D9Vertex){end+bottom,y+h,0,1,c,0,0,0};
}
static void story_rule72(const StoryPanel46 *p,unsigned white,int edge){
    int y=p->y+134;
    if(!p->with_face){story_box46(-1,-edge,y,640+2*edge,2,0,0,white);return;}
    /* No valid ST_WIN this frame. Leave the same notch in the rule and
       fill only below the translucent rectangle to avoid a dark seam. */
    int l=p->side?640+edge-tailX55-28:tailX55-edge,r=l+28,tip=p->side?r-2:l;
    D9Vertex q[20];
    rule_quad72(q,-edge,y,l+edge,-edge,l+edge,2,white);
    rule_quad72(q+4,r,y,640+edge-r,r,640+edge-r,2,white);
    rule_quad72(q+8,l+(p->side?4:0),y+10,24,tip,2,52,story_tint51(0x89000000u,p->opacity));
    rule_quad72(q+12,l,y,2,tip,2,62,white);
    rule_quad72(q+16,r-2,y,2,tip,2,62,white);
    mb_gpu_draw(-1,q,5);
}
static void story_draw46(const StoryPanel46 *p){
    int y=p->y,ty=y-winY55+speakTop55(p->rows)-6;
    unsigned a=p->opacity;
    if(!a)return;
    unsigned white=story_tint51(0xffffffffu,a);
    int edge=storyInset117(),span=640+2*edge;
    /* Epilogue text and page marks stay on the original centred grid. */
    int inset=p->ending?0:edge;
    /* ST_WIN00.DDS has an unscaled 128px central slice with the
       pointer at (50,134). The narrow sides may be extended freely. */
    if(p->frame.w){
        if(p->with_face && p->side){
            story_slice55(&p->frame,-edge,y,span-160,144,96,0,32,144,white,edge);
            story_slice55(&p->frame,480+edge,y,128,200,128,0,-128,200,white,edge);
            story_slice55(&p->frame,608+edge,y,32,144,0,0,32,144,white,edge);
        }else if(p->with_face){
            story_slice55(&p->frame,-edge,y,32,144,0,0,32,144,white,edge);
            story_slice55(&p->frame,32-edge,y,128,200,0,0,128,200,white,edge);
            story_slice55(&p->frame,160-edge,y,span-160,144,96,0,32,144,white,edge);
        }else story_slice55(&p->frame,-edge,y,span,144,0,0,32,144,white,edge);
    }else{
        /* The original texture may not yet have a slot on a streamed
           frame. Retain legibility while waiting for the real packet. */
        story_box46(-1,-edge,y,span,144,0,0,story_tint51(0x89000000u,a));
        story_box46(-1,-edge,y+8,span,2,0,0,white);
        story_rule72(p,white,edge);
    }
    if(p->with_face){
        story_face72(p,&p->listener,&p->listener_name,p->side^1,!p->unison,edge);
        story_face72(p,&p->actor,&p->name,p->side,0,edge);
    }
    float u=p->srcw/(p->full86?672.f:576.f),v=p->h/(p->full86?120.f:96.f);
    int height=p->rows*speakPitch55(p->rows);
    story_box46(D9_TEX_MAX+1,p->x-inset+1,ty+1,p->w,height,u,v,story_tint51(0xff404040u,a));
    story_box46(D9_TEX_MAX+1,p->x-inset,ty,p->w,height,u,v,white);
    if(p->finished && p->mark.w)
        story_slice55(&p->mark,p->last_x-inset,p->last_y+y-winY55,24,24,p->mark_x,488,24,24,white,edge);
}
