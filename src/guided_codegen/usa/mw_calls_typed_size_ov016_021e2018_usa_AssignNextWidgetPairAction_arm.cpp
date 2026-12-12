/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AssignNextWidgetPairAction ov016_021e2018_usa_AssignNextWidgetPairAction
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_021e53f0[], gNoCallback;
}

extern "C" void AssignNextWidgetPairAction(u8 *s,
                                                              u8 *widget) {
  if (s[0xc6dc]) {
    int index = *(int *)(s + 0xc6e0) * 2;
    MemberCallbackRecord action = target_021e53f0[36];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + index * 368 + 0x740c) = action;
    *(MemberCallbackRecord *)(widget + 0x5c) = gNoCallback;
    widget[0x2c] &= ~2;
  }
}
