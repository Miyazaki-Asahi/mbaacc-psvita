/* 42FFA0 allocates five separators and a PC-only CHANGE SCREEN button.
 * Reuse the last separator for voice volume after SE, and the native
 * screen button for the confirm binding. Keep all 24 original owners. */
extern int mb_menu_count60(void),mb_language60(void),mb_song60(void),mb_save_options60(int,int);
extern void mb_menu_sync60(int,int);
extern unsigned mb_hide_saber71(void);
extern int mb_save_saber71(unsigned);
extern int mb_pref_system73(void),mb_save_system73(unsigned);
extern unsigned mb_cross109(void),mb_fullscreen116(void);
extern int mb_save_screen116(unsigned);
extern int mb_save_confirm109(unsigned);
extern unsigned mb_voice_level117(void);
extern int mb_save_voice117(unsigned);
static unsigned failed60,queuedSong85,queuedVoice117;
static unsigned voiceChoice117(void){
    return queuedVoice117?queuedVoice117-1:mb_voice_level117();
}
unsigned mb_settings60(void){
    unsigned song=queuedSong85?queuedSong85-1:(unsigned)mb_song60();
    return (voiceChoice117()<<20)|(mb_cross109()<<19)|((unsigned)mb_pref_system73()<<17)|(mb_hide_saber71()<<2)|
           ((unsigned)mb_language60()<<4)|(song<<8)|(failed60<<16);
}
static int localKey85(X86Guest *g,unsigned slot,const char *s){
    unsigned n=strlen(s);
    return RD32(g,slot+16)==n && RD32(g,slot+20)==15 &&
           !memcmp(mb_span(g,slot,n+1),s,n+1);
}
static void inline85(X86Guest *g,unsigned slot,const char *s){
    unsigned n=strlen(s);
    memcpy(mb_span(g,slot,n+1),s,n+1);
    WR32(g,slot+16,n);
}
static __attribute__((noinline,noclone)) unsigned optionColumn85(X86Guest *g,unsigned root){
    if(!root || !mb_span(g,root,0xe0) || RD32(g,root)!=0x5366a0)return 0;
    unsigned list=RD32(g,root+16);
    if(!list || !mb_span(g,list,4) || RD32(g,root+20)!=list+4)return 0;
    unsigned column=RD32(g,list);
    if(!column || !mb_span(g,column,0x78) || RD32(g,column)!=0x5366d0)return 0;
    unsigned rows=RD32(g,column+0x4c);
    if(!rows || !mb_span(g,rows,24*4) || RD32(g,column+0x50)!=rows+24*4)return 0;
    unsigned lang=RD32(g,rows+18*4);
    if(!lang || !mb_span(g,lang,0x58))return 0;
    if(RD32(g,lang)==0x53604c && localKey85(g,lang+64,"VitaPref1"))return column;
    /* Validate all original records before modifying anything. Install
       only before the first navigation, when the cursor is on Difficulty. */
    if(RD32(g,column+0x40) || !localKey85(g,root+36,"Difficulty"))return 0;
    static const unsigned char order[]={
        0,1,2,3,4,6,7,21,9,10,11,12,13,15,16,18,19,20,5,8,14,17,22,23};
    static const char *const labels[]={"LANGUAGE","MENU MUSIC","HIDDEN CAST","MENU THEME","CONFIRM BUTTON","VOICE VOLUME"};
    unsigned row[24];
    for(unsigned i=0;i<24;i++){
        unsigned v=row[i]=RD32(g,rows+4*order[i]);
        if(!v || !mb_span(g,v,0x58))return 0;
        if(i==7 || (i>=18 && i<=21)){
            if(RD32(g,v)!=0x536094 || !localKey85(g,v+36,"") || !localKey85(g,v+64,""))return 0;
        }else if(RD32(g,v+24)!=15)return 0;
    }
    /* Native index 20 becomes 17 after the Vita rows move. The
       original short strings have capacity 15, so no heap pointer is lost. */
    if(RD32(g,row[17])!=0x53604c || !localKey85(g,row[17]+36,"CHANGE SCREEN") ||
       !localKey85(g,row[17]+64,"ChangeScreen") ||
       !localKey85(g,row[22]+64,"Default") || !localKey85(g,row[23]+64,"Exit"))return 0;
    for(unsigned i=0;i<24;i++){
        unsigned v=row[i];
        WR32(g,rows+4*i,v);
        WR32(g,v+24,14);
        if(i==7 || i==17 || (i>=18 && i<=21)){
            unsigned field=i==7?5:i==17?4:i-18;
            char key[]="VitaPref1";key[8]+=(char)field;
            WR32(g,v,0x53604c);
            WR32(g,v+4,1); WR32(g,v+12,1);
            inline85(g,v+36,labels[field]);
            inline85(g,v+64,key);
        }
    }
    return column;
}
/* Native selector rows store their choice at +0x58. Do not replace the
   vectors or shorten them: the original owner frees these on exit. */
static void displayChoice116(X86Guest *g,unsigned column,unsigned i,const char *key,unsigned value){
    unsigned row=RD32(g,RD32(g,column+0x4c)+4*i);
    if(row && mb_span(g,row,0x5c) && RD32(g,row)==0x536654 &&
       localKey85(g,row+64,key) && RD32(g,row+88)!=value)WR32(g,row+88,value);
}
static int settingsInput60(X86Guest *g,unsigned scene,unsigned last,unsigned keys,unsigned edge,unsigned dir){
    static unsigned olddir,repeat;
#if defined(__vita__) && defined(__arm__) && defined(MB_VITA)
    extern void mb_sync_volume116(X86Guest *,unsigned);
    mb_sync_volume116(g,scene);
#endif
    if(scene!=12){
        if(queuedVoice117)mb_save_voice117(queuedVoice117-1);
        olddir=queuedVoice117=queuedSong85=failed60=0;
        return 0;
    }
    unsigned root=RD32(g,0x76e98c),column=optionColumn85(g,root);
    if(!column)return 0;
    /* NORMAL means no frame skipping, standard game aspect. SCREEN MODE
       is a separate Vita presentation choice (native index 0 = FULL). */
    displayChoice116(g,column,12,"FrameSkip",1);
    displayChoice116(g,column,13,"ASPECT_RATIO",0);
    displayChoice116(g,column,16,"ScreenMode",!mb_fullscreen116());
    if(last!=12 || RD32(g,root+0x84)!=2 || !RD32(g,root+0x7c))return 0;
    unsigned focus=RD32(g,column+64);
    unsigned moved=olddir!=dir,now=(unsigned)d9_frame_count;
    olddir=dir;
    if(moved)repeat=now+13;
    unsigned horizontal=dir==4 || dir==6;
    unsigned shoulders=edge&(SCE_CTRL_LTRIGGER|SCE_CTRL_RTRIGGER);
    /* Commit only the final volume when a held input ends. */
    if(queuedVoice117 && (!horizontal || focus!=7 || (edge&(SCE_CTRL_CROSS|SCE_CTRL_CIRCLE)))){
        failed60=!mb_save_voice117(queuedVoice117-1);
        queuedVoice117=0;
        if(failed60)return 1;
    }
    /* Holding the music control updates the display without writing a
       file on every repeat. Flush the final choice before leaving it. */
    if(queuedSong85 && (!horizontal || focus!=19 || (edge&(SCE_CTRL_CROSS|SCE_CTRL_CIRCLE)))){
        failed60=!mb_save_options60(mb_language60(),(int)queuedSong85-1);
        queuedSong85=0;
        if(failed60)return 1;
    }
    if(dir==2 || dir==8)failed60=0;
    if((edge&SCE_CTRL_CIRCLE) && focus==22 && !dir){
        failed60=!(mb_save_options60(1,0) && mb_save_saber71(0) && mb_save_system73(0) && mb_save_confirm109(0) && mb_save_screen116(0) && mb_save_voice117(10));
        displayChoice116(g,column,16,"ScreenMode",!mb_fullscreen116());
        return 0; /* Let 4323E8 reset the PC options. */
    }
    if(focus==12 || focus==13 || focus==16){
        /* Keep vertical navigation and Back available. Block duplicate
           samples, diagonal input and held keys from the native handler. */
        int adjust=dir && dir!=2 && dir!=8;
        if(keys&SCE_CTRL_CROSS)return adjust;
        int confirm=!dir && (edge&SCE_CTRL_CIRCLE);
        if(focus==16 && (confirm || (horizontal && moved) || shoulders)){
            unsigned full=confirm?!mb_fullscreen116():dir==4 || (shoulders&SCE_CTRL_LTRIGGER);
            failed60=!mb_save_screen116(full);
            displayChoice116(g,column,16,"ScreenMode",!mb_fullscreen116());
        }
        return adjust || (keys&(SCE_CTRL_CIRCLE|SCE_CTRL_LTRIGGER|SCE_CTRL_RTRIGGER))!=0;
    }
    if(keys&SCE_CTRL_CROSS)return 0;
    if(focus==17){
        /* Menu input is already normalized to CIRCLE. Consume the full
           press here; the caller latches the physical key until release
           so a second controller poll cannot reinterpret it as Back. */
        int confirm=!dir && (edge&SCE_CTRL_CIRCLE);
        if(confirm || (horizontal && moved) || shoulders)
            failed60=!mb_save_confirm109(mb_cross109()^1u);
        return horizontal || (keys&(SCE_CTRL_CIRCLE|SCE_CTRL_LTRIGGER|SCE_CTRL_RTRIGGER))!=0;
    }
    if(focus!=7 && (focus<18 || focus>21))return 0;
    if(!horizontal && !shoulders){
        /* A held shoulder is sampled twice. Never forward the second
           raw L/R button as a PC action from the voice slider. */
        unsigned consume=SCE_CTRL_CIRCLE;
        if(focus==7)consume|=SCE_CTRL_LTRIGGER|SCE_CTRL_RTRIGGER;
        return (keys&consume)!=0;
    }
    if(!moved && !shoulders){
        if((focus!=7 && focus!=19) || (int)(now-repeat)<0)return 1;
        repeat=now+3;
    }
    int step=(dir==4 || (shoulders&SCE_CTRL_LTRIGGER))?-1:1;
    if(focus==7){
        int level=(int)voiceChoice117()+step;
        if((unsigned)level<=20){
            if(horizontal){queuedVoice117=(unsigned)level+1;failed60=0;}
            else failed60=!mb_save_voice117((unsigned)level);
        }
    }
    if(focus==18)failed60=!mb_save_options60((mb_language60()+3+step)%3,mb_song60());
    if(focus==19){
        int count=mb_menu_count60();
        if(count>1){
            int song=queuedSong85?(int)queuedSong85-1:mb_song60();
            song=(song+count+step)%count;
            if(horizontal){queuedSong85=(unsigned)song+1;failed60=0;}
            else failed60=!mb_save_options60(mb_language60(),song);
        }
    }
    if(focus==20)failed60=!mb_save_saber71(mb_hide_saber71()^1);
    if(focus==21)failed60=!mb_save_system73((mb_pref_system73()+3+step)%3);
    return 1;
}
