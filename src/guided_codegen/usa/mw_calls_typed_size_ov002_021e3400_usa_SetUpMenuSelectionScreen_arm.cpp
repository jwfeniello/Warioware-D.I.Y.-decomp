#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern int target_020c94f4[];
extern MemberCallbackRecord target_020bfc00, target_021ef7c0[];
void target_021e69a8(u8 *, int, int, int), target_021eb2c8(u8 *, int, int, int),
    target_020116a4(u8 *, int), target_0200ea20(u8 *, int),
    target_0200ee2c(u8 *, int),
    target_021e9b38(u8 *, int, MemberCallbackRecord),
    target_02037bd4(u8 *, int, int, int, int), target_021eb1ec(u8 *, int, int),
    target_021e647c(u8 *, int, int), target_0200f274(u8 *, int);
}

extern "C" void ov002_021e3400_usa_SetUpMenuSelectionScreen(u8 *scene,
                                                            int mode) {
  target_021e69a8(scene, 1, 0, 1);
  target_020c94f4[4] |= 1;
  target_021eb2c8(scene, 2048, 4096, 1);
  target_020116a4(scene + 0x4c54, 0);
  target_0200ea20(scene + 0x642c, 0);
  target_0200ee2c(scene + 0x10874, 0);
  target_021e9b38(scene, 1, target_020bfc00);
  target_02037bd4(scene, mode, 0, 1, 0);
  target_021eb1ec(scene, 0, 0);
  target_021e647c(scene, 1, 0);
  target_0200f274(scene + 56, 8);
  MemberCallbackRecord p = target_021ef7c0[100];
  p.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 236) = p;
}
