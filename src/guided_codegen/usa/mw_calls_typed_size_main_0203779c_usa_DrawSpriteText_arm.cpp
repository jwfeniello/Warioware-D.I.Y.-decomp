typedef unsigned char u8;
struct Direction {
  signed char x, y;
};
#include "src/guided_codegen/usa/prompt_char_canvas.h"
extern "C" {
extern u8 target_021a0a38[];
int target_0200aa84(u8 *);
void target_0208b0c4(CharCanvas *, u8 *, int, int, int);
void target_0203734c(TextCanvas *, CharCanvas *, void *, int, int);
Direction target_02037360(void *);
void target_0208b7c8(TextCanvas *, int, int, int, int, const char *, Direction);
int target_020011ec(const char *);
int target_0208a1cc(void *, int, const char *);
}

extern "C" void main_0203779c_usa_DrawSpriteText(u8 *sprite, const char *text,
                                                 void *font, int width,
                                                 int height, int x) {
  CharCanvas characters;
  TextCanvas canvas;
  int tile = target_0200aa84(sprite + 0xc8);
  unsigned base = ((*(short *)(sprite + 0x16c) & 0x30) == 0x10)
                      ? 0x6400000 + tile * 128
                      : 0x6600000 + tile * 128;
  target_0208b0c4(&characters, (u8 *)base, width, height, 4);
  characters.methods->clear(&characters, 0);
  int midpoint = height * 8 / 2;
  while (true) {
    int count = target_020011ec(text);
    if (count <= 0 || count >= 4)
      break;
    char glyph[4];
    for (int i = 0; i < count; i++)
      glyph[i] = *text++;
    glyph[count] = 0;
    target_0203734c(&canvas, &characters, font, 6, 1);
    int extent = target_0208a1cc(canvas.font, canvas.horizontalSpacing, glyph);
    target_0208b7c8(&canvas, x + ((6 - extent) / 2 + 2), midpoint + 1, 1, 0x20a,
                    glyph, target_02037360(canvas.font));
    x += 11;
  }
}
