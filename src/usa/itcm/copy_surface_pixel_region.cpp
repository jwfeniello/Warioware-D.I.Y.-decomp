typedef unsigned char u8;
#include "wwdiy/canvas.h"

extern "C" {
u8 GetCanvasPixel(CanvasSurface *, int x, int y);
void SetCanvasPixel(CanvasSurface *, int x, int y, u8 color);
}

// Copies a width x height block of pixels from (sx, sy) of `source` to
// (x, y) of `dest`, one pixel at a time, so both clip rectangles apply.
extern "C" void CopySurfacePixelRegion(CanvasSurface *dest, int x, int y,
                                       unsigned width, unsigned height,
                                       CanvasSurface *source, int sx, int sy) {
  for (int row = 0; row < height; ++row)
    for (int col = 0; col < width; ++col)
      SetCanvasPixel(dest, x + col, y + row,
                     (u8)GetCanvasPixel(source, sx + col, sy + row));
}
