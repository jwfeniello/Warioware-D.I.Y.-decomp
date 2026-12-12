/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectFourOptionMenuEntry ov002_021e7ba8_usa_SelectFourOptionMenuEntry
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define gNoCallback target_020bfc00
#define SetMenuPanelControlsVisibility target_021e751c
#define ResetMenuOptionState target_021e6690
#define SetMenuMessageTextIfReady target_021eb284
#define MoveControlToControl target_0200ef78
#define MoveSpriteToObjectPos target_0200f144
#define PushControlAnimationKeyframe target_0200d840
#define SetPairedWidgetVisibility target_021e9b38
#define SetAnimationActive target_0200ee2c
#define SetMenuActionButtons target_021e9c2c
#define ApplyMenuCategoryLayout target_021ea520
#define SetMenuCategoryControlVisibility target_021ea710
#define InitializeMenuSlotDisplay target_021e5b10
#define AnimateMenuSlotTransition target_021e59cc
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
extern "C" void SetPairedWidgetVisibility(u8 *, int, MemberCallbackRecord),
    SetAnimationActive(u8 *, int);

extern "C" void SelectFourOptionMenuEntry(u8 *scene,
                                                             int choice,
                                                             int immediate) {
  if (immediate) {
    SetMenuPanelControlsVisibility(scene);
    SetControlVisibility(scene + 0x3e8c, 1);
    SetPairedWidgetVisibility(scene, 1, gNoCallback);
  }
  for (int i = 0; i < 4; i++) {
    u8 *item = scene + 0x3f64 + (i + 5) * 368;
    SetEntryAnimation(item, 0, 0);
    ResetMenuOptionState(scene, item);
  }
  target_021a2bdc = choice;
  if (choice >= 0 && choice < 4) {
    if (!target_021a2c60) {
      SetMenuMessageTextIfReady(scene, choice + 0x50000);
    }
    SetControlVisibility(scene + 0x4524, 1);
    if (immediate) {
      MoveControlToControl(scene + 0x4524, scene + 0x3f64 + target_021a2bdc * 368);
    } else {
      MoveSpriteToObjectPos(scene + 0x4524, scene + 0x3f64 + target_021a2bdc * 368, 8,
                      4);
    }
    SetEntryAnimation(scene + 0x3f64 + (target_021a2bdc + 5) * 368, 0, 1);
    PushControlAnimationKeyframe(
        ((CategoryWidget *)(scene + 0x3f64))[target_021a2bdc + 5].animation, 4);
  } else {
    SetControlVisibility(scene + 0x4524, 0);
    SetAnimationActive(scene + 0x10874, 0);
  }
}
