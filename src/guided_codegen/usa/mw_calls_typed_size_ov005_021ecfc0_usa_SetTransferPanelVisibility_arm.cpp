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
    target_021eda80(u8 *, int, int), target_0200aa2c(u8 *, int),
    target_02202574(u8 *);
}
struct Button {
  u8 data[0x170];
};

extern "C" void ov005_021ecfc0_usa_SetTransferPanelVisibility(u8 *s, int show,
                                                              int reset,
                                                              int busy) {
  if (busy)
    return;
  if (show) {
    target_02201bec(s, 1, 1);
    *(MemberCallbackRecord *)(s + 0x28d5c) = target_02204fa0[122];
    target_0220185c(s, 1, 1, 0);
    target_022025a8(s, 4);
    if (reset) {
      target_021a2b80 = 0;
      target_021a2bd0 = 0;
    }
    target_021fa784(s, 13);
    target_02202e40(s);
  } else if (!reset) {
    target_022025a8(s, 3);
    target_02201e48(s, 0, 0, 0);
    if (!target_021a2bd8)
      target_020956d8(target_021a2bb8, target_021a2b90 + 0x964, 1536);
  }
  target_0200ea20(s + 0x6bec, !show && !reset);
  if (show)
    target_021ede64(
        s, s + 0x6e74 + (target_021a2b80 + 14 + target_021a2bd0 * 3) * 0x170);
  target_0200e360((u8 *)(((Button *)(s + 0x4adc)) + 5));
  target_0200e360((u8 *)(((Button *)(s + 0x4adc)) + 6));
  target_0200e360((u8 *)(((Button *)(s + 0x4adc)) + 7));
  target_021eda80(s, show, 1);
  u8 *button = (u8 *)(((Button *)(s + 0x6e74)) + 13);
  target_0200ea20(button, show);
  target_0200aa2c(button + 0xc8, target_021a2bd8 == 0 ? 133 : 134);
  target_02202574(s);
}
