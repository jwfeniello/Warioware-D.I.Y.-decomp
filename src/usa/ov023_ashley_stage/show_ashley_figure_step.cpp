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
          LoadCharacterGraphicsMemory(TARGET_MAIN_BG1,
                                      gAshleyCharacters[gAshleyMainPictures[picture].characters],
                                      0, 1);
          CopyWholeTilemap(&gMainBg1, 0, &stage->mainScreens[picture]);
          gScreens[SCREEN_MAIN].layers |= SCREEN_LAYER_BG1;
          stage->shownMainBg1 = picture;
        }
      }
      gScreens[SCREEN_SUB].layers &= ~SCREEN_LAYER_BG1;
      return;
    }
  }
}
