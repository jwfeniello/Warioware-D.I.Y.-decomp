/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillTilemapSequenceFlipX main_020097fc_usa_FillTilemapSequenceFlipX
#define GetTilemapCellAddress target_020099ec
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned short u16;
extern "C" u16 *GetTilemapCellAddress(Tilemap *, unsigned, unsigned);

/* FillTilemapSequence mirrored left to right: each row takes its tiles in
 * reverse order, with TILE_FLIP_X set. */
extern "C" void FillTilemapSequenceFlipX(Tilemap *map, unsigned x, unsigned y, u16 tile,
                                         unsigned width, unsigned height) {
  tile |= TILE_FLIP_X;
  int cellBytes = TILEMAP_CELL_BYTES(map);
  if (cellBytes != 1 && cellBytes != 2)
    return;
  for (unsigned row = 0; row < height; row++) {
    u16 *cell = GetTilemapCellAddress(map, x, y + row);
    tile += width;
    for (unsigned column = 0; column < width; column++)
      *cell++ = --tile;
    tile += width;
  }
}
