/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplySceneLayerStep_021ed69c ov023_021ed69c_usa_ApplySceneLayerStep
#define LoadPaletteFromBuffer target_02007b0c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
/* NAMES END */
#include "src/guided_codegen/usa/ov023_scene_layers.h"
extern "C" void ApplySceneLayerStep_021ed69c(u8 *scene, int frame,
                                                       Step *steps, int count) {
  for (int i = 0; i < count; i++) {
    Step *step = steps + i;
    if (frame <= step->end) {
      {
        int image = step->primary;
        if (image < 0) {
          target_020c94f4.primary &= ~2;
          *(int *)(scene + 0x4500c) = -1;
        } else if (*(int *)(scene + 0x4500c) != image) {
          LoadPaletteFromBuffer(target_021a0a6c + 12 * GetSpriteShapeSizeIndex(20),
                          target_021efb2c[target_021eec6c[image].tiles], 96);
          LoadSceneBackgroundCharData(21, target_021eff90[target_021eec6c[image].image], 0,
                          1);
          LoadTileResourceAt(target_021a0ae4, 0, scene + 0x428f4 + image * 20);
          target_020c94f4.primary |= 2;
          *(int *)(scene + 0x4500c) = image;
        }
      }
      target_020c94f4.secondary &= ~2;
      return;
    }
  }
}
