/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SampleCanvasBrush main_0201318c_usa_SampleCanvasBrush
#define GetCanvasPixel target_01ff8a38
/* NAMES END */
#include "wwdiy/canvas.h"

extern "C" int GetCanvasPixel(CanvasBitmap *, int x, int y);

/* Reads the brush-sized block of the canvas centred on (x, y) into `out`,
 * width x height bytes row by row (pixels outside the clip rectangle read
 * 0). The opposite of BlitCanvasBrush. Does nothing without a brush. */
extern "C" void SampleCanvasBrush(CanvasBitmap *canvas, int x, int y,
                                  unsigned char *out) {
  if (!canvas->brush)
    return;
  x -= (unsigned)canvas->brush->width >> 1;
  y -= (unsigned)canvas->brush->height >> 1;
  for (int j = 0; j < canvas->brush->height; ++j)
    for (int i = 0; i < canvas->brush->width; ++i) {
      int pixel = GetCanvasPixel(canvas, x + i, y + j);
      /* out[j * width + i], in the order the retail code adds. */
      (out + i)[j * canvas->brush->width] = pixel;
    }
}
