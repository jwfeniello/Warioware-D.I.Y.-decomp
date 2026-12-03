#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern int target_020c94f4[], target_021a2be0, target_021a2bdc, target_021a2cc4,
    target_021a2c7c;
extern u8 target_021a2b68, target_0219f010[];
extern MemberCallbackRecord target_021ef7c0[];
void target_021e74ac(u8 *, int), target_02011960(u8 *, int, int),
    target_0200ea20(u8 *, int), target_021e59cc(u8 *, int),
    target_021e72a0(u8 *, int, int, int), target_021e647c(u8 *, int, int),
    target_021eb2c8(u8 *, int, int, int),
    target_021e63c8(u8 *, MemberCallbackRecord, int),
    target_02037bd4(u8 *, int, int, int, int);
}

extern "C" void ov002_021e3584_usa_FocusSelectedMenuSlot(u8 *scene, int event) {
  target_020c94f4[4] &= ~4;
  if (target_021a2be0 != 2) {
    target_021e74ac(scene, target_021a2be0);
    scene[0x2dc52] |= 4;
    scene[0x2dc53] &= ~2;
    target_021a2cc4 = 0;
    target_021a2c7c = 0;
    target_02011960(scene + 0x10104, 0, 0);
    target_0200ea20(scene + 0x4c54, 0);
    target_021e59cc(scene, 0);
    target_021e72a0(scene, 1, 0, 0);
    target_021e647c(scene, 4, 0);
    target_021eb2c8(scene, 8192, 4096, 2);
    if (target_021a2b68)
      target_0219f010[211] = 1;
  } else if (target_021a2bdc == 0) {
    target_0200ea20(scene + 0x4c54, 0);
    target_021e59cc(scene, 0);
    target_021e647c(scene, 7, 0);
    target_021eb2c8(scene, 8192, 4096, 2);
    *(short *)(scene + 0x18074) = 0;
    *(short *)(scene + 0x18076) = -192;
  } else if (target_021a2bdc == 1) {
    target_0200ea20(scene + 0x4c54, 0);
    target_021eb2c8(scene, 8192, 4096, 2);
    MemberCallbackRecord p = target_021ef7c0[99];
    p.encodedThisAdjustment -= 112;
    target_021e63c8(scene, p, 8);
  }
  target_02037bd4(scene, event, 0, 1, 0);
}
