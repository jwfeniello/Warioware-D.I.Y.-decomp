/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateControlCallbacks_021fe168 ov005_021fe168_usa_UpdateControlCallbacks
#define PlaySoundEffectAlt target_02005bb0
#define CheckTransferChoiceResult target_021fea1c
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_02204fa0[];
void PlaySoundEffectAlt(u8 *, int);
int CheckTransferChoiceResult(u8 *, int, int, int);
}
extern "C" void UpdateControlCallbacks_021fe168(u8 *editor) {
  int result24 = CheckTransferChoiceResult(editor, 1, 1, 1);
  if (result24 == 0)
    return;
  PlaySoundEffectAlt(editor + 0x4bb80, 15);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_02204fa0 + 0xe70);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x158) = callback;
  }
  *(MemberCallbackRecord *)(editor + 0x2588) = gNoCallback;
}
