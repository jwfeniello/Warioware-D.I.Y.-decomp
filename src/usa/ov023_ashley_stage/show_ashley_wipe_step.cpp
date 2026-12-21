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
          LoadCharacterGraphicsMemory(TARGET_MAIN_BG1,
                                      gAshleyCharacters[gAshleyMainPictures[picture].characters],
                                      0, 1);
          CopyWholeTilemap(&gMainBg1, 0, &stage->mainScreens[picture]);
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
          LoadCharacterGraphicsMemory(TARGET_SUB_BG1,
                                      gAshleyCharacters[gAshleySubPictures[picture].characters],
                                      0, 1);
          CopyWholeTilemap(&gSubBg1, 0, &stage->subScreens[picture]);
          gScreens[SCREEN_SUB].layers |= SCREEN_LAYER_BG1;
          stage->shownSubBg2 = picture;
        }
      }
      return;
    }
  }
}
