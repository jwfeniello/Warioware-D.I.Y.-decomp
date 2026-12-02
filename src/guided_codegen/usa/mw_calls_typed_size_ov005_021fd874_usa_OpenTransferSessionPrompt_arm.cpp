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
extern "C" {
extern u8 *target_021a2b34;
void target_02201bec(u8 *, int, int), target_0201def8(u8 *),
    target_0201e050(u8 *), target_021fff00(u8 *),
    target_02038600(u8 *, MemberCallbackRecord, MemberCallbackRecord);
}

extern "C" void ov005_021fd874_usa_OpenTransferSessionPrompt(u8 *s) {
  u8 *session = target_021a2b34;
  target_02005ba4(s + 0x4bb80, 38);
  target_02201bec(s, 1, 0);
  if (s[0x25a1]) {
    target_0201def8(session);
    target_021fff34(s, 1, 0, target_02204fa0[193]);
    *(MemberCallbackRecord *)(s + 0x2588) = target_02204fa0[195];
    *(int *)(s + 0x2534) = 0;
    target_021fcb2c(s, target_0200c3cc(target_021a2760, 0x7004e), s + 0x28610,
                    s + 0x28b4c);
    MemberCallbackRecord cb = target_02204fa0[196];
    cb.encodedThisAdjustment -= 112;
    target_02038600(s, cb, target_020bfc00);
  } else {
    target_021fff00(s);
    target_0201e050(session);
    *(MemberCallbackRecord *)(s + 0x2588) = target_02204fa0[199];
    *(int *)(s + 0x2534) = 0;
    u8 *window = target_021ea9f4(s) ? s + 0x263c8 : s + 0x26258;
    target_021fcb2c(s, target_0200c3cc(target_021a2760, 0x70093), window,
                    s + 0x28b4c);
    MemberCallbackRecord cb = target_02204fa0[201];
    cb.encodedThisAdjustment -= 112;
    MemberCallbackRecord *const next = &cb;
    window = target_021ea9f4(s) ? s + 0x263c8 : s + 0x26258;
    target_020386ec(s, window, *next);
  }
}
