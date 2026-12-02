#include "src/guided_codegen/usa/ov022_animation_step.h"

extern "C" {
extern AnimationStep target_021eb814[];
void target_0200ea20(u8 *, int);
}
extern "C" void ov022_021ea32c_usa_UpdateFrameResources(u8 *scene, int time) {
  int frame = time >> 12;
  if (frame > 20) {
    for (int j = 0; j < 4; ++j)
      target_0200ea20(scene + 0x43744 + j * 0x170, 1);
  }
  int layer, image;
  for (int i = 0; i < 10; ++i) {
    if (frame <= target_021eb814[i].end) {
      layer = target_021eb814[i].layer;
      image = target_021eb814[i].frame;
      break;
    }
  }
  target_021eb180(scene, layer);
  target_021eb1f8(scene, image, 1, 0);
  if (frame >= 90 && image != 89 && image != 90)
    target_0200ea20(scene + 0x43d04, 0);
}
