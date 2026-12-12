/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021e0784 ov013_021e0784_usa_UpdateSceneControls
#define SetSpriteAnimationIndex target_0200aa2c
#define SceneThunk_CallMember38Virtual08_021e3440 target_021e3440
#define UpdateAnimationTimer target_0200d814
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_0219f010[];
extern u8 target_021cad24[];
extern u8 SceneThunk_CallMember38Virtual08_021e3440[];
void SetSpriteAnimationIndex(u8 *, int);
void UpdateAnimationTimer(u8 *);
}
extern "C" void UpdateSceneControls_021e0784(u8 *editor,
                                                       u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(SceneThunk_CallMember38Virtual08_021e3440 + 0x120);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(control + 0x6c) = callback;
  }
  *(u8 *)(target_0219f010 + 0xd3) = 1;
  *(u8 *)(editor + 0x18628) = 1;
  UpdateAnimationTimer(editor + 0x6d34);
  if (*(u8 *)((*(int *)(target_021cad24 + 0xb2c) + 256)) != 0) {
    SetSpriteAnimationIndex(editor + 0x6dd8, 80);
  } else {
    SetSpriteAnimationIndex(editor + 0x6dd8, 77);
  }
}
