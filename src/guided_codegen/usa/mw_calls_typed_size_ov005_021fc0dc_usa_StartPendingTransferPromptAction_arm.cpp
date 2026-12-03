#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_02204fa0[];
void target_021fc004(u8 *, int, MemberCallbackRecord);
}

extern "C" void
ov005_021fc0dc_usa_StartPendingTransferPromptAction(u8 *s,
                                                    MemberCallbackRecord cb) {
  MemberCallbackRecord action = target_02204fa0[81];
  action.encodedThisAdjustment -= 112;
  target_021fc004(s, 1, action);
  *(MemberCallbackRecord *)(s + 0x2588) = cb;
  *(int *)(s + 0x2534) = 0;
}
