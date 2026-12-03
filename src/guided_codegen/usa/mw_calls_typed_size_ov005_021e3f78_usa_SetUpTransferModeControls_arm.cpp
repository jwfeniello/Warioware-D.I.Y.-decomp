#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef MemberCallbackRecord CB;
extern "C" {
extern CB target_020bfc00, target_02205fa0[], target_02204fa0[];
extern u8 target_021a2760[];
int target_0200c3cc(u8 *, int);
void target_02202800(u8 *, CB), target_021fc71c(u8 *, int, int),
    target_0220185c(u8 *, int, int, int), target_02201c78(u8 *),
    target_0200ea20(u8 *, int), target_02202574(u8 *),
    target_0220356c(u8 *, int, int), target_021e4690(u8 *, int, int, int),
    target_021e452c(u8 *, int, int);
}
struct Widget {
  u8 data[368];
};
struct Menu {
  u8 pad[0x6e74];
  Widget icons[5];
};

extern "C" void ov005_021e3f78_usa_SetUpTransferModeControls(u8 *s, u8 mode) {
  target_02202800(s, target_020bfc00);
  target_021fc71c(s, target_0200c3cc(target_021a2760, 0x7002f), 0);
  target_0220185c(s, 0, mode, 1);
  target_0220185c(s, 1, !mode, 1);
  target_0220185c(s, 2, 0, 1);
  target_0220185c(s, 11, mode, 1);
  target_0220185c(s, 12, 0, 1);
  *(CB *)(s + 0x28d5c) = target_02205fa0[66];
  *(CB *)(s + 0x28dac) = target_02204fa0[249];
  s[0x25df] = mode;
  *(int *)(s + 0x25e0) = 0;
  target_0220185c(s, 13, 1, 1);
  target_0220185c(s, 14, 0, 1);
  target_0220185c(s, 11, 0, 1);
  target_02201c78(s);
  target_0200ea20(((Widget *)(s + 0x6e74))[2].data, 0);
  target_0200ea20(((Widget *)(s + 0x6e74))[3].data, 0);
  target_0200ea20(((Widget *)(s + 0x6e74))[4].data, 0);
  target_0200ea20(((Widget *)(s + 0x6e74))[0].data, 0);
  target_02202574(s);
  target_0220356c(s, 1, 1);
  target_021e4690(s, 0, 1, 0);
  target_021e452c(s, 0x700b2, 0x700b0);
}
