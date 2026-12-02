#include "src/guided_codegen/usa/ov022_animation_step.h"
extern "C" {
extern AnimationStep target_021eb6b8[];
void target_0200aa6c(u8 *, int), target_0200ea20(u8 *, int);
}
extern "C" int ov022_021eaf94_usa_UpdateFrameResources(u8 *scene, int time) {
  int frame = time >> 12;
  int layer = 0, image = 0;
  for (int i = 0; i < 9; ++i) {
    if (frame <= target_021eb6b8[i].end) {
      layer = target_021eb6b8[i].layer;
      image = target_021eb6b8[i].frame;
      break;
    }
  }
  target_021eb180(scene, layer);
  if (frame <= 120) {
    target_021eb1f8(scene, image, 0, 1);
    if (frame > 0) {
      target_0200aa6c(scene + 0x4369c, 14);
      target_0200ea20(scene + 0x435d4, 1);
    }
    if (frame > 30) {
      target_0200aa6c(scene + 0x4352c, 14);
      target_0200ea20(scene + 0x43464, 1);
    }
    if (frame > 60) {
      target_0200aa6c(scene + 0x433bc, 14);
      target_0200ea20(scene + 0x432f4, 1);
    }
    if (frame > 90) {
      target_0200aa6c(scene + 0x4324c, 14);
      target_0200ea20(scene + 0x43184, 1);
    }
  } else
    target_021eb1f8(scene, image, 1, 1);
  return frame >= 240;
}
