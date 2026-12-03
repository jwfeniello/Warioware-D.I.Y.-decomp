#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern volatile int target_021a2c28;
extern u8 target_021a2b6e, target_021a5d24[], target_021b5d24[],
    target_021cad24[], target_020ca010[];
extern MemberCallbackRecord target_021e2c00[], target_020bfc00;
int target_0202da58(u8 *);
void target_021e2498(u8 *, u8 *, int, int), target_0200f274(u8 *, int),
    target_02012198(u8 *, int, int, int, int), target_02005f8c(u8 *, int),
    target_021defd8(u8 *), target_021e0ae8(u8 *, int);
}

extern "C" void ov014_021e0ea8_usa_FinishSceneRecordSwitch(u8 *s) {
  target_021e2498(s, target_021a5d24, s[0x5bc0], target_021a2c28);
  *(u8 *volatile *)(target_021cad24 + 0xb2c) = target_021b5d24;
  target_021a2b6e = 0;
  *(int *)(s + 0x12968) = target_021a2c28;
  target_0200f274(s + 56, 32);
  MemberCallbackRecord action = target_021e2c00[26];
  action.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 236) = action;
  target_02012198(s + 0x69c4, 2, 16, 1, 1);
  target_02005f8c(target_020ca010, 16);
}
