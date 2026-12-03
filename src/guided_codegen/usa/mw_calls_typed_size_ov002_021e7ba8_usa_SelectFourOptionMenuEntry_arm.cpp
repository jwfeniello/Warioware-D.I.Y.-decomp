struct CategoryWidget {
  unsigned char prefix[36], animation[332];
};
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Choices {
  int base[3];
};
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern Choices target_021ed2a0;
extern int target_021a2bdc, target_021a2be0, target_021a2c60, target_021a2c04;
void target_021e751c(u8 *),
    target_021e9c2c(u8 *, int, int, MemberCallbackRecord),
    target_021ea520(u8 *, int), target_021ea710(u8 *),
    target_02011960(u8 *, int, int), target_021e6690(u8 *, u8 *),
    target_021eb284(u8 *, int), target_0200ea20(u8 *, int),
    target_0200ef78(u8 *, u8 *), target_021e5b10(u8 *),
    target_0200f144(u8 *, u8 *, int, int), target_021e59cc(u8 *, int),
    target_0200d840(u8 *, int);
}
extern "C" void target_021e9b38(u8 *, int, MemberCallbackRecord),
    target_0200ee2c(u8 *, int);

extern "C" void ov002_021e7ba8_usa_SelectFourOptionMenuEntry(u8 *scene,
                                                             int choice,
                                                             int immediate) {
  if (immediate) {
    target_021e751c(scene);
    target_0200ea20(scene + 0x3e8c, 1);
    target_021e9b38(scene, 1, target_020bfc00);
  }
  for (int i = 0; i < 4; i++) {
    u8 *item = scene + 0x3f64 + (i + 5) * 368;
    target_02011960(item, 0, 0);
    target_021e6690(scene, item);
  }
  target_021a2bdc = choice;
  if (choice >= 0 && choice < 4) {
    if (!target_021a2c60) {
      target_021eb284(scene, choice + 0x50000);
    }
    target_0200ea20(scene + 0x4524, 1);
    if (immediate) {
      target_0200ef78(scene + 0x4524, scene + 0x3f64 + target_021a2bdc * 368);
    } else {
      target_0200f144(scene + 0x4524, scene + 0x3f64 + target_021a2bdc * 368, 8,
                      4);
    }
    target_02011960(scene + 0x3f64 + (target_021a2bdc + 5) * 368, 0, 1);
    target_0200d840(
        ((CategoryWidget *)(scene + 0x3f64))[target_021a2bdc + 5].animation, 4);
  } else {
    target_0200ea20(scene + 0x4524, 0);
    target_0200ee2c(scene + 0x10874, 0);
  }
}
