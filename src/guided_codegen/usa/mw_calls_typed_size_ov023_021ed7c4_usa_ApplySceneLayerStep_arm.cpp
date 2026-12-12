/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplySceneLayerStep_021ed7c4 ov023_021ed7c4_usa_ApplySceneLayerStep
#define gScreens target_020c94f4
#define LoadPaletteFromBuffer target_02007b0c
#define gPalettes target_021a0a6c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
/* NAMES END */
#include "src/guided_codegen/usa/ov023_scene_layers.h"
extern "C" void ApplySceneLayerStep_021ed7c4(u8 *scene, int frame,
                                                       Step *steps, int count) {
  for (int i = 0; i < count; i++) {
    Step *step = steps + i;
    if (frame <= step->end) {
      {
        int image = step->primary;
        if (image < 0) {
          gScreens.primary &= ~4;
          *(int *)(scene + 0x45004) = -1;
        } else if (*(int *)(scene + 0x45004) != image) {
          LoadPaletteFromBuffer(gPalettes + 12 * GetSpriteShapeSizeIndex(20),
                          target_021efb2c[target_021eec6c[image].tiles], 0);
          LoadSceneBackgroundCharData(22, target_021eff90[target_021eec6c[image].image], 0,
                          1);
          LoadTileResourceAt(target_021a0af8, 0, scene + 0x428f4 + image * 20);
          gScreens.primary |= 4;
          *(int *)(scene + 0x45004) = image;
        }
      }
      {
        int image = step->secondary;
        if (image < 0) {
          gScreens.secondary &= ~4;
          *(int *)(scene + 0x45008) = -1;
        } else if (*(int *)(scene + 0x45008) != image) {
          LoadPaletteFromBuffer(gPalettes + 12 * GetSpriteShapeSizeIndex(36),
                          target_021efb2c[target_021eea04[image].tiles], 0);
          LoadSceneBackgroundCharData(38, target_021eff90[target_021eea04[image].image], 0,
                          1);
          LoadTileResourceAt(target_021a0b48, 0, scene + 0x42d18 + image * 20);
          gScreens.secondary |= 4;
          *(int *)(scene + 0x45008) = image;
        }
      }
      return;
    }
  }
}
