#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern MemberCallbackRecord target_021ef7c0[];
extern int target_021a2c7c, target_021a2cc4;
void target_021e66b0(u8 *, u8 *, int), target_0200f144(u8 *, u8 *, int, int),
    target_02011960(u8 *, int, int), target_0200ef78(u8 *, u8 *),
    target_0200d814(u8 *), target_0200d75c(u8 *, int, int, int, int, int),
    target_021e832c(u8 *, int), target_021e8550(u8 *);
}

extern "C" void ov002_021e2114_usa_SelectMenuEntryTab(u8 *scene, u8 *widget) {
  if (target_021a2c7c == widget[188])
    return;
  target_021e66b0(scene, widget, 0);
  target_021a2c7c = widget[188];
  target_021a2cc4 = 0;
  target_0200f144(scene + 0x7514, widget, 8, 4);
  target_02011960(scene + 0x7514, 0, target_021a2c7c);
  target_0200ef78(scene + 0xadfc, scene + 0x913c + target_021a2cc4 * 368);
  u8 *anim = scene + 0x9088;
  *(short *)(anim + 20) = 0;
  *(short *)(anim + 22) = 0;
  target_0200d814(anim);
  target_0200d75c(anim, 0, -1, 256, 0, 4);
  target_0200d75c(anim, 8, -1, 0, 0, 0);
  MemberCallbackRecord callback = target_021ef7c0[17];
  callback.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 0x90c0) = callback;
  target_021e832c(scene, 0);
  target_021e8550(scene);
}
