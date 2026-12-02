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

extern "C" void ov005_021e8130_usa_SelectMenuStatusMessage(u8 *s) {
  target_021fc26c(s, target_02205e38);
  target_021fff34(s, 1, 1, target_02204fa0[466]);
  target_021ff5e0(s, 0, s + 0x25c4, 4);
  u8 *window = target_021fc8ec(s, 8);
  target_021fcb2c(
      s, target_0200c3cc(target_021a2760, s[0x25b5] ? 0x7008d : 0x7008e),
      window, s + 0x28b4c);
  MemberCallbackRecord cb = target_02204fa0[465];
  cb.encodedThisAdjustment -= 112;
  target_020386ec(s, window, cb);
}
