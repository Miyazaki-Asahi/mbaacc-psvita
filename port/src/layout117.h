/* Texture roles follow slot lifetimes. A moved control is a rigid group;
 * its input range and the original PC/RT vertex buffer are unaffected. */
#ifndef MB_LAYOUT117_H
#define MB_LAYOUT117_H
enum { AUTO117, GRID117, SLEEVE117, STYLE117, PALETTE117, LIST117,
       GAUGE117, CAT117, BACK117, MENU117, PHASE117 };
extern unsigned char mb_role117[1024];
/* Per-frame PC texture bindings. Slots are reused between bouts. */
enum { FLASH117=1, CUT117, SCORE117, SCORE_L117, SCORE_R117, ROLL117,
       SNAP117, WIN_L117, WIN_R117, SUN117, WAVE117, INK117, PLATE117, NAME117 };
extern unsigned char mb_fx117[1024];
extern unsigned mb_winner117,mb_score117;
#endif
