/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WritePackedTileRegion itcm_01ff8bc4_usa_WritePackedTileRegion
#define GetTilePixelAddress target_020080c8
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/canvas.h"

extern "C" u8 *GetTilePixelAddress(CanvasSurface *, int x, int y);

// The reverse of ReadPackedTileRegion: fills the tiles inside the clip
// rectangle from 4-bit tile data in `packed`. An 8-bit surface gets one
// pixel per byte, the low nibble first.
extern "C" void WritePackedTileRegion(CanvasSurface *surface, u8 *packed) {
  int tileY, firstTileX, endTileX, endTileY;
  firstTileX = surface->clipLeft / CANVAS_TILE;
  endTileX = surface->clipRight / CANVAS_TILE;
  tileY = surface->clipTop / CANVAS_TILE;
  endTileY = surface->clipBottom / CANVAS_TILE;
  u8 *pixels = GetTilePixelAddress(surface, surface->clipLeft, surface->clipTop);
  if (surface->format == CANVAS_4BPP) {
    for (; tileY < endTileY; ++tileY) {
      for (int tileX = firstTileX; tileX < endTileX; ++tileX) {
        for (int i = 0; i < CANVAS_TILE_BYTES_4BPP; ++i) {
          *pixels++ = *packed++;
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
        unsigned pair = *packed++;
        pixels[0] = pair & 15;
        pixels[1] = pair >> 4;
        pixels += 2;
      }
    }
    pixels += (firstTileX + (surface->widthTiles - endTileX)) * CANVAS_TILE_BYTES_8BPP;
  }
}
