#include "src/guided_codegen/usa/overlay4_label_canvas.h"

extern "C" void ov004_021de8ec_usa_DrawCachedRowLabel(u8 *scene, int bank,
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
  int layer = target_02009c9c(bank);
  target_02009770(target_021a0ad0 + 20 * layer, x, y,
                  ((int)0x320 + 44 * row) | (palette << 12), 22, 2);
  target_0208b098(&chars, *(u8 **)(scene + slot * 40 + 0x694), 22, 2, 4);
  target_0203734c(&canvas, &chars, target_021a0a38, 0, 0);
  chars.methods->clear(&chars, fill);
  target_0200bf04(&canvas, 6, 4, 1, text, target_0200b8a0, 0);
  target_01ff87cc(scene + 0x690 + slot * 40, bank,
                  ((int)0x320 + 44 * row) << 5);
  if (!found) {
    ((const char **)(scene + 0x898))[scene[0x8b9]] = text;
    ++scene[0x8b9];
  }
}
