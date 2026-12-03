#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e1b80[];
void target_02005ba4(u8 *, int);
}
extern "C" {
extern u8 target_020c97d8[];
unsigned short *target_020059b4(u8 *);
}
extern "C" {
void target_02011960(u8 *, int, int), target_02005bb0(u8 *, int),
    target_0200f084(u8 *, short, short, int, int);
extern u8 target_021a5855[], target_021a58d5[], target_021cad24[];
}

extern "C" void ov009_021dfe80_usa_UpdateScrollBarDrag(u8 *s) {
  int touch = target_020059b4(target_020c97d8)[1];
  int y = (*(int *)(s + 0x11280)) + (touch - (*(int *)(s + 0x1127c)));
  int lo = (*(int *)(s + 0x11288));
  int hi = lo + (*(int *)(s + 0x11284));
  if (y < lo)
    y = lo;
  if (y > hi)
    y = hi;
  int last = (*(int *)(s + 0x11268));
  int ratio = (y - lo) * 4096 / (*(int *)(s + 0x11284));
  int current = ratio * (((*(int *)(s + 0x11258)) - 7) * 19) / 4096;
  (*(int *)(s + 0x11264)) = current;
  (*(int *)(s + 0x11268)) = current;
  if (!s[0x112b4]) {
    if (last == (*(int *)(s + 0x11268))) {
      target_02005bb0(s + 0x120, 1);
      s[0x112b4] = 1;
    }
  } else if (last != (*(int *)(s + 0x11268))) {
    target_02005ba4(s + 0x120, 46);
    s[0x112b4] = 0;
  }
}
