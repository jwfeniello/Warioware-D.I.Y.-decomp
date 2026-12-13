/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BlitCanvasBrush main_0201308c_usa_BlitCanvasBrush
#define SetCanvasPixel target_01ff89bc
/* NAMES END */
#include "wwdiy/canvas.h"

extern "C" void SetCanvasPixel(CanvasBitmap *, int x, int y, int color);

/* Draws the brush's pattern centred on (x, y) as an image: the pattern
 * bytes are read one after the other for the pixels the mask allows (all
 * of them without a mask), and 0 bytes are skipped. Unlike
 * StampCanvasBrush the pattern does not repeat over the canvas; it is
 * probably a pasted picture (a stamp or the lifted selection). Does
 * nothing without a brush or pattern. */
extern "C" void BlitCanvasBrush(CanvasBitmap *canvas, int x, int y) {
  CanvasBrush *brush = canvas->brush;
  if (!brush)
    return;
  x -= (unsigned)brush->width >> 1;
  y -= (unsigned)brush->height >> 1;
  const unsigned char *pixels = brush->pattern;
  if (!pixels)
    return;
  if (!brush->mask) {
    for (int j = 0; j < canvas->brush->height; ++j)
      for (int i = 0; i < canvas->brush->width; ++i) {
        int color = *pixels++;
        if (color)
          SetCanvasPixel(canvas, x + i, y + j, color);
      }
  } else {
    for (int j = 0; j < canvas->brush->height; ++j)
      for (int i = 0; i < canvas->brush->width; ++i) {
        if (!(canvas->brush->mask + i)[j * canvas->brush->width])
          continue;
        int color = *pixels++;
        if (color)
          SetCanvasPixel(canvas, x + i, y + j, color);
      }
  }
}
