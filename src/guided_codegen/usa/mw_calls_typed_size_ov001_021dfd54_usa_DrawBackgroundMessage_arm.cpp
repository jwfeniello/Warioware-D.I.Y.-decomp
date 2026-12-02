#include "src/guided_codegen/usa/text_direction.h"
extern "C" {
u8 *target_02008ac0(int), *target_02009d54(int);
void target_0208b098(CharCanvas *, u8 *, int, int, int),
    target_0208b14c(u8 *, int, int, int, int, int, int, int);
void target_0208b7c8(TextCanvas *, int, int, int, int, const char *, Direction);
extern u8 target_021a0a38[], target_021a2760[];
extern int target_021a2b88, target_021e0368[];
const char *target_0200c3cc(u8 *, int);
}

extern "C" void ov001_021dfd54_usa_DrawBackgroundMessage() {
  CharCanvas chars;
  TextCanvas canvas;
  target_0208b098(&chars, target_02008ac0(36) + 0x600, 10, 13, 4);
  chars.methods->clear(&chars, 7);
  target_0208b14c(target_02009d54(36), 10, 13, 1, 1, 64, 48, 9);
  canvas.characters = &chars;
  canvas.font = target_021a0a38;
  canvas.horizontalSpacing = 0;
  canvas.verticalSpacing = 1;
  const char *text =
      target_0200c3cc(target_021a2760, target_021e0368[target_021a2b88]);
  Direction dir;
  void *font = canvas.font;
  target_020b68d0(&dir, sizeof(dir));
  switch (static_cast<const CanvasFont *>(font)->info->glyph->flags) {
  case 0:
  case 7:
    dir.x = 1;
    break;
  case 1:
  case 2:
    dir.y = 1;
    break;
  case 3:
  case 4:
    dir.x = -1;
    break;
  case 5:
  case 6:
    dir.y = -1;
    break;
  }

  target_0208b7c8(&canvas, 0, 5, 1, 0x209, text, dir);
}
