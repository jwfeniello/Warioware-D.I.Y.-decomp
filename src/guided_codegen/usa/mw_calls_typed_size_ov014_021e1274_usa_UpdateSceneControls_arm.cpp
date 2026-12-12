/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021e1274 ov014_021e1274_usa_UpdateSceneControls
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021e2c00[];
void SetAnimationActive(u8 *, int);
void RestartControlAnimation(u8 *, int);
}
extern "C" void UpdateSceneControls_021e1274(u8 *editor) {
  RestartControlAnimation(editor + 0x7318, 8);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e2c00 + 0xb0);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x73cc) = callback;
  }
  SetAnimationActive(editor + 0x11f48, 0);
  SetAnimationActive(editor + 0x12228, 0);
  *(u8 *)(editor + 0xcb0) = (*(u8 *)(editor + 0xcb0) & ~1);
}
