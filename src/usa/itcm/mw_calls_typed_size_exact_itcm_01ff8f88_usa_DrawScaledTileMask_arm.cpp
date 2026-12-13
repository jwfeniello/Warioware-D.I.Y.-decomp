/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawScaledTileMask itcm_01ff8f88_usa_DrawScaledTileMask
#define GetTilePixelAddress target_020080c8
#define SetCanvasPixel target_01ff89bc
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/canvas.h"

extern "C" u8 *GetTilePixelAddress(CanvasSurface *, int x, int y);

extern "C" void SetCanvasPixel(CanvasSurface *, int x, int y, u8 color);

// Draws a 1-bit image over the whole clip rectangle (rounded to tiles):
// `ink` where a bit is set, `clear` elsewhere. The image is in 8x8 tiles of
// 8 bytes (one byte per row, leftmost pixel in bit 7) and is `step` times
// the size of the rectangle; every step-th pixel is drawn. The result of
// GetTilePixelAddress is not used.
extern "C" void DrawScaledTileMask(CanvasSurface *surface, const u8 *bitmap,
                                   u8 clear, u8 ink, int step) {
  int left = surface->clipLeft / 8, right = surface->clipRight / 8,
      top = surface->clipTop / 8, bottom = surface->clipBottom / 8;
  GetTilePixelAddress(surface, surface->clipLeft, surface->clipTop);
  // width and height in pixels; stride is the image's width in tiles.
  int width = (right - left) * 8, height = (bottom - top) * 8,
      stride = width * step / 8;
  for (int y = 0; y < height; ++y) {
    int x;
    int sy = y * step;
    int row = (sy & ~7) * stride;
    int sub = sy & 7;
    for (x = 0; x < width; ++x) {
      int sx = x * step;
      unsigned index = sub + ((sx & ~7) + row);
      u8 bit = (bitmap[index] << (sx & 7)) & 128;
      SetCanvasPixel(surface, x + left * 8, y + top * 8, bit ? ink : clear);
    }
  }
}
