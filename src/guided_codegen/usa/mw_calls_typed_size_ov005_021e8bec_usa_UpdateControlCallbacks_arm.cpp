/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateControlCallbacks_021e8bec ov005_021e8bec_usa_UpdateControlCallbacks
#define HandleTransferChannelChoiceState target_021ffa80
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_02205fa0[];
int HandleTransferChannelChoiceState(u8 *, int, int, int);
}
extern "C" void UpdateControlCallbacks_021e8bec(u8 *editor) {
  int result24 = HandleTransferChannelChoiceState(editor, 0, 1, 0);
  if (result24 == 0)
    return;
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_02205fa0 + 0x340);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x158) = callback;
  }
  *(MemberCallbackRecord *)(editor + 0x2588) = gNoCallback;
}
