/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowNineVoltCastle ov025_021ef858_usa_typed_bounded_dwarf
#define LoadTileResourceAt target_02008fac
#define LoadPaletteFromBuffer target_02007b0c
#define GetPaletteIndexForTarget target_02007eb0
#define LoadSceneBackgroundCharData target_02008a28
#define gPalettes target_021a0a6c
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

void LoadPaletteFromBuffer(PaletteBuffer *palette, unsigned char *data, int);
int GetPaletteIndexForTarget(int target);
void LoadSceneBackgroundCharData(int target, const void *chars, int, int);
void LoadTileResourceAt(BgLayer *layer, int, BgLayer *tilemap);

/* Shows the castle: gate and battlements on BG1, the sky on BG2. */
void ShowNineVoltCastle(NineVoltStage *stage)
{
  LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_MAIN_BG)], gNineVoltCastlePalette, 0);
  LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_SUB_BG)], gNineVoltCastlePalette, 0);
  LoadSceneBackgroundCharData(STAGE_BOTH_BG1, gNineVoltCastleChars, 0, 1);
  LoadTileResourceAt(&gMainBg1, 0, &stage->castleMain);
  LoadTileResourceAt(&gSubBg1, 0, &stage->castleSub);
  LoadSceneBackgroundCharData(STAGE_BOTH_BG2, gNineVoltCastleChars, 0, 1);
  LoadTileResourceAt(&gMainBg2, 0, &stage->castleSkyMain);
  LoadTileResourceAt(&gSubBg2, 0, &stage->castleSkySub);
}
