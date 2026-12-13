/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SprayCanvasBrush main_02012f54_usa_SprayCanvasBrush
#define SetCanvasPixel target_01ff89bc
#define gRandom target_01ffe200
#define RandomRangeInclusive_01ff8090 target_01ff8090
/* NAMES END */
#include "wwdiy/canvas.h"

extern "C" void SetCanvasPixel(CanvasBitmap *, int x, int y, int color);
extern "C" {
extern int gRandom;
int RandomRangeInclusive_01ff8090(int *random, int min, int max);
}

/* The spray: as StampCanvasBrush, but each pixel the mask allows is drawn
 * only when a random number from 0 to 15 is 0 (1 in 16). */
extern "C" void SprayCanvasBrush(CanvasBitmap *canvas, int x, int y, int color) {
  if (!canvas->brush)
    return;
  x -= (unsigned)canvas->brush->width >> 1;
  y -= (unsigned)canvas->brush->height >> 1;
  for (int j = 0; j < canvas->brush->height; ++j)
    for (int i = 0; i < canvas->brush->width; ++i) {
      CanvasBrush *brush = canvas->brush;
      if (brush->mask && !(brush->mask + i)[j * brush->width])
        continue;
      if (RandomRangeInclusive_01ff8090(&gRandom, 0, 15))
        continue;
      const unsigned char *pattern = canvas->brush->pattern;
      if (!pattern) {
        SetCanvasPixel(canvas, x + i, y + j, color);
        continue;
      }
      int px = x + i, py = y + j;
      unsigned width = canvas->brush->width;
      unsigned column = (px + canvas->surface.clipLeft) % width;
      /* Unsigned: the retail code divides unsigned (the height alone
       * would make it a signed division). */
      unsigned row = (py + (unsigned)canvas->surface.clipTop) % canvas->brush->height;
      int ink = (pattern + column)[width * row];
      if (ink)
        SetCanvasPixel(canvas, px, py, ink);
    }
}
