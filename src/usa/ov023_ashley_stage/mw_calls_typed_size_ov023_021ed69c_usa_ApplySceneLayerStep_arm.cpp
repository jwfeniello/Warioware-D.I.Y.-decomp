/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowAshleyFigureStep ov023_021ed69c_usa_ApplySceneLayerStep
#define gScreens target_020c94f4
#define LoadPaletteFromBuffer target_02007b0c
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
#define gMainBg1 target_021a0ae4
/* NAMES END */
#include "wwdiy/ashley_stage.h"

// Shows Ashley on main BG1, over the scenery: finds the step of `steps`
// that `ticks` falls in and loads its picture unless it is already there.
// Her palette goes into rows 3 and up. Sub BG1 stays hidden.
extern "C" void ShowAshleyFigureStep(AshleyStage *stage, int ticks, AshleyStep *steps,
                                             int count) {
  for (int i = 0; i < count; i++) {
    AshleyStep *step = steps + i;
    if (ticks <= step->end) {
      {
        int picture = step->main;
        if (picture < 0) {
          gScreens[SCREEN_MAIN].layers &= ~SCREEN_LAYER_BG1;
          stage->shownMainBg1 = ASHLEY_NO_PICTURE;
        } else if (stage->shownMainBg1 != picture) {
          LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_MAIN_BG),
                                gAshleyPalettes[gAshleyMainPictures[picture].palette],
                                3 * PALETTE_ROW_BYTES);
          LoadSceneBackgroundCharData(TARGET_MAIN_BG1,
                                      gAshleyCharacters[gAshleyMainPictures[picture].characters],
                                      0, 1);
          LoadTileResourceAt(&gMainBg1, 0, &stage->mainScreens[picture]);
          gScreens[SCREEN_MAIN].layers |= SCREEN_LAYER_BG1;
          stage->shownMainBg1 = picture;
        }
      }
      gScreens[SCREEN_SUB].layers &= ~SCREEN_LAYER_BG1;
      return;
    }
  }
}
