#include "src/guided_codegen/usa/text_direction.h"
extern "C" void target_0208b0c4(CharCanvas *, u8 *, int, int, int);
extern "C" void target_0208b7c8(TextCanvas *, int, int, int, int, const char *,
                                Direction);
extern "C" u8 target_021a0a30[];
extern "C" int target_0200aa84(u8 *);
extern "C" void ov006_021e116c_usa_DrawSpriteLabel(u8 *scene, u8 *sprite,
                                                   const char *text) {
  int tile = target_0200aa84(sprite + 0xc8);
  CharCanvas chars;
  target_0208b0c4(&chars, (u8 *)(0x6600000 + (tile << 7)), 8, 4, 4);
  chars.methods->clear(&chars, 0);
  TextCanvas canvasObj;
  canvasObj.characters = &chars;
  canvasObj.font = target_021a0a30;
  canvasObj.horizontalSpacing = 0;
  canvasObj.verticalSpacing = 2;
  Direction dir;
  void *font = canvasObj.font;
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

  target_0208b7c8(&canvasObj, 32, 17, 14, 0x412, text, dir);
}
