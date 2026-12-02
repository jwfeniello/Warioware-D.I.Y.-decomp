#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021e53f0[];
void target_0200ea20(u8 *, int);
void target_02012198(u8 *, int, int, int, int);
}
extern "C" void ov016_021e13c4_usa_UpdateControlCallbacks(u8 *editor,
                                                          u8 *control) {
  *(MemberCallbackRecord *)(control + 0xb4) = target_020bfc00;
  target_0200ea20(editor + 0x5c18, 0);
  target_0200ea20(editor + 0x5d88, 0);
  target_0200ea20(editor + 0x5ef8, 0);
  target_0200ea20(editor + 0x6068, 1);
  *(int *)(editor + 0xc6c4) = 1;
  *(int *)(editor + 0xc39c) = 16;
  target_02012198(editor + 0xc2d4, 2, 16, 8, 1);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e53f0 + 0x20);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0xc388) = callback;
  }
}
