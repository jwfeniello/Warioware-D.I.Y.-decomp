/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillTilemapSequenceFlipY main_020098a8_usa_FillTilemapSequenceFlipY
#define GetTilemapCellAddress target_020099ec
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned short u16;
extern "C" u16 *GetTilemapCellAddress(Tilemap *, unsigned, unsigned);

/* FillTilemapSequence mirrored top to bottom: the rows are filled from the
 * bottom up, with TILE_FLIP_Y set. */
extern "C" void FillTilemapSequenceFlipY(Tilemap *map, unsigned x, unsigned y, u16 tile,
                                         unsigned width, unsigned height) {
  tile |= TILE_FLIP_Y;
  int cellBytes = TILEMAP_CELL_BYTES(map);
  if (cellBytes != 1 && cellBytes != 2)
    return;
  for (int row = height - 1; row >= 0; row--) {
    u16 *cell = GetTilemapCellAddress(map, x, y + row);
    for (unsigned column = 0; column < width; column++)
      *cell++ = tile++;
  }
}
