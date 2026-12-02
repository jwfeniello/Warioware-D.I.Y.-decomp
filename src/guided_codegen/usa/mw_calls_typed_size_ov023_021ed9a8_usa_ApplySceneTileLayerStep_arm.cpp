#include "src/guided_codegen/usa/ov023_scene_layers.h"
extern "C" {
extern u8 target_021f03f4[];
extern Pair target_021ee7a4[], target_021ee438[];
extern int target_021eee3c[];
void target_0200136c(u8 *), target_02007a58(u8 *, int, int),
    target_01ff87cc(u8 *, int, int);
}

extern "C" void ov023_021ed9a8_usa_ApplySceneTileLayerStep(u8 *scene, int frame,
                                                           Step *steps,
                                                           int count) {
  target_0200136c(target_021f03f4);
  for (int i = 0; i < count; i++) {
    Step *step = steps + i;
    if (frame <= step->end) {
      {
        int image = step->primary;
        if (image < 0) {
          target_020c94f4.primary &= ~2;
          *(int *)(scene + 0x4500c) = -1;
        } else if (*(int *)(scene + 0x4500c) != image) {
          target_02007a58(target_021a0a6c + 12 * target_02007eb0(20),
                          target_021eee3c[target_021ee7a4[image].tiles], 192);
          target_01ff87cc(scene + 0x4232c + 40 * target_021ee7a4[image].image,
                          21, 0);
          target_02008fac(target_021a0ae4, 0, scene + 0x42fd4 + image * 20);
          target_020c94f4.primary |= 2;
          *(int *)(scene + 0x4500c) = image;
        }
      }
      {
        int image = step->secondary;
        if (image < 0) {
          target_020c94f4.secondary &= ~2;
          *(int *)(scene + 0x45010) = -1;
        } else if (*(int *)(scene + 0x45010) != image) {
          target_02007a58(target_021a0a6c + 12 * target_02007eb0(36),
                          target_021eee3c[target_021ee438[image].tiles], 192);
          target_01ff87cc(scene + 0x4232c + 40 * target_021ee438[image].image,
                          37, 0);
          target_02008fac(target_021a0b34, 0, scene + 0x4318c + image * 20);
          target_020c94f4.secondary |= 2;
          *(int *)(scene + 0x45010) = image;
        }
      }
      return;
    }
  }
}
