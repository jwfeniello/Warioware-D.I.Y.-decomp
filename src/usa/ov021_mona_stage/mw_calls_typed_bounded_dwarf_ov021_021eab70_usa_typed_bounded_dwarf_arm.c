/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_OnLevelUp ov021_021eab70_usa_typed_bounded_dwarf
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
#define LoadPaletteFromMemory target_02007bac
#define PlaySoundIfEnabled target_02005b84
#define SetControlVisibility target_0200ea20
#define GetPaletteIndexForTarget target_02007eb0
/* NAMES END */
#include "wwdiy/mona_stage.h"

extern int GetPaletteIndexForTarget();
extern int LoadSceneBackgroundCharData();
extern int LoadTileResourceAt();
extern MonaStageTables gMonaTables;
extern unsigned int LoadPaletteFromMemory();
extern void PlaySoundIfEnabled();
extern void SetControlVisibility();

/* Hook onLevelUp: starts the level-up screen in the plain corridor, with
 * the logo outside the bottom screen on the right. */
void MonaStage_OnLevelUp(MonaStage *stage)
{
  gStageDisplay.main.priority[0] = 0;
  gStageDisplay.main.priority[1] = 1;
  gStageDisplay.main.priority[2] = 2;
  gStageDisplay.main.blend[STAGE_BLEND_BOTTOM_LAYERS] = STAGE_LAYER_BG2 | STAGE_LAYER_OBJ;
  gStageDisplay.sub.blend[STAGE_BLEND_BOTTOM_LAYERS] = STAGE_LAYER_BG2 | STAGE_LAYER_OBJ;
  LoadPaletteFromMemory(STAGE_PALETTE(STAGE_BOTTOM_BG), gMonaTables.wonBottomPalettes[0], 0, 0, STAGE_PALETTE_BYTES);
  LoadPaletteFromMemory(STAGE_PALETTE(STAGE_TOP_BG), gMonaTables.wonTopPalettes[0], 0, 0, STAGE_PALETTE_BYTES);
  LoadSceneBackgroundCharData(STAGE_BOTTOM_BG | 2, gMonaTables.wonBottomChars[0], 0, 1);
  LoadTileResourceAt(&gMainBg2, 0, &stage->wonBottom[0]);
  LoadSceneBackgroundCharData(STAGE_TOP_BG | 2, gMonaTables.wonTopChars[0], 0, 1);
  LoadTileResourceAt(&gSubBg2, 0, &stage->wonTop[0]);
  stage->logo.x = 304;
  stage->logo.y = 130;
  SetControlVisibility(&stage->logo, 1);
  stage->levelUpStep = MONA_LEVEL_UP_LOGO;
  PlaySoundIfEnabled(stage->play.music, MONA_MUSIC_LEVEL_UP);
}
