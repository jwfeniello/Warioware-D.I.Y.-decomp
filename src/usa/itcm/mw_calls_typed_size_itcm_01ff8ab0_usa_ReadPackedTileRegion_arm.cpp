/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadPackedTileRegion itcm_01ff8ab0_usa_ReadPackedTileRegion
#define GetTilePixelAddress target_020080c8
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/canvas.h"

extern "C" u8 *GetTilePixelAddress(CanvasSurface *, int x, int y);

// Copies the tiles inside the clip rectangle into `packed` as 4-bit tile
// data, row of tiles by row of tiles. An 8-bit surface is packed two pixels
// to a byte, the first in the low nibble.
extern "C" void ReadPackedTileRegion(CanvasSurface *surface, u8 *packed) {
  if (!packed)
    return;
  int tileY, firstTileX, endTileX, endTileY;
  firstTileX = surface->clipLeft / CANVAS_TILE;
  endTileX = surface->clipRight / CANVAS_TILE;
  tileY = surface->clipTop / CANVAS_TILE;
  endTileY = surface->clipBottom / CANVAS_TILE;
  u8 *pixels = GetTilePixelAddress(surface, surface->clipLeft, surface->clipTop);
  if (!pixels)
    return;
  if (surface->format == CANVAS_4BPP) {
    for (; tileY < endTileY; ++tileY) {
      for (int tileX = firstTileX; tileX < endTileX; ++tileX) {
        for (int i = 0; i < CANVAS_TILE_BYTES_4BPP; ++i) {
          *packed++ = *pixels++;
        }
      }
      // Skip the tiles of this row outside the rectangle.
      pixels += (firstTileX + (surface->widthTiles - endTileX)) * CANVAS_TILE_BYTES_4BPP;
    }
    return;
  }
  for (; tileY < endTileY; ++tileY) {
    for (int tileX = firstTileX; tileX < endTileX; ++tileX) {
      for (int i = 0; i < CANVAS_TILE_BYTES_4BPP; ++i) {
        u8 pair = pixels[0] | (pixels[1] << 4);
        pixels += 2;
        *packed++ = pair;
      }
    }
    pixels += (firstTileX + (surface->widthTiles - endTileX)) * CANVAS_TILE_BYTES_8BPP;
  }
}
