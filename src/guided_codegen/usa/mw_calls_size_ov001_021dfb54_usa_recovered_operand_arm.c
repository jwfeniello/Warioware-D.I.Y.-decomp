/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ZoomMainMenuPictures ov001_021dfb54_usa_recovered_operand
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/main_menu.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

/* The four words (pa, pb, pc, pd) of a sub screen affine matrix. */
#define SUB_MATRIX(offset) ((s32 *)((u8 *)&gScreens[SCREEN_SUB] + (offset)))
s32 target_0208f6e8(s32);

/* The zoom while a building opens, the fade's step
 * (MAIN_MENU_CALLBACK_ZOOM): grows zoomBg2 and zoomBg3 by
 * 0x800 - zoomStep * 0x80 and sets the sub screen's BG2 and BG3 matrices
 * to its reciprocal on the diagonal (target_0208f6e8 is FX_Inv:
 * it divides 0x1000 << 32 by the value with the hardware divider), so the
 * pictures grow. */
void ZoomMainMenuPictures(MainMenu *menu) {
    s32 scale;
    s32 scale_2;

    menu->zoomBg2 = (s32) (menu->zoomBg2 + (0x800 - (menu->zoomStep << 7)));
    scale = target_0208f6e8(menu->zoomBg2);
    SUB_MATRIX(MAIN_MENU_BG2_MATRIX)[0] = scale;
    SUB_MATRIX(MAIN_MENU_BG2_MATRIX)[1] = 0;
    SUB_MATRIX(MAIN_MENU_BG2_MATRIX)[2] = 0;
    SUB_MATRIX(MAIN_MENU_BG2_MATRIX)[3] = scale;
    menu->zoomBg3 = (s32) (menu->zoomBg3 + (0x800 - (menu->zoomStep << 7)));
    scale_2 = target_0208f6e8(menu->zoomBg3);
    SUB_MATRIX(MAIN_MENU_BG3_MATRIX)[0] = scale_2;
    SUB_MATRIX(MAIN_MENU_BG3_MATRIX)[1] = 0;
    SUB_MATRIX(MAIN_MENU_BG3_MATRIX)[2] = 0;
    SUB_MATRIX(MAIN_MENU_BG3_MATRIX)[3] = scale_2;
    menu->zoomStep = (s32) (menu->zoomStep + 1);
}
