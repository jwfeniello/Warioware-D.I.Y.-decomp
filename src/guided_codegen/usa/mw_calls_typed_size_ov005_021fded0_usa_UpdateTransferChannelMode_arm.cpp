#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2b34;
extern MemberCallbackRecord target_02204fa0[], target_020bfc00;
int target_0201dc78(u8 *), target_0201e16c(u8 *);
void target_021fff34(u8 *, int, int, MemberCallbackRecord),
    target_02005bb0(u8 *, int), target_021ff878(u8 *);
}

extern "C" void ov005_021fded0_usa_UpdateTransferChannelMode(u8 *s) {
  u8 *channel = target_021a2b34;
  int wait = 0;
  switch (target_0201dc78(channel)) {
  case 0:
    break;
  case 2:
  case 3:
  case 4:
    wait = 1;
    break;
  default:
    target_021fff34(s, 1, 1, target_02204fa0[424]);
    return;
  }
  if (wait) {
    if (*(int *)(s + 0x2534) >= 60) {
      target_02005bb0(s + 0x4bb80, 15);
      MemberCallbackRecord action = target_02204fa0[434];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0x158) = action;
      *(MemberCallbackRecord *)(s + 0x2588) = target_020bfc00;
    }
  } else if (target_0201e16c(channel)) {
    target_021ff878(s);
    *(MemberCallbackRecord *)(s + 0x2588) = target_02204fa0[439];
  }
}
