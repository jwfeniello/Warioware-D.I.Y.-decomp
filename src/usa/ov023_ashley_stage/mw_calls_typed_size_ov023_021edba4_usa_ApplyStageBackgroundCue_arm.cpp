/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowAshleyDemoStep ov023_021edba4_usa_ApplyStageBackgroundCue
#define gScreens target_020c94f4
#define QueueCanvasToVram target_01ff87cc
#define CopyTilemapRectangle target_0200906c
#define LoadPaletteFile target_02007a58
#define LoadTileResourceAt target_02008fac
#define SetRomDirectory target_0200136c
/* NAMES END */
#include "wwdiy/ashley_stage.h"

// The second words of the picture tables: the code loads their addresses
// directly, so they are symbols of their own.
#define gAshleyMainDemoCharacters target_021ee7a8
#define gAshleySubDemoCharacters target_021ee43c
extern "C" {
extern int gAshleyMainDemoCharacters[][2], gAshleySubDemoCharacters[][2];
void QueueCanvasToVram(CanvasSurface *, int target, int),
    CopyTilemapRectangle(BgLayer *, int x, int y, int width, int height, BgLayer *source,
                         int sourceX, int sourceY);
}

// The scenery of the intro, on BG2 of both screens: shows the step of
// `steps` that `ticks` falls in, from the files SetUp loaded.
extern "C" void ShowAshleyDemoStep(AshleyStage *stage, int ticks, AshleyStep *steps,
                                        int count) {
  SetRomDirectory(gAshleyFolder);
  for (int i = 0; i < count; i++) {
    AshleyStep *step = steps + i;
    if (ticks > step->end)
      continue;
    int main = step->main;
    if (main < 0) {
      gScreens[SCREEN_MAIN].layers &= ~SCREEN_LAYER_BG2;
      stage->shownMainBg2 = ASHLEY_NO_PICTURE;
    } else if (stage->shownMainBg2 != main) {
      LoadPaletteFile(STAGE_PALETTE(TARGET_MAIN_BG),
                               gAshleyDemoPaletteFiles[gAshleyMainDemoPictures[main].palette], 0);
      QueueCanvasToVram(&stage->demoImages[gAshleyMainDemoCharacters[main][0]], TARGET_MAIN_BG2, 0);
      if (main == ASHLEY_MAIN_DEMO_MANSION)  // 64 tiles wide
        CopyTilemapRectangle(&gMainBg2, 0, 0, 64, 24, &stage->mainDemoScreens[main], 0, 0);
      else
        LoadTileResourceAt(&gMainBg2, 0, &stage->mainDemoScreens[main]);
      gScreens[SCREEN_MAIN].layers |= SCREEN_LAYER_BG2;
      stage->shownMainBg2 = main;
    }
    int sub = step->sub;
    if (sub < 0) {
      gScreens[SCREEN_SUB].layers &= ~SCREEN_LAYER_BG2;
      stage->shownSubBg2 = ASHLEY_NO_PICTURE;
    } else if (stage->shownSubBg2 != sub) {
      LoadPaletteFile(STAGE_PALETTE(TARGET_SUB_BG),
                               gAshleyDemoPaletteFiles[gAshleySubDemoPictures[sub].palette], 0);
      QueueCanvasToVram(&stage->demoImages[gAshleySubDemoCharacters[sub][0]], TARGET_SUB_BG2, 0);
      LoadTileResourceAt(&gSubBg2, 0, &stage->subDemoScreens[sub]);
      gScreens[SCREEN_SUB].layers |= SCREEN_LAYER_BG2;
      stage->shownSubBg2 = sub;
    }
    break;
  }
}
