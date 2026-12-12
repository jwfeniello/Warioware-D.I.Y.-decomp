/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCachedRowLabel ov004_021de8ec_usa_DrawCachedRowLabel
#define GetBackgroundLayerIndex target_02009c9c
#define FillTilemapSequence target_02009770
#define gBgLayers target_021a0ad0
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define NNS_G2dTextCanvasInit target_0203734c
#define gFont target_021a0a38
#define DrawOrientedTaggedText target_0200bf04
#define HandleResourceChunk1A target_0200b8a0
#define QueueCanvasToVram target_01ff87cc
/* NAMES END */
#include "src/guided_codegen/usa/overlay4_label_canvas.h"

extern "C" void DrawCachedRowLabel(u8 *scene, int bank,
                                                      int row, const char *text,
                                                      int palette, int fill,
                                                      int x, int y) {
  CharCanvas chars;
  TextCanvas canvas;
  u8 slot = scene[0x8b9];
  int found = 0;
  for (int i = 0; i < slot; ++i)
    if (((const char **)(scene + 0x898))[i] == text) {
      slot = i;
      found = 1;
      break;
    }
  int layer = GetBackgroundLayerIndex(bank);
  FillTilemapSequence(gBgLayers + 20 * layer, x, y,
                  ((int)0x320 + 44 * row) | (palette << 12), 22, 2);
  NNS_G2dCharCanvasInitForBG(&chars, *(u8 **)(scene + slot * 40 + 0x694), 22, 2, 4);
  NNS_G2dTextCanvasInit(&canvas, &chars, gFont, 0, 0);
  chars.methods->clear(&chars, fill);
  DrawOrientedTaggedText(&canvas, 6, 4, 1, text, HandleResourceChunk1A, 0);
  QueueCanvasToVram(scene + 0x690 + slot * 40, bank,
                  ((int)0x320 + 44 * row) << 5);
  if (!found) {
    ((const char **)(scene + 0x898))[scene[0x8b9]] = text;
    ++scene[0x8b9];
  }
}
