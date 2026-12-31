/* The two EX file stems have byte-identical table, win and story
 * records. Keep both addressable, but expose just one EX switch. */
static int introBoss53(unsigned id){
    switch(id){
        case 7:return 3;
        case 20:case 25:return 2;
        case 0:case 1:case 2:case 3:case 4:case 5:case 6:case 8:
        case 14:case 17:case 18:case 19:case 22:case 29:case 30:
        case 33:case 34:case 35:case 51:return 0;
        default:return 1;
    }
}
static void paintChoice53(int pick,int boss,int color,int moon){
    int c=extraColor53,m=extraMoon53;
    extraColor53=color;extraMoon53=moon;editing55=1;
    roster52(boss,pick,0);
    extraColor53=c;extraMoon53=m;
    int x=192+32*(color%8),y=236+16*(color/8);
    box48(x-2,y-2,36,20,0xffffff,256);
    box48(x,y,32,16,0x240815,256);
    unsigned off=palettePos53+pick*65536;
    sprite52(192,236,off,256,64);
    for(int j=0;j<16;j++)sprite52(192,300+j,off+512*(64+j),128,1);
    char v[4];snprintf(v,sizeof v,"%02u",(unsigned)(color+1)%100);
    label48(380,201,v,0xffffff);
}
static int editChoice53(int pick,int boss){
    int color=extraColor53,moon=extraMoon53;
    for(;;){
        paintChoice53(pick,boss,color,moon);
        unsigned k=waitSelect54();editing55=0;
        if(k&back48)return 0;
        if(k&accept48){extraMoon53=moon;extraColor53=color;return 1;}
        if(k&(SCE_CTRL_LEFT|SCE_CTRL_RIGHT))color=(color+(k&SCE_CTRL_LEFT?35:1))%36;
        else if(boss && (k&(SCE_CTRL_DOWN|SCE_CTRL_UP)))moon=(moon+(k&SCE_CTRL_UP?2:1))%3;
    }
}
static const char *versusName53(unsigned id){
    if(extraLanguage60()==2)return fighterName84(id);
    if(id<16 || id==17 || id==18 || id==20 || id==22 || id==23)return name48(id);
    switch(id){
        case 16:return "G. AKIHA";case 26:return "DAMIEN";case 27:return "G. CHAOS";
        case 28:return "KISHIMA KOUMA";case 32:return "HERMES";case 59:return "WARACHIA";
        case 58:return name48(8);case 73:return name48(23);case 72:return name48(22);
        case 85:return "KOHA & MECH";case 53:return "H. AKIHA";default:return "?";
    }
}
/* A stage is a row in a campaign, never an unrelated map override.
 * The normal confirm path always begins with stage one. */
static void drawLadder53(int boss,int pick,int table,int at){
    const Match50 *list=boss?bosses50:opponents50+(pick*4+table)*10;
    int n=boss?8:10;char t[42];
    field51();
    box48(15,90,277,315,0x0b061c,226);
    if(boss)strcpy(t,"AA BOSS RUSH");
    else snprintf(t,sizeof t,"VER.B   ROUTE %d",table+1);
    label48(50,111,t,0xffedc8);
    unsigned stage=list[at].stage;
    if(stage<COUNT50(previewPos53) && previewPos53[stage])sprite52(25,165,previewPos53[stage],256,96);
    snprintf(t,sizeof t,"STAGE  %02d / %02d",at+1,n);
    label48(57,287,t,0xffe4b5);
    if(!playerPlate84(36,342,pick,0xfff4ff))
        mask52(36,342,names52+pick*232*35,232,35,0xfff4ff);
    for(int i=0;i<n;i++){
        int y=89+(10-n)*16+32*i;
        box48(302,y,322,31,at==i?0x7442a7:0x130923,234);
        if(at==i)box48(302,y,4,31,0xffdf97,256);
        snprintf(t,sizeof t,"%02d   %s",i+1,versusName53(list[i].cpu));
        label48(317,y,t,at==i?0xffffff:0xc1afd1);
    }
    hints53(2);
}
static int chooseLadder53(int boss,int pick,int *table){
    int n=boss?8:10,at=0;
    for(;;){
        drawLadder53(boss,pick,*table,at);show48();
        unsigned k;do{k=edge48();}while(!k);
        if(k&back48)return -1;
        if(k&accept48)return at;
        if(k&(prev48|next48))at=(at+(k&prev48?n-1:1))%n;
        else if(!boss && k&(SCE_CTRL_LTRIGGER|SCE_CTRL_RTRIGGER))
            *table=(*table+(k&SCE_CTRL_LTRIGGER?3:1))%4;
    }
}
static int random53(int boss,unsigned seed){
    int k=((seed*214013u+2531011u)>>16&32767u)%(boss?31:23);
    if(!boss)return k==22?24:k;
    return gridAA53[k];
}
#include "verbtext87.inc"
/* MBAC's CT puts both Chaos entries on one portrait. START cycles the
 * regular and extra routes. The packed selector IDs never reach battle. */
static int drawVerb56(int pick,int color,int edit){
    if(((unsigned)pick>=25 && pick!=99) || (unsigned)color>=36 || !acquireSelect57(1))return 0;
    int pos=pick==99?25:pick;
    if(edit && pick==99)return 0;
    extern int mb_language60(void);
    static int cardLang87=-1;
    int language=mb_language60();
    if(pick!=actor57 || cardLang87!=language){
        if(pick!=99){
            const unsigned *v=verbFigures56[pick];
            unsigned cn=!!mb_chinese50(),bytes=v[1]+cardWords57*2;
            profileWidth57=v[4+cn];
            if(bytes>sizeof ui48->scene || profileWidth57>2048 ||
               !load48(bank57,v[0],ui48->scene,bytes) ||
               (language!=2 && !load48(bank57,v[0]+bytes+cn*scrollWords57*2,bannerB57(),scrollWords57*2)) ||
               !idleRead57(pick)){
                actor57=-1;settled57=0;return 0;
            }
            memcpy(nameB57(),ui48->scene+v[1]/2,cardWords57*2);
            if(pick==1) /* Ver.B subtitle, blue backing to the right of the separator. */
                for(unsigned y=71;y<=75;y++)for(unsigned x=50;x<=55;x++)
                    nameB57()[256*y+x]=nameB57()[256*y+56];
            if(language==2)verbEnglish87((unsigned)pick);
        }
        focusX56=verbSlots56[pos][0];focusY56=verbSlots56[pos][1];
        changed57=now48();
        actor57=pick;cardLang87=language;settled57=0;
    }
    pane56=edit?2:1;variant57=color;
    previewId54=pick==99?99:cast53[pick];still54=pick!=99;previewColor54=color;
    return 1;
}
static int arrowVerb57(int pick,unsigned k){
    int here=pick==99?25:pick;
    int dx=k&SCE_CTRL_RIGHT?1:k&SCE_CTRL_LEFT?-1:0;
    int dy=!!(k&(SCE_CTRL_UP|SCE_CTRL_DOWN));
    if(!dx && !dy)return pick;
    int best=here,score=2000;
    for(int i=0;i<26;i++){
        if(i==21 || i==22 || i==23)continue;
        int delta=(int)verbSlots56[i][0]-(int)verbSlots56[here][0];
        int other=verbSlots56[i][1]!=verbSlots56[here][1];
        if(dx && !other){delta*=dx;if(delta<=0)delta+=640;}
        else if(!dx && dy && other)delta=delta<0?-delta:delta;
        else continue;
        if(delta<score){score=delta;best=i;}
    }
    return best==25?99:best;
}
/* CHARASELECT.CT defaults 1P to CharaNo 18 (LEN). */
static void colorMove56(unsigned k,int *wild);
static int lastVerb57=17;
static int fallbackVerb119(unsigned *style){
    int choice=*style%3;
    pane56=1;beginClassic118();
    for(;;){
        paper48(127);
        plane118=classic118;
        if(plane118)back118(ui48->scene);
        moonPanel57(choice,0,0);show48();plane118=NULL;
        unsigned k;do{k=edge48();}while(!k);
        if(k&(back48|accept48)){
            endClassic118();pane56=0;
            if(k&back48)return 0;
            *style=choice;return 1;
        }
        if(k&(prev48|next48))choice=(choice+((k&prev48)?2:1))%3;
    }
}
static int verbSelect56(void){
    scriptStart55=now48();showRoute55=0;
    int pick=lastVerb57,table=0,result=-1;
    extraColor53=extraMoon53=0;releaseSelect57();
    for(;;){
        unsigned k;
        if(drawVerb56(pick,extraColor53,0))k=wait56();
        else{roster52(0,pick,table);k=waitSelect54();tick56(k);}
        if(k&back48)break;
        if(k&(accept48|SCE_CTRL_SQUARE|SCE_CTRL_TRIANGLE)){
            if(pick==99)pick=random53(0,now48());
            if(!(k&SCE_CTRL_SQUARE)){
                unsigned before=extraColor53;
                int preview=!!(k&SCE_CTRL_TRIANGLE),accepted=0;
                wild84=0;
                for(;;){
                    if(!drawVerb56(pick,extraColor53,1)){
                        accepted=editChoice53(pick,0);break;
                    }
                    k=wait56();
                    if(k&back48){extraColor53=before;break;}
                    if(k&accept48){
                        if(wild84)extraColor53=((now48()*214013u+2531011u)>>16)%36;
                        accepted=1;break;
                    }
                    colorMove56(k,&wild84);
                }
                wild84=0;
                if(!accepted || preview)continue;
            }
            int row=0;
            if(k&SCE_CTRL_SQUARE){
                unsigned enter=now48();
                row=chooseLadder53(0,pick,&table);
                entry57+=now48()-enter;
                actor57=-1;
            }
            if(row<0)continue;
            /* A route shortcut skips color editing, never style selection.
               Keep the palette preview and the route timer on cancellation. */
            if(drawVerb56(pick,extraColor53,0)){
                if(!pickMoon57(&extraMoon53))continue;
                commitPick85(0);
            }else{
                releaseSelect57();
                if(!fallbackVerb119(&extraMoon53))continue;
            }
            session48.round=row;session48.table=table;result=pick;break;
        }
        if(k&(SCE_CTRL_LTRIGGER|SCE_CTRL_RTRIGGER)){
            table=(table+(k&SCE_CTRL_LTRIGGER?3:1))%4;
            showRoute55=table+1;routeWhen55=now48();continue;
        }
        if(k&SCE_CTRL_START){
            if(pick==10)pick=21;
            else if(pick==21)pick=22;
            else if(pick==22)pick=10;
            continue;
        }
        pick=arrowVerb57(pick,k);
    }
    lastVerb57=pick;
    releaseSelect57();return result;
}

static void colorPick56(int pick,int wild){
    editing55=3;
    roster52(1,pick,0);
    Cards56 *c=&front55.cards;
    c->index=extraColor53;c->wild=wild;
    unsigned off=palettePos53+pick*65536;
    for(int row=0;row<5;row++){
        if(!load48(mod52,off+512*(16*row+8),ui48->tile,512)){valid55=0;break;}
        for(int j=0;j<8 && row*8+j<36;j++){
            unsigned v=ui48->tile[32*j+16];
            c->colors[row*8+j]=(((v&3840)<<8)|((v&240)<<4)|(v&15))*17;
        }
    }
}
static void colorMove56(unsigned k,int *wild){
    unsigned c=extraColor53;
    if(*wild){
        if(k&(SCE_CTRL_UP|SCE_CTRL_DOWN)){
            extraColor53=c-c%6+(k&SCE_CTRL_UP?5:0);
            *wild=0;
        }
    }else if(k&SCE_CTRL_LEFT)extraColor53=(c+30)%36;
    else if(k&SCE_CTRL_RIGHT)extraColor53=(c+6)%36;
    else if(k&SCE_CTRL_UP){
        if(!(c%6))*wild=1;else --extraColor53;
    }else if(k&SCE_CTRL_DOWN){
        if(c%6==5)*wild=1;else ++extraColor53;
    }
}

/* As in 00427920, confirm advances one step: fighter, moon, color,
 * ready. Cancel in either sub-page goes back to character selection. */
static int routeExtra50(int boss){
    if(!boss)return verbSelect56();
    scriptStart55=now48();showRoute55=0;editing55=0;
    int at=cell53(1,0),step=0,table=0,wild=0,row=0;
    extraColor53=extraMoon53=0;
    for(;;){
        int pick=gridAA53[at];
        if(step==2)colorPick56(pick,wild);
        else{
            editing55=step?2:0;
            roster52(1,pick,0);
        }
        unsigned k=waitSelect54();editing55=0;tick56(k);
        if(k&back48){
            if(!step)return -1;
            step=wild=row=0;continue;
        }
        if(!step){
            if(!(k&(accept48|SCE_CTRL_SQUARE|SCE_CTRL_TRIANGLE))){
                at=arrow53(1,at,k);continue;
            }
            if(pick==99){pick=random53(1,now48());at=cell53(1,pick);}
            if(k&SCE_CTRL_TRIANGLE){editChoice53(pick,1);continue;}
            if(k&SCE_CTRL_SQUARE){
                row=chooseLadder53(1,pick,&table);
                if(row<0){row=0;continue;}
            }
            step=1;continue;
        }
        if(k&accept48){
            if(step==1){step=2;continue;}
            if(wild)extraColor53=((now48()*214013u+2531011u)>>16)%36;
            session48.round=row;session48.table=0;
            return pick;
        }
        if(step==1){
            if(k&(prev48|next48))extraMoon53=(extraMoon53+(k&prev48?2:1))%3;
        }else colorMove56(k,&wild);
    }
}
