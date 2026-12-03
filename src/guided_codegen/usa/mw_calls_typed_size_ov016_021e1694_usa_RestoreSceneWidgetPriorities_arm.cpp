#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_021e53f0[], target_020bfc00;
extern int target_020c94f4[];
extern u8 target_021a0b48[], target_0219f010[];
void target_020116a4(u8 *, int), target_0200ee98(u8 *),
    target_0200ea20(u8 *, int), target_0200d814(u8 *),
    target_0200d78c(u8 *, unsigned short, int, int, int, int, int),
    target_0200f274(u8 *, int), target_02008fac(u8 *, int, u8 *),
    target_02005ba4(u8 *, int);
}
extern "C" {
extern u8 target_021a0b20[], target_021a0ad0[], target_021a0af8[];
}
extern "C" void target_021e2c14(u8 *, u8 *);
struct Attribute {
  unsigned short low : 10, priority : 2, high : 4;
};

extern "C" void ov016_021e1694_usa_RestoreSceneWidgetPriorities(u8 *s,
                                                                u8 *widget) {
  target_020c94f4[101] = 2;
  target_020c94f4[78] &= ~4;
  target_020c94f4[4] &= ~4;
  target_02008fac(target_021a0b20, 0, s + 0x2538);
  target_02008fac(target_021a0ad0, 0, s + 0x25b0);
  *(MemberCallbackRecord *)(widget + 164) = target_020bfc00;
  *(MemberCallbackRecord *)(widget + 180) = target_020bfc00;
  target_020116a4(s + 0x64b8, 1);
  target_0200ea20(s + 0x6fa0, 0);
  target_0200ea20(s + 0x7110, 0);
  ((Attribute *)(s + 0x66f4))->priority = 2;
  ((Attribute *)(s + 0x6864))->priority = 2;
  ((Attribute *)(s + 0x69d4))->priority = 2;
  ((Attribute *)(s + 0x6b44))->priority = 2;
  ((Attribute *)(s + 0x6cb4))->priority = 2;
  target_021e2c14(s, s + 0x64b8);
  {
    MemberCallbackRecord action = target_021e53f0[23];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x6514) = action;
  }
  {
    MemberCallbackRecord action = target_021e53f0[47];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x656c) = action;
  }
  target_020116a4(s + 0x8a58, 1);
  target_021e2c14(s, s + 0x8a58);
  target_0200ea20(s + 0x8ca0, 1);
  target_020116a4(s + 0x8ca0, 1);
  target_021e2c14(s, s + 0x8ca0);
}
