#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2b34;
extern MemberCallbackRecord target_02204fa0[], target_020bfc00;
int target_021fe940(u8 *, int, int, int), target_021ff5a0(u8 *),
    target_0201dc60(u8 *);
void target_021fff34(u8 *, int, int, MemberCallbackRecord),
    target_02005bb0(u8 *, int), target_0220137c(u8 *), target_021e9e20(u8 *),
    target_021ff748(u8 *, int);
}

extern "C" void ov005_021fdff0_usa_HandleTransferChannelResult(u8 *s) {
  if (target_021fe940(s, 0, 1, 1)) {
    if (*(int *)(s + 0x2534) < 60)
      return;
    target_0220137c(s);
    if (s[0x28e60]) {
      target_02005bb0(s + 0x4bb80, 15);
      MemberCallbackRecord action = target_02204fa0[442];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0x158) = action;
      *(MemberCallbackRecord *)(s + 0x2588) = target_020bfc00;
    } else {
      target_021fff34(s, 1, 1, target_02204fa0[446]);
      *(MemberCallbackRecord *)(s + 0x2588) = target_02204fa0[449];
      target_021e9e20(*(u8 **)(s + 0x28e7c));
      target_021ff748(s, 3);
    }
  } else if (target_021ff5a0(s) || target_0201dc60(target_021a2b34)) {
    target_02005bb0(s + 0x4bb80, 15);
    MemberCallbackRecord action = target_02204fa0[452];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x158) = action;
    *(MemberCallbackRecord *)(s + 0x2588) = target_020bfc00;
  }
}
