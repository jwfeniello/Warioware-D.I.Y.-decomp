/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawOrientedTaggedText main_0200bf04_usa_DrawOrientedTaggedText
#define NNSi_G2dTextCanvasDrawTaggedText target_0208b9cc
#define MemClear target_020b68d0
/* NAMES END */
#include "src/guided_codegen/usa/text_direction.h"
extern "C" void NNSi_G2dTextCanvasDrawTaggedText(TextCanvas *, int, int, int, const char *,
                                TagCallback, void *, Direction);

/* Draws tagged text on a text canvas at (x, y) in `color`, with `callback`
 * handling the tags, in the direction the font's glyph flags give (its
 * rotation, probably): 0 and 7 left to right, 1 and 2 downwards, 3 and 4
 * right to left, 5 and 6 upwards. */
extern "C" void DrawOrientedTaggedText(TextCanvas *canvas, int x, int y, int color,
                                       const char *text, TagCallback callback, void *context) {
  Direction direction;
  void *font = canvas->font;
  MemClear(&direction, sizeof(direction));
  switch (static_cast<const CanvasFont *>(font)->info->glyph->flags) {
  case 0:
  case 7:
    direction.x = 1;
    break;
  case 1:
  case 2:
    direction.y = 1;
    break;
  case 3:
  case 4:
    direction.x = -1;
    break;
  case 5:
  case 6:
    direction.y = -1;
    break;
  }
  NNSi_G2dTextCanvasDrawTaggedText(canvas, x, y, color, text, callback, context, direction);
}
