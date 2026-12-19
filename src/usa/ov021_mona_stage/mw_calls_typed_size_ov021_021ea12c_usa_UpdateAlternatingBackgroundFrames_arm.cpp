/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_UpdateWonOutro ov021_021ea12c_usa_UpdateAlternatingBackgroundFrames
#define LoadTileResourceAt target_02008fac
#define LoadPaletteFromMemory target_02007bac
#define LoadSceneBackgroundCharData target_02008a28
#define gSubBg1 target_021a0b34
#define gScreens target_020c94f4
#define gMainBg1 target_021a0ae4
#define gBgLayers target_021a0ad0
#define GetPaletteIndexForTarget target_02007eb0
/* NAMES END */
#include "wwdiy/mona_stage.h"

extern "C" {
extern int gMonaWonBottomPalettes[], gMonaWonTopChars[], gMonaWonTopPalettes[], gMonaWonBottomChars[];
int GetPaletteIndexForTarget(int);
void LoadPaletteFromMemory(PaletteBuffer *, int, int, int, int),
    LoadSceneBackgroundCharData(int, int, int, int),
    LoadTileResourceAt(BgLayer *, int, Tilemap *);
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
  LoadSceneBackgroundCharData(STAGE_BOTTOM_BG | 2, gMonaWonBottomChars[picture], 0, 1);
  LoadTileResourceAt(&gMainBg2, 0, &stage->wonBottom[picture]);
  LoadSceneBackgroundCharData(STAGE_TOP_BG | 2, gMonaWonTopChars[picture], 0, 1);
  LoadTileResourceAt(&gSubBg2, 0, &stage->wonTop[picture]);
  if (tick > 100) {
    gScreens[SCREEN_MAIN].layers |= STAGE_LAYER_BG1;
    if (tick > 103) {
      LoadTileResourceAt(&gMainBg1, 0, &stage->lightBottom[1]);
    } else {
      LoadTileResourceAt(&gMainBg1, 0, &stage->lightBottom[0]);
    }
    gBgLayers[1].visible = 1;
  }
  if (tick <= 92) {
    return;
  }
  gScreens[SCREEN_SUB].layers |= STAGE_LAYER_BG1;
  if (tick > 98) {
    LoadTileResourceAt(&gSubBg1, 0, &stage->lightTop[2]);
  } else if (tick > 95) {
    LoadTileResourceAt(&gSubBg1, 0, &stage->lightTop[1]);
  } else {
    LoadTileResourceAt(&gSubBg1, 0, &stage->lightTop[0]);
  }
  gBgLayers[5].visible = 1;
}
