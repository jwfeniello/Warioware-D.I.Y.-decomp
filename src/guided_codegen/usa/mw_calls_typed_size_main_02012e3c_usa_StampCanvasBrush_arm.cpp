/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StampCanvasBrush main_02012e3c_usa_StampCanvasBrush
#define SetCanvasPixel target_01ff89bc
/* NAMES END */
#include "wwdiy/canvas.h"

extern "C" void SetCanvasPixel(CanvasBitmap *, int x, int y, int color);

/* Stamps the canvas's brush centred on (x, y): every pixel the mask
 * allows gets `color`, or with a pattern the pattern's colour at that
 * point (0 pixels of the pattern are skipped). Does nothing without a
 * brush. The repeated canvas->brush loads are the retail code's. */
extern "C" void StampCanvasBrush(CanvasBitmap *canvas, int x, int y, int color) {
  if (!canvas->brush)
    return;
  x -= (unsigned)canvas->brush->width >> 1;
  y -= (unsigned)canvas->brush->height >> 1;
  for (int j = 0; j < canvas->brush->height; ++j)
    for (int i = 0; i < canvas->brush->width; ++i) {
      const CanvasBrush *brush = canvas->brush;
      if (canvas->brush->mask && !(canvas->brush->mask + i)[j * canvas->brush->width])
        continue;
      const unsigned char *pattern = brush->pattern;
      if (!pattern) {
        SetCanvasPixel(canvas, x + i, y + j, color);
        continue;
      }
      int py = y + j;
      unsigned width = brush->width;
      int px = x + i;
      unsigned left = canvas->surface.clipLeft;
      unsigned column = (px + left) % width;
      /* Unsigned: the retail code divides unsigned (the height alone
       * would make it a signed division). */
      unsigned row = (py + (unsigned)canvas->surface.clipTop) % brush->height;
      int ink = (pattern + column)[width * row];
      if (ink)
        SetCanvasPixel(canvas, px, py, ink);
    }
}
