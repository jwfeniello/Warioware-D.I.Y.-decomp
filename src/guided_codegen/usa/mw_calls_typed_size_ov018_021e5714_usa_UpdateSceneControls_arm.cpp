/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021e5714 ov018_021e5714_usa_UpdateSceneControls
#define SetMasterVolume target_0200620c
#define SetControlVisibility target_0200ea20
#define StopSoundStreamIfActive target_020183dc
#define AnimatePromptTextFromTable target_02037cf8
#define UpdatePlayheadSprites target_021eb160
#define MuteSoundChannels target_021ebda8
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_020ca010[];
extern u8 target_021a2b3c[];
extern u8 target_02207820[];
void SetMasterVolume(u8 *, int, int);
void SetControlVisibility(u8 *, int);
void StopSoundStreamIfActive(u8 *);
void AnimatePromptTextFromTable(u8 *, u8 *, int, int);
void UpdatePlayheadSprites(u8 *);
void MuteSoundChannels(u8 *);
}
extern "C" void UpdateSceneControls_021e5714(u8 *editor,
                                                       u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 1, 1, 2);
  AnimatePromptTextFromTable(editor, control, 1, 0);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_02207820 + 0x150);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(control + 0x6c) = callback;
  }
  *(int *)(editor + 0x2b740) = 2;
  *(int *)(editor + 0x1aab0) = 0;
  SetControlVisibility(editor + 0x1ac04, 0);
  *(u8 *)(editor + 0x6520) = (*(u8 *)(editor + 0x6520) | 4);
  *(int *)(editor + 0x65e8) = 0;
  UpdatePlayheadSprites(editor);
  MuteSoundChannels(editor);
  if (*(short *)(editor + 0x26c2) == 3) {
    StopSoundStreamIfActive(editor + 0x2bf78);
    SetMasterVolume(target_020ca010, 127, 1);
    *(u8 *)(target_021a2b3c + 0x5) = (*(u8 *)(target_021a2b3c + 0x5) & ~32);
  }
  *(u8 *)(editor + 0x2b72a) = (*(int *)(editor + 0x2b740) != 1 ? 1 : 0);
}
