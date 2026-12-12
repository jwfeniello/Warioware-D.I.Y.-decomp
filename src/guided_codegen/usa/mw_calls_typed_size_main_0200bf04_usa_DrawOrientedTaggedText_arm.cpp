/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawOrientedTaggedText main_0200bf04_usa_DrawOrientedTaggedText
#define NNSi_G2dTextCanvasDrawTaggedText target_0208b9cc
#define MemClear target_020b68d0
/* NAMES END */
#include "src/guided_codegen/usa/text_direction.h"
extern "C" void NNSi_G2dTextCanvasDrawTaggedText(TextCanvas *, int, int, int, const char *,
                                TagCallback, void *, Direction);
extern "C" void
DrawOrientedTaggedText(TextCanvas *canvas, int x, int y,
                                         int color, const char *text,
                                         TagCallback callback, void *context) {
  Direction dir;
  void *font = canvas->font;
  MemClear(&dir, sizeof(dir));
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
  NNSi_G2dTextCanvasDrawTaggedText(canvas, x, y, color, text, callback, context, dir);
}
