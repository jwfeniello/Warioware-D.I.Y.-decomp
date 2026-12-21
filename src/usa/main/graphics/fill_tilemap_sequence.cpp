#include "wwdiy/widget.h"
typedef unsigned short u16;
extern "C" u16 *GetTilemapCellAddress(Tilemap *, unsigned, unsigned);

/* Fills a width x height rectangle at (x, y) with consecutive cells,
 * `tile`, tile + 1, ..., row by row. The cells are written as 16-bit
 * entries whatever the map's format. */
extern "C" void FillTilemapSequence(Tilemap *map, unsigned x, unsigned y, u16 tile,
                                    unsigned width, unsigned height) {
  int cellBytes = TILEMAP_CELL_BYTES(map);
  if (cellBytes != 1 && cellBytes != 2)
    return;
  for (unsigned row = 0; row < height; row++) {
    u16 *cell = GetTilemapCellAddress(map, x, y + row);
    for (unsigned column = 0; column < width; column++)
      *cell++ = tile++;
  }
}
