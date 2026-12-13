/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSelectedEntryPanelCallback ov002_021e5c04_usa_SetSelectedEntryPanelCallback
#define gNoCallback target_020bfc00
#define SlideCaseOut target_02042710
#define ShowStatPanel target_021eae70
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern MemberCallbackRecord gShopSteps[];
extern MemberCallbackRecord gNoCallback;
void SetControlVisibility(ShopCase *, int), SlideCaseOut(ShopCase *),
    ShowStatPanel(ShopScene *, int);
}

/* Starts the item panel's SlideCaseOut (called by
 * func_ov002_021e381c, 0x021e832c, ConfigureRecordMenuActions and
 * ActivateSelectedMenuEntry): clears the panel list's step and done, shows the item panel and starts
 * the animation, whose callback is InitControlAndSetCallback6574
 * (SHOP_STEP_START_STAT_DELAY: the stat rows follow after a delay) when
 * `withStats` is set, else UpdateAndResetGlobal_021e54ac. Hides the stat
 * list for now (ShowStatPanel(scene, 0)), sets SHOP_FLAG_20 and
 * clears SHOP_FLAG_BADGE_SHOWN. */
extern "C" void SetSelectedEntryPanelCallback(ShopScene *scene, int withStats) {
  *(MemberCallbackRecord *)&scene->panelList.step = gNoCallback;
  *(MemberCallbackRecord *)&scene->panelList.done = gNoCallback;
  SetControlVisibility(&scene->itemPanel, 1);
  SlideCaseOut(&scene->itemPanel);
  MemberCallbackRecord first;
  MemberCallbackRecord second;
  MemberCallbackRecord callback;
  if (withStats) {
    first = gShopSteps[SHOP_STEP_START_STAT_DELAY];
    first.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    callback = first;
  } else {
    second = gShopSteps[SHOP_STEP_RESET_GLOBAL_54AC];
    second.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    callback = second;
  }
  *(MemberCallbackRecord *)&scene->itemPanel.callback = callback;
  ShowStatPanel(scene, 0);
  scene->flags |= SHOP_FLAG_20;
  scene->flags &= ~SHOP_FLAG_BADGE_SHOWN;
}
