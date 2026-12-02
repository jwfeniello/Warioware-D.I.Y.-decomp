#include "src/guided_codegen/usa/overlay4_label_canvas.h"

extern "C" void ov004_021dea48_usa_DrawCenteredLabel(u8 *scene, int bank,
                                                     const char *text) {
  CharCanvas chars;
  TextCanvas canvas;
  target_02009770(target_021a0ad0 + 20 * target_02009c9c(bank), 6, 9, 0xc340,
                  20, 2);
  target_0208b098(&chars, *(u8 **)(scene + 0x7d4), 20, 2, 4);
  target_0203734c(&canvas, &chars, scene + 0x8bc, 0, 0);
  chars.methods->clear(&chars, 2);
  int width = target_0208a1cc(canvas.font, canvas.horizontalSpacing, text);
  target_0200bf04(&canvas, (160 - width) / 2, 4, 14, text, target_0200b8a0, 0);
  target_01ff87cc(scene + 0x7d0, bank, 0x6800);
}
