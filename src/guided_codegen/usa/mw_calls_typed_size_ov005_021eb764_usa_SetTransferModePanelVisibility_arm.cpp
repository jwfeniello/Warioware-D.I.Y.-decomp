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
extern int target_021a2b80, target_021a2bd0, target_021a2bd8;
extern u8 *target_021a2b90, *target_021a2bb8;
void target_02201bec(u8 *, int, int), target_0220185c(u8 *, int, int, int),
    target_022025a8(u8 *, int), target_021fa784(u8 *, int),
    target_02202e40(u8 *), target_02201e48(u8 *, int, int, int),
    target_020956d8(u8 *, u8 *, int), target_0200ea20(u8 *, int),
    target_021ede64(u8 *, u8 *), target_0200e360(u8 *),
    target_021eda80(u8 *, int, int), target_0200aa2c(u8 *, short),
    target_02202574(u8 *);
}
struct Button {
  u8 data[0x170];
};
typedef void (*Clear)(u8 *, int);
extern "C" {
void target_021fb9c4(u8 *), target_021fc004(u8 *, int, MemberCallbackRecord),
    target_01ff87cc(u8 *, int, int), target_021fa5b0(u8 *, int),
    target_021ebcf4(u8 *), target_021ebd38(u8 *, u8 *);
}

extern "C" void ov005_021eb764_usa_SetTransferModePanelVisibility(u8 *s,
                                                                  int show,
                                                                  int reset,
                                                                  int busy) {
  if (busy)
    return;
  int entering = 0;
  if (show && reset)
    entering = 1;
  int leaving = 0;
  if (!show && !reset)
    leaving = 1;
  if (show) {
    *(int *)(s + 0x28d50) = 5;
    target_021fb9c4(s);
    target_02201bec(s, 1, 1);
    MemberCallbackRecord cb = target_02204fa0[355];
    cb.encodedThisAdjustment -= 112;
    target_021fc004(s, 1, cb);
    *(MemberCallbackRecord *)(s + 0x28d5c) = target_02204fa0[354];
    target_0220185c(s, 1, 1, 0);
    *(MemberCallbackRecord *)(s + 0x28d64) = target_02204fa0[353];
    target_0220185c(s, 2, 1, 0);
    target_022025a8(s, 3);
    if (reset)
      target_021a2bd8 = 0;
    target_021fa784(s, 5);
    (*(Clear **)(s + 0x28c14))[1](s + 0x28c00, 0);
    target_01ff87cc(s + 0x28bd8, 22, 32);
    if (entering) {
      target_021a2b90[1] = 0;
      target_021a2b90[2] = 0;
    }
  } else if (!reset)
    target_022025a8(s, 0);
  if (entering || leaving)
    target_021fa5b0(s, 1);
  s[0x25f4] = !leaving;
  target_0200ea20((u8 *)(((Button *)(s + 0x6e74)) + 11), show);
  target_0200ea20((u8 *)(((Button *)(s + 0x6e74)) + 12), show);
  target_021ebcf4(s);
  if (show) {
    int slot = 7;
    switch (target_021a2bd8) {
    case 0:
      slot = 11;
      break;
    case 1:
      slot = 12;
      break;
    }
    target_021ebd38(s, s + 0x6e74 + slot * 368);
  }
}
