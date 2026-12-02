#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern int target_021a2c90;
extern MemberCallbackRecord target_021e53f0[];
void target_0200ea20(u8 *, int), target_0200f274(u8 *, unsigned short);
int target_0204f2b4(int), target_02088374(void *, unsigned short);
}

extern "C" void ov016_021e1258_usa_ActivateSelectedSceneWidget(u8 *s,
                                                               u8 *widget) {
  *(MemberCallbackRecord *)(widget + 0xb4) = target_020bfc00;
  target_0200ea20(s + 23576, 1);
  *(int *)(s + 23820) = 1;
  unsigned short value = target_0204f2b4(target_02088374(
      *(void **)(s + 0x24d4),
      ((*(unsigned short **)(s + 23580)) + target_021a2c90)[4]));
  target_0200f274(s + 23576, value);
  MemberCallbackRecord cb = target_021e53f0[53];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 23756) = cb;
}
