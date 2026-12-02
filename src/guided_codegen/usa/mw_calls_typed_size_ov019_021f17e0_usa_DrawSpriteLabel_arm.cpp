typedef unsigned char u8;
#include "src/guided_codegen/usa/prompt_char_canvas.h"
struct Direction {
  signed char x, y;
};
extern "C" {
extern u8 target_021a0a38[];
Direction target_02037360(void *);
void target_0203734c(TextCanvas *, CharCanvas *, void *, int, int);
void target_01ff87cc(u8 *, int, int);
}
extern "C" {
int target_0200aa84(u8 *);
void target_0208b0c4(CharCanvas *, u8 *, int, int, int);
void target_0208b7c8(TextCanvas *, int, int, int, int, const char *, Direction);
}
extern "C" void ov019_021f17e0_usa_DrawSpriteLabel(u8 *scene, int index,
                                                   u8 *sprite, const char *text,
                                                   int color) {
  int tile = target_0200aa84(sprite + 0xc8);
  u8 *slot = scene + index * 40;
  CharCanvas chars;
  target_0208b0c4(&chars, *(u8 **)(slot + 0x25f4), 8, 2, 4);
  chars.methods->clear(&chars, 0);
  TextCanvas canvas;
  target_0203734c(&canvas, &chars, target_021a0a38, 0, 1);
  target_0208b7c8(&canvas, 32, 9, color, 0x212, text,
                  target_02037360(canvas.font));
  target_01ff87cc(scene + 0x25f0 + index * 40, *(short *)(sprite + 0x16c),
                  tile << 7);
}
