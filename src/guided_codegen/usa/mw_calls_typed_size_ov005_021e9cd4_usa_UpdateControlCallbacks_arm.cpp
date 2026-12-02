#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_02204fa0[];
void target_021e6ec4(u8 *);
int target_021ffa80(u8 *, int, int, int);
}
extern "C" void ov005_021e9cd4_usa_UpdateControlCallbacks(u8 *editor) {
  *(int *)(editor + 0x2618) = *(int *)((*(int *)(editor + 0x28e7c) + 24));
  int result44 = target_021ffa80(editor, 1, 0, 0);
  if (result44 == 0)
    return;
  target_021e6ec4(editor);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_02204fa0 + 0x510);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x158) = callback;
  }
  *(MemberCallbackRecord *)(editor + 0x2588) = target_020bfc00;
}
