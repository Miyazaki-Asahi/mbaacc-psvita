/* The two story players share the MAIN MENU plate, type, focus ribbon
 * and rules. A movie is a cropped 640x360 surface, so every modal fits
 * in rows 60..419. No reader state is changed behind a paused movie. */
static unsigned progressHero53(int save,unsigned bits);
static int unlocked117(unsigned flags,unsigned at){
    if(at>=COUNT50(palaces50))return 0;
    unsigned previous=(1u<<at)-1;
    return (flags&previous)==previous;
}
static int cleared117(unsigned flags,unsigned at){
    return unlocked117(flags,at) && (flags&(1u<<at));
}
static void ink117(int x,int y,unsigned key,int left,unsigned color){
    /* Width controls glyph scale. Pitch controls the receiving surface. */
    ExtraCanvas60 v={image118()+mid118(),640,480,width118()};
    if(left)x+=(extraGlyph60[key][1]*640+362)/1448;
    extraText60(v,x+1,y+2,key,0x030312);
    extraText60(v,x,y,key,color);
}
static void bottom117(int y,int h,unsigned key){
    glass117(0,y,width118(),h,y>=421?256:223);
    ink117(320,y+h/2,key,0,0xf8faff);
}
static void title117(int palace){
    field51();
#if (defined(__vita__) && defined(__arm__)) || defined(TEST_READER_WIDE117)
    listEdges117=1;listFocusY117=listFocusH117=0;
#endif
    ink117(75,80,6+7*extraLanguage60()+(palace?3:2),1,0xffffff);
    box48(0,107,640,1,0xe6f8ff,212);
    bottom117(402,67,11+7*extraLanguage60());
}
static void root117(int palace,int selected){
    int lang=extraLanguage60();
    title117(palace);
    for(int i=0;i<3;i++){
        int y=180+61*i;
        if(selected==i)ribbon117(0,y-19,640,39);
        if(palace)ink117(82,y,palChallenge117+3*i+lang,1,0xffffff);
        else renderLine60(82,y-11,uiLines50[5+i],501,~0u,0,0);
    }
}
static void arenaModal117(int mode,const int *ids,int count,int pos){
    int y=modal117(count,pos,46);
    if(mode==3)ink117(320,y,palPause117+extraLanguage60(),0,0xffffff);
    else mid50(y-11,arena50+(mode==1?17:18));
    for(int i=0;i<count;i++)mid50(y+46*(1+i)-11,arena50+ids[i]);
}
