#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_021e5540[];
void target_0200f144(u8 *, u8 *, int, int), target_0200ea20(u8 *, int),
    target_02005ba4(u8 *, int);
}

extern "C" void ov008_021e2384_usa_SelectScenePanelTab(u8 *s, u8 *w) {
  int tab = w[0xbc];
  if (*(int *)(s + 0x2fb20) == tab)
    return;
  *(int *)(s + 0x2fb20) = tab;
  target_0200f144(s + 0x2565c, s + 0x2537c + tab * 0x170, 8, 4);
  s[0x25688] &= ~1;
  target_0200ea20(s + 0x273f4, *(int *)(s + 0x2fb20) == 0);
  target_0200ea20(s + 0x2a5ac, *(int *)(s + 0x2fb20) == 1);
  *(int *)(s + 0x25948) = 0;
  MemberCallbackRecord cb = *(MemberCallbackRecord *)(target_021e5540 + 0x150);
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x25998) = cb;
  target_02005ba4(s + 0x22654, 14);
}
