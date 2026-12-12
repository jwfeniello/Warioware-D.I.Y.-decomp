/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplySceneLayerStep_021edde4 ov023_021edde4_usa_ApplySceneLayerStep
#define LoadPaletteFromBuffer target_02007b0c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
/* NAMES END */
#include "src/guided_codegen/usa/ov023_scene_layers.h"
extern "C" void ApplySceneLayerStep_021edde4(u8 *scene, int frame,
                                                       Step *steps, int count) {
  for (int i = 0; i < count; i++) {
    Step *step = steps + i;
    if (frame <= step->end) {
      {
        int image = step->primary;
        if (image < 0) {
          target_020c94f4.primary &= ~2;
          *(int *)(scene + 0x45004) = -1;
        } else if (*(int *)(scene + 0x45004) != image) {
          LoadPaletteFromBuffer(target_021a0a6c + 12 * GetSpriteShapeSizeIndex(20),
                          target_021efb2c[target_021eec6c[image].tiles], 192);
          LoadSceneBackgroundCharData(21, target_021eff90[target_021eec6c[image].image], 0,
                          1);
          LoadTileResourceAt(target_021a0ae4, 0, scene + 0x428f4 + image * 20);
          target_020c94f4.primary |= 2;
          *(int *)(scene + 0x45004) = image;
        }
      }
      {
        int image = step->secondary;
        if (image < 0) {
          target_020c94f4.secondary &= ~2;
          *(int *)(scene + 0x45008) = -1;
        } else if (*(int *)(scene + 0x45008) != image) {
          LoadPaletteFromBuffer(target_021a0a6c + 12 * GetSpriteShapeSizeIndex(36),
                          target_021efb2c[target_021eea04[image].tiles], 192);
          LoadSceneBackgroundCharData(37, target_021eff90[target_021eea04[image].image], 0,
                          1);
          LoadTileResourceAt(target_021a0b34, 0, scene + 0x42d18 + image * 20);
          target_020c94f4.secondary |= 2;
          *(int *)(scene + 0x45008) = image;
        }
      }
      return;
    }
  }
}
