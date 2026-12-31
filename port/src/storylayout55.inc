/* Shared 640x480 arcade coordinates. PC 004C3090 also initializes the
 * fifth text slot at y=346 for epilogues, outside the speech bubble. */
#ifndef MB_STORYLAYOUT55
#define MB_STORYLAYOUT55
enum {
    speakX55=64,speakY55=54,winY55=32,winHeight55=144,
    nameX55=96,nameY55=432,lineY55=462,tailX55=82
};
static int speakPitch55(unsigned rows){
    return rows>4?24:rows==4?28:36;
}
static int speakTop55(unsigned rows){
    return rows>4?44:rows==4?51:speakY55;
}
/* Reserve one 24-pixel end-of-page mark even on a full last row. */
static int speakSpan55(unsigned cols){
    return cols>26?548:520;
}
static int speakCell55(unsigned cols){
    return cols && 20*cols>(unsigned)speakSpan55(cols)?speakSpan55(cols)/cols:20;
}
static const unsigned pageBits55[18]={
    0x3fff0,0x20018,0x20014,0x2f012,0x2001f,0x2f801,
    0x20001,0x2efbd,0x20001,0x2d701,0x20001,0x2fbbd,
    0x20001,0x2fdfd,0x20001,0x20001,0x20001,0x3ffff
};
#endif
