/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetOrbulonMainBg2 ov024_021ef200_usa_SetPrimarySceneVariant
#define gScreens target_020c94f4
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
/* NAMES END */
#include "wwdiy/orbulon_stage.h"

// Shows a picture (enum OrbulonMainScreen) on main BG2, the sky or speed
// lines in the colours of this level; a negative number hides the layer.
// Does nothing when the picture is already there.
extern "C" void SetOrbulonMainBg2(OrbulonStage *stage, int picture) {
  if (!picture)
    picture += stage->sky;
  if (picture >= ORBULON_MAIN_SPEED && picture <= ORBULON_MAIN_SPEED + 4)
    picture += ORBULON_SPEED_STEPS * stage->sky;
  if (stage->shownMainBg2 != ORBULON_NO_PICTURE && stage->shownMainBg2 == picture)
    return;
  if (picture < 0) {
    gScreens[SCREEN_MAIN].layers &= ~SCREEN_LAYER_BG2;
    stage->shownMainBg2 = ORBULON_NO_PICTURE;
    return;
  }
  gScreens[SCREEN_MAIN].layers |= SCREEN_LAYER_BG2;
  LoadSceneBackgroundCharData(TARGET_MAIN_BG2, gOrbulonCharacters[gOrbulonMainCharacters[picture]],
                              0, 1);
  LoadTileResourceAt(&gMainBg2, 0, &stage->mainScreens[picture]);
  stage->shownMainBg2 = picture;
}
