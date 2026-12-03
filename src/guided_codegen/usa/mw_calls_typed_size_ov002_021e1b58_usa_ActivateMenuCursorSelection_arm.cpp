#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

struct Flags {
  u8 low : 2, selected : 1, enabled : 1, other : 4;
};
extern "C" {
extern MemberCallbackRecord target_020bfc00, target_021ef7c0[];
void target_0200ee2c(u8 *, int), target_0200ea20(u8 *, int),
    target_02005ba4(u8 *, int), target_021e1cac(u8 *, u8 *),
    target_020463c0(u8 *, int, int, int);
int target_021e7700(u8 *);
}

extern "C" void ov002_021e1b58_usa_ActivateMenuCursorSelection(u8 *scene,
                                                               u8 *widget) {
  if (((Flags *)(scene + 0x24b4))->selected) {
    *(MemberCallbackRecord *)(widget + 92) = target_020bfc00;
    target_0200ee2c(scene + 0x275c, 0);
    target_0200ea20(scene + 0x17a70, 0);
    target_02005ba4(scene + 0x120, 25);
    if (target_021e7700(scene))
      target_021e1cac(scene, widget);
    else {
      target_020463c0(scene + 0x21c9c, 2, 16, -1);
      MemberCallbackRecord p = target_021ef7c0[15];
      p.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(scene + 0x21d50) = p;
    }
  }
}
