/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetPairedWidgetVisibility ov002_021e9b38_usa_SetPairedWidgetVisibility
#define InitMenuButtonFromLayout target_021e9a6c
#define ResetWidgetCallbacks target_021e9ab0
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern int target_021a2c60;
extern u8 target_021efff0[], target_021f01cc[];
extern MemberCallbackRecord target_021ef7c0[];
void InitMenuButtonFromLayout(u8 *, u8 *, u8 *),
    ResetWidgetCallbacks(u8 *, u8 *, int, MemberCallbackRecord),
    SetControlVisibility(u8 *, int), SetAnimationActive(u8 *, int);
}

extern "C" void
SetPairedWidgetVisibility(u8 *scene, int active,
                                             MemberCallbackRecord callback) {
  if (active) {
    if (target_021a2c60 == 2)
      InitMenuButtonFromLayout(scene, scene + 0x1034c, target_021efff0);
    else
      InitMenuButtonFromLayout(scene, scene + 0x1034c, target_021f01cc);
    MemberCallbackRecord p = target_021ef7c0[26];
    p.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x103b8) = p;
  }
  ResetWidgetCallbacks(scene, scene + 0x10274, active, callback);
  for (int i = 0; i < 2; i++) {
    u8 *w = scene + 0x1034c + 0x170 * i;
    SetControlVisibility(w, 1);
    SetAnimationActive(w, active);
  }
}
