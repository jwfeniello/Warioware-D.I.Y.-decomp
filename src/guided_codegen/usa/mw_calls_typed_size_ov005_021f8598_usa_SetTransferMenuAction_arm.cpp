#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_020bfc00;
}

extern "C" void ov005_021f8598_usa_SetTransferMenuAction(u8 *s, int enabled) {
  MemberCallbackRecord action, result;
  if (enabled) {
    action = target_02204fa0[143];
    action.encodedThisAdjustment -= 112;
    result = action;
  } else
    result = target_020bfc00;
  *(MemberCallbackRecord *)(s + 0x4e18) = result;
}
