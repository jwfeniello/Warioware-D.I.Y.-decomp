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
extern MemberCallbackRecord target_02205690;
int target_021f0880(u8 *), target_02202524(u8 *, int), target_021ea9f4(u8 *);
void target_021fc350(u8 *, MemberCallbackRecord),
    target_0200c250(u8 *, int, int), target_0200c084(u8 *, int),
    target_021fae40(u8 *, int, int, int), target_021ff514(u8 *, int),
    target_021fc004(u8 *, int, MemberCallbackRecord);
}

extern "C" void ov005_021f22c0_usa_ShowSelectedEntryMessage(u8 *s) {
  if (!target_021f0880(s)) {
    target_021fcb2c(s, target_0200c3cc(target_021a2760, 0x70082), s + 0x28610,
                    s + 0x28b60);
    MemberCallbackRecord cb0 = target_02204fa0[223];
    cb0.encodedThisAdjustment -= 112;
    target_02038514(s, cb0, target_020bfc00);
  } else {
    target_021fc350(s, target_02205690);
    target_0200c250(s + 0x28cc8, 11, target_02202524(s, *(int *)(s + 0x25cc)));
    u8 *window = target_021fc8ec(s, 5);
    target_0200c084(s + 0x28cc8, target_0200c3cc(target_021a2760, 0x7007f));
    target_021fcb2c(s, *(int *)(s + 0x28ccc), window, s + 0x28b4c);
    MemberCallbackRecord cb1 = target_02204fa0[202];
    cb1.encodedThisAdjustment -= 112;
    target_020386ec(s, window, cb1);
    target_021fae40(s, 4, 0, 0);
  }
}
