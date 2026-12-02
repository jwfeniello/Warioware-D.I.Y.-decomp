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
extern MemberCallbackRecord target_02205b90;
void target_021dee44(u8 *), target_021f0938(u8 *, int),
    target_021f0a5c(u8 *, int), target_021f0c44(u8 *),
    target_0209561c(u8 *, int, int);
}

extern "C" void ov005_021ea880_usa_ClearTransferMenuRecords(u8 *s) {
  target_021dee44(target_021a2b90 + 0xf64);
  target_021a2b90[0x1041] = 0;
  target_021a2b90[0x1042] = 0;
  target_021f0938(s, 0);
  target_021f0a5c(s, 0);
  target_021f0c44(s);
  *(int *)(target_021a2b90 + 0x1bc4) = 0;
  target_0209561c(target_021a2b90 + 0x1d58, 0, 28);
  target_0209561c(target_021a2b90 + 0x1d74, 0, 28);
  target_0209561c(target_021a2b90 + 0x1c78, 0, 221);
  target_021fc350(s, target_02205b90);
  u8 *window = target_021ea9f4(s) ? s + 0x263c8 : s + 0x26258;
  target_021fcb2c(s, target_0200c3cc(target_021a2760, 0x70083), window,
                  s + 0x28b4c);
  MemberCallbackRecord cb = target_02204fa0[381];
  cb.encodedThisAdjustment -= 112;
  MemberCallbackRecord *const next = &cb;
  window = target_021ea9f4(s) ? s + 0x263c8 : s + 0x26258;
  target_020386ec(s, window, *next);
  target_02005ba4(s + 0x4bb80, 38);
}
