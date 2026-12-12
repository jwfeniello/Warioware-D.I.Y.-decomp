/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021e0548 ov013_021e0548_usa_UpdateSceneControls
#define SceneThunk_CallMember38Virtual08_021e3440 target_021e3440
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_020ca010[];
extern u8 target_0219f010[];
extern u8 SceneThunk_CallMember38Virtual08_021e3440[];
void ResetMenuSoundState(u8 *, int);
void ShowControlWithParams(u8 *, int, int, int, int);
}
extern "C" void UpdateSceneControls_021e0548(u8 *editor,
                                                       u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  ResetMenuSoundState(target_020ca010, 16);
  ShowControlWithParams(editor + 0xc690, 2, 16, 1, 1);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(SceneThunk_CallMember38Virtual08_021e3440 + 0x138);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0xc744) = callback;
  }
  *(u8 *)(target_0219f010 + 0xd3) = 0;
}
