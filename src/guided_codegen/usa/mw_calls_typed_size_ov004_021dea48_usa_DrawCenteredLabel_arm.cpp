/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCenteredLabel ov004_021dea48_usa_DrawCenteredLabel
#define FillTilemapSequence target_02009770
#define GetBackgroundLayerIndex target_02009c9c
#define DrawTextDefaultFont target_0208b098
#define SetRect_0203734c target_0203734c
#define NNSi_G2dFontGetTextWidth target_0208a1cc
#define DrawOrientedTaggedText target_0200bf04
#define HandleResourceChunk1A target_0200b8a0
#define CopyTilesWithDefault target_01ff87cc
/* NAMES END */
#include "src/guided_codegen/usa/overlay4_label_canvas.h"

extern "C" void DrawCenteredLabel(u8 *scene, int bank,
                                                     const char *text) {
  CharCanvas chars;
  TextCanvas canvas;
  FillTilemapSequence(target_021a0ad0 + 20 * GetBackgroundLayerIndex(bank), 6, 9, 0xc340,
                  20, 2);
  DrawTextDefaultFont(&chars, *(u8 **)(scene + 0x7d4), 20, 2, 4);
  SetRect_0203734c(&canvas, &chars, scene + 0x8bc, 0, 0);
  chars.methods->clear(&chars, 2);
  int width = NNSi_G2dFontGetTextWidth(canvas.font, canvas.horizontalSpacing, text);
  DrawOrientedTaggedText(&canvas, (160 - width) / 2, 4, 14, text, HandleResourceChunk1A, 0);
  CopyTilesWithDefault(scene + 0x7d0, bank, 0x6800);
}
