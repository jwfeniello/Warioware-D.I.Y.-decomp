/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetOrbulonSubBg2 ov024_021ef2e0_usa_UpdateLowerBackgroundLayer
#define gScreens target_020c94f4
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
/* NAMES END */
#include "wwdiy/orbulon_stage.h"

// Shows a picture (enum OrbulonSubScreen) on sub BG2, the sky or speed lines
// in the colours of this level; a negative number hides the layer. Does
// nothing when the picture is already there.
extern "C" void SetOrbulonSubBg2(OrbulonStage *stage, int picture) {
  if (!picture)
    picture += stage->sky;
  if (picture >= ORBULON_SUB_SPEED && picture <= ORBULON_SUB_SPEED + 4)
    picture += ORBULON_SPEED_STEPS * stage->sky;
  if (stage->shownSubBg2 != ORBULON_NO_PICTURE && stage->shownSubBg2 == picture)
    return;
  if (picture < 0) {
    gScreens[SCREEN_SUB].layers &= ~SCREEN_LAYER_BG2;
    stage->shownSubBg2 = ORBULON_NO_PICTURE;
    return;
  }
  gScreens[SCREEN_SUB].layers |= SCREEN_LAYER_BG2;
  LoadSceneBackgroundCharData(TARGET_SUB_BG2, gOrbulonCharacters[gOrbulonSubCharacters[picture]],
                              0, 1);
  LoadTileResourceAt(&gSubBg2, 0, &stage->subScreens[picture]);
  stage->shownSubBg2 = picture;
}
