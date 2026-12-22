#include "wwdiy/nine_volt_stage.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"

void LoadPaletteFromBuffer(PaletteBuffer *palette, unsigned char *data, int);
void CopyWholeTilemap(BgLayer *layer, int, BgLayer *tilemap);

/* Shows the castle: gate and battlements on BG1, the sky on BG2. */
void ShowNineVoltCastle(NineVoltStage *stage)
{
  LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_MAIN_BG)], gNineVoltCastlePalette, 0);
  LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_SUB_BG)], gNineVoltCastlePalette, 0);
  LoadCharacterGraphicsMemory(STAGE_BOTH_BG1, gNineVoltCastleChars, 0, 1);
  CopyWholeTilemap(&gMainBg1, 0, &stage->castleMain);
  CopyWholeTilemap(&gSubBg1, 0, &stage->castleSub);
  LoadCharacterGraphicsMemory(STAGE_BOTH_BG2, gNineVoltCastleChars, 0, 1);
  CopyWholeTilemap(&gMainBg2, 0, &stage->castleSkyMain);
  CopyWholeTilemap(&gSubBg2, 0, &stage->castleSkySub);
}
