#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_02205fa0[];
u8 target_021e5a34(u8 *, int);
}

extern "C" void ov005_021e8a9c_usa_SetTransferResultCallbacks(u8 *s) {
  int result = target_021e5a34(*(u8 **)(s + 0x28e7c), 1);
  switch (result) {
  case 1: {
    *(MemberCallbackRecord *)(s + 0x2588) =
        *(MemberCallbackRecord *)(target_02205fa0 + 0x280);
    break;
  }
  case 4: {
    MemberCallbackRecord cb =
        *(MemberCallbackRecord *)(target_02205fa0 + 0x2a0);
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x158) = cb;
    *(MemberCallbackRecord *)(s + 0x2588) = target_020bfc00;
    break;
  }
  case 0:
    break;
  default:
    s[0x28e8c] = 1;
    break;
  }
}
