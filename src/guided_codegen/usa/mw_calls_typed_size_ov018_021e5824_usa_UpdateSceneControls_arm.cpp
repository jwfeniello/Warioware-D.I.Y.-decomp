/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021e5824 ov018_021e5824_usa_UpdateSceneControls
#define SetMasterVolume target_0200620c
#define SetControlVisibility target_0200ea20
#define StartSoundStreamIfInactive target_020183a4
#define AnimatePromptTextFromTable target_02037cf8
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_020ca010[];
extern u8 target_021a2b3c[];
extern u8 target_02207820[];
void SetMasterVolume(u8 *, int, int);
void SetControlVisibility(u8 *, int);
void StartSoundStreamIfInactive(u8 *);
void AnimatePromptTextFromTable(u8 *, u8 *, int, int);
}
extern "C" void UpdateSceneControls_021e5824(u8 *editor,
                                                       u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  AnimatePromptTextFromTable(editor, control, (*(int *)(editor + 0x2be58) == -20 ? 0 : 2),
                  0);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_02207820 + 0x330);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(control + 0x6c) = callback;
  }
  *(int *)(editor + 0x2b740) = 1;
  *(int *)(editor + 0x1aab0) = 1;
  *(int *)(editor + 0x1acf8) = 1;
  SetControlVisibility(editor + 0x1ac04, 1);
  *(u8 *)(editor + 0x6520) = (*(u8 *)(editor + 0x6520) & ~4);
  *(int *)(editor + 0x65e8) = 1;
  if (*(short *)(editor + 0x26c2) == 3) {
    StartSoundStreamIfInactive(editor + 0x2bf78);
    SetMasterVolume(target_020ca010, 50, 1);
    *(u8 *)(target_021a2b3c + 0x5) = (*(u8 *)(target_021a2b3c + 0x5) | 32);
  }
  *(u8 *)(editor + 0x2b72a) = (*(int *)(editor + 0x2b740) != 1 ? 1 : 0);
}
