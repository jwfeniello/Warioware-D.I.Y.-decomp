/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartPendingTransferPromptAction ov005_021fc0dc_usa_StartPendingTransferPromptAction
#define SetTransferPromptCallback target_021fc004
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_02204fa0[];
void SetTransferPromptCallback(u8 *, int, MemberCallbackRecord);
}

extern "C" void
StartPendingTransferPromptAction(u8 *s,
                                                    MemberCallbackRecord cb) {
  MemberCallbackRecord action = target_02204fa0[81];
  action.encodedThisAdjustment -= 112;
  SetTransferPromptCallback(s, 1, action);
  *(MemberCallbackRecord *)(s + 0x2588) = cb;
  *(int *)(s + 0x2534) = 0;
}
