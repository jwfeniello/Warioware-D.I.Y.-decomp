/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetOrbulonSubBg1 ov024_021ef180_usa_SelectLowerBackgroundLayer
#define gScreens target_020c94f4
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
#define gSubBg1 target_021a0b34
/* NAMES END */
#include "wwdiy/orbulon_stage.h"

// Shows a picture (enum OrbulonSubScreen) on sub BG1, the smoke in front of
// the sky; a negative number hides the layer.
extern "C" void SetOrbulonSubBg1(OrbulonStage *stage, int picture) {
  if (picture < 0) {
    gScreens[SCREEN_SUB].layers &= ~SCREEN_LAYER_BG1;
    return;
  }
  gScreens[SCREEN_SUB].layers |= SCREEN_LAYER_BG1;
  LoadSceneBackgroundCharData(TARGET_SUB_BG1, gOrbulonCharacters[gOrbulonSubCharacters[picture]],
                              0, 1);
  LoadTileResourceAt(&gSubBg1, 0, &stage->subScreens[picture]);
}
