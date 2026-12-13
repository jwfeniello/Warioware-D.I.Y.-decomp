/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTilemapCellAddress main_020099ec_usa_GetTilemapCellAddress
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned char u8;

#define CELLS ((u8 *)map->cells)
#define CELL_BYTES TILEMAP_CELL_BYTES(map)

/* Returns the address of cell (x, y). A map up to 32 cells wide is stored
 * row by row; a wider one as TILEMAP_BLOCK_WIDTH-wide blocks of its full
 * height one after another, the last block only as wide as the remaining
 * columns (width % 32). The block offset keeps the height in a local and
 * multiplies it in this order; other orders compile differently. */
extern "C" u8 *GetTilemapCellAddress(Tilemap *map, unsigned x, unsigned y) {
  if (map->width <= TILEMAP_BLOCK_WIDTH)
    return CELLS + x * CELL_BYTES + (y * CELL_BYTES) * map->width;
  if (map->width / TILEMAP_BLOCK_WIDTH <= x / TILEMAP_BLOCK_WIDTH) {
    unsigned height = map->height;
    return CELLS + (x % TILEMAP_BLOCK_WIDTH) * CELL_BYTES
        + (y * CELL_BYTES) * (map->width % TILEMAP_BLOCK_WIDTH)
        + (x / TILEMAP_BLOCK_WIDTH) * (CELL_BYTES * (height * TILEMAP_BLOCK_WIDTH));
  }
  {
    unsigned height = map->height;
    return CELLS + (x % TILEMAP_BLOCK_WIDTH) * CELL_BYTES + (y * CELL_BYTES) * TILEMAP_BLOCK_WIDTH
        + (x / TILEMAP_BLOCK_WIDTH) * (CELL_BYTES * (height * TILEMAP_BLOCK_WIDTH));
  }
}
