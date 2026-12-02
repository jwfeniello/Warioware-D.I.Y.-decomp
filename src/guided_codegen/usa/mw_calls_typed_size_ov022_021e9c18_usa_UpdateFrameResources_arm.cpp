#include "src/guided_codegen/usa/ov022_animation_step.h"

extern "C" {
extern AnimationStep target_021eb724[];
}
extern "C" void ov022_021e9c18_usa_UpdateFrameResources(u8 *scene, int time) {
  int frame = time >> 12;
  int layer, image;
  for (int i = 0; i < 10; ++i) {
    if (frame <= target_021eb724[i].end) {
      layer = target_021eb724[i].layer;
      image = target_021eb724[i].frame;
      break;
    }
  }
  target_021eb180(scene, layer);
  target_021eb1f8(scene, image, 1, 0);
}
