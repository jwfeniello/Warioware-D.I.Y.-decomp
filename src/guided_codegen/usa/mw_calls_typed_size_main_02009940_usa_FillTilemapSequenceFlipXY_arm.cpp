/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillTilemapSequenceFlipXY main_02009940_usa_FillTilemapSequenceFlipXY
#define GetTilemapCellAddress target_020099ec
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned short u16;
extern "C" u16 *GetTilemapCellAddress(Tilemap *, unsigned, unsigned);

/* FillTilemapSequence mirrored both ways: rows from the bottom up, each in
 * reverse order, with TILE_FLIP_X and TILE_FLIP_Y set. */
extern "C" void FillTilemapSequenceFlipXY(Tilemap *map, unsigned x, unsigned y, u16 tile,
                                          unsigned width, unsigned height) {
  tile |= TILE_FLIP_X | TILE_FLIP_Y;
  int cellBytes = TILEMAP_CELL_BYTES(map);
  if (cellBytes != 1 && cellBytes != 2)
    return;
  for (int row = height - 1; row >= 0; row--) {
    u16 *cell = GetTilemapCellAddress(map, x, y + row);
    tile += width;
    for (unsigned column = 0; column < width; column++)
      *cell++ = --tile;
    tile += width;
  }
}
