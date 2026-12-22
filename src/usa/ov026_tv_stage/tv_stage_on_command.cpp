#include "wwdiy/tv_stage.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"

extern "C" {
void SetRomDirectory(char *folder), CopyWholeTilemap(BgLayer *layer, int, BgLayer *tilemap);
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
