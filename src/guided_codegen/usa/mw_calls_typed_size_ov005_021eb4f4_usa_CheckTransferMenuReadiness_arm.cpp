#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_02205fa0[],
    target_02205e38;
void target_021fff34(u8 *, int, int, MemberCallbackRecord),
    target_021fc26c(u8 *, MemberCallbackRecord),
    target_021fcb2c(u8 *, int, u8 *, u8 *),
    target_020386ec(u8 *, u8 *, MemberCallbackRecord),
    target_02005ba4(u8 *, int), target_021ff748(u8 *, u8),
    target_021ff5e0(u8 *, int, u8 *, int);
u8 *target_021fc8ec(u8 *, int);
}
extern "C" {
extern u8 *target_021a2b90;
extern MemberCallbackRecord target_02205af0, target_02205ad8;
int target_021fc6c4(u8 *),
    target_02200620(u8 *, MemberCallbackRecord, MemberCallbackRecord);
void target_0220276c(u8 *, MemberCallbackRecord, int, int, int),
    target_021fc004(u8 *, int, MemberCallbackRecord);
}

extern "C" void ov005_021eb4f4_usa_CheckTransferMenuReadiness(u8 *s) {
  if (target_021fc6c4(s) ||
      target_02200620(s, target_02205af0, target_02204fa0[142]))
    return;
  target_021fc004(s, 0, target_020bfc00);
  s[0x264c] &= ~128;
  if (target_021a2b90[0x1041]) {
    target_021fcb2c(s, target_0200c3cc(target_021a2760, 0x7007d), s + 0x28610,
                    s + 0x28b4c);
    MemberCallbackRecord cb = target_02204fa0[360];
    cb.encodedThisAdjustment -= 112;
    target_02038514(s, cb, target_020bfc00);
  } else {
    target_0220276c(s, target_02205ad8, 1, 1, 1);
    target_021fc004(s, 0, target_020bfc00);
  }
}
