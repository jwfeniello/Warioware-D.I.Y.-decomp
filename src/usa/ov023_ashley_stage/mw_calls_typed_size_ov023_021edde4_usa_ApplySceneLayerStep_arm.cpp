/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowAshleyWipeStep ov023_021edde4_usa_ApplySceneLayerStep
#define gScreens target_020c94f4
#define LoadPaletteFromBuffer target_02007b0c
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
/* NAMES END */
#include "wwdiy/ashley_stage.h"

// The wipe at the start of a session, on BG1 of both screens
// (gAshleySessionWipe). It remembers its pictures in the fields of BG2,
// which the caller's ShowAshleyDemoStep also uses.
extern "C" void ShowAshleyWipeStep(AshleyStage *stage, int ticks, AshleyStep *steps,
                                             int count) {
  for (int i = 0; i < count; i++) {
    AshleyStep *step = steps + i;
    if (ticks <= step->end) {
      {
        int picture = step->main;
        if (picture < 0) {
          gScreens[SCREEN_MAIN].layers &= ~SCREEN_LAYER_BG1;
          stage->shownMainBg2 = ASHLEY_NO_PICTURE;
        } else if (stage->shownMainBg2 != picture) {
          LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_MAIN_BG),
                                gAshleyPalettes[gAshleyMainPictures[picture].palette],
                                6 * PALETTE_ROW_BYTES);
          LoadSceneBackgroundCharData(TARGET_MAIN_BG1,
                                      gAshleyCharacters[gAshleyMainPictures[picture].characters],
                                      0, 1);
          LoadTileResourceAt(&gMainBg1, 0, &stage->mainScreens[picture]);
          gScreens[SCREEN_MAIN].layers |= SCREEN_LAYER_BG1;
          stage->shownMainBg2 = picture;
        }
      }
      {
        int picture = step->sub;
        if (picture < 0) {
          gScreens[SCREEN_SUB].layers &= ~SCREEN_LAYER_BG1;
          stage->shownSubBg2 = ASHLEY_NO_PICTURE;
        } else if (stage->shownSubBg2 != picture) {
          LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_SUB_BG),
                                gAshleyPalettes[gAshleySubPictures[picture].palette],
                                6 * PALETTE_ROW_BYTES);
          LoadSceneBackgroundCharData(TARGET_SUB_BG1,
                                      gAshleyCharacters[gAshleySubPictures[picture].characters],
                                      0, 1);
          LoadTileResourceAt(&gSubBg1, 0, &stage->subScreens[picture]);
          gScreens[SCREEN_SUB].layers |= SCREEN_LAYER_BG1;
          stage->shownSubBg2 = picture;
        }
      }
      return;
    }
  }
}
