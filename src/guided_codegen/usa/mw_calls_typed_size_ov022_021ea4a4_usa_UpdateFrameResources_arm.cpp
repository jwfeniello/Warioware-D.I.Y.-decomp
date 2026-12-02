struct SceneSprite {
  unsigned char prefix[0xc8];
  unsigned char animation[0xa8];
};
#include "src/guided_codegen/usa/ov022_animation_step.h"
extern "C" {
extern AnimationStep target_021eb670[];
void target_0200aa6c(u8 *, int), target_0200ea20(u8 *, int);
}
extern "C" void ov022_021ea4a4_usa_UpdateFrameResources(u8 *scene, int time) {
  int frame = time >> 12;
  int layer, image;
  for (int i = 0; i < 6; ++i) {
    if (frame <= target_021eb670[i].end) {
      layer = target_021eb670[i].layer;
      image = target_021eb670[i].frame;
      break;
    }
  }
  target_021eb180(scene, layer);
  if (frame > 45) {
    target_0200aa6c(
        ((SceneSprite *)(scene + 0x43184))[*(int *)(scene + 0x411f4)].animation,
        12);
    target_021eb1f8(scene, image, 0, 1);
  } else if (frame > 15) {
    target_0200aa6c(
        ((SceneSprite *)(scene + 0x43184))[*(int *)(scene + 0x411f4)].animation,
        14);
    target_021eb1f8(scene, image, 0, 0);
  } else
    target_021eb1f8(scene, image, 0, 0);
}
