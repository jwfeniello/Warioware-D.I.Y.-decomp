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
extern "C" {
extern int target_021a2b84, target_021a2bc8;
u8 *target_021ed528(u8 *, int, int);
int target_02202ae0(u8 *, int, u8 *, int);
void target_0200c250(u8 *, int, u8 *), target_0200c084(u8 *, int),
    target_021fc71c(u8 *, int, int);
}

extern "C" void ov005_021ed7dc_usa_UpdateTransferSlotActions(u8 *s) {
  int occupied =
      *(int *)(target_021ed528(s, target_021a2b80, target_021a2bd0) + 8) != 0;
  if (occupied) {
    target_0220185c(s, 5, 0, 0);
    if (!target_021a2bd8) {
      *(MemberCallbackRecord *)(s + 167308) = target_02204fa0[314];
      target_0220185c(s, 7, 1, 0);
    }
    if (target_02202ae0(s, target_021a2b80,
                        target_021a2bb8 + target_021a2b80 * 512 +
                            target_021a2bd0 * 256,
                        0)) {
      target_0220185c(s, 6, 0, 0);
    } else {
      *(MemberCallbackRecord *)(s + 167300) = target_02205fa0[89];
      target_0220185c(s, 6, 1, 0);
    }
  } else {
    if (!target_021a2bd8) {
      *(MemberCallbackRecord *)(s + 167292) = target_02204fa0[312];
      target_0220185c(s, 5, 1, 0);
    }
    target_0220185c(s, 6, 0, 0);
    target_0220185c(s, 7, 0, 0);
  }
  int msg;
  if (!target_021a2bd8)
    msg = occupied ? 0x70005 : 0x70004;
  else {
    msg = 0x70008;
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 2; j++) {
        if (*(int *)(target_021ed528(s, i, j) + 8)) {
          msg = 0x70006;
          break;
        }
      }
    }
    if (msg == 0x70008) {
      int slot = target_021a2b84 + 5 * target_021a2bc8;
      target_0200c250(s + 0x28cc8, 0, target_021a2b90 + 0x2e4 + slot * 19);
      target_0200c084(s + 0x28cc8, target_0200c3cc(target_021a2760, msg));
      target_021fc71c(s, *(int *)(s + 0x28ccc), 0);
      return;
    }
  }
  target_021fc71c(s, target_0200c3cc(target_021a2760, msg), 0);
}
