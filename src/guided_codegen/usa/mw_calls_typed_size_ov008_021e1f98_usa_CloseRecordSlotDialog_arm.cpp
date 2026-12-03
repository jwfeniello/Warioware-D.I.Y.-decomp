#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern int target_021a2c34, target_021a2bec, target_021a2bf0;
extern u8 target_021a2d24[], target_021cad24[];
extern MemberCallbackRecord target_021e5540[];
void target_02037bd4(u8 *, u8 *, int, int, int),
    target_020955c4(u8 *, u8 *, unsigned), target_0202a3dc(u8 *, int, int, int),
    target_0200ee2c(u8 *, int), target_0200f274(u8 *, int),
    target_02005ba4(u8 *, int);
unsigned target_0202d410(int);
short target_0202a3f0(u8 *, int, int);
}

extern "C" void ov008_021e1f98_usa_CloseRecordSlotDialog(u8 *s) {
  target_0200f274(s + 0x2fb50, 8);
  MemberCallbackRecord cb = target_021e5540[25];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x2fc04) = cb;
  target_0200ee2c(s + 0x3a780, 0);
  target_0200ee2c(s + 0x3aa60, 0);
  s[0xcb0] &= ~1;
  switch (target_021a2c34) {
  case 0:
    target_021a2bf0 = target_021a2bec + 1;
    break;
  case 1:
    target_021a2bf0 = target_021a2bec + 3;
    break;
  case 2:
    target_021a2bf0 = target_021a2bec + 5;
    break;
  }
  target_0200ee2c(s + 0x241fc, 1);
  target_0200ee2c(s + 0x2464c, 0);
}
