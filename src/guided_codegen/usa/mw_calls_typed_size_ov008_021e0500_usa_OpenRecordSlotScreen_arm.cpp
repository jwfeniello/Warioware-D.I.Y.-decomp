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
struct Widget {
  u8 data[368];
};
extern "C" {
extern u8 target_021e63a4[], target_021a0ad0[], target_021a0b20[],
    target_020c94f4[], *target_021e5700[], *target_021e56dc[];
extern MemberCallbackRecord target_020bfc00;
void target_0202be60(u8 *, u8 *, int, int, int), target_021e3578(u8 *),
    target_0200136c(u8 *), target_02009380(u8 *, u8 *, int, int),
    target_0200ea20(u8 *, int), target_02012198(u8 *, int, int, int, int),
    target_02005b84(u8 *, int), target_02005bb0(u8 *, int),
    target_0200ef78(u8 *, u8 *), target_0200d814(u8 *),
    target_0200e560(u8 *, int, int), target_0200d840(u8 *, int),
    target_0200aa2c(u8 *, short);
int target_02039df4();
}

extern "C" void ov008_021e0500_usa_OpenRecordSlotScreen(u8 *s) {
  for (int i = 0; i < 2; i++)
    target_0202be60(target_021a2d24, s + 0x24c8 + i * 65536, target_021a2c34,
                    10, i);
  target_021e3578(s);
  target_0200136c(target_021e63a4);
  target_02009380(target_021a0ad0, target_021e5700[target_021a2c34], 0, 0);
  target_02009380(target_021a0b20, target_021e56dc[target_021a2c34], 0, 0);
  *(int *)(target_020c94f4 + 16) = 17;
  *(int *)(target_020c94f4 + 0x138) = 17;
  target_0200ea20(s + 0x2266c, 0);
  target_0200ea20(s + 0x23714, 1);
  *(int *)(s + 0x23720) = 0;
  target_0200ea20(s + 150172, 0);
  target_0200ea20(s + 152228, 0);
  target_0200ea20(s + 153916, 0);
  target_0200ea20(s + 160756, 0);
  target_0200ea20(s + 173484, 0);
  target_0200ea20(s + 191364, 0);
  target_0200ea20(s + 194524, 0);
  target_02012198(s + 0x2fa44, 1, 16, 1, 1);
  *(MemberCallbackRecord *)(s + 0x2faf8) = target_020bfc00;
  if (target_02039df4())
    target_02005b84(s + 0x22654, 200);
  *(int *)(s + 68) = 0;
  target_0200f274(s + 56, 60);
  {
    MemberCallbackRecord cb = target_021e5540[15];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 236) = cb;
  }
  {
    MemberCallbackRecord cb = target_021e5540[38];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 148) = cb;
  }
}
