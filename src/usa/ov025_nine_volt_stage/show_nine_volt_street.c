#include "wwdiy/nine_volt_stage.h"

void LoadPaletteFromBuffer(PaletteBuffer *palette, unsigned char *data, int);
int GetPaletteIndexForTarget(int target);
void LoadCharacterGraphicsMemory(int target, const void *chars, int, int);
void CopyWholeTilemap(BgLayer *layer, int, BgLayer *tilemap);
void CopyTilemapRectangle(BgLayer *target, int x, int y, int width, int height, BgLayer *source,
                          int sourceX, int sourceY);

/* Shows the street: street and clouds on BG1 of both screens, the sky behind
 * them on BG2, red while the boss is on. */
void ShowNineVoltStreet(NineVoltStage *stage)
{
  LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_MAIN_BG)], gNineVoltStreetPalette, 0);
  LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_SUB_BG)], gNineVoltStreetPalette, 0);
  LoadCharacterGraphicsMemory(STAGE_BOTH_BG1, gNineVoltStreetChars, 0, 1);
  CopyTilemapRectangle(&gMainBg1, 0, 0, 64, 24, &stage->streetMain, 0, 0);
  CopyTilemapRectangle(&gSubBg1, 0, 0, 64, 24, &stage->streetSub, 0, 0);
  LoadCharacterGraphicsMemory(STAGE_BOTH_BG2, gNineVoltStreetChars, 0, 1);
  if (stage->bossSky != 0) {
    CopyWholeTilemap(&gMainBg2, 0, &stage->bossSkyMain);
    CopyWholeTilemap(&gSubBg2, 0, &stage->bossSkySub);
  } else {
    CopyWholeTilemap(&gMainBg2, 0, &stage->skyMain);
    CopyWholeTilemap(&gSubBg2, 0, &stage->skySub);
  }
}
