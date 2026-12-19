/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowAshleySceneryStep ov023_021ed7c4_usa_ApplySceneLayerStep
#define gScreens target_020c94f4
#define LoadPaletteFromBuffer target_02007b0c
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
/* NAMES END */
#include "wwdiy/ashley_stage.h"

// Shows the forest (or the television around it) on BG2 of both screens:
// finds the step of `steps` that `ticks` falls in and loads its pictures
// unless they are already there.
extern "C" void ShowAshleySceneryStep(AshleyStage *stage, int ticks, AshleyStep *steps,
                                             int count) {
  for (int i = 0; i < count; i++) {
    AshleyStep *step = steps + i;
    if (ticks <= step->end) {
      {
        int picture = step->main;
        if (picture < 0) {
          gScreens[SCREEN_MAIN].layers &= ~SCREEN_LAYER_BG2;
          stage->shownMainBg2 = ASHLEY_NO_PICTURE;
        } else if (stage->shownMainBg2 != picture) {
          LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_MAIN_BG),
                                gAshleyPalettes[gAshleyMainPictures[picture].palette], 0);
          LoadSceneBackgroundCharData(TARGET_MAIN_BG2,
                                      gAshleyCharacters[gAshleyMainPictures[picture].characters],
                                      0, 1);
          LoadTileResourceAt(&gMainBg2, 0, &stage->mainScreens[picture]);
          gScreens[SCREEN_MAIN].layers |= SCREEN_LAYER_BG2;
          stage->shownMainBg2 = picture;
        }
      }
      {
        int picture = step->sub;
        if (picture < 0) {
          gScreens[SCREEN_SUB].layers &= ~SCREEN_LAYER_BG2;
          stage->shownSubBg2 = ASHLEY_NO_PICTURE;
        } else if (stage->shownSubBg2 != picture) {
          LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_SUB_BG),
                                gAshleyPalettes[gAshleySubPictures[picture].palette], 0);
          LoadSceneBackgroundCharData(TARGET_SUB_BG2,
                                      gAshleyCharacters[gAshleySubPictures[picture].characters],
                                      0, 1);
          LoadTileResourceAt(&gSubBg2, 0, &stage->subScreens[picture]);
          gScreens[SCREEN_SUB].layers |= SCREEN_LAYER_BG2;
          stage->shownSubBg2 = picture;
        }
      }
      return;
    }
  }
}
