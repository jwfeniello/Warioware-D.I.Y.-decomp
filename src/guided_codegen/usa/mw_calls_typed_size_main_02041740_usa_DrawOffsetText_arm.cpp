#include "src/guided_codegen/usa/text_direction.h"
extern "C" {
extern u8 target_021a0a38[], target_020b8034[];
void target_0208b098(CharCanvas *, u8 *, int, int, int),
    target_0203734c(TextCanvas *, CharCanvas *, void *, int, int),
    target_020175e4(TextCanvas *, int, int, int, int, const char *),
    target_01ff87cc(u8 *, int, int);
}

extern "C" void main_02041740_usa_DrawOffsetText(u8 *scene, const char *text,
                                                 int x, int y, int width,
                                                 int height, u8 fill, int inset,
                                                 int flags) {
  CharCanvas chars;
  TextCanvas canvas;
  target_0208b098(&chars, *(u8 **)(scene + 0xec), width, height, 4);
  target_0203734c(&canvas, &chars, target_021a0a38, 0, 1);
  chars.methods->clear(&chars, fill);
  if (text)
    target_020175e4(&canvas, x % 8 + inset, y % 8,
                    target_020b8034[*(int *)(scene + 0x1c8)], flags, text);
  target_01ff87cc(scene + 0xe8, *(int *)(scene + 0xd8), 0x7800);
}
