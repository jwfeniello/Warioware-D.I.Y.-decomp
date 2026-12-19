/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMenuActionButtons ov002_021e9c2c_usa_SetMenuActionButtons
#define InitMenuButtonFromLayout target_021e9a6c
#define SetSlideInFromBottom target_0200f610
#define SetControlVisibility target_0200ea20
#define SetMenuActionButtons_data_021ed55c target_021ed55c
#define SetSlideInFromLeft target_0200f67c
#define SetSlideInFromRight target_0200f5e0
#define SetMotionReverse target_0200ee2c
#define SetWidgetListEnabled target_021e9ab0
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern MemberCallbackRecord gShopSteps[];
extern int gShopEntryMode, gShopOption;
/* gShopEntryHome: set by the screen that requests the shop (entry mode 2). */
extern u8 target_021a2b67;
/* Layout records (MenuLayout) of the action buttons, ov002 data. */
extern u8 target_021efff0[], target_021ed51c[], SetMenuActionButtons_data_021ed55c[], target_021f0030[];
void InitMenuButtonFromLayout(ShopScene *, MenuSprite *, u8 *), SetSlideInFromLeft(MenuSprite *, int),
    SetSlideInFromRight(MenuSprite *, int), SetSlideInFromBottom(MenuSprite *, int),
    SetControlVisibility(MenuSprite *, int), SetMotionReverse(MenuSprite *, int),
    SetWidgetListEnabled(ShopScene *, SceneList *, int, MemberCallbackRecord);
}

/* Sets the press callback of `sprite` to gShopSteps[step] with the stored
 * adjustment. */
#define SET_PRESS(sprite, step)                                     \
  {                                                                 \
    MemberCallbackRecord cb = gShopSteps[step];                     \
    cb.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;              \
    *(MemberCallbackRecord *)&(sprite).press = cb;                  \
  }

/* Sets up the two action buttons (actionButtons[0] and [1]) for button set
 * `set` when `active`, then enables or disables the action list with
 * `callback` and shows both buttons, animated while `active`. The sets and
 * the steps their buttons run (gShopSteps index: name):
 *   2 a booth: [0] 11 StartDefaultMenuCursorTransition (ExitShop) in entry
 *     mode 2 without gShopEntryHome, otherwise 127 SetUpMenuSelectionScreen
 *     (58 pixels lower); [1] 20 FocusSelectedMenuSlot at x 58, unlocked.
 *   3 booth 3: [0] 43 SetUpMenuSelectionScreen, [1] 113
 *     OpenBoothOptionView, unlocked.
 *   4 the shelf: in entry mode 2 [0] 10 CloseShopShelf and [1]
 *     146 ChooseMenuEntryCursorCallback, otherwise [0] 105
 *     UpdateSceneControls_021e4258 and [1] 102 ShowShopRecordResult; [1]
 *     at y 32, locked.
 *   5, 6 the ranking and view 6: [0] 42 CloseSalesRanking, [1] 98
 *     UpdateSelectedEntryStatus, shown only for gShopOption 0, locked. */
extern "C" void SetMenuActionButtons(ShopScene *scene, int active, int set, MemberCallbackRecord callback) {
  if (active) {
    switch (set) {
    case 2:
      if (gShopEntryMode == 2 && !target_021a2b67) {
        InitMenuButtonFromLayout(scene, &scene->actionButtons[0], target_021efff0);
        SET_PRESS(scene->actionButtons[0], 11)
      } else {
        InitMenuButtonFromLayout(scene, &scene->actionButtons[0], target_021ed51c);
        SET_PRESS(scene->actionButtons[0], 127)
        SetSlideInFromLeft(&scene->actionButtons[0], 58);
      }
      InitMenuButtonFromLayout(scene, &scene->actionButtons[1], SetMenuActionButtons_data_021ed55c);
      SET_PRESS(scene->actionButtons[1], 20)
      SetSlideInFromRight(&scene->actionButtons[1], 58);
      scene->actionButtons[1].flags &= ~SCENE_CONTROL_LOCKED;
      break;
    case 3:
      SET_PRESS(scene->actionButtons[0], 43)
      SET_PRESS(scene->actionButtons[1], 113)
      scene->actionButtons[1].flags &= ~SCENE_CONTROL_LOCKED;
      break;
    case 4:
      if (gShopEntryMode == 2) {
        InitMenuButtonFromLayout(scene, &scene->actionButtons[0], target_021ed51c);
        SET_PRESS(scene->actionButtons[0], 10)
        InitMenuButtonFromLayout(scene, &scene->actionButtons[1], target_021f0030);
        SET_PRESS(scene->actionButtons[1], 146)
        SetSlideInFromBottom(&scene->actionButtons[1], 32);
        scene->actionButtons[1].flags |= SCENE_CONTROL_LOCKED;
      } else {
        InitMenuButtonFromLayout(scene, &scene->actionButtons[0], target_021efff0);
        SET_PRESS(scene->actionButtons[0], 105)
        InitMenuButtonFromLayout(scene, &scene->actionButtons[1], target_021f0030);
        SET_PRESS(scene->actionButtons[1], 102)
        SetSlideInFromBottom(&scene->actionButtons[1], 32);
        scene->actionButtons[1].flags |= SCENE_CONTROL_LOCKED;
      }
      break;
    case 5:
    case 6:
      SET_PRESS(scene->actionButtons[0], 42)
      SET_PRESS(scene->actionButtons[1], 98)
      SetControlVisibility(&scene->actionButtons[1], gShopOption == 0);
      scene->actionButtons[1].flags |= SCENE_CONTROL_LOCKED;
      break;
    }
  }
  SetWidgetListEnabled(scene, &scene->actionList, active, callback);
  for (int i = 0; i < 2; i++) {
    MenuSprite *button = &scene->actionButtons[i];
    SetControlVisibility(button, 1);
    SetMotionReverse(button, active);
  }
}
