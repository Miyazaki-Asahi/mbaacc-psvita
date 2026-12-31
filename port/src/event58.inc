/* MBAC & AA dialogue. Keep the tiny portrait and name textures for this
 * chapter only. The CD mask selects the actual standby actors independently
 * of the FC / FS portrait slots. A cut-in can have neither, one, or both. */
typedef struct {
    uint16_t img[154*154],title[128*32];
    unsigned face,name;
    int lo,hi;
    uint32_t *native98;
} FaceCache58;

#ifdef MB_READER_TEST
#define BOSS_FC99 "build/r99/boss99.bin"
#else
#define BOSS_FC99 "app0:/boss99.bin"
#endif
/* Source is displayed at one texel per pixel. Every sheet contains the
 * horizontal limits of its 224 visible rows, then their ARGB8888 pixels.
 * Allocate two copies of the largest trimmed sheet for this chapter. */
enum { bossRows99=224, bossCount99=38, bossLimit99=152*1024 };
static FILE *bossFile98;
static unsigned bossLoan98, bossOffset99[bossCount99+1];
static void openBossFaces98(FaceCache58 *cache){
    if(!cache)return;
    FILE *f=fopen(BOSS_FC99,"rb");
    if(!f)return;
    char sig[8];
    if(!load48(f,0,sig,8) || memcmp(sig,"BOSSFC99",8) ||
       !load48(f,8,bossOffset99,sizeof bossOffset99) ||
       bossOffset99[0]!=8+sizeof bossOffset99 ||
       fseek(f,0,SEEK_END) || ftell(f)!=bossOffset99[bossCount99])goto fail;
    unsigned largest=0;
    for(unsigned i=0;i<bossCount99;i++){
        unsigned size=bossOffset99[i+1]-bossOffset99[i];
        if(size<2*bossRows99 || size>bossLimit99 || (size&3))goto fail;
        if(size>largest)largest=size;
    }
    cache[0].native98=allocate51(2*largest,&bossLoan98);
    if(!cache[0].native98)goto fail;
    cache[1].native98=cache[0].native98+largest/4;
    bossFile98=f;
    return;
fail:
    fclose(f);
}
static int loadFace99(unsigned face,uint32_t *data){
    /* R98 stores a fixed-stride offset per art ID. Only the ordinal is
     * shared with the new bank. Validate every row before caching it. */
    unsigned slot=(bossFaceAt98[face]-8)/(224*224*2);
    if(slot>=bossCount99)return 0;
    unsigned at=bossOffset99[slot],size=bossOffset99[slot+1]-at;
    if(!load48(bossFile98,at,data,size))return 0;
    const unsigned char *spans=(const unsigned char *)data;
    unsigned expected=2*bossRows99;
    for(int i=0;i<2*bossRows99;i+=2){
        unsigned lo=spans[i],hi=spans[i+1];
        if(lo>hi || hi>224)return 0;
        expected+=4*(hi-lo);
    }
    return expected==size;
}
static void closeBossFaces98(FaceCache58 *cache){
    if(!bossFile98)return;
    fclose(bossFile98);bossFile98=NULL;
    release51(cache[0].native98,&bossLoan98);
    cache[0].native98=cache[1].native98=NULL;
    cache[0].face=cache[1].face=0;
}

static unsigned ink58(unsigned rgb,unsigned level){
    return level==256?rgb:blend48(0,rgb,level);
}
/* The two sides crop the same columns and differ only in screen direction.
 * Quantize alpha once at the last blend, never while loading the sheet. */
static void nativeFace99(const uint32_t *data,int side,int crop,int y0,
                         unsigned level,unsigned opacity){
    const unsigned char *span=(const unsigned char *)data;
    const uint32_t *src=data+2*bossRows99/4;
    for(int y=0;y<bossRows99 && y0+y<480;y++){
        int lo=span[2*y],hi=span[2*y+1];
        const uint32_t *row=src;
        src+=hi-lo;
        if(hi<=crop)continue;
        int first=lo>crop?lo:crop;
        uint32_t *dst=ui48->out+(y0+y)*640;
        for(int x=first;x<hi;x++){
            unsigned c=row[x-lo],a=c>>24;
            if(!a)continue;
            int at=side?639-(x-crop):x-crop;
            unsigned color=level==256?c:blend48(0,c,level);
            if(a==255 && opacity==256)dst[at]=color;
            else dst[at]=blend48(dst[at],color,((a+(a>>7))*opacity+128)>>8);
        }
    }
}
static void portrait58(FaceCache58 *cache,unsigned face,unsigned name,unsigned side,
                       unsigned focus,unsigned opacity,int boss,int hidePlate){
    if(!face || face>=COUNT50(art50) || name>=99)return;
    const Art50 *a=art50+face;
    if(!cache || a->w!=154 || a->h!=154){
        extraFace56(face,side,focus>=128);
        if(!hidePlate)extraName60(name,side,focus>=128);
        return;
    }
    int native=boss && cache->native98 && face<COUNT50(bossFaceAt98) && bossFaceAt98[face];
    if(cache->face!=face && cache->face!=(face|0x10000u)){
        cache->face=0;
        if(native && loadFace99(face,cache->native98))
            cache->face=face|0x10000u;
        else if(load48(extraFile50,a->pos,cache->img,sizeof cache->img))cache->face=face;
        else return;
    }
    native=cache->face>65535;
    /* Non-speakers drop 16 px, sit farther out and keep their silhouettes
     * opaque. The text baseline is shared by both speaker slots. */
    int dim=(256-focus)/16,slide=(256-opacity)/8;
    unsigned level=96+(160*focus>>8);
    /* Native BOSS sheets start at (-32,224), mirrored on the right.
     * The discarded 32 rows are transparent and the first 32 columns
     * lie off screen even when focused. */
    int ox=side?432+dim+slide:207-dim-slide;
    int oy=224+dim+slide/2;
    if(native)nativeFace99(cache->native98,side,dim+slide,oy+32,level,opacity);
    else for(int y=boss?32:0;oy+y<480;y++){
        const uint16_t *src=cache->img+154*(y*154/256);
        uint32_t *dst=ui48->out+(oy+y)*640;
        for(int x=0;x<(boss?224:208)-dim-slide;x++){
            int u=boss?x+32+dim+slide:x;
            unsigned c=src[u*154/256],alpha=c>>12;
            if(!alpha)continue;
            unsigned rgb=(((c&3840)<<8)|((c&240)<<4)|(c&15))*17;
            int at=boss?(side?639-x:x):(side?ox+x:ox-x);
            unsigned tint=ink58(rgb,level);
            dst[at]=alpha==15 && opacity==256?0xff000000u|tint:
                blend48(dst[at],tint,alpha*17*opacity>>8);
        }
    }
    if(hidePlate)return;
    if(cache->name!=name+1){
        cache->name=0;
        if(!plate60(name,cache->title))return;
        cache->lo=128;cache->hi=-1;
        for(int i=0;i<128*32;i++)if(cache->title[i]>>12){
            int x=i%128;
            if(x<cache->lo)cache->lo=x;
            if(x>cache->hi)cache->hi=x;
        }
        cache->name=name+1;
    }
    if(cache->hi<cache->lo)return;
    int left=(boss?(side?477:157):(side?445:195))-(cache->hi+cache->lo)/2;
    for(int j=0;j<32;j++)for(int i=cache->lo;i<=cache->hi;i++){
        unsigned c=cache->title[128*j+i],alpha=c>>12;
        if(!alpha)continue;
        unsigned rgb=(((c&3840)<<8)|((c&240)<<4)|(c&15))*17;
        uint32_t *dst=ui48->out+(nameY55+j)*640+left+i;
        *dst=blend48(*dst,ink58(rgb,level),alpha*17*opacity>>8);
    }
    unsigned rule=blend48(0x707070,0xffffff,focus);
    for(int i=0;i<256;i++){
        unsigned fade=i<=78?256:(256-i)*256/178;
        box48(side?639-i:i,lineY55,1,2,rule,fade*opacity>>8);
    }
}

static unsigned ease58(unsigned us,unsigned duration){
    if(us>=duration)return 256;
    unsigned left=256-(us*256u/duration);
    return 256-(left*left>>8);
}
#include "bosstail97.inc"
#include "eventwide117.inc"
/* WD is a vertical opening after EF, before any portrait or speech.
 * A pose-only redraw leaves the band and letters intact. */
static void bossPanel98(int face,int height,int poseOnly){
    int y=winY55+(winHeight55-height)/2;
    if(height<4)return;
    int inset=height*8/winHeight55;
    if(!poseOnly){
        box48(0,y,640,height,0,138);
        box48(0,y+inset,640,2,0xffffff,256);
        if(!face)box48(0,y+height-inset-2,640,2,0xffffff,256);
    }
    if(!face)return;
    int right=face==2,left=right?640-tailX55-28:tailX55;
    int top=y+134;
    if(!poseOnly){
        box48(0,top,left,2,0xffffff,256);
        box48(left+28,top,640-left-28,2,0xffffff,256);
    }
    for(int j=poseOnly?10:0;j<65;j++){
        uint32_t *dst=ui48->out+(top+j)*640+left;
        for(int x=0;x<28;x++){
            unsigned c=bossTail97[j][right?27-x:x],a=c>>8;
            if(!a)continue;
            /* The first ten scanlines already contain the shaded band. */
            if(j<10 && !(c&255))continue;
            dst[x]=a==255?0xffffffffu:blend48(dst[x],(c&255)*0x010101,a);
        }
    }
}
static int bossChapter97(unsigned chapter){
    return chapter>=bossScenes50[0] && chapter<=bossScenes50[COUNT50(bossScenes50)-1];
}
static int talkLayer98(const EventExtra50 *e,const EventExtra50 *prev,FaceCache58 *cache,
                       unsigned us,int poseOnly){
    unsigned row=(unsigned)(e-pages50);
    const unsigned char *names=speakers56[row];
    const unsigned char *before=prev?speakers56[prev-pages50]:NULL;
    unsigned flags=names[2];
    /* The explicit GB 00 between the courtyard and the hall is black.
     * Other zero stage numbers are unspecified and use the match stage. */
    int opening=row>=chapters50[bossScenes50[3]].first &&
        row<chapters50[bossScenes50[3]].first+chapters50[bossScenes50[3]].count;
    int boss=e->type<2 && row>=chapters50[bossScenes50[0]].first;
    if(poseOnly==1){
        /* All four talking battle pairs stay below the WD band. Restore
         * the stage from the RGB565 cache, then repaint the tail and FC. */
        for(unsigned j=(winY55+winHeight55)*640;j<640*480;j++){
            unsigned c=ui48->scene[j];
            ui48->out[j]=0xff000000u|((c&0xf800)<<8)|((c&0x7e0)<<5)|((c&31)<<3);
        }
    }else if(opening && e->bg==60000){
        /* Square can step back here from GB 09. Its flame must never be
         * composited onto the explicit blackout between the two scenes. */
        ui48->bg=~0u;
        memset(ui48->out,0,sizeof ui48->out);
    }else pageBack58(e,flags);
    if(poseOnly==1)bossFlame98(now48());
    foldTalk117(e,poseOnly==1?winY55+winHeight55:0);
    if(session48.kind==3 && e->type<2){
        int pair=(flags&3)!=0;
        if(pair){dialogue84(32);dialogue84(248);}else dialogue84(144);
        for(unsigned side=0;side<2;side++){
            unsigned face=side?e->b:e->a;
            if(!face || face>=COUNT50(art50) || names[side]>=99 || (!pair && e->type!=side))continue;
            const Art50 *a=art50+face;
            int native=classic84 && face<COUNT50(faceAt84) && faceAt84[face];
            if(!native && (a->w!=154 || a->h!=154))continue;
            FaceCache58 *slot=cache?cache+side:NULL;
            uint16_t *pic=slot?slot->img:(uint16_t *)ui48->portrait50;
            unsigned key=face+(native?65536:0);
            if(!slot || slot->face!=key){
                if(slot)slot->face=0;
                if(!load48(native?classic84:extraFile50,native?faceAt84[face]:a->pos,pic,
                           native?112*156*2:154*154*2))continue;
                if(slot)slot->face=key;
            }
            int left=pair && side?496:32,y=pair?(side?264:48):152;
            unsigned a84=prev && (side?prev->b:prev->a)==face?256:ease58(us,166667);
            if(native)paintStamp54(pic,left,y,112,156,a84);
            else paintStamp54(pic,left-20,y,154,154,a84);
        }
        unsigned letters=1+us/56000;
        int bottom=pair && e->type;
        revealText58(bottom?28:156,(bottom?296:pair?80:184)-speakY55,e->line,436,letters);
        return us<200000 || letters<lines50[e->line].count;
    }
    if(e->type<2 && (flags&3))stageCast56(extraColor53,flags&3);
    unsigned face[]={e->a,e->b};
    for(unsigned s=0;s<2;s++)if(names[s]>=99 || face[s]>=COUNT50(art50))face[s]=0;
    int y=e->type==2?324:winY55;
    int flip=boss && bossRight98();
    int tail=e->type<2 && face[e->type]?(e->type^flip)+1:0;
    if(boss){if(poseOnly!=2)bossPanel98(tail,winHeight55,poseOnly);}
    else panelAacc54(y,tail);
    if(e->type<2)for(unsigned s=0;s<2;s++){
        if(!face[s])continue;
        unsigned same=before && before[s]==names[s] && (s?prev->b:prev->a);
        unsigned focus=e->type==s?256:0;
        if(same && (prev->type==s)!=(e->type==s)){
            unsigned ease=ease58(us,200000);
            focus=focus?ease:256-ease;
        }
        /* FC 16 is the lower-left cut-in on XH 9700. It has no plate,
         * but its speech still has the left tail and the other FC dims. */
        portrait58(cache?cache+s:NULL,face[s],names[s],s^flip,focus,
                   same?256:ease58(us,166667),boss,(flags&4) && names[s]==16);
    }
    if(poseOnly)return 1;
    unsigned letters=1+us/56000;
    revealText58(speakX55,y-winY55,e->line,520,letters);
    return us<200000 || letters<lines50[e->line].count || (flags&3);
}

static int talkFrame58(const EventExtra50 *e,const EventExtra50 *prev,FaceCache58 *cache,unsigned us){
    return talkLayer98(e,prev,cache,us,0);
}

/* Render EF transitions from the script. Freeze the old page at its
 * authored final state, keeping the input edge detector alive throughout. */
static int leavePage58(const EventExtra50 *e,FaceCache58 *cache,unsigned color,unsigned ticks){
    unsigned start=now48(),period=ticks*1000000/60,last=~0u;
    for(;;){
        unsigned elapsed=now48()-start;
        if(elapsed>=period || elapsed/16667!=last){
            last=elapsed/16667;
            unsigned shade=elapsed<period?(uint64_t)elapsed*256/period:256;
            if(elapsed<period)talkFrame58(e,NULL,cache,~0u);
            box48(0,0,640,480,color,shade);
            showTalk117(e,winHeight55,color,shade);
            if(elapsed>=period || ui48->missing==2)return ui48->missing!=2;
        }
        unsigned key=edgeUI65(start+last*16667);
        if(key&SCE_CTRL_START){if(recap88)jump88=1;return 0;}
        if(key&accept48)return 1;
    }
}
/* Script delays not implicit in a background change. RASH08 has two
 * independent ten-frame flash pairs before the 30-frame XH 9700 fade.
 * The ending holds on black only after MC, not over the last speech. */
static int bossEffectsAfter98(const EventExtra50 *e,FaceCache58 *cache,int closed){
    unsigned row=e-pages50;
    for(unsigned i=0;i<COUNT50(bossEffects98);i++){
        const unsigned short *op=bossEffects98[i];
        if(op[0]!=row || (op[1]==3)!=closed)continue;
        unsigned begin=now48(),duration=op[2]*1000000u/60,last=~0u;
        for(;;){
            unsigned dt=now48()-begin;
            if((op[1]==1 || op[1]==2) && (dt>=duration || dt/16667!=last)){
                unsigned blend=dt>=duration?256:dt*256/duration;
                if(op[1]==1)blend=256-blend;
                talkFrame58(e,NULL,cache,~0u);
                if(blend)box48(0,0,640,480,0xffffff,blend);
                showTalk117(e,winHeight55,0xffffff,blend);
            }
            if(ui48->missing==2)return 0;
            if(dt>=duration)break;
            last=dt/16667;
            unsigned key=edgeUI65(begin+last*16667);
            if(key&SCE_CTRL_START){if(recap88)jump88=1;return 0;}
            if(key&accept48)return 1;
        }
    }
    return 1;
}
static int afterPage56(const EventExtra50 *e,FaceCache58 *cache){
    unsigned row=(unsigned)(e-pages50);
    for(unsigned i=0;i<COUNT50(afterVoice56);i++){
        if(afterVoice56[i][0]!=row)continue;
        unsigned cue=afterVoice56[i][1];
        if(cue>=COUNT50(sound50))break;
        mb_speech52(cue);
        unsigned start=now48(),last=0,mask=session48.kind==3?0:speakers56[row][2]&3;
        unsigned pose=talkPose60(mask,start);
        unsigned limit=1500000u+(unsigned)((uint64_t)sound50[cue].samples*1000000u/24000);
        for(;;){
            unsigned key=edge48(),delta=now48()-start;
            if(key&SCE_CTRL_START){if(recap88)jump88=1;return 0;}
            if(ui48->missing==2)return 0;
            if((key&accept48) || delta>limit || (delta>=300000 && !mb_line_live48()))break;
            if(mask && delta/33333!=last){
                last=delta/33333;
                unsigned next=talkPose60(mask,start+delta);
                if(next!=pose){pose=next;talkFrame58(e,NULL,cache,~0u);showTalk117(e,winHeight55,0,0);}
            }
        }
    }
    return 1;
}

static unsigned rgb565event58(unsigned c){
    return 0xff000000|((c&0xf800)<<8)|((c&0x7e0)<<5)|((c&31)<<3);
}
/* XW 0 30, XH final 200, SW 139, XP 120. The image transition continues
 * during the scripted wait. Do not carry the last XM's confirm into XR. */
static int endCard58(unsigned art,uint16_t *tmp){
    int blend=tmp && load48(extraFile50,art50[art].pos,tmp,sizeof ui48->scene);
    unsigned start=now48(),last=~0u;
    while(ui48->missing!=2){
        unsigned tick=(unsigned)((uint64_t)(now48()-start)*60/1000000);
        if(tick>=30+139+120)break;
        if(tick/2!=last){
            last=tick/2;
            if(tick<30){
                unpackScene54();
                unsigned mask=(30-tick)*256/30;
                box48(0,324,640,144,0,138*mask>>8);
                box48(0,332,640,2,0xffffff,mask);
                box48(0,458,640,2,0xffffff,mask);
                showEnding119(1);
            }else if(tick<230 && blend){
                unsigned a=(tick-30)*256/200;
                for(int i=0;i<640*480;i++)
                    ui48->out[i]=blend48(rgb565event58(ui48->scene[i]),rgb565event58(tmp[i]),a);
                showEnding119(1);
            }else if(ui48->bg!=10000+art){
                if(blend){memcpy(ui48->scene,tmp,sizeof ui48->scene);ui48->bg=10000+art;unpackScene54();}
                else paint50(0,0,art);
                showEnding119(1);
            }
        }
        if(edgeFrame56(start+last*33333)&SCE_CTRL_START)return 0;
    }
    if(ui48->bg!=10000+art){paint50(0,0,art);showEnding119(1);}
    return ui48->missing!=2;
}
static void staffFrame58(int scroll,FILE *f,const uint16_t *pixels){
    unpackScene54();
    for(unsigned j=0;j<COUNT50(staff56);j++){
        int y=480+(int)staff56[j][0]-scroll;
        if(y>=480)break;
        if(y<=-48)continue;
        const uint16_t *src;
        if(pixels)src=pixels+2*staff56[j][1];
        else{
            unsigned n=4*staff56[j][2];
            if(n>sizeof ui48->tile || !load48(f,creditAt56+4*staff56[j][1],ui48->tile,n))continue;
            src=ui48->tile;
        }
        for(unsigned i=0;i<staff56[j][2];i++,src+=2){
            int v=y+(src[0]>>9);
            if((unsigned)v>=480)continue;
            uint32_t *d=ui48->out+640*v+64+(src[0]&511);
            unsigned c=src[1],rgb=(((c&3840)<<8)|((c&240)<<4)|(c&15))*17;
            *d=blend48(*d,rgb,(c>>12)*17);
        }
    }
}
static void creditRoll56(unsigned chapter){
    unsigned art=0;
    for(unsigned i=0;i<COUNT50(finalArt56);i++)
        if(finalArt56[i][0]==chapter){art=finalArt56[i][1];break;}
    if(!art || art>=COUNT50(art50))return;
    trace51("VerB ending chapter/art/ms",chapter,art,mb_extra_clock50());
    int reuse=menu52 && creditBytes56<=menuSize52;
    unsigned loan=0;
    uint16_t *pixels=reuse?(uint16_t*)menu52:allocate51(creditBytes56,&loan);
    _Static_assert(creditBytes56>=sizeof ui48->scene,"ED transition scratch");
    FILE *f=NULL;
    int skipped=1;
    if(!endCard58(art,pixels))goto done;
    f=fopen(EVENT_FILE56,"rb");
    char tag[8];
    int sheet=load48(f,0,tag,8) && !memcmp(tag,"MBEVT056",8);
    int loaded=sheet && pixels && load48(f,creditAt56,pixels,creditBytes56);
    unsigned start=now48(),last=~0u,clock=mb_extra_clock50(),alive=0;
    /* SW 4743 is the minimum length of the staff sequence. BP 95/97
     * begins at the first XM. With fast dialogue the recorded outro can
     * outlast SW, so wait for the mixer to drain its final queued block.
     * No signal from failed/stuck media may hold the screen indefinitely. */
    while(ui48->missing!=2){
        unsigned elapsed=now48()-start,ms=mb_extra_clock50();
        if(ms!=clock){clock=ms;alive=elapsed;}
        if(elapsed>=79050000u && (!mb_extra_live50() || elapsed-alive>=4000000u || elapsed>=130000000u)){
            skipped=0;break;
        }
        unsigned frame=elapsed/33333;
        if(sheet && frame!=last && last!=~1u){
            last=frame;
            int scroll=(int)((uint64_t)elapsed*75u/1000000u);
            staffFrame58(scroll,f,loaded?pixels:NULL);
            showEnding119(1);
            if(scroll>=(int)staff56[COUNT50(staff56)-1][0]+528)last=~1u;
        }
        if((last==~1u || !sheet?edge48():edgeFrame56(start+last*33333))&SCE_CTRL_START)break;
    }
    /* Let the final still fade to black before restoring the EXTRA UI. */
    if(!skipped){
        unsigned t=now48(),frame=~0u;
        for(;;){
            unsigned elapsed=now48()-t;
            if(elapsed/33333!=frame || elapsed>=500000){
                frame=elapsed/33333;
                unpackScene54();
                box48(0,0,640,480,0,elapsed>=500000?256:elapsed*256/500000);
                showEnding119(1);
                if(elapsed>=500000 || ui48->missing==2)break;
            }
            if(edgeFrame56(t+frame*33333)&SCE_CTRL_START)break;
        }
    }
done:
    trace51("VerB end chapter/ms/skip",chapter,mb_extra_clock50(),skipped);
    if(f)fclose(f);
    if(reuse){
        if(!load48(mod52,8,menu52,menuSize52)){free(menu52);menu52=NULL;}
    }else release51(pixels,&loan);
}

/* In Shiki's opening the EF commands precede WD, FC and SE. Fade the
 * actual backdrop first, with no portrait or speech from the new page.
 * The middle GB 00 is black in the script, not the current arena. */
static int enterBoss60(const EventExtra50 *e,unsigned first,int wd){
    unsigned color=first?0xffffff:0;
    unsigned duration=first?1000000u:500000u;
    unsigned actors=wd?speakers56[e-pages50][2]&3:0;
    if(actors && !idlePixels60)beginCast60();
    if(e->bg!=60000){
        pageBack58(e,0);
        /* Warm both idle banks before timing the initial EF. */
        if(actors)stageCast56(extraColor53,actors);
    }
    unsigned begin=now48(),last=~0u;
    for(;;){
        unsigned dt=now48()-begin;
        if(dt>=duration+(wd?166667u:0u))return 1;
        if(dt/16667!=last){
            last=dt/16667;
            if(e->bg!=60000){
                pageBack58(e,0);
                foldTalk117(e,0);
                if(actors)stageCast56(extraColor53,actors);
                unsigned shade=dt<duration?256-dt*256/duration:0;
                int height=dt<duration?0:winHeight55*ease58(dt-duration,166667)/256;
                if(shade)box48(0,0,640,480,color,shade);
                else bossPanel98(0,height,0);
                showTalk117(e,height,color,shade);
            }else if(!last){
                memset(ui48->out,0,sizeof ui48->out);
                if(talkKind117(e))ui48->bg=~0u;
                showTalk117(e,0,0,0);
            }
        }
        unsigned k=edgeUI65(begin+last*16667);
        if(k&SCE_CTRL_START){if(recap88)jump88=1;return 0;}
        if(ui48->missing==2)return 0;
        if(k&accept48)return 1;
    }
}
/* In RASH08 the incoming EF runs after MC, XH, FC and BP, before
 * SE and MD. Reveal the new art and portraits without the next line. */
static int revealBossCut98(const EventExtra50 *e,FaceCache58 *cache){
    talkLayer98(e,NULL,cache,~0u,2);
    unsigned start=now48(),last=~0u;
    for(;;){
        unsigned dt=now48()-start;
        if(dt>=500000)return 1;
        if(dt/16667!=last){
            if(last!=~0u)talkLayer98(e,NULL,cache,~0u,2);
            last=dt/16667;
            box48(0,0,640,480,0xffffff,256-dt*256/500000);
            showTalk117(e,0,0xffffff,256-dt*256/500000);
        }
        if(ui48->missing==2)return 0;
        unsigned k=edgeUI65(start+last*16667);
        if(k&SCE_CTRL_START){if(recap88)jump88=1;return 0;}
        if(k&accept48)return 1;
    }
}
static int postVs60;
static int runTalk58(unsigned chapter,FaceCache58 *cache){
    const Section50 *c=chapters50+chapter;
    int boss=bossChapter97(chapter);
    unsigned interval=boss?16667u:33333u;
    unsigned music=0;
    const EventExtra50 *prev=NULL;
    for(unsigned i=0;i<c->count;){
        unsigned row=c->first+i;
        const EventExtra50 *e=pages50+row;
        int change=prev && (prev->bg!=e->bg || ((speakers56[prev-pages50][2]^speakers56[row][2])&4));
        int flash=speakers56[row][2]&4;
        if(change && e->type!=2){
            if(!leavePage58(prev,cache,flash?0xffffff:0,30))return 1;
            if(boss && !bossEffectsAfter98(prev,cache,1))return 1;
        }
        unsigned track=modCue52[row][0];
        if(track!=music && track<COUNT50(modTracks52)){
            const unsigned *t=modTracks52[track];
            mb_track52(t[0],t[1],t[2],t[3]);music=track;
        }
        int opening=chapter==bossScenes50[3];
        if((boss && !prev) || (opening && change) ||
           (session48.kind==3 && !prev && !session48.round && e->type<2)){
            if(!enterBoss60(e,!prev,boss && !prev))return ui48->missing!=2;
        }
        unsigned actors=session48.kind!=3 && e->type<2?speakers56[row][2]&3:0;
        if(actors && !idlePixels60)beginCast60();
        /* Load the first frame and both actor banks before starting the
         * speech clock. Further redraws never re-issue a sound request. */
        int cut=boss && change && flash;
        if(cut && !revealBossCut98(e,cache))return ui48->missing!=2;
        int rolling=talkFrame58(e,cut?e:prev,cache,0);
        unsigned fade=change && !opening && !cut?500000:0;
        unsigned drawn=0,pose=actors?talkPose60(actors,now48()):0;
        if(fade)box48(0,0,640,480,flash?0xffffff:0,256);
        showTalk117(e,winHeight55,flash?0xffffff:0,fade?256:0);mb_speech52(e->snd);
        unsigned start=now48(),last=0,back=0;
        unsigned textEnd=lines50[e->line].count*56000u+300000;
        if(textEnd<700000)textEnd=700000;
        for(;;){
            /* Transfer at most 16 KiB in a dialogue poll with >= 8 ms
               spare. Include that time in the same input deadline. */
            unsigned k;
            if(nextBoss121.f){
                unsigned due=rolling?start+last*interval:now48();
                unsigned wait=rolling?interval:14000u;
                if(now48()-due<wait-8000u)readNextBoss121(16384u);
                k=edgeDue65(due,wait);
            }else k=rolling?edgeDue65(start+last*interval,interval):edge48();
            if(ui48->missing==2)return 0;
            if(k&back48){
                unsigned paused=now48();
                mb_extra_pause50(1);
                int again;
                if(postVs60){
                    /* The VS commit is complete. Never promise to unwind it. */
                    const char *opts[]={"RESUME","SKIP"};
                    again=prompt48("PAUSE",opts,2)!=1;
                }else again=askExtra50(0);
                mb_extra_pause50(0);
                if(!again)return 0;
                start+=now48()-paused;rolling=1;last=~0u;drawn=0;
            }
            if(k&SCE_CTRL_START){if(recap88)jump88=1;return 1;}
            if(k&accept48)break;
            if((k&SCE_CTRL_SQUARE) && i){back=1;break;}
            unsigned us=now48()-start;
            if(rolling && us/interval!=last){
                last=us/interval;
                /* Continue idling even with a complete line and no input.
                 * Held HA6 poses cost no redraw or 640x480 transfer. */
                unsigned next=actors?talkPose60(actors,start+us):0;
                unsigned complete=1+drawn/56000>=lines50[e->line].count;
                if(drawn<200000 || drawn<fade || next!=pose ||
                   (!complete && us/56000!=drawn/56000)){
                    /* Once the portraits settle, the panel stays in out.
                     * Append new glyphs in the same order as a full draw.
                     * A pause, page change or fade always forces a redraw. */
                    if(boss && drawn>=200000 && drawn>=fade && e->type<2){
                        unsigned a=visible97(e->line,1+drawn/56000);
                        unsigned b=visible97(e->line,1+us/56000);
                        int move=actors && next!=pose;
                        int append=b>a && a<extraLine60(e->line)->count;
                        if(move)talkLayer98(e,prev,cache,us,1);
                        if(!actors && append && e->bg==60009 && !talkKind117(e))bossFlame98(start+us);
                        if(append)renderRange97(speakX55,0,e->line,520,a,b,1,1);
                        if(move || append)showTalk117(e,winHeight55,0,0);
                        pose=next;drawn=us;
                        rolling=actors || 1+us/56000<lines50[e->line].count;
                        continue;
                    }
                    pose=next;drawn=us;
                    rolling=talkFrame58(e,cut?e:prev,cache,us);
                    unsigned shade=us<fade?256-us*256/fade:0;
                    if(shade){
                        box48(0,0,640,480,flash?0xffffff:0,shade);
                        rolling=1;
                    }
                    showTalk117(e,winHeight55,flash?0xffffff:0,shade);
                }
            }
            if(e->snd && us>=textEnd && !mb_line_live48())break;
        }
        if(!back && !afterPage56(e,cache))return 1;
        if(!back && boss && !bossEffectsAfter98(e,cache,0))return 1;
        prev=e;
        i=back?i-1:i+1;
    }
    creditRoll56(chapter);
    return 1;
}
static int readTalk58(unsigned chapter){
    unsigned loan=0;
    FaceCache58 *cache=NULL;
    if(pages50[chapters50[chapter].first].type<2){
        cache=allocate51(2*sizeof *cache,&loan);
        if(cache)memset(cache,0,2*sizeof *cache);
    }
    trace51("dialog chapter/first/count",chapter,chapters50[chapter].first,chapters50[chapter].count);
    if(session48.kind==3)
        classic84=openBank81(CLASSIC_BANK84,"ACST0084",classicSize84,classicSize84);
    if(bossChapter97(chapter)){
        openBossFaces98(cache);
        openNextBoss121(chapters50+chapter);
    }
    int ok=runTalk58(chapter,cache);
    closeNextBoss121();
    closeBossFaces98(cache);
    if(classic84){closeBank81(classic84);classic84=NULL;}
    stopExtra50();endCast60();release51(cache,&loan);
    return ok;
}
