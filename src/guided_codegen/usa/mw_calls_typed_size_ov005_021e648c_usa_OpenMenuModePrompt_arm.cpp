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

extern "C" void ov005_021e648c_usa_OpenMenuModePrompt(u8 *s) {
  s[0x264c] |= 128;
  if (s[0x25aa]) {
    u8 *window = target_021fc8ec(s, 2);
    target_021fcb2c(s, target_0200c3cc(target_021a2760, 0x70048), window,
                    s + 0x28b4c);
    MemberCallbackRecord cb = target_02205fa0[5];
    cb.encodedThisAdjustment -= 112;
    target_020386ec(s, window, cb);
    s[0x25b4] = 0;
  } else {
    u8 *window = target_021fc8ec(s, 1);
    target_021fcb2c(s, target_0200c3cc(target_021a2760, 0x7008b), window,
                    s + 0x28b4c);
    MemberCallbackRecord cb = target_02205fa0[4];
    cb.encodedThisAdjustment -= 112;
    target_020386ec(s, window, cb);
    target_02005ba4(s + 0x4bb80, 38);
  }
  target_021ff748(s, s[0x25aa] ? 1 : 2);
  s[0x25ad] = 1;
  s[0x25ae] = 0;
  *(int *)(s + 0x2534) = 0;
}
