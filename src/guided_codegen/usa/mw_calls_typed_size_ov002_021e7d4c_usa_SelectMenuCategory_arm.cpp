/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMenuCategory ov002_021e7d4c_usa_SelectMenuCategory
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define SetMenuPanelControlsVisibility target_021e751c
#define SetMenuActionButtons target_021e9c2c
#define ApplyMenuCategoryLayout target_021ea520
#define SetMenuCategoryControlVisibility target_021ea710
#define ResetMenuOptionState target_021e6690
#define SetMenuMessageTextIfReady target_021eb284
#define MoveControlToControl target_0200ef78
#define InitializeMenuSlotDisplay target_021e5b10
#define MoveSpriteToObjectPos target_0200f144
#define AnimateMenuSlotTransition target_021e59cc
#define PushControlAnimationKeyframe target_0200d840
/* NAMES END */
struct CategoryWidget {
  unsigned char prefix[36], animation[332];
};
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Choices {
  int base[3];
};
extern "C" {
extern MemberCallbackRecord gNoCallback;
extern Choices target_021ed2a0;
extern int target_021a2bdc, target_021a2be0, target_021a2c60, target_021a2c04;
void SetMenuPanelControlsVisibility(u8 *),
    SetMenuActionButtons(u8 *, int, int, MemberCallbackRecord),
    ApplyMenuCategoryLayout(u8 *, int), SetMenuCategoryControlVisibility(u8 *),
    SetEntryAnimation(u8 *, int, int), ResetMenuOptionState(u8 *, u8 *),
    SetMenuMessageTextIfReady(u8 *, int), SetControlVisibility(u8 *, int),
    MoveControlToControl(u8 *, u8 *), InitializeMenuSlotDisplay(u8 *),
    MoveSpriteToObjectPos(u8 *, u8 *, int, int), AnimateMenuSlotTransition(u8 *, int),
    PushControlAnimationKeyframe(u8 *, int);
}

extern "C" void SelectMenuCategory(u8 *scene, int choice,
                                                      int immediate) {
  if (immediate) {
    SetMenuPanelControlsVisibility(scene);
    SetMenuActionButtons(scene, 1, 2, gNoCallback);
    ApplyMenuCategoryLayout(scene, target_021a2bdc);
    SetMenuCategoryControlVisibility(scene);
  }
  for (int i = 0; i < 3; i++) {
    u8 *item = scene + 0x4d2c + (i + 4) * 368;
    SetEntryAnimation(item, target_021a2bdc, 0);
    ResetMenuOptionState(scene, item);
  }
  target_021a2be0 = choice;
  if (choice >= 0 && choice < 3) {
    if (!target_021a2c60) {
      Choices choices = target_021ed2a0;
      SetMenuMessageTextIfReady(scene, choice + choices.base[target_021a2c04]);
    }
    SetControlVisibility(scene + 0x517c, 1);
    if (immediate) {
      MoveControlToControl(scene + 0x517c, scene + 0x4d2c + target_021a2be0 * 368);
      InitializeMenuSlotDisplay(scene);
    } else {
      MoveSpriteToObjectPos(scene + 0x517c, scene + 0x4d2c + target_021a2be0 * 368, 8,
                      4);
      AnimateMenuSlotTransition(scene, 1);
    }
    if (target_021a2be0 == 2)
      SetEntryAnimation(scene + 0x517c, 1, target_021a2bdc);
    else
      SetEntryAnimation(scene + 0x517c, 0, 0);
    SetEntryAnimation(scene + 0x4d2c + (target_021a2be0 + 4) * 368,
                    target_021a2bdc, 1);
    PushControlAnimationKeyframe(
        ((CategoryWidget *)(scene + 0x4d2c))[target_021a2be0 + 4].animation, 4);
  } else
    SetControlVisibility(scene + 0x517c, 0);
}
