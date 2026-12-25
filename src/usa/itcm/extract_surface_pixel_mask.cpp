#include "wwdiy/canvas.h"
typedef unsigned char u8;
extern "C" u8 *GetTilePixelAddress(CanvasSurface *, int, int);

/* Sets the mask's lowest bit if the pixel has the colour. */
#define TEST(condition) \
  if (condition)        \
    mask |= 1;
#define NEXT mask <<= 1;

/* The two pixels of a byte of a 4-bit image. Without parentheses, probably by
 * mistake, `pixel & 0xf == color` means `pixel & (0xf == color)`: colour 0xf
 * sets the left pixel's bit wherever the byte's lowest bit is set, 0xf0 the
 * right pixel's, and any other colour finds nothing. */
#define TEST_PIXEL_PAIR           \
  TEST(*pixels & 0xf == color)    \
  NEXT                            \
  TEST(*pixels++ & 0xf0 == color)
#define TEST_PIXEL TEST(*pixels++ == color)

/* Turns the clip rectangle of a canvas surface into a 1-bit mask, one byte for
 * each 8 pixels of a tile row: a bit is set where the pixel has `color` (but
 * see TEST_PIXEL_PAIR for 4-bit images). The rectangle is taken in whole
 * tiles. */
extern "C" void ExtractSurfacePixelMask(CanvasSurface *surface, u8 *out, int color) {
  int left = surface->clipLeft / 8, right = surface->clipRight / 8;
  int top = surface->clipTop / 8, bottom = surface->clipBottom / 8;
  u8 *pixels = GetTilePixelAddress(surface, surface->clipLeft, surface->clipTop);
  if (surface->format == CANVAS_4BPP) {
    for (int y = top; y < bottom; ++y) {
      for (long x = left; x < right; ++x)
        for (int row = 0; row < 8; ++row) {
          int mask = 0;
          TEST_PIXEL_PAIR NEXT
          TEST_PIXEL_PAIR NEXT
          TEST_PIXEL_PAIR NEXT
          TEST_PIXEL_PAIR
          *out++ = mask;
        }
      pixels += (left + (surface->widthTiles - right)) * 32;
    }
  } else {
    for (int y = top; y < bottom; ++y) {
      for (long x = left; x < right; ++x)
        for (int row = 0; row < 8; ++row) {
          int mask = 0;
          TEST_PIXEL NEXT
          TEST_PIXEL NEXT
          TEST_PIXEL NEXT
          TEST_PIXEL NEXT
          TEST_PIXEL NEXT
          TEST_PIXEL NEXT
          TEST_PIXEL NEXT
          TEST_PIXEL
          *out++ = mask;
        }
      pixels += (left + (surface->widthTiles - right)) * 64;
    }
  }
}
