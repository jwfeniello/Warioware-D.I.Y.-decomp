/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FocusSelectedMenuSlot ov002_021e3584_usa_FocusSelectedMenuSlot
#define SetControlVisibility target_0200ea20
#define StartMenuZoom target_021eb2c8
#define AnimateMenuSlotTransition target_021e59cc
#define ShowMenuEntryControl target_021e647c
#define gScreens target_020c94f4
#define LoadMenuSlotTilemap target_021e74ac
#define SetEntryAnimation target_02011960
#define RefreshMenuSlotVisibility target_021e72a0
#define StartCursorTransition target_021e63c8
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern int gScreens[], target_021a2be0, target_021a2bdc, target_021a2cc4,
    target_021a2c7c;
extern u8 target_021a2b68, target_0219f010[];
extern MemberCallbackRecord target_021ef7c0[];
void LoadMenuSlotTilemap(u8 *, int), SetEntryAnimation(u8 *, int, int),
    SetControlVisibility(u8 *, int), AnimateMenuSlotTransition(u8 *, int),
    RefreshMenuSlotVisibility(u8 *, int, int, int), ShowMenuEntryControl(u8 *, int, int),
    StartMenuZoom(u8 *, int, int, int),
    StartCursorTransition(u8 *, MemberCallbackRecord, int),
    ActivateButtonAndPlaySound(u8 *, int, int, int, int);
}

extern "C" void FocusSelectedMenuSlot(u8 *scene, int event) {
  gScreens[4] &= ~4;
  if (target_021a2be0 != 2) {
    LoadMenuSlotTilemap(scene, target_021a2be0);
    scene[0x2dc52] |= 4;
    scene[0x2dc53] &= ~2;
    target_021a2cc4 = 0;
    target_021a2c7c = 0;
    SetEntryAnimation(scene + 0x10104, 0, 0);
    SetControlVisibility(scene + 0x4c54, 0);
    AnimateMenuSlotTransition(scene, 0);
    RefreshMenuSlotVisibility(scene, 1, 0, 0);
    ShowMenuEntryControl(scene, 4, 0);
    StartMenuZoom(scene, 8192, 4096, 2);
    if (target_021a2b68)
      target_0219f010[211] = 1;
  } else if (target_021a2bdc == 0) {
    SetControlVisibility(scene + 0x4c54, 0);
    AnimateMenuSlotTransition(scene, 0);
    ShowMenuEntryControl(scene, 7, 0);
    StartMenuZoom(scene, 8192, 4096, 2);
    *(short *)(scene + 0x18074) = 0;
    *(short *)(scene + 0x18076) = -192;
  } else if (target_021a2bdc == 1) {
    SetControlVisibility(scene + 0x4c54, 0);
    StartMenuZoom(scene, 8192, 4096, 2);
    MemberCallbackRecord p = target_021ef7c0[99];
    p.encodedThisAdjustment -= 112;
    StartCursorTransition(scene, p, 8);
  }
  ActivateButtonAndPlaySound(scene, event, 0, 1, 0);
}
