#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_020bfc00;
extern u8 *target_021a2b90;
int target_021fc1d8(u8 *), target_020263b8(), target_022004ac(u8 *, int, int),
    target_02026584(int, int), target_02202b54(u8 *);
void target_020387d4(u8 *), target_02005bb0(u8 *, int),
    target_021fc004(u8 *, int, MemberCallbackRecord);
}

extern "C" void ov005_02200e60_usa_AdvanceTimedTransferPrompt(u8 *s) {
  if (!target_021fc1d8(s))
    return;
  int slot = target_020263b8();
  if (!*(int *)(target_021a2b90 + 8) && target_022004ac(s, 0, 0)) {
    MemberCallbackRecord next = target_02204fa0[121];
    next.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x158) = next;
    return;
  }
  if (*(int *)(s + 0x2534) < 60 || !target_02026584(slot, 3))
    return;
  if (target_02202b54(s)) {
    *(MemberCallbackRecord *)(s + 0x158) = target_020bfc00;
    target_020387d4(s);
    target_02005bb0(s + 0x4bb80, 15);
  }
  MemberCallbackRecord action = target_02204fa0[118];
  action.encodedThisAdjustment -= 112;
  target_021fc004(s, 1, action);
}
