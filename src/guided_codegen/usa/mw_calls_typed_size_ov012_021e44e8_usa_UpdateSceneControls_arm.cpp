/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021e44e8 ov012_021e44e8_usa_UpdateSceneControls
#define gSaveManagerHigh target_021cad24
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 gSaveManagerHigh[];
extern u8 target_021ecd00[];
void SetAnimationActive(u8 *, int);
void RestartControlAnimation(u8 *, int);
}
extern "C" void UpdateSceneControls_021e44e8(u8 *editor,
                                                       u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  SetAnimationActive(editor + 0x18984, 0);
  *(u8 *)(editor + 0xcb0) = (*(u8 *)(editor + 0xcb0) & ~1);
  *(u8 *)(editor + 0x58) = (*(u8 *)(editor + 0x58) | 128);
  RestartControlAnimation(editor + 0x38, 8);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021ecd00 + 0x320);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0xec) = callback;
  }
  *(int *)(editor + 0x1e824) =
      *(u8 *)(((*(int *)(gSaveManagerHigh + 0xb2c) + 57344) + 1541));
  *(int *)(editor + 0x182f8) = 0;
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021ecd00 + 0x368);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x18348) = callback;
  }
}
