/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferResultCallbacks ov005_021e8a9c_usa_SetTransferResultCallbacks
#define ReadTransferSelectionAndReply target_021e5a34
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_02205fa0[];
u8 ReadTransferSelectionAndReply(u8 *, int);
}

extern "C" void SetTransferResultCallbacks(u8 *s) {
  int result = ReadTransferSelectionAndReply(*(u8 **)(s + 0x28e7c), 1);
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
    *(MemberCallbackRecord *)(s + 0x2588) = gNoCallback;
    break;
  }
  case 0:
    break;
  default:
    s[0x28e8c] = 1;
    break;
  }
}
