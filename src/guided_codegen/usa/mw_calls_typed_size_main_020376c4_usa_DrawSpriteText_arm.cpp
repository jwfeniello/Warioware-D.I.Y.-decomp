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

extern "C" void main_020376c4_usa_DrawSpriteText(u8 *sprite, const char *text,
                                                 int color) {
  CharCanvas characters;
  TextCanvas canvas;
  int tile = target_0200aa84(sprite + 0xc8);
  unsigned base = ((*(short *)(sprite + 0x16c) & 0x30) == 0x10)
                      ? 0x6400000 + tile * 128
                      : 0x6600000 + tile * 128;
  target_0208b0c4(&characters, (u8 *)base, 8, 2, 4);
  characters.methods->clear(&characters, 0);
  target_0203734c(&canvas, &characters, target_021a0a38, 0, 1);
  if (text)
    target_0208b7c8(&canvas, 32, 9, color, 0x212, text,
                    target_02037360(canvas.font));
}
