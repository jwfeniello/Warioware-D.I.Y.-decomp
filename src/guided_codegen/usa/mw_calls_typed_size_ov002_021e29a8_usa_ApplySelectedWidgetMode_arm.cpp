/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunUnlockAnnouncement ov002_021e29a8_usa_ApplySelectedWidgetMode
#define gNoCallback target_020bfc00
#define FlashStage5Tile target_021e23e0
#define FlashStage6Tile target_021e2548
#define UnlockFinalMenuEntries target_021e26b0
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern MemberCallbackRecord gNoCallback, gShopSteps[];
void FlashStage5Tile(ShopScene *, u8 *), FlashStage6Tile(ShopScene *, u8 *),
    UnlockFinalMenuEntries(ShopScene *, u8 *), RestartControlAnimation(MenuMask *, int);
}

/* Runs when the unlock announcement window is open: flashes stage 5's or
 * 6's tile (AnimateWidgetModeTransition_*), or for stage 18 unlocks the
 * last stages and lets the window run 90 frames more, then
 * StartFadeAndSetCursor_021e2a44 (gShopSteps[22]). */
extern "C" void RunUnlockAnnouncement(ShopScene *scene,
                                                           u8 *widget) {
  *(MemberCallbackRecord *)(widget + 180) = gNoCallback; /* done */
  switch (scene->announcedStage) {
  case 5:
    FlashStage5Tile(scene, widget);
    break;
  case 6:
    FlashStage6Tile(scene, widget);
    break;
  case 18:
    UnlockFinalMenuEntries(scene, widget);
    RestartControlAnimation(&scene->textWidget, 90);
    MemberCallbackRecord p = gShopSteps[SHOP_STEP_FADE_AND_SET_CURSOR];
    p.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&scene->textWidget.done = p;
    break;
  }
}
