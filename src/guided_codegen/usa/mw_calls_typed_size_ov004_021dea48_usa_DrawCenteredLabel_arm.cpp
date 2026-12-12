/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCenteredLabel ov004_021dea48_usa_DrawCenteredLabel
#define FillTilemapSequence target_02009770
#define gBgLayers target_021a0ad0
#define GetBackgroundLayerIndex target_02009c9c
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define NNS_G2dTextCanvasInit target_0203734c
#define NNSi_G2dFontGetTextWidth target_0208a1cc
#define DrawOrientedTaggedText target_0200bf04
#define HandleResourceChunk1A target_0200b8a0
#define QueueCanvasToVram target_01ff87cc
/* NAMES END */
#include "src/guided_codegen/usa/overlay4_label_canvas.h"

extern "C" void DrawCenteredLabel(u8 *scene, int bank,
                                                     const char *text) {
  CharCanvas chars;
  TextCanvas canvas;
  FillTilemapSequence(gBgLayers + 20 * GetBackgroundLayerIndex(bank), 6, 9, 0xc340,
                  20, 2);
  NNS_G2dCharCanvasInitForBG(&chars, *(u8 **)(scene + 0x7d4), 20, 2, 4);
  NNS_G2dTextCanvasInit(&canvas, &chars, scene + 0x8bc, 0, 0);
  chars.methods->clear(&chars, 2);
  int width = NNSi_G2dFontGetTextWidth(canvas.font, canvas.horizontalSpacing, text);
  DrawOrientedTaggedText(&canvas, (160 - width) / 2, 4, 14, text, HandleResourceChunk1A, 0);
  QueueCanvasToVram(scene + 0x7d0, bank, 0x6800);
}
