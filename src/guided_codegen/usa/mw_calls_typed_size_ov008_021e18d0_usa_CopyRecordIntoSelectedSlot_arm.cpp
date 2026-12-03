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

extern "C" void ov008_021e18d0_usa_CopyRecordIntoSelectedSlot(u8 *s, u8 *b) {
  target_02037bd4(s, b, 0, 1, 0);
  u8 *src = s + 0x24c8 + *(int *)(s + 0x2fb24) * 65536;
  u8 *dst = s + 0x24c8 + target_021a2bec * 65536;
  target_020955c4(src, dst, target_0202d410(target_021a2c34));
  target_0202a3dc(
      target_021a2d24, target_021a2c34, target_021a2bec,
      target_0202a3f0(target_021a2d24, target_021a2c34, *(int *)(s + 0x2fb24)));
  target_021cad24[0xb08] = 1;
  target_0200ee2c(s + 0x247bc, 0);
  s[0xcb0] &= ~1;
  s[88] |= 128;
  target_0200f274(s + 56, 9);
  MemberCallbackRecord cb = target_021e5540[31];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 236) = cb;
  target_02005ba4(s + 0x22654, 35);
}
