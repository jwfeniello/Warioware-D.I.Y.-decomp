#include "src/guided_codegen/usa/overlay4_label_canvas.h"

extern "C" void ov004_021deb3c_usa_DrawCachedSpriteLabel(u8 *scene, int bank,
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
  int tile = target_0200aa84(sprite + 0xc8);
  target_0208b0c4(&chars, *(u8 **)(scene + slot * 40 + 0x54), 10, 2, 4);
  target_0203734c(&canvas, &chars, target_021a0a38, 0, 0);
  chars.methods->clear(&chars, fill);
  int width = target_0208a1cc(canvas.font, canvas.horizontalSpacing, text);
  int height = target_0208a158(canvas.font, canvas.verticalSpacing, text);
  target_0200bf04(&canvas, (80 - width) / 2, (17 - height) / 2, color, text,
                  target_0200b8a0, 0);
  target_01ff87cc(scene + 0x50 + slot * 40, bank, tile << 7);
  if (!found) {
    ((const char **)(scene + 0x7f8))[scene[0x8b8]] = text;
    ++scene[0x8b8];
  }
}
