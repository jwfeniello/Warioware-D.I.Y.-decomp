/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateMenuCursorSelection ov002_021e1b58_usa_ActivateMenuCursorSelection
#define gNoCallback target_020bfc00
#define SetAnimationActive target_0200ee2c
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define ShowMenuNotificationAndSetPos target_021e1cac
#define SetMenuControlsVisibility target_020463c0
#define IsMenuCursorSelectable target_021e7700
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

struct Flags {
  u8 low : 2, selected : 1, enabled : 1, other : 4;
};
extern "C" {
extern MemberCallbackRecord gNoCallback, target_021ef7c0[];
void SetAnimationActive(u8 *, int), SetControlVisibility(u8 *, int),
    PlaySoundEffect(u8 *, int), ShowMenuNotificationAndSetPos(u8 *, u8 *),
    SetMenuControlsVisibility(u8 *, int, int, int);
int IsMenuCursorSelectable(u8 *);
}

extern "C" void ActivateMenuCursorSelection(u8 *scene,
                                                               u8 *widget) {
  if (((Flags *)(scene + 0x24b4))->selected) {
    *(MemberCallbackRecord *)(widget + 92) = gNoCallback;
    SetAnimationActive(scene + 0x275c, 0);
    SetControlVisibility(scene + 0x17a70, 0);
    PlaySoundEffect(scene + 0x120, 25);
    if (IsMenuCursorSelectable(scene))
      ShowMenuNotificationAndSetPos(scene, widget);
    else {
      SetMenuControlsVisibility(scene + 0x21c9c, 2, 16, -1);
      MemberCallbackRecord p = target_021ef7c0[15];
      p.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(scene + 0x21d50) = p;
    }
  }
}
