#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_02205fa0[];
void target_02005bb0(u8 *, int);
u8 target_021e5a34(u8 *, int);
}
extern "C" void ov005_021fe4c8_usa_UpdateControlCallbacks(u8 *editor) {
  u8 result24 = target_021e5a34((u8 *)(*(int *)(editor + 0x28e7c)), 0);
  if (result24 != 4)
    return;
  u8 result48 = target_021e5a34((u8 *)(*(int *)(editor + 0x28e7c)), 1);
  target_02005bb0(editor + 0x4bb80, 15);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_02205fa0 + 0x478);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x158) = callback;
  }
  *(MemberCallbackRecord *)(editor + 0x2588) = target_020bfc00;
}
