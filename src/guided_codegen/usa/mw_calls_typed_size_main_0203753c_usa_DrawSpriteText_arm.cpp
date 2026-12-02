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

extern "C" void main_0203753c_usa_DrawSpriteText(u8 *sprite, const char *text) {
  CharCanvas characters;
  TextCanvas canvas;
  int tile = target_0200aa84(sprite + 0xc8);
  unsigned base = 0x6600000;
  target_0208b0c4(&characters, (u8 *)(base + tile * 128), 10, 2, 4);
  characters.methods->clear(&characters, 0);
  target_0203734c(&canvas, &characters, target_021a0a38, 0, 1);
  target_0208b7c8(&canvas, 39, 9, 1, 0x212, text, target_02037360(canvas.font));
}
