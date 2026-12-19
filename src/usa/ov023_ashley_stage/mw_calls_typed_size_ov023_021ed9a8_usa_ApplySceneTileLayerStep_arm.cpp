/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowAshleyFilmNoiseStep ov023_021ed9a8_usa_ApplySceneTileLayerStep
#define gScreens target_020c94f4
#define QueueCanvasToVram target_01ff87cc
#define LoadPaletteFile target_02007a58
#define LoadTileResourceAt target_02008fac
#define SetRomDirectory target_0200136c
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
/* NAMES END */
#include "wwdiy/ashley_stage.h"

extern "C" void QueueCanvasToVram(CanvasSurface *, int target, int);

// The film scratches of the intro, on BG1 of both screens: shows the step
// of `steps` that `ticks` falls in. Unlike the pictures of the session
// these come from files, whose characters SetUp loaded into demoImages.
extern "C" void ShowAshleyFilmNoiseStep(AshleyStage *stage, int ticks, AshleyStep *steps,
                                        int count) {
  SetRomDirectory(gAshleyFolder);
  for (int i = 0; i < count; i++) {
    AshleyStep *step = steps + i;
    if (ticks <= step->end) {
      {
        int picture = step->main;
        if (picture < 0) {
          gScreens[SCREEN_MAIN].layers &= ~SCREEN_LAYER_BG1;
          stage->shownMainBg1 = ASHLEY_NO_PICTURE;
        } else if (stage->shownMainBg1 != picture) {
          LoadPaletteFile(STAGE_PALETTE(TARGET_MAIN_BG),
                                   gAshleyDemoPaletteFiles[gAshleyMainDemoPictures[picture].palette],
                                   6 * PALETTE_ROW_BYTES);
          QueueCanvasToVram(&stage->demoImages[gAshleyMainDemoPictures[picture].characters],
                            TARGET_MAIN_BG1, 0);
          LoadTileResourceAt(&gMainBg1, 0, &stage->mainDemoScreens[picture]);
          gScreens[SCREEN_MAIN].layers |= SCREEN_LAYER_BG1;
          stage->shownMainBg1 = picture;
        }
      }
      {
        int picture = step->sub;
        if (picture < 0) {
          gScreens[SCREEN_SUB].layers &= ~SCREEN_LAYER_BG1;
          stage->shownSubBg1 = ASHLEY_NO_PICTURE;
        } else if (stage->shownSubBg1 != picture) {
          LoadPaletteFile(STAGE_PALETTE(TARGET_SUB_BG),
                                   gAshleyDemoPaletteFiles[gAshleySubDemoPictures[picture].palette],
                                   6 * PALETTE_ROW_BYTES);
          QueueCanvasToVram(&stage->demoImages[gAshleySubDemoPictures[picture].characters],
                            TARGET_SUB_BG1, 0);
          LoadTileResourceAt(&gSubBg1, 0, &stage->subDemoScreens[picture]);
          gScreens[SCREEN_SUB].layers |= SCREEN_LAYER_BG1;
          stage->shownSubBg1 = picture;
        }
      }
      return;
    }
  }
}
