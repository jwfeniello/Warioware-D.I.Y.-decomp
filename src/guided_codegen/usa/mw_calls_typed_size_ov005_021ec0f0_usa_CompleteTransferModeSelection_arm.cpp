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
extern "C" {
extern int target_021a2bd8;
extern u8 *target_021a2bb8;
extern MemberCallbackRecord target_02205a48, target_02205a38, target_02205a30;
void target_020956d8(u8 *, u8 *, int), target_02027bb4(),
    target_021fbd50(u8 *, int, MemberCallbackRecord, int);
}

extern "C" void ov005_021ec0f0_usa_CompleteTransferModeSelection(u8 *s) {
  if (target_021fc6c4(s) ||
      target_02200620(s, target_02205a48, target_02204fa0[9]))
    return;
  if (target_021a2bd8 == 0)
    target_021a2b90[1] = 1;
  if (target_021a2bd8 == 1)
    target_021a2b90[2] = 1;
  target_021fc004(s, 0, target_020bfc00);
  s[0x264c] &= ~128;
  if (!target_021a2bd8) {
    target_020956d8(target_021a2b90 + 0x964, target_021a2bb8, 1536);
    target_0220276c(s, target_02205a38, 1, 0, 1);
    target_021fc004(s, 0, target_020bfc00);
  } else {
    target_02027bb4();
    target_021fbd50(s, 0, target_02205a30, 1);
  }
}
