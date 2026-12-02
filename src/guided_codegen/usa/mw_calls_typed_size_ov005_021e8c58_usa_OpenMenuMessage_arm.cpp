#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02205fa0[], target_02206350;
void target_021fff34(u8 *, int, int, MemberCallbackRecord),
    target_021fc26c(u8 *, MemberCallbackRecord),
    target_021fcb2c(u8 *, int, u8 *, u8 *),
    target_020386ec(u8 *, u8 *, MemberCallbackRecord),
    target_021fae40(u8 *, int, int, int);
u8 *target_021fc8ec(u8 *, int);
}

extern "C" void ov005_021e8c58_usa_OpenMenuMessage(u8 *s) {
  target_021fff34(s, 1, 1, target_02205fa0[117]);
  target_021fc26c(s, target_02206350);
  u8 *window = target_021fc8ec(s, 10);
  target_021fcb2c(s, target_0200c3cc(target_021a2760, 458824), window,
                  s + 0x28b4c);
  MemberCallbackRecord cb = target_02205fa0[126];
  cb.encodedThisAdjustment -= 112;
  target_020386ec(s, window, cb);
  target_021fae40(s, 7, 0, 0);
  s[0x261c] = 0;
}
