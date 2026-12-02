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
extern MemberCallbackRecord target_02205120;
void target_021e7218(u8 *), target_021e7ab0(u8 *),
    target_0200c250(u8 *, int, int), target_0200c084(u8 *, int),
    target_021ff514(u8 *, int), target_02005bb0(u8 *, int),
    target_021fb020(u8 *);
int target_021e5a34(u8 *, int), target_02202524(u8 *, int),
    target_021ea9f4(u8 *), target_021ff998(u8 *);
}

extern "C" void ov005_021fe694_usa_OpenTransferStatusPrompt(u8 *s) {
  target_021fc26c(s, target_02205120);
  target_021fff34(s, 1, 1, target_02204fa0[3]);
  target_021ff748(s, 4);
  u8 *window = target_021ea9f4(s) ? s + 0x263c8 : s + 0x26258;
  target_021fcb2c(s, target_0200c3cc(target_021a2760, 0x70093), window,
                  s + 0x28b4c);
  MemberCallbackRecord cb = target_02204fa0[46];
  cb.encodedThisAdjustment -= 112;
  MemberCallbackRecord *const pending = &cb;
  window = target_021ea9f4(s) ? s + 0x263c8 : s + 0x26258;
  target_020386ec(s, window, *pending);
}
