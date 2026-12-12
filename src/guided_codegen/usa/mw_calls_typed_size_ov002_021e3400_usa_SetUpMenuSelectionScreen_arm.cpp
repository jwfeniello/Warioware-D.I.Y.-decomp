/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpMenuSelectionScreen ov002_021e3400_usa_SetUpMenuSelectionScreen
#define gScreens target_020c94f4
#define gNoCallback target_020bfc00
#define LoadMenuScreenBackgrounds target_021e69a8
#define StartMenuZoom target_021eb2c8
#define SetWidgetListVisibility target_020116a4
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define SetPairedWidgetVisibility target_021e9b38
#define ActivateButtonAndPlaySound target_02037bd4
#define SetMenuEntryAnimationState target_021eb1ec
#define ShowMenuEntryControl target_021e647c
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern int gScreens[];
extern MemberCallbackRecord gNoCallback, target_021ef7c0[];
void LoadMenuScreenBackgrounds(u8 *, int, int, int), StartMenuZoom(u8 *, int, int, int),
    SetWidgetListVisibility(u8 *, int), SetControlVisibility(u8 *, int),
    SetAnimationActive(u8 *, int),
    SetPairedWidgetVisibility(u8 *, int, MemberCallbackRecord),
    ActivateButtonAndPlaySound(u8 *, int, int, int, int), SetMenuEntryAnimationState(u8 *, int, int),
    ShowMenuEntryControl(u8 *, int, int), RestartControlAnimation(u8 *, int);
}

extern "C" void SetUpMenuSelectionScreen(u8 *scene,
                                                            int mode) {
  LoadMenuScreenBackgrounds(scene, 1, 0, 1);
  gScreens[4] |= 1;
  StartMenuZoom(scene, 2048, 4096, 1);
  SetWidgetListVisibility(scene + 0x4c54, 0);
  SetControlVisibility(scene + 0x642c, 0);
  SetAnimationActive(scene + 0x10874, 0);
  SetPairedWidgetVisibility(scene, 1, gNoCallback);
  ActivateButtonAndPlaySound(scene, mode, 0, 1, 0);
  SetMenuEntryAnimationState(scene, 0, 0);
  ShowMenuEntryControl(scene, 1, 0);
  RestartControlAnimation(scene + 56, 8);
  MemberCallbackRecord p = target_021ef7c0[100];
  p.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 236) = p;
}
