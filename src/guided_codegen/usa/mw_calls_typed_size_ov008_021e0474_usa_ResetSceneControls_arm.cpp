/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSceneControls_021e0474 ov008_021e0474_usa_ResetSceneControls
#define PlaySoundEffectAlt target_02005bb0
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_0219f010[];

extern u8 target_021e5540[];
void PlaySoundEffectAlt(u8 *, int);
void ShowControlWithParams(u8 *, int, int, int, int);
}

extern "C" void ResetSceneControls_021e0474(u8 *editor, u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  ShowControlWithParams(editor + 0x2fa44, 2, 16, 1, 1);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e5540 + 0xd0);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x2faf8) = callback;
  }
  PlaySoundEffectAlt(editor + 0x2265c, 16);
  *(int *)(target_0219f010 + 0xd8) = 0;
  target_0219f010[0xd3] = 0;
}
