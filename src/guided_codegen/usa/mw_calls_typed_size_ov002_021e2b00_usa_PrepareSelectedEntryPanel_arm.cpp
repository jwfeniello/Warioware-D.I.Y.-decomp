#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

struct Flags {
  u8 a : 1, b : 1, pushed : 1, ready : 1, pending : 1, c : 2, hidden : 1;
};
extern "C" {
extern int target_021a2c60;
extern u8 target_021a2d24[];
extern MemberCallbackRecord target_021ef7c0[];
void target_021e97e8(u8 *, int, int), target_02011960(u8 *, int, int),
    target_021ecc44(u8 *, int), target_0200f274(u8 *, int),
    target_0204263c(u8 *), target_0200ea20(u8 *, int);
int target_02040094(u8 *, int), target_0202da58(u8 *);
}

extern "C" void ov002_021e2b00_usa_PrepareSelectedEntryPanel(u8 *scene) {
  if (((Flags *)(scene + 0x18148))->hidden)
    return;
  *(int *)(scene + 0x2dc48) = *(int *)(scene + 0x21ab8);
  ((Flags *)(scene + 0x2dc52))->pushed = 0;
  ((Flags *)(scene + 0x2dc52))->ready = 0;
  ((Flags *)(scene + 0x2dc53))->a = 0;
  ((Flags *)(scene + 0x2dc52))->pending = 1;
  *(int *)(scene + 0x2dc70) = 20;
  target_021e97e8(scene, 0, ((Flags *)(scene + 0x2dc52))->pushed);
  if (target_021a2c60 == 1 &&
      target_02040094(scene + 0x18128, *(int *)(scene + 0x21ab8))) {
    ((Flags *)(scene + 0x2dc53))->b = 0;
    target_02011960(scene + 0x10104, 0, 0);
  }
  scene[0x2ea1c] = 0;
  target_021ecc44(scene, 0);
  u8 *data = target_021a2d24 + 0x3000;
  if (data && target_0202da58(data)) {
    target_0200f274(scene + 0xfebc, 1);
    MemberCallbackRecord p = target_021ef7c0[115];
    p.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0xff70) = p;
  }
  target_0204263c(scene + 0x12854);
  target_0200ea20(scene + 0x1107c, 0);
}
