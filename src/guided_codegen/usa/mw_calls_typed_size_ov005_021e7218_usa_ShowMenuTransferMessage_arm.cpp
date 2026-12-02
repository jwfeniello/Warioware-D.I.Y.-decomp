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
extern u8 target_0219f010[];
void target_0200c250(u8 *, int, int), target_0200c084(u8 *, int),
    target_022003f0(u8 *), target_02005bb0(u8 *, int);
int target_021ea9f4(u8 *);
}

extern "C" void ov005_021e7218_usa_ShowMenuTransferMessage(u8 *s) {
  *(int *)(s + 0x2534) = 0;
  if (s[0x25ae]) {
    target_0200c250(s + 0x28cc8, 0, *(int *)(s + 0x39fb0));
    if (*(int *)(s + 0x25b0) == 1) {
      target_0200c084(s + 0x28cc8, target_0200c3cc(target_021a2760, 0x7003a));
      target_021fcb2c(s, *(int *)(s + 0x28ccc), s + 0x28610, s + 0x28b4c);
    } else {
      s[0x25af] = 1;
      s[0x25ae] = 0;
      s[0x25ad] = 0;
      return;
    }
    MemberCallbackRecord cb = target_02204fa0[337];
    cb.encodedThisAdjustment -= 112;
    target_02038514(s, cb, target_020bfc00);
  } else
    s[0x25ad] = 0;
}
