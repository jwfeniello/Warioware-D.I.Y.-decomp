#include "wwdiy/nine_volt_stage.h"

void LoadPaletteFromBuffer(PaletteBuffer *palette, unsigned char *data, int);
int GetPaletteIndexForTarget(int target);
void LoadCharacterGraphicsMemory(int target, const void *chars, int, int);
void CopyWholeTilemap(BgLayer *layer, int, BgLayer *tilemap);
void CopyTilemapRectangle(BgLayer *target, int x, int y, int width, int height, BgLayer *source,
                          int sourceX, int sourceY);

/* As ShowNineVoltStreet for the first round of a session: the street with
 * the airship, under a blue sky. */
void ShowNineVoltFirstStreet(NineVoltStage *stage)
{
  LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_MAIN_BG)], gNineVoltStreetPalette, 0);
  LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_SUB_BG)], gNineVoltStreetPalette, 0);
  LoadCharacterGraphicsMemory(STAGE_BOTH_BG1, gNineVoltStreetChars, 0, 1);
  CopyTilemapRectangle(&gMainBg1, 0, 0, 64, 24, &stage->firstStreetMain, 0, 0);
  CopyTilemapRectangle(&gSubBg1, 0, 0, 64, 24, &stage->firstStreetSub, 0, 0);
  LoadCharacterGraphicsMemory(STAGE_BOTH_BG2, gNineVoltStreetChars, 0, 1);
  CopyWholeTilemap(&gMainBg2, 0, &stage->skyMain);
  CopyWholeTilemap(&gSubBg2, 0, &stage->skySub);
}
