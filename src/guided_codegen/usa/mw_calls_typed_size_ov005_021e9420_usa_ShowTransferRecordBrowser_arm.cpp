#include "src/guided_codegen/usa/prompt_positions.h"
typedef MemberCallbackRecord CB;
struct Widget {
  u8 data[0x170];
};
extern "C" {
extern CB target_02204fa0[];
void target_021fb9c4(u8 *), target_02201bec(u8 *, int, int),
    target_0220185c(u8 *, int, int, int), target_022025a8(u8 *, int),
    target_021e6cbc(u8 *), target_021fa784(u8 *, int),
    target_0200ea20(void *, int), target_021fff34(u8 *, int, int, CB),
    target_021e8744(u8 *), target_021e8788(u8 *, void *);
}
extern "C" {
extern int target_021a2b80;
void target_021fc71c(u8 *, int, int), target_021fce78(u8 *, int, int, int),
    target_021fcbf4(u8 *, int, int, int, int),
    target_02201e48(u8 *, int, int, int), target_02201cac(u8 *, int, int),
    target_0220193c(u8 *);
}

extern "C" void ov005_021e9420_usa_ShowTransferRecordBrowser(u8 *s, int show,
                                                             int reset,
                                                             int busy) {
  int visible = 0;
  if (!show && !reset)
    visible = 1;
  if (busy)
    return;
  if (show) {
    target_02201bec(s, 1, 0);
    target_021fc71c(s, target_0200c3cc(target_021a2760, 0x70038), 0);
    target_0220185c(s, 2, 0, reset);
    if (reset) {
      target_0220185c(s, 1, 1, reset);
      target_0220185c(s, 3, 1, reset);
    }
    *(CB *)(s + 0x28d5c) = target_02204fa0[419];
    *(CB *)(s + 0x28d6c) = target_02204fa0[418];
    *(int *)(s + 0x25c8) = 0;
    target_021fce78(s, *(int *)(s + 0x25c8), 0, 0);
    target_021a2b80 = 0;
    s[0x25aa] = 1;
    target_021fcbf4(s, 0, s[0x25aa], *(int *)(s + 0x25c8), -1);
    s[0x264c] &= ~128;
    if (reset)
      target_0200ea20(s + 0x10474, 1);
    target_021fff34(s, 1, 1, target_02204fa0[417]);
  } else if (!reset) {
    target_0200ea20(s + 0x191f4, 0);
    target_02201e48(s, 0, 1, 0);
    target_0200ea20(s + 0x45b4, 0);
    target_0200ea20(s + 0x10474, 0);
    target_02201cac(s, 0, 1);
    target_0220193c(s);
  }
  target_0200ea20(s + 0x6bec, visible);
  target_0200ea20(s + 0x6cc4, visible);
  target_0200ea20(s + 0x6d9c, visible);
}
