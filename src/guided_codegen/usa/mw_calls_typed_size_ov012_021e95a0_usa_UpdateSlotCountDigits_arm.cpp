/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMakerImportAnimationRow ov012_021e95a0_usa_UpdateSlotCountDigits
#define SetEntryAnimation target_02011960
#define SetWidgetPosition target_0200e560
#define _s32_div_f target_020b3f68
#define SetControlVisibility target_0200ea20
#define gSaveManagerHigh target_021cad24
#define CountArtBlocks target_02031200
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
extern u8 gSaveManagerHigh[];
int CountArtBlocks(u8 *game, int object, int animation);
/* The runtime division helper: the quotient in the low word (r0), the
 * remainder in the high word (r1). Plain / and % compile differently. */
long long _s32_div_f(int dividend, int divisor);
void SetEntryAnimation(void *control, int animation, int frame), SetControlVisibility(void *control, int visible),
    SetWidgetPosition(void *control, short x, short y);
}

/* Redraws row `animation` of the animation chooser: a row marked "Gimme"
 * has its picture, name, frame count and digits moved by 4 pixels (probably
 * pressed in) and its toggle and label show the mark; the digits show the
 * animation's art blocks, the tens only from 10, in grey for "Nah". The
 * label's animation is set twice. */
extern "C" void DrawMakerImportAnimationRow(MicrogameMaker *scene, int animation) {
  u8 gimme = scene->importAnimations[animation];
  short shift = gimme == 0 ? 0 : IMPORT_PRESSED_SHIFT;
  SetWidgetPosition(&scene->importAnimationWidgets[IMPORT_PICTURE + animation], shift, shift);
  SetWidgetPosition(&scene->importAnimationWidgets[IMPORT_NAME + animation], shift, shift);
  SetWidgetPosition(&scene->importAnimationWidgets[IMPORT_FRAMES + animation], shift, shift);
  SetWidgetPosition(&scene->importAnimationWidgets[IMPORT_TENS + animation], shift, shift);
  SetWidgetPosition(&scene->importAnimationWidgets[IMPORT_ONES + animation], shift, shift);
  SetEntryAnimation(&scene->importAnimationWidgets[IMPORT_TOGGLE + animation], 0, gimme);
  SetEntryAnimation(&scene->importAnimationWidgets[IMPORT_LABEL + animation], 0, gimme);
  SetEntryAnimation(&scene->importAnimationWidgets[IMPORT_LABEL + animation], 0, gimme);
  int blocks = CountArtBlocks(*(u8 **)(gSaveManagerHigh + MAKER_GAME_OFFSET),
                              scene->importWidgets[IMPORT_CURSOR].id, animation);
  if (blocks >= 10) {
    int grey = gimme ? 0 : IMPORT_DIGIT_GREY;
    int digit = (int)_s32_div_f(blocks, 10);
    SetEntryAnimation(&scene->importAnimationWidgets[IMPORT_TENS + animation], 0, digit + grey);
    SetControlVisibility(&scene->importAnimationWidgets[IMPORT_TENS + animation], 1);
  } else
    SetControlVisibility(&scene->importAnimationWidgets[IMPORT_TENS + animation], 0);
  int grey = gimme ? 0 : IMPORT_DIGIT_GREY;
  int digit = (int)(_s32_div_f(blocks, 10) >> 32);
  SetEntryAnimation(&scene->importAnimationWidgets[IMPORT_ONES + animation], 0, digit + grey);
}
