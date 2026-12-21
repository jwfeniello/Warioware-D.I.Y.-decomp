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
