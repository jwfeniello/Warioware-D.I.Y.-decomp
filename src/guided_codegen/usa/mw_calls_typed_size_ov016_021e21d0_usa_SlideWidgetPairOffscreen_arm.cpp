#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_021e53f0[], target_020bfc00;
extern int target_021a2c24;
extern u8 target_0219f010[], target_020ca010[];
void target_021e2cb0(u8 *, u8 *), target_0200f274(u8 *, int),
    target_0200efac(u8 *, int, int, int, int), target_02005ba4(u8 *, int),
    target_02012198(u8 *, int, int, int, int), target_02005f8c(u8 *, int);
}

extern "C" void ov016_021e21d0_usa_SlideWidgetPairOffscreen(u8 *s, u8 *widget) {
  *(MemberCallbackRecord *)(widget + 0x5c) = target_020bfc00;
  *(MemberCallbackRecord *)(widget + 0xb4) = target_020bfc00;
  target_0200efac(s + 0x8ca0, -256, 0, 30, 2);
  target_0200f274(s + 56, 60);
  {
    MemberCallbackRecord action = target_021e53f0[33];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0xec) = action;
  }
  target_02005ba4(s + 0x120, 250);
}
