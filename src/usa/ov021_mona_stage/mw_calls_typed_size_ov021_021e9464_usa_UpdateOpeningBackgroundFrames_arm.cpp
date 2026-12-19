/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_UpdateRoundStart ov021_021e9464_usa_UpdateOpeningBackgroundFrames
#define LoadTileResourceAt target_02008fac
#define _s32_div_f target_020b3f68
#define LoadPaletteFromMemory target_02007bac
#define LoadSceneBackgroundCharData target_02008a28
#define SetControlVisibility target_0200ea20
#define gBgLayers target_021a0ad0
#define GetPaletteIndexForTarget target_02007eb0
#define gScreens target_020c94f4
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
/* NAMES END */
#include "wwdiy/mona_stage.h"

extern "C" {
extern int gMonaWalkBottomPalettes[], gMonaWalkBottomChars[], gMonaWalkTopChars[], gMonaWalkTopPalettes[];
int GetPaletteIndexForTarget(int), _s32_div_f(int, int);
void LoadPaletteFromMemory(PaletteBuffer *, int, int, int, int),
    LoadSceneBackgroundCharData(int, int, int, int),
    LoadTileResourceAt(BgLayer *, int, Tilemap *), SetControlVisibility(StageSprite *, int);
}

/* Hook updateRoundStart: in the first 30 ticks the explorers walk a piece
 * down the corridor (6 pictures of 5 ticks), their light swaying, until
 * the sign on the ceiling is near; then it shows the score. From tick 113
 * on the light layer goes, for the microgame. */
extern "C" void MonaStage_UpdateRoundStart(MonaStage *stage, int time) {
  int tick;
  int lightTop;
  int i;
  int picture;

  tick = STAGE_TICKS(time);
  if (tick >= 30) {
    picture = 5;
  } else {
    picture = _s32_div_f(tick, 5);
  }
  if (picture == 5) {
    i = 0;
    do {
      SetControlVisibility(&stage->scoreDigits[i], 1);
      i += 1;
    } while (i < MONA_SCORE_DIGITS);
  }
  LoadPaletteFromMemory(STAGE_PALETTE(STAGE_BOTTOM_BG), gMonaWalkBottomPalettes[picture], 0, 0, STAGE_PALETTE_BYTES);
  LoadPaletteFromMemory(STAGE_PALETTE(STAGE_TOP_BG), gMonaWalkTopPalettes[picture], 0, 0, STAGE_PALETTE_BYTES);
  LoadSceneBackgroundCharData(STAGE_BOTTOM_BG | 2, gMonaWalkBottomChars[picture], 0, 1);
  LoadTileResourceAt(&gMainBg2, 0, &stage->walkBottom[picture]);
  LoadSceneBackgroundCharData(STAGE_TOP_BG | 2, gMonaWalkTopChars[picture], 0, 1);
  LoadTileResourceAt(&gSubBg2, 0, &stage->walkTop[picture]);
  if (tick < 30) {
    picture = _s32_div_f(tick, 5);
  } else if (tick >= 113) {
    gScreens[SCREEN_MAIN].layers &= ~STAGE_LAYER_BG1;
  } else {
    picture = 0;
  }
  LoadTileResourceAt(&gMainBg1, 0, &stage->swayLight[picture]);
  lightTop = 1;
  gBgLayers[1].visible = 1;
  if (tick < 113) {
    lightTop = 2;
  } else if (tick >= 116) {
    lightTop = 0;
  }
  LoadTileResourceAt(&gSubBg1, 0, &stage->lightTop[lightTop]);
  gBgLayers[5].visible = 1;
}
