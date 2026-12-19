/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMenuSecondaryActionButtons ov002_021e9fe4_usa_SetMenuSecondaryActionButtons
#define SetControlVisibility target_0200ea20
#define InitMenuButtonFromLayout target_021e9a6c
#define SetEntryAnimation target_02011960
#define JumpObjectMotionToStart target_0200e47c
#define JumpObjectMotionToForwardEnd target_0200e4a4
#define IsCurrentEntryFlagSet target_021ec6a8
#define SetMenuSecondaryActionButtons_data_021f064c target_021f064c
#define SetMenuSecondaryActionButtons_data_021f068c target_021f068c
#define gSaveWorkBuffer target_021a5d24
#define SetWidgetListEnabled target_021e9ab0
#define IsCreationHeaderValid target_0202da58
#define gSaveManager target_021a2d24
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern MemberCallbackRecord gShopSteps[];
extern int gShopEntryMode, gShopOption, gShopKind;
/* Layout records (MenuLayout) of the secondary action buttons, ov002 data. */
extern u8 SetMenuSecondaryActionButtons_data_021f064c[], SetMenuSecondaryActionButtons_data_021f068c[], target_021f0070[], target_021f00b0[];
/* data_021a5d24: gSaveManager + 0x3000, work buffer 0 (wwdiy/save.h). */
extern u8 gSaveWorkBuffer[];
void InitMenuButtonFromLayout(ShopScene *, MenuSprite *, u8 *), SetControlVisibility(MenuSprite *, int),
    SetWidgetListEnabled(ShopScene *, SceneList *, int, MemberCallbackRecord);
int IsCurrentEntryFlagSet(ShopScene *), IsCreationHeaderValid(u8 *);
void SetEntryAnimation(MenuSprite *, int, int), JumpObjectMotionToStart(MenuSprite *),
    JumpObjectMotionToForwardEnd(MenuSprite *);
}

/* Sets the press callback of `sprite` to gShopSteps[step] with the stored
 * adjustment. */
#define SET_PRESS(sprite, step)                                     \
  {                                                                 \
    MemberCallbackRecord cb = gShopSteps[step];                     \
    cb.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;              \
    *(MemberCallbackRecord *)&(sprite).press = cb;                  \
  }

/* Sets up the four secondary action buttons (secondaryActionButtons[0]-[3])
 * for button set `set` when `active`, then enables or disables the list
 * with `callback`. The sets and the steps their buttons run (gShopSteps
 * index: name):
 *   4 the shelf: [0] 38 CloseShopShelf, [1] 40
 *     ShowShopRecordMessage (shown in entry mode 0 with gShopOption 0),
 *     [2] 14 ConfirmSelectedMenuEntry (shown when IsCurrentEntryFlagSet),
 *     [3] 4 ApplyMenuEntryStatusChange, its animation gShopKind.
 *   5 the ranking: [0] 12 CloseSalesRanking, [1] 89
 *     ShowShopRecordMessage, [3] 34 UpdateSelectedEntryStatus; [1] and
 *     [2] hidden.
 *   7 the stages: [0] 32 CloseStageMenu, [1] 33
 *     ShowShopSlotConfirmation, [2] 80 ShowSelectedRecordDialog, [3] 31
 *     StartMenuCursorTransition, all shown.
 * Buttons [1]-[3] are then enabled when work buffer 0 holds a valid
 * creation and closed otherwise. */
extern "C" void SetMenuSecondaryActionButtons(ShopScene *scene, int active, int set, MemberCallbackRecord callback) {
  if (active) {
    switch (set) {
    case 4:
      InitMenuButtonFromLayout(scene, &scene->secondaryActionButtons[1], SetMenuSecondaryActionButtons_data_021f064c);
      InitMenuButtonFromLayout(scene, &scene->secondaryActionButtons[2], SetMenuSecondaryActionButtons_data_021f068c);
      SetControlVisibility(&scene->secondaryActionButtons[1], gShopEntryMode == 0 && gShopOption == 0);
      SetControlVisibility(&scene->secondaryActionButtons[2], IsCurrentEntryFlagSet(scene));
      SET_PRESS(scene->secondaryActionButtons[1], 40)
      SET_PRESS(scene->secondaryActionButtons[2], 14)
      SET_PRESS(scene->secondaryActionButtons[0], 38)
      SET_PRESS(scene->secondaryActionButtons[3], 4)
      SetEntryAnimation(&scene->secondaryActionButtons[3], gShopKind, 0);
      break;
    case 5:
      SetControlVisibility(&scene->secondaryActionButtons[2], 0);
      SetControlVisibility(&scene->secondaryActionButtons[1], 0);
      SET_PRESS(scene->secondaryActionButtons[1], 89)
      SET_PRESS(scene->secondaryActionButtons[0], 12)
      SET_PRESS(scene->secondaryActionButtons[3], 34)
      SetEntryAnimation(&scene->secondaryActionButtons[3], 0, 0);
      break;
    case 7:
      InitMenuButtonFromLayout(scene, &scene->secondaryActionButtons[1], target_021f0070);
      InitMenuButtonFromLayout(scene, &scene->secondaryActionButtons[2], target_021f00b0);
      SetControlVisibility(&scene->secondaryActionButtons[1], 1);
      SetControlVisibility(&scene->secondaryActionButtons[2], 1);
      SET_PRESS(scene->secondaryActionButtons[1], 33)
      SET_PRESS(scene->secondaryActionButtons[2], 80)
      SET_PRESS(scene->secondaryActionButtons[0], 32)
      SET_PRESS(scene->secondaryActionButtons[3], 31)
      SetEntryAnimation(&scene->secondaryActionButtons[3], 0, 0);
      break;
    }
  }
  SetWidgetListEnabled(scene, &scene->secondaryActionList, active, callback);
  u8 *creation = gSaveWorkBuffer;
  if ((int)creation && IsCreationHeaderValid(creation)) {
    JumpObjectMotionToStart(&scene->secondaryActionButtons[1]);
    JumpObjectMotionToStart(&scene->secondaryActionButtons[2]);
    JumpObjectMotionToStart(&scene->secondaryActionButtons[3]);
  } else {
    JumpObjectMotionToForwardEnd(&scene->secondaryActionButtons[1]);
    JumpObjectMotionToForwardEnd(&scene->secondaryActionButtons[2]);
    JumpObjectMotionToForwardEnd(&scene->secondaryActionButtons[3]);
  }
}
