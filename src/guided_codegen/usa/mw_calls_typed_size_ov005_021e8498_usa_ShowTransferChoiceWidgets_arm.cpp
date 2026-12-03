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

extern "C" void ov005_021e8498_usa_ShowTransferChoiceWidgets(u8 *s, int show,
                                                             int reset,
                                                             int busy) {
  if (busy)
    return;
  if (show) {
    *(int *)(s + 0x28d50) = 11;
    target_021fb9c4(s);
    target_02201bec(s, 1, 0);
    *(CB *)(s + 0x28d5c) = target_02204fa0[460];
    target_0220185c(s, 1, 1, 0);
    *(CB *)(s + 0x28d64) = target_02204fa0[463];
    target_0220185c(s, 2, 1, 0);
    target_022025a8(s, 0);
    if (reset) {
      *(int *)(s + 0x25e8) = 1;
      target_021e6cbc(*(u8 **)(s + 0x28e7c));
    }
    target_021fa784(s, 2);
    target_0200ea20(s + 0x6bec, 1);
    target_021fff34(s, 1, 1, target_02204fa0[472]);
  }
  target_0200ea20(&((Widget *)(s + 0x6e74))[5], show);
  target_0200ea20(&((Widget *)(s + 0x6e74))[6], show);
  target_021e8744(s);
  if (show) {
    int index = 5;
    int type = *(int *)(s + 0x25e8);
    if (type == 0)
      index = 5;
    else if (type == 1)
      index = 6;
    target_021e8788(s, &((Widget *)(s + 0x6e74))[index]);
  }
}
