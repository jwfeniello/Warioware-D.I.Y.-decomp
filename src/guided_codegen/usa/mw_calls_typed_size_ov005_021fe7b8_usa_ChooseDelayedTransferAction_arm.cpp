/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChooseDelayedTransferAction ov005_021fe7b8_usa_ChooseDelayedTransferAction
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_02204fa0[], gNoCallback;
}

extern "C" void ChooseDelayedTransferAction(u8 *s) {
  if (*(int *)(s + 0x2534) >= 60) {
    MemberCallbackRecord next;
    if (*(int *)(s + 0x28e58) >= 0)
      next = target_02204fa0[44];
    else
      next = target_02204fa0[6];
    MemberCallbackRecord action = next;
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x158) = action;
    *(MemberCallbackRecord *)(s + 0x2588) = gNoCallback;
  }
}
