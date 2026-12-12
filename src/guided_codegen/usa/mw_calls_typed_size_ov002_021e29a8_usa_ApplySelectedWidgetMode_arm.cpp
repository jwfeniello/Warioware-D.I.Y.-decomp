/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplySelectedWidgetMode ov002_021e29a8_usa_ApplySelectedWidgetMode
#define gNoCallback target_020bfc00
#define AnimateWidgetModeTransition_Anim8D target_021e23e0
#define AnimateWidgetModeTransition_Anim8F target_021e2548
#define UnlockFinalMenuEntries target_021e26b0
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern MemberCallbackRecord gNoCallback, target_021ef7c0[];
void AnimateWidgetModeTransition_Anim8D(u8 *, u8 *), AnimateWidgetModeTransition_Anim8F(u8 *, u8 *),
    UnlockFinalMenuEntries(u8 *, u8 *), RestartControlAnimation(u8 *, int);
}

extern "C" void ApplySelectedWidgetMode(u8 *scene,
                                                           u8 *widget) {
  *(MemberCallbackRecord *)(widget + 180) = gNoCallback;
  switch (*(int *)(scene + 0x2dc4c)) {
  case 5:
    AnimateWidgetModeTransition_Anim8D(scene, widget);
    break;
  case 6:
    AnimateWidgetModeTransition_Anim8F(scene, widget);
    break;
  case 18:
    UnlockFinalMenuEntries(scene, widget);
    RestartControlAnimation(scene + 0x21c9c, 90);
    MemberCallbackRecord p = target_021ef7c0[22];
    p.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x21d50) = p;
    break;
  }
}
