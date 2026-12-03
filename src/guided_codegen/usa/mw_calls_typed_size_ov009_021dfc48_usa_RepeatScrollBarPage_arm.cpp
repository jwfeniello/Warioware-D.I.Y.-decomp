#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e1b80[];
void target_02005ba4(u8 *, int);
}
extern "C" {
extern u8 target_020c97d8[];
unsigned short *target_020059b4(u8 *);
}

extern "C" void ov009_021dfc48_usa_RepeatScrollBarPage(u8 *s) {
  if (--(*(int *)(s + 0x11274)) >= 0)
    return;
  int touchY = target_020059b4(target_020c97d8)[1];
  short top = *(short *)(s + 0xe05e);
  short bottom = *(short *)(s + 0xe1ce);
  if (touchY < top) {
    (*(int *)(s + 0x11268)) -= 133;
    (*(int *)(s + 0x1126c)) = (*(int *)(s + 0x11264));
    if ((*(int *)(s + 0x11268)) < 0)
      (*(int *)(s + 0x11268)) = 0;
    else
      target_02005ba4(s + 0x120, 5);
    (*(int *)(s + 0x11270)) = 8;
    target_02005ba4(s + 0x120, 5);
  } else if (touchY > bottom) {
    (*(int *)(s + 0x11268)) += 133;
    (*(int *)(s + 0x1126c)) = (*(int *)(s + 0x11264));
    int max = ((*(int *)(s + 0x11258)) - 7) * 19;
    if ((*(int *)(s + 0x11268)) > max)
      (*(int *)(s + 0x11268)) = max;
    else
      target_02005ba4(s + 0x120, 5);
    (*(int *)(s + 0x11270)) = 8;
    target_02005ba4(s + 0x120, 5);
  }
  (*(int *)(s + 0x11274)) = 8;
}
