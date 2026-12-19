/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_ShowCorridor ov021_021ece94_usa_ConfigureSceneBackgroundBanks
#define LoadPaletteFromMemory target_02007bac
#define LoadTileResourceAt target_02008fac
#define LoadSceneBackgroundCharData target_02008a28
#define gScreens target_020c94f4
#define gBgLayers target_021a0ad0
#define GetPaletteIndexForTarget target_02007eb0
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
/* NAMES END */
#include "wwdiy/mona_stage.h"

extern "C" {
extern MonaStageTables gMonaTables;
extern u8 gMonaLightPalette[], gMonaLightChars[];
int GetPaletteIndexForTarget(int);
void LoadPaletteFromMemory(PaletteBuffer *, void *, int, int, int),
    LoadSceneBackgroundCharData(int, void *, int, int),
    LoadTileResourceAt(BgLayer *, int, Tilemap *);
}

/* Changes the view into the temple: the first picture of the corridor on
 * BG2 of both screens, and over it on BG1 the light layer, blended, with
 * no light yet. */
extern "C" void MonaStage_ShowCorridor(MonaStage *stage) {
  gStageDisplay.main.blend[STAGE_BLEND_TOP_LAYERS] = STAGE_LAYER_BG1;
  gStageDisplay.main.blend[STAGE_BLEND_BOTTOM_LAYERS] = STAGE_LAYER_BG2;
  gStageDisplay.main.blend[STAGE_BLEND_TOP_WEIGHT] = MONA_DARKNESS_MIN;
  gStageDisplay.main.blend[STAGE_BLEND_BOTTOM_WEIGHT] = 16 - MONA_DARKNESS_MIN;
  gStageDisplay.main.blendMode = DISPLAY_BLEND_ALPHA;
  gStageDisplay.sub.blend[STAGE_BLEND_TOP_LAYERS] = STAGE_LAYER_BG1;
  gStageDisplay.sub.blend[STAGE_BLEND_BOTTOM_LAYERS] = STAGE_LAYER_BG2;
  gStageDisplay.sub.blend[STAGE_BLEND_TOP_WEIGHT] = MONA_DARKNESS_MIN;
  gStageDisplay.sub.blend[STAGE_BLEND_BOTTOM_WEIGHT] = 16 - MONA_DARKNESS_MIN;
  gStageDisplay.sub.blendMode = DISPLAY_BLEND_ALPHA;
  gStageDisplay.main.priority[1] = 0;
  gStageDisplay.sub.priority[1] = 0;
  gStageDisplay.main.bg01[1].charBase = 7;
  gStageDisplay.sub.bg01[1].charBase = 7;
  gScreens[SCREEN_MAIN].layers |= STAGE_LAYER_BG1;
  gScreens[SCREEN_SUB].layers |= STAGE_LAYER_BG1;
  LoadPaletteFromMemory(STAGE_PALETTE(STAGE_BOTTOM_BG), gMonaLightPalette, MONA_LIGHT_PALETTE_OFFSET, 0, MONA_LIGHT_PALETTE_BYTES);
  LoadPaletteFromMemory(STAGE_PALETTE(STAGE_TOP_BG), gMonaLightPalette, MONA_LIGHT_PALETTE_OFFSET, 0, MONA_LIGHT_PALETTE_BYTES);
  LoadSceneBackgroundCharData(STAGE_BOTH_BG | 1, gMonaLightChars, 0, 1);
  LoadTileResourceAt(&gMainBg1, 0, &stage->lightBottom[5]);
  gBgLayers[1].visible = 1;
  LoadTileResourceAt(&gSubBg1, 0, &stage->lightTop[2]);
  gBgLayers[5].visible = 1;
  LoadPaletteFromMemory(STAGE_PALETTE(STAGE_BOTTOM_BG), (void *)gMonaTables.walkBottomPalettes[0], 0, 0, STAGE_PALETTE_BYTES);
  LoadPaletteFromMemory(STAGE_PALETTE(STAGE_TOP_BG), (void *)gMonaTables.walkTopPalettes[0], 0, 0, STAGE_PALETTE_BYTES);
  LoadSceneBackgroundCharData(STAGE_BOTTOM_BG | 2, (void *)gMonaTables.walkBottomChars[0], 0, 1);
  LoadTileResourceAt(&gMainBg2, 0, &stage->walkBottom[0]);
  LoadSceneBackgroundCharData(STAGE_TOP_BG | 2, (void *)gMonaTables.walkTopChars[0], 0, 1);
  LoadTileResourceAt(&gSubBg2, 0, &stage->walkTop[0]);
}
