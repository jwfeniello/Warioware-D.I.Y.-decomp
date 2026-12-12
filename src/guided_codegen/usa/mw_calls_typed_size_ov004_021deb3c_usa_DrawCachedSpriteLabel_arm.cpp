/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCachedSpriteLabel ov004_021deb3c_usa_DrawCachedSpriteLabel
#define GetSpriteTileNumber target_0200aa84
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define NNS_G2dTextCanvasInit target_0203734c
#define gFont target_021a0a38
#define NNSi_G2dFontGetTextWidth target_0208a1cc
#define NNSi_G2dFontGetTextHeight target_0208a158
#define DrawOrientedTaggedText target_0200bf04
#define HandleResourceChunk1A target_0200b8a0
#define QueueCanvasToVram target_01ff87cc
/* NAMES END */
#include "src/guided_codegen/usa/overlay4_label_canvas.h"

extern "C" void DrawCachedSpriteLabel(u8 *scene, int bank,
                                                         u8 *sprite,
                                                         const char *text,
                                                         int fill, int color) {
  CharCanvas chars;
  TextCanvas canvas;
  u8 slot = scene[0x8b8];
  int found = 0;
  for (int i = 0; i < slot; ++i)
    if (((const char **)(scene + 0x7f8))[i] == text) {
      slot = i;
      found = 1;
      break;
    }
  int tile = GetSpriteTileNumber(sprite + 0xc8);
  NNS_G2dCharCanvasInitForOBJ1D(&chars, *(u8 **)(scene + slot * 40 + 0x54), 10, 2, 4);
  NNS_G2dTextCanvasInit(&canvas, &chars, gFont, 0, 0);
  chars.methods->clear(&chars, fill);
  int width = NNSi_G2dFontGetTextWidth(canvas.font, canvas.horizontalSpacing, text);
  int height = NNSi_G2dFontGetTextHeight(canvas.font, canvas.verticalSpacing, text);
  DrawOrientedTaggedText(&canvas, (80 - width) / 2, (17 - height) / 2, color, text,
                  HandleResourceChunk1A, 0);
  QueueCanvasToVram(scene + 0x50 + slot * 40, bank, tile << 7);
  if (!found) {
    ((const char **)(scene + 0x7f8))[scene[0x8b8]] = text;
    ++scene[0x8b8];
  }
}
