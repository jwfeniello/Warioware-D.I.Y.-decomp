#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_020ca010[];
extern u8 target_021e53f0[];
void target_02005f8c(u8 *, int);
void target_02012198(u8 *, int, int, int, int);
void target_020387d4(u8 *);
}
extern "C" void ov016_021e25f0_usa_UpdateControlCallbacks(u8 *editor,
                                                          u8 *control) {
  target_020387d4(editor);
  *(MemberCallbackRecord *)(control + 0x5c) = target_020bfc00;
  *(MemberCallbackRecord *)(control + 0xb4) = target_020bfc00;
  target_02012198(editor + 0xc2d4, 2, 16, 1, 1);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e53f0 + 0x1e0);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0xc388) = callback;
  }
  target_02005f8c(target_020ca010, 16);
}
