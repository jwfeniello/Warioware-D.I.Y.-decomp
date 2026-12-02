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
extern "C" {
extern u8 target_020c94f4[];
void target_0220193c(u8 *), target_021f46a4(u8 *),
    target_021f478c(u8 *, int, int), target_021f3d1c(u8 *, int, int, int);
}
static inline void resetBrowserFields() {
  target_021a2b90[0x1d90] = 0;
  target_021a2b90[0x1d92] = 0;
  target_021a2b90[0x1d93] = 0;
  *(int *)(target_021a2b90 + 0x1da4) = 0;
}

extern "C" void ov005_021f2860_usa_SetTransferBrowserVisibility(u8 *s, int show,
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
  target_021a2b90[0x1d90] = 0;
  target_021a2b90[0x1d92] = 0;
  target_021a2b90[0x1d93] = 0;
  *(int *)(target_021a2b90 + 0x1da4) = 0;
  if (show) {
    target_02201bec(s, 1, 1);
    MemberCallbackRecord cb = target_02204fa0[211];
    cb.encodedThisAdjustment -= 112;
    target_021fc004(s, 1, cb);
    target_0220193c(s);
    *(MemberCallbackRecord *)(s + 167372) = target_02204fa0[213];
    target_0220185c(s, 15, 1, 0);
    *(MemberCallbackRecord *)(s + 167380) = target_02204fa0[214];
    target_0220185c(s, 16, 1, 0);
    *(MemberCallbackRecord *)(s + 167388) = target_02204fa0[305];
    target_0220185c(s, 17, 1, 0);
    target_0220185c(s, 15, 1, 1);
    target_0220185c(s, 16, 0, 1);
    target_0220185c(s, 17, 0, 1);
    if (reset) {
      *(int *)(target_021a2b90 + 0xf64) = 0;
      if (*(int *)(target_021a2b90 + 0x15c8))
        *(int *)(target_021a2b90 + 0xf64) = 0;
      else if (*(int *)(target_021a2b90 + 0x1680))
        *(int *)(target_021a2b90 + 0xf64) = 1;
      else if (*(int *)(target_021a2b90 + 0x1738))
        *(int *)(target_021a2b90 + 0xf64) = 2;
      int count = *(int *)(target_021a2b90 + 0x1738);
      *(int *)(target_021a2b90 + 0xf94) = count > 0 ? count - 1 : 0;
      target_021fa5b0(s, 1);
    }
  }
  target_021f46a4(s);
  if (leaving) {
    target_02201e48(s, 0, 0, 0);
    *(int *)(target_020c94f4 + 0xc8) = 0;
    *(int *)(target_020c94f4 + 0xd0) = 0;
  }
  if (entering || leaving)
    target_02202e40(s);
  target_0200ea20(s + 0x11af4, !leaving);
  target_0200ea20(s + 0x13e4c, !leaving);
  target_0200ea20(s + 0x144e4, !leaving);
  if (show) {
    *(int *)(s + 0x255c) = 0;
    s[0x25dc] = 1;
    target_021f478c(s, 0, 0);
    int tab = *(int *)(target_021a2b90 + 0xf64);
    *(int *)(target_021a2b90 + 0xf64) = 3;
    target_021f3d1c(s, tab, !reset, 0);
  }
}
