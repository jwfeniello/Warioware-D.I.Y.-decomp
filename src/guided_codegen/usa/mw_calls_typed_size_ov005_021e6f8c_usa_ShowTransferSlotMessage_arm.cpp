#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_02205fa0[];
u8 target_021e5a34(u8 *, int);
}
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_02205490;
extern u8 target_021a2760[];
int target_021fffd8(u8 *), target_021fffb4(u8 *), target_0200c3cc(u8 *, int);
void target_021e6ec4(u8 *), target_021fae40(u8 *, int, int, int),
    target_021ff694(u8 *, int, u8 *, int), target_021fc8ec(u8 *, int),
    target_020387d4(u8 *), target_021fc71c(u8 *, int, int),
    target_02012198(u8 *, int, int, int, int),
    target_021fbcd8(u8 *, MemberCallbackRecord, int),
    target_021ea6ac(u8 *, u8 *);
}

extern "C" void ov005_021e6f8c_usa_ShowTransferSlotMessage(u8 *s) {
  (*(int *)(s + 0x2618)) = *(int *)((*(u8 **)(s + 0x28e7c)) + 0x64);
  if (!target_021fffd8(s) && *(int *)((*(u8 **)(s + 0x28e7c)) + 0x5c) == 3) {
    target_021e6ec4(s);
    (*(MemberCallbackRecord *)(s + 0x2588)) = target_02204fa0[501];
    MemberCallbackRecord cb = target_02204fa0[500];
    cb.encodedThisAdjustment -= 112;
    (*(MemberCallbackRecord *)(s + 0x158)) = cb;
    target_020387d4(s);
    target_021fc71c(
        s, target_0200c3cc(target_021a2760, s[0x25aa] ? 0x7000d : 0x7000e), 0);
  }
}
