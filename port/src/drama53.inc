/* The MOD supplies its own line breaks, nameplates, fixed signs and
 * simultaneous dialogue columns. Never move an overlapping voice above
 * the video, and never truncate a comment to fit a static dialogue row. */
typedef struct {unsigned pos;unsigned short w,h;} DramaArt53;
typedef struct {unsigned pos;unsigned short x,y,w,h;} DramaStamp57;
/* endx,endy store the static page mark, or first/count for video glyphs. */
typedef struct {unsigned short name,line,cols,face,endx,endy;} DramaLine53;
typedef struct {unsigned short art,fixed;} DramaNote53;
typedef struct {unsigned start,bg,pos;} DramaScene53;
typedef struct {unsigned short first,scene,count;} DramaMap53;
#include "drama_data53.inc"
#ifdef __vita__
extern void mb_radio_wide53(int);
#define DRAMA_FILE53 "app0:/drama53.bin"
#else
static void mb_radio_wide53(int on){(void)on;}
#define DRAMA_FILE53 "build/drama53.bin"
#endif
static FILE *dramaFile53;
static unsigned dramaKeys53[16],dramaHead53;
static void dramaOpen53(void){
    char sig[8];
    dramaFile53=openBank81(DRAMA_FILE53,"DRAMA057",dramaBytes53,dramaBytes53);
    if(!dramaFile53)return;
    if(load48(dramaFile53,0,sig,8) && !memcmp(sig,"DRAMA057",8))return;
    closeBank81(dramaFile53);dramaFile53=NULL;
}
/* No new heap allocation. During video the decoder owns the output, leaving
 * the static 640x480 RGB565 background buffer free to cache subtitle masks. */
static int dramaUnpack54(unsigned id,unsigned char *dst,unsigned bytes){
    const DramaArt53 *a=dramaArt53+id;
    unsigned end=id+1<COUNT50(dramaArt53)?a[1].pos:dramaInkEnd57;
    if(end<=a->pos || end>dramaInkEnd57 || end-a->pos>bytes || bytes>16384)return 0;
    unsigned n=end-a->pos;
    if(n==bytes)return load48(dramaFile53,a->pos,dst,n);
    unsigned char *packed=(unsigned char *)ui48->tile+16384;
    if(!load48(dramaFile53,a->pos,packed,n))return 0;
    unsigned j=0,k=0;
    while(j<n){
        unsigned code=packed[j++],count=(code&127)+1;
        if(count>bytes-k)return 0;
        if(code&128)memset(dst+k,0,count);
        else{
            if(count>n-j)return 0;
            memcpy(dst+k,packed+j,count);j+=count;
        }
        k+=count;
    }
    return k==bytes;
}
static const unsigned char *dramaInk53(unsigned id,int movie){
    const DramaArt53 *a=dramaArt53+id;
    unsigned bytes=a->w*a->h/2;
    if(!bytes || bytes>sizeof ui48->tile)return NULL;
    unsigned char *q=(unsigned char *)ui48->tile;
    if(movie){
        for(unsigned j=0;j<16;j++)
            if(dramaKeys53[j]==id)return (unsigned char *)ui48->scene+32768*j;
        unsigned k=dramaHead53++&15;
        q=(unsigned char *)ui48->scene+32768*k;
        dramaKeys53[k]=0;ui48->bg=~0u;
        if(!dramaUnpack54(id,q,bytes))return NULL;
        dramaKeys53[k]=id;return q;
    }
    return dramaUnpack54(id,q,bytes)?q:NULL;
}
static void dramaClip57(unsigned id,int x,int y,int movie,unsigned color,unsigned stop){
    if(!id || id>=COUNT50(dramaArt53))return;
    const DramaArt53 *a=dramaArt53+id;
    const unsigned char *q=dramaInk53(id,movie);
    if(!q)return;
    /* The retry prompt is a packed mask in drama53.bin. Its two 8px
       symbols are 70 columns apart. Do not change cached subtitle bytes. */
    int swap=id==dramaLabels53[8] && a->w==250 && crossReader109();
    int first=x<0?-x:0,last=x+a->w>639?639-x:a->w;
    for(int j=0;j<a->h;j++,q+=a->w/2){
        if((unsigned)(y+j)>=479)continue;
        int limit=last;
        if(stop && j>=(int)(stop>>10)){
            if(j>=(int)(stop>>10)+21)break;
            if(limit>(int)(stop&1023))limit=stop&1023;
        }
        for(int i=first;i<limit;i++){
            int col=i;
            if(swap){
                if(i>=125 && i<133)col+=70;
                else if(i>=195 && i<203)col-=70;
            }
            unsigned a=((q[col>>1]>>((col&1)?0:4))&15)*17;
            if(!a)continue;
            uint32_t *p=ui48->out+640*(y+j)+x+i;
            p[641]=blend48(p[641],0,a);*p=blend48(*p,color,a);
        }
    }
}
static void dramaMask53(unsigned id,int x,int y,int movie,unsigned color){
    dramaClip57(id,x,y,movie,color,0);
}
static const DramaScene53 *dramaScene57(const DramaMap53 *m,unsigned ms){
    if(!m->count)return NULL;
    const DramaScene53 *a=dramaScenes53+m->scene;
    if(a->start>ms)return NULL;
    for(unsigned i=1;i<m->count && a[1].start<=ms;i++)a++;
    return a;
}
static void dramaStill57(const DramaMap53 *m,unsigned ms){
    const DramaScene53 *a=dramaScene57(m,ms);
    if(a && a->pos){
        /* Different native stages may share one fallback painting. Key
         * this cache by byte offset, never by that shared fallback ID. */
        unsigned key=0x80000000u|a->pos;
        if(ui48->bg!=key){
            ui48->bg=~0u;
            if(load48(dramaFile53,a->pos,ui48->scene,sizeof ui48->scene))ui48->bg=key;
        }
        if(ui48->bg==key){
            for(unsigned j=0;j<640*480;j++){
                unsigned c=ui48->scene[j];
                ui48->out[j]=0xff000000u|((c&0xf800)<<8)|((c&0x7e0)<<5)|((c&31)<<3);
            }
            return;
        }
    }
    if(a && a->bg)paint50(0,0,a->bg);else paper48(127);
}
/* Video has only two speaker plates. The tile cache leaves 90 KiB free.
 * Keep their original outlines without seeking the card on every frame. */
static void dramaStamp57(unsigned id,int x,int y,int movie){
    if(!id || id>=COUNT50(dramaStamps57))return;
    const DramaStamp57 *a=dramaStamps57+id;
    x+=a->x;y+=a->y;
    unsigned bytes=2u*a->w*a->h;
    if(!movie || bytes>32768){
        readStamp54(dramaFile53,a->pos,x,y,a->w,a->h,256);return;
    }
    unsigned key=65536u+id,j=0;
    while(j<16 && dramaKeys53[j]!=key)j++;
    if(j==16){
        j=dramaHead53++&15;
        dramaKeys53[j]=0;ui48->bg=~0u;
        if(!load48(dramaFile53,a->pos,ui48->scene+16384*j,bytes))return;
        dramaKeys53[j]=key;
    }
    paintStamp54(ui48->scene+16384*j,x,y,a->w,a->h,256);
}
static void dramaBox57(int wide){
    /* The two white rules enclose the same fraction of the 480p stills
     * and the 360p video picture; the latter starts 60 rows down. */
    int top=wide?309:332,bottom=wide?404:458;
    box48(0,top,640,bottom-top,0,144);
    box48(0,top,640,2,0xffffff,256);
    box48(0,bottom,640,2,0xffffff,256);
}
/* The radio insert uses a 360-line canvas. Its document glyph follows
 * the last inked character, including a second line or a short final stop. */
static void radioMark58(const DramaLine53 *d,int x,int y,int right,int movie){
    const DramaArt53 *a=dramaArt53+d->line;
    const unsigned char *q=dramaInk53(d->line,movie);
    if(!q || !d->endy)return;
    unsigned last=dramaStops57[d->endx+d->endy-1],row=last>>10;
    int end=last&1023;
    while(end>0){
        unsigned j=row;
        for(;j<a->h;j++){
            unsigned k=end-1;
            if((q[(j*a->w+k)>>1]>>((k&1)?0:4))&15)break;
        }
        if(j<a->h)break;
        end--;
    }
    x+=end+3;y+=row+3;
    if(x+15>right)x=right-15;
    if(x<0 || x+15>640 || y<0 || y+15>406)return;
    for(unsigned v=0;v<14;v++)for(unsigned u=0;u<14;u++){
        unsigned sy=(v*17+6)/13,sx=(u*17+6)/13;
        uint32_t *p=ui48->out+(y+v)*640+x+u;
        if(pageBits55[sy]&(1u<<(17-sx))){
            p[641]=0xff161616;*p=0xfffafafa;
        }else if(sx<=sy+13)*p=blend48(*p,0x030309,160);
    }
}
static int dramaPaint53(int index,unsigned ms,unsigned cue,int movie,int held){
    const Section50 *s=chapters50+radioScenes50[index];
    const DramaMap53 *m=dramaMap53+index;
    if(movie){
        if(!mb_radio_frame50(ui48->out,ms))memset(ui48->out,0,sizeof ui48->out);
    }else{
        dramaStill57(m,ms);
#if (defined(__vita__) && defined(__arm__)) || defined(TEST_READER_WIDE117)
        /* Fold only the scenery. Portraits, moving notes, subtitles and
           pause dialogs still use their original square-pixel coordinates. */
        extern int mb_present_wide117(void);
        if(mb_present_wide117() && ui48->bg!=~0u){
            const uint16_t *column=readerColumns117();
            for(int y=0;y<480;y++){
                const uint16_t *base=ui48->scene+y*640;
                uint32_t *p=ui48->out+y*640;
                for(int x=0;x<640;x++)p[x]=expand117(base[column[x+104]]);
            }
        }
#endif
    }
    /* The two radio films have timed blanks, overlaps and a credit roll.
     * Only the two spoken albums latch a cue while waiting for circle. */
    int framed=0,wide=index>=19;
    if(wide)cue=ms;
    for(unsigned i=0;i<s->count;i++){
        const EventExtra50 *e=pages50+s->first+i;
        if(e->start>cue || e->start>ms)break;
        if(e->end<=cue)continue;
        const DramaLine53 *d=dramaWords53+m->first+i;
        int w=640/d->cols,x=w*e->type;
        if(!framed){dramaBox57(wide);framed=1;}
        if(localLines60 && !mb_chinese50()){
            int tx=x+(wide?(d->cols==1?108:92):(d->cols==1?62:10));
            unsigned visible=~0u;
            if(wide){
                unsigned dur=(e->end-e->start)/2,chars=extraLine60(e->line)->count;
                if(dur>chars*42)dur=chars*42;
                if(!held && ms-e->start<dur)visible=1+(ms-e->start)*chars/dur;
                renderLine60(x+8,319,e->b,tx-x-14,~0u,0,0);
            }else{
                const DramaStamp57 *face=dramaStamps57+d->face;
                int left=d->cols==1?(face->x<8?-face->x:-8):0;
                dramaStamp57(d->face,x+left,332-face->h-face->y,0);
                renderLine60(x+(d->cols==1?120:w-155),300,e->b,148,~0u,0,0);
            }
            renderLine60(tx,wide?319:347,e->line,x+w-tx-19,visible,0,held || wide);
        }else if(wide){
            int tx=x+(d->cols==1?108:100);
            const DramaStamp57 *plate=dramaStamps57+d->name;
            dramaStamp57(d->name,tx-10-plate->x-plate->w,317,movie);
            unsigned stop=0;
            if(!held && d->endy>1){
                /* Whole glyphs follow the soundtrack, including seeks and
                 * pauses. Always finish by the midpoint of a short line. */
                unsigned span=d->endy*50u,half=(e->end-e->start)/2;
                if(span>half)span=half;
                if(ms-e->start<span){
                    unsigned glyph=(ms-e->start)*d->endy/span;
                    stop=dramaStops57[d->endx+glyph];
                }
            }
            dramaClip57(d->line,tx,320,movie,0xffffff,stop);
            if(!stop)radioMark58(d,tx,320,x+w,movie);
        }else{
            int sx=x+(d->cols==1?62:10);
            const DramaStamp57 *face=dramaStamps57+d->face;
            int left=d->cols==1?(face->x<8?-face->x:-8):0;
            dramaStamp57(d->face,x+left,332-face->h-face->y,0);
            dramaStamp57(d->name,x+(d->cols==1?120:w-128),300,0);
            dramaMask53(d->line,sx,347,0,0xffffff);
            if(held)pageMark55(sx+d->endx,346+d->endy);
        }
    }
    for(unsigned j=0;j<s->nnotes;j++){
        const Comment50 *n=notes50+s->notes+j;
        if(ms<n->start || ms>=n->end)continue;
        const DramaNote53 *a=dramaNotes53+s->notes+j;
        if(localLines60 && !mb_chinese50()){
            int w=width50(n->line);
            int x=a->fixed?(640-w)/2:640-(int)((uint64_t)(ms-n->start)*(640+w)/(n->end-n->start));
            text50(x,60+(int)n->y,n->line);continue;
        }
        int w=dramaArt53[a->art].w;
        int x=a->fixed?(640-w)/2:640-(int)((uint64_t)(ms-n->start)*(640+w)/(n->end-n->start));
        dramaMask53(a->art,x,60+(int)n->y,movie,0xffffff);
    }
    return framed;
}
static void dramaShow53(int movie){
    mb_radio_wide53(movie);show48();mb_radio_wide53(0);
}
#if (defined(__vita__) && defined(__arm__)) || defined(TEST_READER_WIDE117)
typedef struct {
    ReaderLayer117 layer;
    int top,bottom,paused;
} DramaLayer117;
static void paintDrama117(const ReaderLayer117 *layer,unsigned char *out,unsigned stride){
    const DramaLayer117 *d=(const DramaLayer117 *)layer;
    const uint16_t *column=readerColumns117();
    for(int y=0;y<480;y++){
        const uint16_t *base=ui48->scene+y*640;
        uint32_t *dst=(uint32_t *)(out+y*stride);
        memcpy(dst+104,ui48->out+y*640,640*4);
        unsigned rule=(unsigned)(y-d->top)<2 || (unsigned)(y-d->bottom)<2;
        for(int side=0;side<=744;side+=744)for(int x=side;x<side+104;x++){
            unsigned c=expand117(base[column[x]]);
            if(rule)c=0xffffffffu;
            else if(y>=d->top && y<d->bottom)c=blend48(c,0,144);
            dst[x]=d->paused?blend48(c,0x00020a,89):c;
        }
    }
}
static void showDrama117(int movie,int wide,int framed,int paused){
    extern int mb_present_wide117(void);
    if(movie || ui48->bg==~0u || !mb_present_wide117()){dramaShow53(movie);return;}
    const DramaLayer117 d={{paintDrama117},framed?(wide?309:332):480,framed?(wide?404:458):480,paused};
    readerLayer117=&d.layer;
    dramaShow53(0);
    readerLayer117=NULL;
}
#else
static void showDrama117(int movie,int wide,int framed,int paused){
    (void)wide;(void)framed;(void)paused;dramaShow53(movie);
}
#endif
static int dramaPause53(int index,unsigned ms,unsigned cue,int movie,int held){
    int confirm=0,sel=0;
    if(!dramaFile53)return askExtra50(0);
    for(;;){
        int framed=dramaPaint53(index,ms,cue,movie,held);
        int title=modal117(2,sel,49);
        for(int i=0;i<3;i++){
            if(localLines60 && !mb_chinese50()){
                mid50(title+49*i-11,uiLines50[i==0?(confirm?10:15):(confirm?16+i-1:8+i-1)]);
                continue;
            }
            unsigned id=dramaLabels53[i==0?(confirm?2:5):(confirm?2+i:i-1)];
            dramaMask53(id,(640-dramaArt53[id].w)/2,title+49*i-dramaArt53[id].h/2,movie,0xffffff);
        }
        showDrama117(movie,index>=19,framed,1);unsigned b=arenaKeys50();
        if(ui48->missing==2)return 0;
        if(b&(back48|SCE_CTRL_START)){
            if(!confirm)return 1;
            confirm=0;sel=1;continue;
        }
        if(b&(SCE_CTRL_UP|SCE_CTRL_DOWN))sel^=1;
        if(!(b&accept48))continue;
        if(!confirm && !sel)return 1;
        if(confirm && sel)return 0;
        confirm^=1;sel=!confirm;
    }
}
/* Each spoken album is sliced per page. A radio episode is one continuous
 * stream, restarted only on an explicit seek, replay or error recovery. */
#if !defined(MB_READER_TEST) || defined(TEST_DRAMA55)
extern void mb_drama_slice55(unsigned offset,unsigned first,unsigned end);
#endif
static unsigned dramaNext53(int index,unsigned ms){
    const Section50 *s=chapters50+radioScenes50[index];
    const DramaMap53 *m=dramaMap53+index;
    unsigned next=s->length;
    if(s->count && pages50[s->first].start>ms)next=pages50[s->first].start;
    for(unsigned i=0;i<m->count;i++){
        unsigned t=dramaScenes53[m->scene+i].start;
        if(t>ms && t<next)next=t;
    }
    for(unsigned i=0;i<s->nnotes;i++){
        const Comment50 *n=notes50+s->notes+i;
        if(n->end<=ms)continue;
        unsigned t=n->start>ms?n->start:n->end<ms+40?n->end:ms+40;
        if(t<next)next=t;
    }
    return next;
}
static unsigned radioSeek58(const Section50 *s,unsigned ms){
    const EventExtra50 *e=pages50+s->first;
    for(unsigned i=0;i<s->count;i++)if(e[i].start>ms)return e[i].start;
    /* The final spoken line leads into a minute of original end cards. */
    return s->count && e[s->count-1].end>ms?e[s->count-1].end:s->length;
}
static unsigned radioNext58(const Section50 *s,unsigned ms){
    /* Absolute MPEG picture boundaries prevent drift after a late draw.
     * A timed cue start/end between pictures also needs a redraw. */
    unsigned hz=12;
#ifndef MB_READER_TEST
    extern unsigned mb_radio_hz60(void);
    hz=mb_radio_hz60();
#endif
    unsigned next=((ms*hz/1000+1)*1000+hz-1)/hz;
    for(unsigned i=0;i<s->count;i++){
        const EventExtra50 *e=pages50+s->first+i;
        if(e->start>=next)break;
        if(e->start>ms){next=e->start;break;}
        if(e->end>ms && e->end<next)next=e->end;
    }
    return next;
}
static int listen50(int from,int limit,int index){
    int finished=1;
    dramaOpen53();
    while(index>=from && index<limit){
        const Section50 *s=chapters50+radioScenes50[index];
        if(!s->count || s->sound>=COUNT50(sound50)){finished=0;break;}
        const Sound50 *voice=sound50+s->sound;
        int radio=index>=19,movie=radio && mb_radio_begin50(index-18);
        unsigned seek=0;
        memset(dramaKeys53,0,sizeof dramaKeys53);
        trace51("drama track/video/pages",index+1,movie,s->count);
        int step=1,leave=0;
        for(unsigned page=0;!leave && page<s->count;){
            const EventExtra50 *e=pages50+s->first+page;
            unsigned first=radio?seek:(page?e->start:0);
            unsigned until=!radio && page+1<s->count?e[1].start:s->length;
            unsigned end=until*24;
            if(end>voice->samples)end=voice->samples;
#if !defined(MB_READER_TEST) || defined(TEST_DRAMA55)
            mb_drama_slice55(voice->offset,first*24,end);
#else
            mb_extra_sound50(voice->offset,end);
#endif
            unsigned last=first,next=0,alive=now48();
            int held=0,redraw=1;
            for(;;){
                unsigned ms=held?last:mb_extra_clock50(),now=now48();
                if(ms<first)ms=first;
                if(ms>=end/24){
                    if(radio){leave=1;break;}
                    /* The following frame belongs to the next page. */
                    ms=until?until-1:0;
                    if(!held){held=1;redraw=1;}
                }
                if(ms!=last){last=ms;alive=now;}
                if(!held && ((!mb_extra_live50() && now-alive>150000u) || now-alive>5000000u)){
                    trace51("drama stalled track/ms/expected",index+1,ms,until);
                    stopExtra50();box48(0,181,640,118,0x120c26,246);
                    unsigned id=dramaLabels53[8];
                    if(dramaFile53)dramaMask53(id,(640-dramaArt53[id].w)/2,229,movie,0xffdb88);
                    else center48(227,crossReader109()?"AUDIO ERROR   X RETRY   O BACK":
                                                       "AUDIO ERROR   O RETRY   X BACK",0xffda84);
                    dramaShow53(movie);
                    unsigned b;do{b=edge48();}while(!(b&(accept48|back48)));
                    if(b&back48){finished=0;leave=1;}
                    if(radio)seek=ms;
                    break; /* retry this line or resume the current movie */
                }
                if(redraw || (!held && ms>=next)){
                    if(dramaFile53){
                        int framed=dramaPaint53(index,ms,e->start,movie,held);
                        showDrama117(movie,index>=19,framed,0);
                    }else radioPaint50(s,radio?ms:e->start,movie);
                    next=radio?radioNext58(s,ms):dramaNext53(index,ms);
                    redraw=0;
                }
                unsigned key=edge48();
                if(ui48->missing==2){finished=0;leave=1;break;}
                if(key&(SCE_CTRL_START|back48)){
                    mb_extra_pause50(1);
                    if(!dramaPause53(index,ms,e->start,movie,held)){finished=0;leave=1;break;}
                    mb_extra_pause50(0);redraw=1;alive=now48();continue;
                }
                if(key&(SCE_CTRL_UP|SCE_CTRL_DOWN|SCE_CTRL_LEFT)){
                    step=key&SCE_CTRL_UP?(index>from?-1:0):key&SCE_CTRL_DOWN?1:0;
                    leave=1;break;
                }
                if(key&accept48){
                    if(radio){
                        seek=radioSeek58(s,ms);
                        if(seek>=end/24)leave=1;
                        trace51("radio seek track/ms/target",index+1,ms,seek);
                    }else page++;
                    break;
                }
            }
        }
        trace51("drama end track/ms/step",index+1,mb_extra_clock50(),finished?step:9);
        stopExtra50();if(movie)mb_radio_close50();
        if(!finished)break;
        index+=step;
    }
    if(dramaFile53)closeBank81(dramaFile53);
    dramaFile53=NULL;ui48->bg=~0u;
    return finished;
}
