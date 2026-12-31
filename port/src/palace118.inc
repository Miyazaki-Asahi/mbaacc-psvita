/* Visible palace scenes use the same 848x480 upload as the other modal
 * readers. Keep the dedicated 960x544 clock and the menu's own renderer
 * outside this lifetime. Neither needs a second wide allocation. */
static void beginPalace118(void){
    beginClassic118();
    plane118=classic118;
}
static void captionHero118(int y,const char *text,unsigned color){
    if(!plane118)center48(y,text,color);
    else label48((848-(int)strlen(text)*13)/2,y,text,color);
}
/* The MOD's 800x600 stills contain baked characters, chapter names and
 * credits. Centre-crop scenery and clock titles. On the unlettered
 * portrait plates, keep the upper 362 source rows including the faces. */
static int cropHero118(unsigned id){
    switch(id){
    case 35: case 40: case 91: case 102: case 128: case 134:
    case 151: case 153: case 166: case 178: case 183: case 210: case 230:
    case 231: case 259: case 269: case 280: case 303: case 308: case 334:
    case 354: case 356: case 375: case 387: case 85: case 113: case 390:
    case 38: case 101: case 127: case 160: case 179: case 209: case 240:
    case 265: case 279: case 324: case 333: case 353: case 374:
        return 59;
    case 57: case 77: case 108: case 130: case 162: case 211: case 217: case 233:
    case 257: case 285: case 291: case 292: case 294: case 304: case 306:
    case 311: case 336: case 344: case 358: case 378: case 380:
        return 0;
    default:return -1;
    }
}
static void stillHero118(unsigned id){
    int top=cropHero118(id);
    if(top==59){back118(ui48->scene);return;}
    if(top>=0){
        for(int y=0;y<480;y++){
            const uint16_t *p=ui48->scene+(top+(20+40*y)/53)*640;
            uint32_t *dst=row118(y);
            for(int x=0;x<848;x++)dst[x]=rgb565_118(p[(20+40*x)/53]);
        }
        return;
    }
    /* Keep all four edges of the credits, preview cards and illustrated
       pages. Carry their colours into the margins without copying glyphs
       or reflecting faces. Black, white and book paper remain solid. */
    int flat=id<=33;
    unsigned tone[2][16];
    if(!flat){
        /* Average a narrow rim in 32-row sections. Interpolating these
           colours prevents a single text stroke from becoming a streak. */
        for(int side=0;side<2;side++){
            for(int band=0;band<15;band++){
                const uint16_t *p=ui48->scene+band*32*640+(side?632:0);
                unsigned r=0,g=0,b=0;
                for(int j=0;j<32;j++)for(int i=0;i<8;i++){
                    unsigned c=p[640*j+i];
                    r+=(c>>11)<<3;g+=((c>>5)&63)<<2;b+=(c&31)<<3;
                }
                tone[side][band]=((r>>8)<<16)|((g>>8)<<8)|(b>>8);
            }
            tone[side][15]=tone[side][14];
        }
    }
    for(int y=0;y<480;y++){
        uint32_t *dst=row118(y);
        const uint16_t *src=ui48->scene+y*640;
        for(int x=0;x<640;x++)dst[104+x]=rgb565_118(src[x]);
        for(int side=0;side<2;side++){
            int start=side?744:103,dir=side?1:-1;
            unsigned c=dst[start-dir];
            if(flat){
                for(int x=0;x<104;x++)dst[start+x*dir]=c;
            }else{
                int k=y<16?0:y-16;
                unsigned glow=blend48(tone[side][k/32],tone[side][k/32+1],(k%32)*8);
                for(int x=0;x<104;x++)
                    dst[start+x*dir]=blend48(glow,0x030819,65+(x*155)/104);
            }
        }
    }
}
/* Widen the part of the arena between platforms. The two HP plates and
 * both character stands use the original pixels at their respective ends.
 * The same mapping is used during the opening zoom, the panel fade and play. */
static const uint16_t *arenaColumns118(void){
    static uint16_t col[848];
    if(!col[847])for(int i=0;i<848;i++)
        col[i]=i<240?i:i>=608?i-208:240+(i-240)*160/368;
    return col;
}
static void arenaBase118(void){
    const uint16_t *cols=arenaColumns118();
    for(int y=0;y<480;y++){
        const uint16_t *p=ui48->scene+y*640;
        uint32_t *dst=row118(y);
        for(int x=0;x<848;x++)dst[x]=rgb565_118(p[cols[x]]);
    }
}
/* Use the authored centre for actors, including their off-screen entry.
 * Bolts follow the same path between the two stationary damage targets.
 * Full-width lettered strips keep their aspect and travel an extra 208px. */
static int layerX118(const HeroLayer55 *d){
    if(!plane118)return d->x;
    if(d->w==640 && d->h==40)
        return d->x+104+(d->x*104)/640;
    int center=d->x+d->w/2;
    int delta=center<=216?0:center>=424?208:center-216;
    return d->x+delta;
}
