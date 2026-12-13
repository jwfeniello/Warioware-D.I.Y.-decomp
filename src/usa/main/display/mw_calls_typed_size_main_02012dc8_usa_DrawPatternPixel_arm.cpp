/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawPatternPixel main_02012dc8_usa_DrawPatternPixel
#define SetCanvasPixel target_01ff89bc
/* NAMES END */
#include "wwdiy/canvas.h"

extern "C" void SetCanvasPixel(CanvasBitmap *, int x, int y, int color);

/* Draws one pixel of the brush's pattern at (x, y): the pattern colour at
 * that point of the repeating pattern, unless it is 0. Does nothing without
 * a brush or pattern. */
extern "C" void DrawPatternPixel(CanvasBitmap *canvas, int x, int y) {
  const CanvasBrush *brush = canvas->brush;
  if (!brush || !canvas->brush->pattern)
    return;
  const unsigned char *pattern = canvas->brush->pattern;
  unsigned width = canvas->brush->width;
  unsigned column = (x + canvas->surface.clipLeft) % width;
  /* Unsigned: the retail code divides unsigned (the height alone
   * would make it a signed division). */
  unsigned row = (y + (unsigned)canvas->surface.clipTop) % canvas->brush->height;
  /* pattern[row * width + column], in the order the retail code adds. */
  int color = (pattern + column)[width * row];
  if (color)
    SetCanvasPixel(canvas, x, y, color);
}
