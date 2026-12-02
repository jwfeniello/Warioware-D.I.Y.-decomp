#include "src/guided_codegen/usa/text_direction.h"
extern "C" {
extern u8 target_021a0a38[], target_021a0a30[];
int target_0200aa84(u8 *);
void target_0208b0c4(CharCanvas *, u8 *, int, int, int),
    target_0203734c(TextCanvas *, CharCanvas *, void *, int, int);
int target_0200b738(void *, int, const char *);
void target_02042c28(u8 *, TextCanvas *, const char *, int, int, u8, u8, u8);
}

extern "C" void main_02041598_usa_DrawAlignedSpriteLabel(
    u8 *scene, u8 *sprite, const char *text, int width, int height, u8 style1,
    u8 style2, u8 style3, u8 align, u8 altFont) {
  CharCanvas chars;
  TextCanvas canvas;
  int tile = target_0200aa84(sprite + 0xc8);
  unsigned base = ((*(short *)(sprite + 0x16c) & 0x30) == 0x10)
                      ? 0x6400000 + tile * 128
                      : 0x6600000 + tile * 128;
  void *font = altFont ? target_021a0a30 : target_021a0a38;
  target_0208b0c4(&chars, (u8 *)base, width, height, 4);
  chars.methods->clear(&chars, 0);
  target_0203734c(&canvas, &chars, font, 0, 2);
  int x;
  if (!align)
    x = (width * 8) / 2;
  else {
    int length = target_0200b738(font, 0, text);
    x = (width * 8 - length) + length / 2;
  }
  target_02042c28(scene, &canvas, text, x, height * 8 / 2 + 1, style1, style2,
                  style3);
}
