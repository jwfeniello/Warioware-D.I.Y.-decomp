/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplySceneTileLayerStep ov023_021ed9a8_usa_ApplySceneTileLayerStep
#define gScreens target_020c94f4
#define LoadSceneResourceDefault target_02007a58
#define QueueCanvasToVram target_01ff87cc
#define LoadTwoResources target_0200136c
#define gPalettes target_021a0a6c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadTileResourceAt target_02008fac
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
/* NAMES END */
#include "src/guided_codegen/usa/ov023_scene_layers.h"
extern "C" {
extern u8 target_021f03f4[];
extern Pair target_021ee7a4[], target_021ee438[];
extern int target_021eee3c[];
void LoadTwoResources(u8 *), LoadSceneResourceDefault(u8 *, int, int),
    QueueCanvasToVram(u8 *, int, int);
}

extern "C" void ApplySceneTileLayerStep(u8 *scene, int frame,
                                                           Step *steps,
                                                           int count) {
  LoadTwoResources(target_021f03f4);
  for (int i = 0; i < count; i++) {
    Step *step = steps + i;
    if (frame <= step->end) {
      {
        int image = step->primary;
        if (image < 0) {
          gScreens.primary &= ~2;
          *(int *)(scene + 0x4500c) = -1;
        } else if (*(int *)(scene + 0x4500c) != image) {
          LoadSceneResourceDefault(gPalettes + 12 * GetSpriteShapeSizeIndex(20),
                          target_021eee3c[target_021ee7a4[image].tiles], 192);
          QueueCanvasToVram(scene + 0x4232c + 40 * target_021ee7a4[image].image,
                          21, 0);
          LoadTileResourceAt(gMainBg1, 0, scene + 0x42fd4 + image * 20);
          gScreens.primary |= 2;
          *(int *)(scene + 0x4500c) = image;
        }
      }
      {
        int image = step->secondary;
        if (image < 0) {
          gScreens.secondary &= ~2;
          *(int *)(scene + 0x45010) = -1;
        } else if (*(int *)(scene + 0x45010) != image) {
          LoadSceneResourceDefault(gPalettes + 12 * GetSpriteShapeSizeIndex(36),
                          target_021eee3c[target_021ee438[image].tiles], 192);
          QueueCanvasToVram(scene + 0x4232c + 40 * target_021ee438[image].image,
                          37, 0);
          LoadTileResourceAt(gSubBg1, 0, scene + 0x4318c + image * 20);
          gScreens.secondary |= 2;
          *(int *)(scene + 0x45010) = image;
        }
      }
      return;
    }
  }
}
