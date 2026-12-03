#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef MemberCallbackRecord CB;
extern "C" {
extern CB target_02205fa0[], target_02204fa0[];
extern u8 target_021a2760[];
int target_0200c3cc(u8 *, int);
void target_02202800(u8 *), target_021fc71c(u8 *, int, int),
    target_0220185c(u8 *, int, int, int), target_02201c78(u8 *),
    target_0200ea20(u8 *, int), target_02202574(u8 *),
    target_0220356c(u8 *, int, int), target_021e4690(u8 *, int, int, int),
    target_021e452c(u8 *, int, int);
}
struct Widget {
  u8 data[368];
};
struct Menu {
  u8 pad[0x4adc];
  Widget buttons[12];
};
extern "C" {
extern int target_021a2b84, target_021a2bc8;
extern u8 *target_021a2b90;
void target_0200e460(u8 *);
}

extern "C" void ov005_021f8304_usa_RefreshTransferSlotActions(u8 *s) {
  target_0220185c(s, 7, 0, 0);
  target_0220185c(s, 8, 0, 0);
  target_0220185c(s, 10, 0, 0);
  target_0220185c(s, 9, 0, 0);
  if (target_021a2b84 < 0)
    return;
  if ((target_021a2b90 + (target_021a2b84 + target_021a2bc8 * 5))[0x69a]) {
    *(CB *)(s + 167308) = target_02204fa0[35];
    target_0220185c(s, 7, 1, 0);
    *(CB *)(s + 167316) = target_02204fa0[12];
    target_0220185c(s, 8, 1, 0);
    if (s[0x254f]) {
      target_0200e460(((Widget *)(s + 0x4adc))[7].data);
      target_0200e460(((Widget *)(s + 0x4adc))[8].data);
    }
  } else {
    *(CB *)(s + 167332) = target_02204fa0[145];
    target_0220185c(s, 10, 1, 0);
    *(CB *)(s + 167324) = target_02204fa0[144];
    target_0220185c(s, 9, 1, 0);
    if (s[0x254f]) {
      target_0200e460(((Widget *)(s + 0x4adc))[10].data);
      target_0200e460(((Widget *)(s + 0x4adc))[9].data);
    }
  }
}
