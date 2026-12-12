/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectSingleMenuOption ov002_021e7f88_usa_SelectSingleMenuOption
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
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

extern "C" void SelectSingleMenuOption(u8 *scene, int choice,
                                                          int immediate) {
  if (immediate) {
    SetMenuPanelControlsVisibility(scene);
    SetMenuActionButtons(scene, 1, 3, gNoCallback);
    ApplyMenuCategoryLayout(scene, 3);
    SetControlVisibility(scene + 0x642c, 1);
    SetMenuCategoryControlVisibility(scene);
  }
  u8 *widgets = scene + 0x6504;
  SetEntryAnimation(widgets + 736, 0, 0);
  ResetMenuOptionState(scene, widgets + 736);
  target_021a2be0 = choice;
  if (choice >= 0 && choice < 1) {
    SetMenuMessageTextIfReady(scene, choice + 0x50004);
    SetControlVisibility(scene + 0x6674, 1);
    if (immediate) {
      MoveControlToControl(scene + 0x6674, scene + 0x6504 + target_021a2be0 * 368);
      InitializeMenuSlotDisplay(scene);
    } else {
      MoveSpriteToObjectPos(scene + 0x6674, scene + 0x6504 + target_021a2be0 * 368, 8,
                      4);
      AnimateMenuSlotTransition(scene, 1);
    }
    SetEntryAnimation(scene + 0x6504 + (target_021a2be0 + 2) * 368, 0, 1);
    PushControlAnimationKeyframe(
        ((CategoryWidget *)(scene + 0x6504))[target_021a2be0 + 2].animation, 4);
  } else
    SetControlVisibility(scene + 0x6674, 0);
}
