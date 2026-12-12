/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateControlCallbacks_021e9cd4 ov005_021e9cd4_usa_UpdateControlCallbacks
#define RestoreTransferState target_021e6ec4
#define HandleTransferChannelChoiceState target_021ffa80
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_02204fa0[];
void RestoreTransferState(u8 *);
int HandleTransferChannelChoiceState(u8 *, int, int, int);
}
extern "C" void UpdateControlCallbacks_021e9cd4(u8 *editor) {
  *(int *)(editor + 0x2618) = *(int *)((*(int *)(editor + 0x28e7c) + 24));
  int result44 = HandleTransferChannelChoiceState(editor, 1, 0, 0);
  if (result44 == 0)
    return;
  RestoreTransferState(editor);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_02204fa0 + 0x510);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x158) = callback;
  }
  *(MemberCallbackRecord *)(editor + 0x2588) = gNoCallback;
}
