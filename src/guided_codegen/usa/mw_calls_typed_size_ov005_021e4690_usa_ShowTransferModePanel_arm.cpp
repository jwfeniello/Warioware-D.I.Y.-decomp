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
extern "C" {
extern CB target_02205fa0[];
extern u8 target_022082b0[];
void target_021fc71c(u8 *, void *, int), target_021fff00(u8 *),
    target_021e4b0c(u8 *), target_021e4b50(u8 *, void *, int, int);
}

extern "C" void ov005_021e4690_usa_ShowTransferModePanel(u8 *s, int show,
                                                         int reset, int busy) {
  if (busy)
    return;
  if (show) {
    *(int *)(s + 0x28d50) = 2;
    target_021fb9c4(s);
    target_021fc71c(s, target_022082b0, 0);
    int disable = reset || !target_0220286c(s);
    target_0220185c(s, 0, 1, disable);
    target_0220185c(s, 1, 0, 1);
    target_0220185c(s, 2, 1, disable);
    target_0220185c(s, 3, 0, disable);
    target_0220185c(s, 4, 0, disable);
    target_0220185c(s, 5, 0, disable);
    target_0220185c(s, 6, 0, disable);
    target_0220185c(s, 7, 0, disable);
    target_0220185c(s, 8, 0, disable);
    target_0220185c(s, 10, 0, disable);
    target_0220185c(s, 9, 0, disable);
    target_0220185c(s, 11, 0, disable);
    target_0220185c(s, 12, 1, disable);
    target_0220185c(s, 13, 0, disable);
    target_0220185c(s, 14, 0, disable);
    *(CB *)(s + 0x28d64) = target_02205fa0[60];
    *(CB *)(s + 0x28db4) = target_02205fa0[59];
    target_022025a8(s, 0);
    target_02201c10(s, 0, &((Widget *)(s + 0x6e74))[2], 0);
    target_02201c10(s, 1, &((Widget *)(s + 0x6e74))[3], 0);
    target_021fa784(s, *(int *)(s + 0x6c10) <= 0 ? 2 : 3);
    target_0200ea20(s + 0x6bec, 1);
    target_021fff00(s);
  }
  target_0200ea20(&((Widget *)(s + 0x6e74))[2], show);
  target_0200ea20(&((Widget *)(s + 0x6e74))[3], show);
  target_0200ea20(&((Widget *)(s + 0x6e74))[4], show);
  target_021e4b0c(s);
  if (show) {
    int mode = *(int *)(s + 0x25e4);
    *(int *)(s + 0x25e4) = -1;
    switch (mode) {
    case 0:
      target_021e4b50(s, &((Widget *)(s + 0x6e74))[2], 0, 458781);
      break;
    case 1:
      target_021e4b50(s, &((Widget *)(s + 0x6e74))[3], 1, 458779);
      break;
    case 2:
      target_021e4b50(s, &((Widget *)(s + 0x6e74))[4], 2, 458780);
      break;
    }
  }
}
