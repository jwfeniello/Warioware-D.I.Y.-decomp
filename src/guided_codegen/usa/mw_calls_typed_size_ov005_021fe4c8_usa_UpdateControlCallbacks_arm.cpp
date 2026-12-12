/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateControlCallbacks_021fe4c8 ov005_021fe4c8_usa_UpdateControlCallbacks
#define ReadTransferSelectionAndReply target_021e5a34
#define PlaySoundEffectAlt target_02005bb0
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_02205fa0[];
void PlaySoundEffectAlt(u8 *, int);
u8 ReadTransferSelectionAndReply(u8 *, int);
}
extern "C" void UpdateControlCallbacks_021fe4c8(u8 *editor) {
  u8 result24 = ReadTransferSelectionAndReply((u8 *)(*(int *)(editor + 0x28e7c)), 0);
  if (result24 != 4)
    return;
  u8 result48 = ReadTransferSelectionAndReply((u8 *)(*(int *)(editor + 0x28e7c)), 1);
  PlaySoundEffectAlt(editor + 0x4bb80, 15);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_02205fa0 + 0x478);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x158) = callback;
  }
  *(MemberCallbackRecord *)(editor + 0x2588) = gNoCallback;
}
