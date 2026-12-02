#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_02204fa0[];
void target_02005bb0(u8 *, int);
int target_021fea1c(u8 *, int, int, int);
}
extern "C" void ov005_021fe168_usa_UpdateControlCallbacks(u8 *editor) {
  int result24 = target_021fea1c(editor, 1, 1, 1);
  if (result24 == 0)
    return;
  target_02005bb0(editor + 0x4bb80, 15);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_02204fa0 + 0xe70);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x158) = callback;
  }
  *(MemberCallbackRecord *)(editor + 0x2588) = target_020bfc00;
}
