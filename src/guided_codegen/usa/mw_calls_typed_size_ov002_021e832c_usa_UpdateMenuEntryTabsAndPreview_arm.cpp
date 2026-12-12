/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMenuEntryTabsAndPreview ov002_021e832c_usa_UpdateMenuEntryTabsAndPreview
#define SetEntryAnimation target_02011960
#define SetAnimationActive target_0200ee2c
#define SetSelectedEntryPanelCallback target_021e5c04
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define SetMenuSecondaryActionButtons target_021e9fe4
#define ResetMenuPanelLayout target_0204263c
#define SetControlCallback_021e6574 target_021e6574
#define GetRankedMenuRecord target_021eb42c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

struct Flags {
  u8 other : 2, pressed : 1, ready : 1, low : 3, open : 1;
};
extern "C" {
extern MemberCallbackRecord gNoCallback;
extern int target_021a2c7c, target_021a2cc0, target_021a2cc4;
void SetEntryAnimation(u8 *, int, int), target_021e471c(u8 *, u8 *),
    SetMenuSecondaryActionButtons(u8 *, int, int, MemberCallbackRecord),
    ResetMenuPanelLayout(u8 *), SetControlCallback_021e6574(u8 *), SetSelectedEntryPanelCallback(u8 *, int),
    SetAnimationActive(u8 *, int), SetControlVisibility(u8 *, int);
signed char *GetRankedMenuRecord(u8 *, int, int, int);
}

extern "C" void UpdateMenuEntryTabsAndPreview(u8 *scene,
                                                                 int animate) {
  for (int i = 0; i <= 2; i++)
    SetEntryAnimation(scene + 0x6c74 + 368 * i, 0, 0);
  SetEntryAnimation(scene + 0x6c74 + 368 * target_021a2c7c, 0, 1);
  for (int i = 3; i <= 5; i++)
    SetEntryAnimation(scene + 0x6c74 + 368 * i, 0, 0);
  SetEntryAnimation(scene + 0x6c74 + 368 * (target_021a2cc0 + 3), 0, 1);
  target_021e471c(scene, scene + 0x6b9c);
  ((Flags *)(scene + 0x2dc52))->pressed = 0;
  ((Flags *)(scene + 0x2dc52))->ready = 0;
  *(int *)(scene + 0x2dc70) = 20;
  if (animate)
    SetMenuSecondaryActionButtons(scene, 1, 5, gNoCallback);
  signed char *entry =
      GetRankedMenuRecord(scene, target_021a2c7c, target_021a2cc0, target_021a2cc4);
  if (entry && entry[1] != -1) {
    *(int *)(scene + 0x2dc48) = entry[1];
    ResetMenuPanelLayout(scene + 0x12854);
    if (!((Flags *)(scene + 0x2dc52))->open)
      SetControlCallback_021e6574(scene);
    else
      SetSelectedEntryPanelCallback(scene, 1);
    SetAnimationActive(scene + 0x10f0c, 1);
    SetControlVisibility(scene + 0xadfc, 1);
  } else {
    if (((Flags *)(scene + 0x2dc52))->open)
      SetSelectedEntryPanelCallback(scene, 0);
    SetAnimationActive(scene + 0x10f0c, 0);
    SetControlVisibility(scene + 0xadfc, 0);
  }
  scene[0x10f2c] |= 128;
  SetAnimationActive(scene + 0x10104, 0);
}
