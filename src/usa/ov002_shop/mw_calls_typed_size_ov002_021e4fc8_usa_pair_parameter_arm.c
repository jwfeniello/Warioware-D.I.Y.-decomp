/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveShopAfterSaving ov002_021e4fc8_usa_pair_parameter
#define StartClosingFade target_021e63c8_a3935904891
#define CancelPromptWindow target_020387d4
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/shop.h"

/* data_0219f010 + 0xD3: a flag of main that StartClosingFade also
 * clears (OpenBoothOption sets it when data_021a2b68 is set). */
extern signed char target_0219f010[];   /* [0xD3]: probably "busy", set while a song preview or the saving window runs */
extern s32 gShopSteps;
void CancelPromptWindow();

/* Done callback of the prompt sprite at 0x21B0C (step 58): hides the
 * prompt's controls, clears the flag at data_0219f010 + 0xD3 and starts
 * the closing transition into LeaveShop (SHOP_STEP_RELEASE_B).
 * The table entry is read by byte offset, as the matched code was
 * compiled. */
void LeaveShopAfterSaving(ShopScene *scene) {
  extern void StartClosingFade(ShopScene *, SceneCallback, int);
  SceneCallback step;

  CancelPromptWindow();
  target_0219f010[0xD3] = 0;
  step = *(const SceneCallback *)((u8 *)&gShopSteps + SHOP_STEP_RELEASE_B * 8);
  step.words[1] -= SCENE_CALLBACK_ADJUST;
  StartClosingFade(scene, step, 0);
}
