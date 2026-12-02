#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_02205fa0[];
int target_021ffa80(u8 *, int, int, int);
}
extern "C" void ov005_021e8bec_usa_UpdateControlCallbacks(u8 *editor) {
  int result24 = target_021ffa80(editor, 0, 1, 0);
  if (result24 == 0)
    return;
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_02205fa0 + 0x340);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x158) = callback;
  }
  *(MemberCallbackRecord *)(editor + 0x2588) = target_020bfc00;
}
