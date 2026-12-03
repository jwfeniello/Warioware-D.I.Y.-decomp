#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

struct Flags {
  u8 other : 2, pressed : 1, ready : 1, low : 3, open : 1;
};
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern int target_021a2c7c, target_021a2cc0, target_021a2cc4;
void target_02011960(u8 *, int, int), target_021e471c(u8 *, u8 *),
    target_021e9fe4(u8 *, int, int, MemberCallbackRecord),
    target_0204263c(u8 *), target_021e6574(u8 *), target_021e5c04(u8 *, int),
    target_0200ee2c(u8 *, int), target_0200ea20(u8 *, int);
signed char *target_021eb42c(u8 *, int, int, int);
}

extern "C" void ov002_021e832c_usa_UpdateMenuEntryTabsAndPreview(u8 *scene,
                                                                 int animate) {
  for (int i = 0; i <= 2; i++)
    target_02011960(scene + 0x6c74 + 368 * i, 0, 0);
  target_02011960(scene + 0x6c74 + 368 * target_021a2c7c, 0, 1);
  for (int i = 3; i <= 5; i++)
    target_02011960(scene + 0x6c74 + 368 * i, 0, 0);
  target_02011960(scene + 0x6c74 + 368 * (target_021a2cc0 + 3), 0, 1);
  target_021e471c(scene, scene + 0x6b9c);
  ((Flags *)(scene + 0x2dc52))->pressed = 0;
  ((Flags *)(scene + 0x2dc52))->ready = 0;
  *(int *)(scene + 0x2dc70) = 20;
  if (animate)
    target_021e9fe4(scene, 1, 5, target_020bfc00);
  signed char *entry =
      target_021eb42c(scene, target_021a2c7c, target_021a2cc0, target_021a2cc4);
  if (entry && entry[1] != -1) {
    *(int *)(scene + 0x2dc48) = entry[1];
    target_0204263c(scene + 0x12854);
    if (!((Flags *)(scene + 0x2dc52))->open)
      target_021e6574(scene);
    else
      target_021e5c04(scene, 1);
    target_0200ee2c(scene + 0x10f0c, 1);
    target_0200ea20(scene + 0xadfc, 1);
  } else {
    if (((Flags *)(scene + 0x2dc52))->open)
      target_021e5c04(scene, 0);
    target_0200ee2c(scene + 0x10f0c, 0);
    target_0200ea20(scene + 0xadfc, 0);
  }
  scene[0x10f2c] |= 128;
  target_0200ee2c(scene + 0x10104, 0);
}
