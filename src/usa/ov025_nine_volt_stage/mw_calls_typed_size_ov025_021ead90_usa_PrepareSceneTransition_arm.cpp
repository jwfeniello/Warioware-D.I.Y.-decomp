/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_OnCommand ov025_021ead90_usa_PrepareSceneTransition
#define SetControlVisibility target_0200ea20
#define LoadTileResourceAt target_02008fac
#define gScreens target_020c94f4
#define GetPaletteIndexForTarget target_02007eb0
#define LoadPaletteFromBuffer target_02007b0c
#define LoadSceneBackgroundCharData target_02008a28
#define gPalettes target_021a0a6c
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

extern "C" {
int GetPaletteIndexForTarget(int target);
void LoadPaletteFromBuffer(PaletteBuffer *palette, unsigned char *data, int),
    SetControlVisibility(StageSprite *sprite, int visible),
    LoadSceneBackgroundCharData(int target, const void *chars, int, int),
    LoadTileResourceAt(BgLayer *layer, int, BgLayer *tilemap);
}

/* The first character sets of the zoom. The original code addresses them
 * from the start of the overlay's data, where gNineVoltFireworkY is:
 * OPEN_CHARS[40] is gNineVoltOpenMainChars[0], [60] gNineVoltOpenSubChars[0]. */
#define OPEN_CHARS ((const void **)gNineVoltFireworkY)

/* onCommand (slot 50): the microgame opens. Both screens get the first
 * picture of the zoom into the "?" block, under the red sky for the boss, and
 * all the sprites are hidden, as the pictures contain them. */
extern "C" void NineVoltStage_OnCommand(NineVoltStage *stage) {
  gScreens[SCREEN_MAIN].layers |= STAGE_LAYER_BG2;
  gScreens[SCREEN_SUB].layers |= STAGE_LAYER_BG2;
  gScreens[SCREEN_MAIN].bgScroll[1][0] = 0;
  gScreens[SCREEN_SUB].bgScroll[1][0] = 0;
  LoadPaletteFromBuffer(gPalettes + GetPaletteIndexForTarget(STAGE_MAIN_BG), gNineVoltOpenMainPalette, 0);
  LoadPaletteFromBuffer(gPalettes + GetPaletteIndexForTarget(STAGE_SUB_BG), gNineVoltOpenSubPalette, 0);
  LoadSceneBackgroundCharData(STAGE_MAIN_BG2, OPEN_CHARS[40], 0, 1);
  if (stage->bossSky)
    LoadTileResourceAt(&gMainBg2, 0, stage->bossOpenMain);
  else
    LoadTileResourceAt(&gMainBg2, 0, stage->openMain);
  LoadSceneBackgroundCharData(STAGE_SUB_BG2, OPEN_CHARS[60], 0, 1);
  if (stage->bossSky)
    LoadTileResourceAt(&gSubBg2, 0, stage->bossOpenSub);
  else
    LoadTileResourceAt(&gSubBg2, 0, stage->openSub);
  for (int i = 0; i < NINE_VOLT_DIGITS; i++)
    SetControlVisibility(&stage->scoreDigits[i], 0);
  SetControlVisibility(&stage->livesLabel, 0);
  SetControlVisibility(&stage->nameLabel, 0);
  SetControlVisibility(&stage->livesIcon, 0);
  SetControlVisibility(&stage->nineVolt, 0);
  SetControlVisibility(&stage->block, 0);
  SetControlVisibility(&stage->coinMain, 0);
  SetControlVisibility(&stage->coinSub, 0);
  SetControlVisibility(&stage->board, 0);
  SetControlVisibility(&stage->eyes, 0);
  stage->firstRound = 0;
  stage->fromCastle = 0;
}
