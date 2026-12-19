/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetOrbulonMainBg1 ov024_021ef100_usa_SelectPrimaryResource
#define gScreens target_020c94f4
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
#define gMainBg1 target_021a0ae4
/* NAMES END */
#include "wwdiy/orbulon_stage.h"

// Shows a picture (enum OrbulonMainScreen) on main BG1, the smoke in front
// of the sky; a negative number hides the layer.
extern "C" void SetOrbulonMainBg1(OrbulonStage *stage, int picture) {
  if (picture < 0) {
    gScreens[SCREEN_MAIN].layers &= ~SCREEN_LAYER_BG1;
    return;
  }
  gScreens[SCREEN_MAIN].layers |= SCREEN_LAYER_BG1;
  LoadSceneBackgroundCharData(TARGET_MAIN_BG1, gOrbulonCharacters[gOrbulonMainCharacters[picture]],
                              0, 1);
  LoadTileResourceAt(&gMainBg1, 0, &stage->mainScreens[picture]);
}
