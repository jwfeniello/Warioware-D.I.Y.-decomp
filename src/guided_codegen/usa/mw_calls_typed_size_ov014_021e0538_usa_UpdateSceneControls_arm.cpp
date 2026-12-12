/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021e0538 ov014_021e0538_usa_UpdateSceneControls
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_020ca010[];
extern u8 target_021a2b6e[];
extern u8 target_021e2c00[];
void ResetMenuSoundState(u8 *, int);
void ShowControlWithParams(u8 *, int, int, int, int);
}
extern "C" void UpdateSceneControls_021e0538(u8 *editor,
                                                       u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  ShowControlWithParams(editor + 0x69c4, 2, 16, 1, 1);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e2c00 + 0x130);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x6a78) = callback;
  }
  ResetMenuSoundState(target_020ca010, 16);
  *(u8 *)(target_021a2b6e) = 1;
}
