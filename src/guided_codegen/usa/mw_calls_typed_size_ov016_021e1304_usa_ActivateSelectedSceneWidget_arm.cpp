#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern int target_021a2c90;
extern MemberCallbackRecord target_021e53f0[];
void target_0200ea20(u8 *, int), target_0200f274(u8 *, unsigned short);
int target_0204f2b4(int), target_02088374(void *, unsigned short);
}

extern "C" void ov016_021e1304_usa_ActivateSelectedSceneWidget(u8 *s,
                                                               u8 *widget) {
  *(MemberCallbackRecord *)(widget + 0xb4) = target_020bfc00;
  target_0200ea20(s + 23944, 1);
  target_0200ea20(s + 24312, 1);
  *(int *)(s + 24188) = 1;
  *(int *)(s + 24556) = 1;
  unsigned short value = target_0204f2b4(target_02088374(
      *(void **)(s + 0x24d4),
      ((*(unsigned short **)(s + 24316)) + target_021a2c90)[4]));
  target_0200f274(s + 24312, value);
  MemberCallbackRecord cb = target_021e53f0[54];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 24492) = cb;
}
