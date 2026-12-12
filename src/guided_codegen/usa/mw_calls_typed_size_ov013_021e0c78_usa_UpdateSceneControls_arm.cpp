/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021e0c78 ov013_021e0c78_usa_UpdateSceneControls
#define SetAnimationActive target_0200ee2c
#define SceneThunk_CallMember38Virtual08_021e3440 target_021e3440
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 SceneThunk_CallMember38Virtual08_021e3440[];
void SetAnimationActive(u8 *, int);
void RestartControlAnimation(u8 *, int);
}
extern "C" void UpdateSceneControls_021e0c78(u8 *editor) {
  RestartControlAnimation(editor + 0xcfd8, 8);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(SceneThunk_CallMember38Virtual08_021e3440 + 0x78);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0xd08c) = callback;
  }
  SetAnimationActive(editor + 0x17c08, 0);
  SetAnimationActive(editor + 0x17ee8, 0);
  *(u8 *)(editor + 0xcb0) = (*(u8 *)(editor + 0xcb0) & ~1);
}
