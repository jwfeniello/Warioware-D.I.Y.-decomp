#include "src/guided_codegen/usa/ov022_animation_step.h"

extern "C" {
extern AnimationStep target_021eb88c[];
extern AnimationStep target_021eb91c[];
void target_021eb0ec(u8 *, int);
}
extern "C" void ov022_021e9ae4_usa_UpdateFrameResources(u8 *scene, int time) {
  int frame = time >> 12;
  if (frame > 15) {
    int score = *(int *)(scene + 0x411f8);
    if (score > 999)
      score = 999;
    target_021eb0ec(scene, score);
  }
  int layer, image;
  if (scene[0x43fe4]) {
    for (int i = 0; i < 12; ++i) {
      if (frame <= target_021eb88c[i].end) {
        layer = target_021eb88c[i].layer;
        image = target_021eb88c[i].frame;
        break;
      }
    }
  } else {
    for (int i = 0; i < 12; ++i) {
      if (frame <= target_021eb91c[i].end) {
        layer = target_021eb91c[i].layer;
        image = target_021eb91c[i].frame;
        break;
      }
    }
  }
  target_021eb180(scene, layer);
  target_021eb1f8(scene, image, 1, 0);
}
