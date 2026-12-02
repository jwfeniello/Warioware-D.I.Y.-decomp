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

extern "C" void ov005_021f5de0_usa_OpenSelectedMenuPrompt(u8 *s) {
  u8 *window = (target_021ea9f4(s) ? s + 0x263c8 : s + 0x26258);
  target_021fcb2c(s, target_0200c3cc(target_021a2760, 458878), window,
                  s + 0x28b4c);
  MemberCallbackRecord cb0 = target_02204fa0[445];
  cb0.encodedThisAdjustment -= 112;
  MemberCallbackRecord *pending = &cb0;
  target_020386ec(s, (target_021ea9f4(s) ? s + 0x263c8 : s + 0x26258),
                  *pending);
  target_02005ba4(s + 0x4bb80, 38);
  MemberCallbackRecord cb1 = target_02204fa0[447];
  cb1.encodedThisAdjustment -= 112;
  target_021fc004(s, 1, cb1);
  *(int *)(s + 0x2534) = 0;
}
