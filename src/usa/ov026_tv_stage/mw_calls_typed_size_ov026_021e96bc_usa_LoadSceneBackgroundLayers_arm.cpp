/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TvStage_OnCommand ov026_021e96bc_usa_LoadSceneBackgroundLayers
#define LoadPaletteFile target_02007a58
#define LoadCharacterGraphicsMemory target_02008a28
#define CopyWholeTilemap target_02008fac
#define GetPaletteIndexForTarget target_02007eb0
#define SetRomDirectory target_0200136c
#define gPalettes target_021a0a6c
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern "C" {
void SetRomDirectory(char *folder), LoadPaletteFile(PaletteBuffer *, char *file, int),
    LoadCharacterGraphicsMemory(int target, const void *chars, int, int),
    CopyWholeTilemap(BgLayer *layer, int, BgLayer *tilemap);
int GetPaletteIndexForTarget(int target);
}

/* onCommand (slot 50): the microgame opens. Both screens get the first
 * picture of the zoom into the television, with its own palette. */
extern "C" void TvStage_OnCommand(TvStage *stage) {
  SetRomDirectory(gTvFolder);
  LoadPaletteFile(gPalettes + GetPaletteIndexForTarget(STAGE_MAIN_BG), gTvOpenPaletteFile, 0);
  LoadPaletteFile(gPalettes + GetPaletteIndexForTarget(STAGE_SUB_BG), gTvOpenPaletteFile, 0);
  LoadCharacterGraphicsMemory(STAGE_MAIN_BG2, gTvOpenMainChars[stage->style][0], 0, 1);
  CopyWholeTilemap(&gMainBg2, 0, stage->openMain);
  LoadCharacterGraphicsMemory(STAGE_SUB_BG2, gTvOpenSubChars[stage->style][0], 0, 1);
  CopyWholeTilemap(&gSubBg2, 0, stage->openSub);
}
