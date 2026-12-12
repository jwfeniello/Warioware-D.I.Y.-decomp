/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021e064c ov015_021e064c_usa_UpdateSceneControls
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021e3040[];
void SetAnimationActive(u8 *, int);
void RestartControlAnimation(u8 *, int);
}
extern "C" void UpdateSceneControls_021e064c(u8 *editor) {
  RestartControlAnimation(editor + 0x16454, 8);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e3040 + 0x30);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x16508) = callback;
  }
  SetAnimationActive(editor + 0x21084, 0);
  SetAnimationActive(editor + 0x21364, 0);
  *(u8 *)(editor + 0xcb0) = (*(u8 *)(editor + 0xcb0) & ~1);
}
