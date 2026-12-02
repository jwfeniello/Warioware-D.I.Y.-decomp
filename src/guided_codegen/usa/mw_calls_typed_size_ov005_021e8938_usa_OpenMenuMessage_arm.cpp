#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02205fa0[], target_022060a8;
void target_021fff34(u8 *, int, int, MemberCallbackRecord),
    target_021fc26c(u8 *, MemberCallbackRecord),
    target_021fcb2c(u8 *, int, u8 *, u8 *),
    target_020386ec(u8 *, u8 *, MemberCallbackRecord),
    target_021fae40(u8 *, int, int, int);
u8 *target_021fc8ec(u8 *, int);
}

extern "C" void ov005_021e8938_usa_OpenMenuMessage(u8 *s) {
  target_021fff34(s, 1, 1, target_02205fa0[32]);
  target_021fc26c(s, target_022060a8);
  u8 *window = target_021fc8ec(s, 1);
  target_021fcb2c(s, target_0200c3cc(target_021a2760, 458903), window,
                  s + 0x28b4c);
  MemberCallbackRecord cb = target_02205fa0[48];
  cb.encodedThisAdjustment -= 112;
  target_020386ec(s, window, cb);
}
