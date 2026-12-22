#include "wwdiy/mona_stage.h"
#include "wwdiy/decls/main_system.h"

extern "C" {
extern int gMonaWonBottomPalettes[], gMonaWonTopChars[], gMonaWonTopPalettes[], gMonaWonBottomChars[];
void LoadPaletteFromMemory(PaletteBuffer *, int, int, int, int),
    LoadCharacterGraphicsMemory(int, int, int, int),
    CopyWholeTilemap(BgLayer *, int, Tilemap *);
}

/* Hook updateWonOutro: the tiki faces on the walls light up and laugh
 * (pictures 2 and 3 alternate), then go dark; at the end the light layer
 * comes back and the circle of light shrinks to its size in a round. */
extern "C" void MonaStage_UpdateWonOutro(MonaStage *stage, int time) {
  int tick;
  int picture;

  tick = STAGE_TICKS(time);
  if (tick < 15) {
    picture = 0;
  } else if (tick < 22) {
    picture = 1;
  } else if (tick < 29) {
    picture = 2;
  } else if (tick < 36) {
    picture = 3;
  } else if (tick < 44) {
    picture = 2;
  } else if (tick < 52) {
    picture = 3;
  } else if (tick < 60) {
    picture = 2;
  } else if (tick < 68) {
    picture = 3;
  } else if (tick < 75) {
    picture = 2;
  } else if (tick < 82) {
    picture = 1;
  } else {
    picture = 0;
  }
  LoadPaletteFromMemory(STAGE_PALETTE(STAGE_BOTTOM_BG), gMonaWonBottomPalettes[picture], 0, 0, STAGE_PALETTE_BYTES);
  LoadPaletteFromMemory(STAGE_PALETTE(STAGE_TOP_BG), gMonaWonTopPalettes[picture], 0, 0, STAGE_PALETTE_BYTES);
  LoadCharacterGraphicsMemory(STAGE_BOTTOM_BG | 2, gMonaWonBottomChars[picture], 0, 1);
  CopyWholeTilemap(&gMainBg2, 0, &stage->wonBottom[picture]);
  LoadCharacterGraphicsMemory(STAGE_TOP_BG | 2, gMonaWonTopChars[picture], 0, 1);
  CopyWholeTilemap(&gSubBg2, 0, &stage->wonTop[picture]);
  if (tick > 100) {
    gScreens[SCREEN_MAIN].layers |= STAGE_LAYER_BG1;
    if (tick > 103) {
      CopyWholeTilemap(&gMainBg1, 0, &stage->lightBottom[1]);
    } else {
      CopyWholeTilemap(&gMainBg1, 0, &stage->lightBottom[0]);
    }
    gBgLayers[1].visible = 1;
  }
  if (tick <= 92) {
    return;
  }
  gScreens[SCREEN_SUB].layers |= STAGE_LAYER_BG1;
  if (tick > 98) {
    CopyWholeTilemap(&gSubBg1, 0, &stage->lightTop[2]);
  } else if (tick > 95) {
    CopyWholeTilemap(&gSubBg1, 0, &stage->lightTop[1]);
  } else {
    CopyWholeTilemap(&gSubBg1, 0, &stage->lightTop[0]);
  }
  gBgLayers[5].visible = 1;
}
