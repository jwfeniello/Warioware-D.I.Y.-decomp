/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowMakerObjectCost ov012_021e85ec_usa_UpdateObjectCapacityDigits
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
#define gSaveManagerHigh target_021cad24
#define CountObjectArtBlocks target_02031188
#define CountArtBlocks target_02031200
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
extern u8 gSaveManagerHigh[];
extern int gMakerObject;
int CountObjectArtBlocks(u8 *game, int object);
int CountArtBlocks(u8 *game, int object, int animation);
/* The runtime division helper: the quotient in the low word (r0), the
 * remainder in the high word (r1). */
long long _s32_div_f(int dividend, int divisor);
void SetEntryAnimation(void *control, int animation, int frame), SetControlVisibility(void *control, int visible),
    SetSpriteAnimationIndex(u8 *image, short animation);
}

/* Plain / and % compile to other code here. */
#define QUOTIENT(a, b) ((int)_s32_div_f((a), (b)))
#define REMAINDER(a, b) ((int)(_s32_div_f((a), (b)) >> 32))

/* Shows the cost of the object gMakerObject on costDigits: its art blocks,
 * or during an import (the animation chooser shown) the blocks of the
 * animations marked "Gimme"; a free object shows copyCost instead of 0.
 * The label shows which; the digits are hidden for 0, and the leading
 * zeros too. The visibility bit is read as a bit field: the mask form
 * compiles to a different test. */
extern "C" void ShowMakerObjectCost(MicrogameMaker *scene) {
  int cost;
  int i;
  u8 **game;
  game = (u8 **)(gSaveManagerHigh + MAKER_GAME_OFFSET);
  cost = CountObjectArtBlocks(*game, gMakerObject);
  if (MENU_CONTROL_BITS(&scene->importAnimationList)->visible) {
    cost = 0;
    for (i = 0; i < MAKER_ANIMATIONS; i++)
      if (scene->importAnimations[i])
        cost += CountArtBlocks(*game, gMakerObject, i);
  }
  SetEntryAnimation(&scene->costDigits[0], 0, MENU_CONTROL_BITS(&scene->importAnimationList)->visible != 0);
  if (!MENU_CONTROL_BITS(&scene->importAnimationList)->visible && !cost)
    cost = scene->copyCost;
  SetControlVisibility(&scene->costDigits[0], cost ? 1 : 0);
  SetControlVisibility(&scene->costDigits[CAPACITY_ONES], cost ? 1 : 0);
  SetControlVisibility(&scene->costDigits[CAPACITY_TENS], cost ? 1 : 0);
  SetControlVisibility(&scene->costDigits[CAPACITY_HUNDREDS], cost ? 1 : 0);
  if (!cost)
    return;
  SetSpriteAnimationIndex(scene->costDigits[CAPACITY_ONES].image,
                          (short)(REMAINDER(cost, 10) + CAPACITY_DIGIT_ANIMATION));
  SetSpriteAnimationIndex(scene->costDigits[CAPACITY_TENS].image,
                          (short)(REMAINDER(QUOTIENT(cost, 10), 10) + CAPACITY_DIGIT_ANIMATION));
  SetSpriteAnimationIndex(scene->costDigits[CAPACITY_HUNDREDS].image,
                          (short)(REMAINDER(QUOTIENT(cost, 100), 10) + CAPACITY_DIGIT_ANIMATION));
  SetControlVisibility(&scene->costDigits[CAPACITY_ONES], 1);
  SetControlVisibility(&scene->costDigits[CAPACITY_TENS], cost >= 10);
  SetControlVisibility(&scene->costDigits[CAPACITY_HUNDREDS], cost >= 100);
}
