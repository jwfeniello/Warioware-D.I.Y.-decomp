/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021e4258 ov002_021e4258_usa_UpdateSceneControls
#define gEditLock target_021a2c24
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_020ca010[];
extern u8 gEditLock[];
extern u8 target_021ef7c0[];
void ResetMenuSoundState(u8 *, int);
void ShowControlWithParams(u8 *, int, int, int, int);
}
extern "C" void UpdateSceneControls_021e4258(u8 *editor,
                                                       u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  *(u8 *)(editor + 0x59) = ((*(u8 *)(editor + 0x59) & ~1) | 1);
  *(u8 *)(editor + 0x58) = (*(u8 *)(editor + 0x58) | 128);
  ShowControlWithParams(editor + 0x2208c, 2, 16, 1, 1);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021ef7c0 + 0x2b8);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x22140) = callback;
  }
  if (*(int *)(gEditLock) != 2)
    return;
  ResetMenuSoundState(target_020ca010, 16);
}
