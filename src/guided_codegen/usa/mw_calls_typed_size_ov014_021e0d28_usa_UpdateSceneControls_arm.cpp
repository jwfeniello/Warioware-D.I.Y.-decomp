/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021e0d28 ov014_021e0d28_usa_UpdateSceneControls
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021e2c00[];
void SetAnimationActive(u8 *, int);
void RestartControlAnimation(u8 *, int);
}
extern "C" void UpdateSceneControls_021e0d28(u8 *editor,
                                                       u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  *(u8 *)(editor + 0xcb0) = (*(u8 *)(editor + 0xcb0) & ~1);
  RestartControlAnimation(editor + 0x38, 8);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e2c00 + 0x138);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0xec) = callback;
  }
  SetAnimationActive(editor + 0x5c74, 0);
  *(u8 *)(editor + 0x58) = (*(u8 *)(editor + 0x58) | 128);
}
