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
int target_0220286c(u8 *);
void target_021fa5b0(u8 *, int), target_02201c10(u8 *, int, void *, int),
    target_021ea668(u8 *), target_021ea6ac(u8 *, void *);
}

extern "C" void ov005_021ea2b8_usa_ShowTransferSelectionWidgets(u8 *s, int show,
                                                                int reset,
                                                                int busy) {
  if (busy)
    return;
  if (show) {
    *(int *)(s + 0x28d50) = 3;
    target_021fb9c4(s);
    *(CB *)(s + 0x28d5c) = target_02204fa0[391];
    target_0220185c(s, 1, 1, 0);
    *(CB *)(s + 0x28d64) = target_02204fa0[390];
    target_0220185c(s, 2, 1, 0);
    if (!target_0220286c(s)) {
      target_0220185c(s, 1, 1, 1);
      target_0220185c(s, 2, 1, 1);
    }
    target_022025a8(s, 0);
    if (reset)
      *(int *)(s + 0x25ec) = 0;
    target_021fa784(s, 2);
    target_021fa5b0(s, 1);
    target_02201c10(s, 0, &((Widget *)(s + 0x6e74))[7], 1);
    target_02201c10(s, 1, &((Widget *)(s + 0x6e74))[8], 1);
    target_02201c10(s, 2, &((Widget *)(s + 0x6e74))[9], 1);
    s[0x25f4] = 0;
  }
  target_0200ea20(&((Widget *)(s + 0x6e74))[7], show);
  target_0200ea20(&((Widget *)(s + 0x6e74))[8], show);
  target_0200ea20(&((Widget *)(s + 0x6e74))[9], show);
  target_0200ea20(&((Widget *)(s + 0x6e74))[10], show);
  target_021ea668(s);
  if (show) {
    int index = 7;
    switch (*(int *)(s + 0x25ec)) {
    case 0:
      index = 7;
      break;
    case 1:
      index = 8;
      break;
    case 2:
      index = 9;
      break;
    case 3:
      index = 10;
      break;
    }
    target_021ea6ac(s, &((Widget *)(s + 0x6e74))[index]);
  }
}
