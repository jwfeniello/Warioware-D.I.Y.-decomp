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
extern int target_021a2bd8, target_021a2b80, target_021a2bd0;
extern u8 *target_021a2b90;
extern MemberCallbackRecord target_02205a80;
void target_021ffffc(u8 *), target_021ec0f0(u8 *),
    target_021fc350(u8 *, MemberCallbackRecord);
int target_021ea9f4(u8 *);
}

extern "C" void ov005_021ebba0_usa_SelectTransferMode(u8 *s) {
  int mode = target_021a2bd8;
  if (mode == 0 || mode == 1) {
    s[0x25a0] = 0;
    mode = target_021a2bd8;
    target_021a2b80 = 0;
    target_021a2bd0 = 0;
    if ((mode == 0 && target_021a2b90[1]) ||
        (mode == 1 && target_021a2b90[2])) {
      target_021ffffc(s);
      target_021ec0f0(s);
    } else {
      target_021fc350(s, target_02205a80);
      u8 *window = target_021ea9f4(s) ? s + 0x263c8 : s + 0x26258;
      target_021fcb2c(s, target_0200c3cc(target_021a2760, 0x70047), window,
                      s + 0x28b4c);
      MemberCallbackRecord cb = target_02204fa0[347];
      cb.encodedThisAdjustment -= 112;
      MemberCallbackRecord *const next = &cb;
      window = target_021ea9f4(s) ? s + 0x263c8 : s + 0x26258;
      target_020386ec(s, window, *next);
      target_02005ba4(s + 0x4bb80, 38);
    }
  }
}
