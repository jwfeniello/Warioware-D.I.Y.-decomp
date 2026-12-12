/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawOrientedText main_020175e4_usa_DrawOrientedText
#define NNSi_G2dTextCanvasDrawText target_0208b7c8
#define MemClear target_020b68d0
/* NAMES END */
#include "src/guided_codegen/usa/text_direction.h"
extern "C" void NNSi_G2dTextCanvasDrawText(TextCanvas *, int, int, int, int, const char *,
                                Direction);
extern "C" void DrawOrientedText(TextCanvas *canvas, int x,
                                                   int y, int color, int flags,
                                                   const char *text) {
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

  NNSi_G2dTextCanvasDrawText(canvas, x, y, color, flags, text, dir);
}
