/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSceneSelectionControls ov002_021e7668_usa_ShowSceneSelectionControls
#define SetControlVisibility target_0200ea20
#define gSaveManagerHigh target_021cad24
#define SetMenuControlsVisibility target_020463c0
#define ShowPendingMenuNotification target_021e77a8
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern u8 gSaveManagerHigh[];
extern MemberCallbackRecord target_021ef7c0[];
void SetControlVisibility(u8 *, int), SetMenuControlsVisibility(u8 *, int, int, int),
    ShowPendingMenuNotification(u8 *);
}

extern "C" void ShowSceneSelectionControls(u8 *scene) {
  gSaveManagerHigh[0xb08] = 1;
  SetControlVisibility(scene + 0x3e8c, 1);
  MemberCallbackRecord p = target_021ef7c0[41];
  p.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 0x3e20) = p;
  SetControlVisibility(scene + 0x3dc4, 1);
  scene[0x21d64] &= ~4;
  SetMenuControlsVisibility(scene + 0x21c9c, 1, 8, -1);
  ShowPendingMenuNotification(scene);
}
