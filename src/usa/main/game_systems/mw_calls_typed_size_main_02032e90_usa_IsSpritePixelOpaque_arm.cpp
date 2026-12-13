/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsSpritePixelOpaque main_02032e90_usa_IsSpritePixelOpaque
/* NAMES END */
#include "wwdiy/microgame_engine.h"

// Returns 1 when pixel (x, y) of the sprite's current frame is not colour
// 0, else 0; also 0 without a game or pixels. The frame is 4-bit 8x8 tiles
// (32 bytes, 4 bytes a row), (size + 1) * 2 tiles a row: the cases below
// are sizes 0-3, with 2, 4, 6 and 8 tiles a row.
extern "C" int IsSpritePixelOpaque(DisplaySprite *sprite, int x, int y) {
  int pixel = 0;
  if (!sprite->game)
    return pixel;
  u8 *data = sprite->pixels;
  if (!data)
    return pixel;
  switch (sprite->size) {
  case 0:
    pixel =
        data[(x >> 3) * 32 + ((x & 7) >> 1) + (y >> 3) * 32 * 2 + (y & 7) * 4];
    break;
  case 1:
    pixel =
        data[(x >> 3) * 32 + ((x & 7) >> 1) + (y >> 3) * 32 * 4 + (y & 7) * 4];
    break;
  case 2: {
    pixel = data[(x >> 3) * 32 + ((x & 7) >> 1) + ((y >> 3) << 5) * 6 +
                 (y & 7) * 4];
    break;
  }
  case 3:
    pixel =
        data[(x >> 3) * 32 + ((x & 7) >> 1) + (y >> 3) * 32 * 8 + (y & 7) * 4];
    break;
  }
  return ((x & 1) ? (pixel >> 4) : (pixel & 15)) != 0;
}
