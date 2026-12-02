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

extern "C" void
ov005_02201700_usa_ShowMenuActionNotice(u8 *s, MemberCallbackRecord action) {
  u8 *window = target_021ea9f4(s) ? s + 0x278e0 : s + 0x27750;
  target_021fcb2c(s, target_0200c3cc(target_021a2760, 3), window, s + 0x28b4c);
  MemberCallbackRecord cb = action;
  cb.encodedThisAdjustment -= 112;
  target_020386ec(s, window, cb);
  MemberCallbackRecord next = target_02205fa0[109];
  next.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(window + 0xb4) = next;
  target_02005ba4(s + 0x4bb88, 88);
  target_0219f010[0xd3] = 1;
}
