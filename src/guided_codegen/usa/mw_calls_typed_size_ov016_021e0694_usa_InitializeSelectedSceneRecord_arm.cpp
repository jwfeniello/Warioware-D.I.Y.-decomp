#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_021e53f0[];
extern int target_021a2c24, target_021a2c90;
extern u8 target_021a2d24[];
void target_0200ea20(u8 *, int), target_0202b318(u8 *, int),
    target_0202b380(u8 *, int), target_0202b3e8(u8 *), target_0202d8dc(u8 *),
    target_0202d914(u8 *), target_021e07a8(u8 *), target_021e0810(u8 *),
    target_021e0984(u8 *);
}

extern "C" void ov016_021e0694_usa_InitializeSelectedSceneRecord(u8 *s) {
  s[88] |= 128;
  MemberCallbackRecord action = target_021e53f0[58];
  action.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0xc1f8) = action;
  target_0200ea20(s + 0x9120, 1);
  switch (target_021a2c24) {
  case 0:
    target_0202b318(target_021a2d24, target_021a2c90);
    break;
  case 3:
    target_0202b380(target_021a2d24, target_021a2c90);
    break;
  case 2:
    target_0202b3e8(target_021a2d24);
    break;
  }
  target_0202d8dc(*(u8 **)(s + 0xc6bc));
  target_0202d914(*(u8 **)(s + 0xc6bc));
  switch (target_021a2c24) {
  case 0:
    target_021e07a8(s);
    break;
  case 3:
    target_021e0810(s);
    break;
  case 2:
    target_021e0984(s);
    break;
  }
}
