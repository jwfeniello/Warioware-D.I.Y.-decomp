/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021e854c ov004_021e854c_usa_UpdateSceneControls
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_020ca010[];
extern u8 target_021eb480[];
void ResetMenuSoundState(u8 *, int);
void ShowControlWithParams(u8 *, int, int, int, int);
}
extern "C" void UpdateSceneControls_021e854c(u8 *editor,
                                                       u8 *control) {
  *(u8 *)(editor + 0x23a9c) = 5;
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  ShowControlWithParams(editor + 0x239e0, 2, 16, 1, 1);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021eb480 + 0x288);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x23a94) = callback;
  }
  *(int *)(editor + 0x23aa8) = 48;
  ResetMenuSoundState(target_020ca010, 16);
}
