#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern int target_021a2c60;
extern u8 target_021efff0[], target_021f01cc[];
extern MemberCallbackRecord target_021ef7c0[];
void target_021e9a6c(u8 *, u8 *, u8 *),
    target_021e9ab0(u8 *, u8 *, int, MemberCallbackRecord),
    target_0200ea20(u8 *, int), target_0200ee2c(u8 *, int);
}

extern "C" void
ov002_021e9b38_usa_SetPairedWidgetVisibility(u8 *scene, int active,
                                             MemberCallbackRecord callback) {
  if (active) {
    if (target_021a2c60 == 2)
      target_021e9a6c(scene, scene + 0x1034c, target_021efff0);
    else
      target_021e9a6c(scene, scene + 0x1034c, target_021f01cc);
    MemberCallbackRecord p = target_021ef7c0[26];
    p.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x103b8) = p;
  }
  target_021e9ab0(scene, scene + 0x10274, active, callback);
  for (int i = 0; i < 2; i++) {
    u8 *w = scene + 0x1034c + 0x170 * i;
    target_0200ea20(w, 1);
    target_0200ee2c(w, active);
  }
}
