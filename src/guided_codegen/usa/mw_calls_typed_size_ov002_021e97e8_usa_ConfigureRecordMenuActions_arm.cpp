#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct MenuFlags {
  u8 other : 7, selected : 1;
};
struct Scene {
  u8 prefix[0x2dc52];
  MenuFlags flags;
};
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 target_021a5d24[];
extern int target_021a2c04, target_021a2be0, target_021a2c60;
int target_0202da58(u8 *);
void target_021eb1ec(u8 *, int, int), target_021e751c(u8 *),
    target_0200ea20(u8 *, int), target_020116a4(u8 *, int),
    target_020422a8(u8 *, int), target_02037bd4(u8 *, u8 *, int, int, int),
    target_021e2c58(u8 *, int),
    target_021e9fe4(u8 *, int, int, MemberCallbackRecord),
    target_021e9c2c(u8 *, int, int, MemberCallbackRecord),
    target_021e2e2c(u8 *, u8 *), target_0200ee2c(u8 *, int),
    target_0200e360(u8 *), target_021e6574(u8 *), target_021e5c04(u8 *, int),
    target_021ea6d4(u8 *, u8 *);
}

extern "C" void
ov002_021e97e8_usa_ConfigureRecordMenuActions(u8 *scene, int reset, int setup) {
  if (reset) {
    target_021eb1ec(scene, 1, 1);
    target_021e751c(scene);
    target_0200ea20(scene + 0xfebc, 1);
    target_020116a4(scene + 0xfebc, 1);
    target_0200ea20(scene + 0x18128, 1);
    scene[0x18148] &= ~128;
    target_020422a8(scene + 0x12854, target_021a2c04);
    target_02037bd4(scene, scene + 0xff94, target_021a2be0, target_021a2c04, 0);
    target_021e2c58(scene, 0);
  }
  if (setup) {
    if (!target_021a2c60)
      target_021e9fe4(scene, 1, 4, target_020bfc00);
    else {
      target_021e9c2c(scene, 1, 4, target_020bfc00);
      target_021e2e2c(scene, scene + 0x18128);
    }
    target_0200ee2c(scene + 0x10104, 0);
    target_0200e360(scene + 0x10104);
  }
  if ((int)target_021a5d24 && target_0202da58(target_021a5d24)) {
    if (!((Scene *)scene)->flags.selected)
      target_021e6574(scene);
    else
      target_021e5c04(scene, 1);
  } else {
    target_021e5c04(scene, 0);
    target_0200ee2c(scene + 0x10c2c, 0);
    target_0200ee2c(scene + 0x10d9c, 0);
    target_0200ee2c(scene + 0x10f0c, 0);
    if (target_021a2c60 == 2)
      target_0200ee2c(scene + 0x10874, 0);
  }
  scene[0x10c4c] |= 128;
  scene[0x10dbc] |= 128;
  scene[0x10f2c] |= 128;
  if (target_021a2c60 == 2)
    scene[0x10894] |= 128;
  target_0200ee2c(scene + 0x10104, 0);
  if (setup)
    target_021ea6d4(scene,
                    target_021a2c60 == 0 ? scene + 0x109e4 : scene + 0x1062c);
}
