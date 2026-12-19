/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMainMenuDescription ov001_021dfd54_usa_DrawBackgroundMessage
#define GetGraphicsTileBase target_02008ac0
#define GetBackgroundMapAddress target_02009d54
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define NNS_G2dMapScrToCharText target_0208b14c
#define NNSi_G2dTextCanvasDrawText target_0208b7c8
#define gFont target_021a0a38
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define MemClear target_020b68d0
/* NAMES END */
#include "generated/text_direction.h"
extern "C" {
u8 *GetGraphicsTileBase(int), *GetBackgroundMapAddress(int);
void NNS_G2dCharCanvasInitForBG(CharCanvas *, u8 *, int, int, int),
    NNS_G2dMapScrToCharText(u8 *, int, int, int, int, int, int, int);
void NNSi_G2dTextCanvasDrawText(TextCanvas *, int, int, int, int, const char *, Direction);
extern u8 gFont[], gMessageBank[];
/* gMainMenuSelection (data_021a2b88) and gMainMenuDescriptions
 * (DrawMainMenuDescription_data_021e0368, the description message of each building); see
 * wwdiy/main_menu.h. */
extern int target_021a2b88, target_021e0368[];
const char *GetMessageString(u8 *, int);
}

/* The description: a 10 x 13-tile, 4 bits a pixel character canvas at
 * byte 0x600 (character 48) of the sub engine's BG characters (target
 * 0x24), mapped at tile (1, 1) of a 64-tile-wide screen with palette 9,
 * cleared to colour 7. */
#define DESCRIPTION_TARGET 0x24
#define DESCRIPTION_CHARACTERS 0x600
#define DESCRIPTION_WIDTH 10
#define DESCRIPTION_HEIGHT 13

/* Draws the selected building's description on the sub screen
 * (gMainMenuDescriptions[gMainMenuSelection]), in the direction the
 * font's glyph flags give, at (0, 5) with colour 1. */
extern "C" void DrawMainMenuDescription() {
  CharCanvas chars;
  TextCanvas canvas;
  NNS_G2dCharCanvasInitForBG(&chars, GetGraphicsTileBase(DESCRIPTION_TARGET) + DESCRIPTION_CHARACTERS,
                             DESCRIPTION_WIDTH, DESCRIPTION_HEIGHT, 4);
  chars.methods->clear(&chars, 7);
  NNS_G2dMapScrToCharText(GetBackgroundMapAddress(DESCRIPTION_TARGET), DESCRIPTION_WIDTH,
                          DESCRIPTION_HEIGHT, 1, 1, 64, 48, 9);
  canvas.characters = &chars;
  canvas.font = gFont;
  canvas.horizontalSpacing = 0;
  canvas.verticalSpacing = 1;
  const char *text =
      GetMessageString(gMessageBank, target_021e0368[target_021a2b88]);
  Direction dir;
  void *font = canvas.font;
  MemClear(&dir, sizeof(dir));
  switch (static_cast<const CanvasFont *>(font)->info->glyph->flags) {
  case 0:
  case 7:
    dir.x = 1;
    break;
  case 1:
  case 2:
    dir.y = 1;
    break;
  case 3:
  case 4:
    dir.x = -1;
    break;
  case 5:
  case 6:
    dir.y = -1;
    break;
  }

  NNSi_G2dTextCanvasDrawText(&canvas, 0, 5, 1, 0x209, text, dir);
}
