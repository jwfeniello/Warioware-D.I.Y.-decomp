#include "src/guided_codegen/usa/text_direction.h"
extern "C" {
int target_0200aa84(u8 *);
void target_0208b0c4(CharCanvas *, u8 *, int, int, int);
void target_0203734c(TextCanvas *, CharCanvas *, void *, int, int);
Direction target_02037360(void *);
void target_0208b7c8(TextCanvas *, int, int, int, int, const char *, Direction);
}

struct SpriteBuffer {
  int state;
  u8 *pixels;
  u8 reserved[32];
};
extern "C" void target_02001174(const char *), target_01ff81c4(SpriteBuffer *),
    target_01ff82f0(SpriteBuffer *, int, int), target_01ff81fc(SpriteBuffer *),
    target_020955c4(const u8 *, u8 *, int);
extern "C" u8 target_020b7f0c[];

extern "C" void main_02039bd8_usa_DrawRemappedSpriteText(
    u8 *sprite, void *font, const char *text, SpriteBuffer *destinationBuffer,
    int color, u8 remap) {
  CharCanvas chars;
  TextCanvas canvas;
  SpriteBuffer buffer;
  target_02001174(text);
  int tile = target_0200aa84(sprite + 0xc8);
  unsigned base = ((*(short *)(sprite + 0x16c) & 0x30) == 0x10)
                      ? 0x6400000 + tile * 128
                      : 0x6600000 + tile * 128;
  u8 *dest = (u8 *)base;
  if (destinationBuffer)
    dest = destinationBuffer->pixels;
  target_01ff81c4(&buffer);
  target_01ff82f0(&buffer, 32, 4);
  target_0208b0c4(&chars, buffer.pixels, 32, 4, 4);
  chars.methods->clear(&chars, 0);
  target_0203734c(&canvas, &chars, font, 0, 1);
  target_0208b7c8(&canvas, 128, 16, color, 0x212, text,
                  target_02037360(canvas.font));
  if (remap) {
    u8 *p = buffer.pixels;
    for (int i = 0; i < 4096; i++, p++)
      *p = target_020b7f0c[*p];
  }
  target_020955c4(buffer.pixels, dest, 4096);
  target_01ff81fc(&buffer);
}
