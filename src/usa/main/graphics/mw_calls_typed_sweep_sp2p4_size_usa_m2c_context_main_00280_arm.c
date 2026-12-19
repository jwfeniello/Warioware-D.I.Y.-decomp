/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AddTilemapCellPalette main_020096dc_usa_m2c_context_sweep_sp2p4_natural_s
#define GetTilemapCellAddress target_020099ec
/* NAMES END */
#include "wwdiy/widget.h"

unsigned short *GetTilemapCellAddress();

/* Adds `palette` to the palette number of the cell (x, y), which must be 0 or
 * leave room for the sum. The cells of affine maps have none. */
void AddTilemapCellPalette(Tilemap *map, unsigned int x, int y, int palette) {
    int cellBytes;
    unsigned short *cell;

    cell = GetTilemapCellAddress(map, x, y);
    if (map->format == TILEMAP_AFFINE) {
        cellBytes = 1;
    } else {
        cellBytes = 2;
    }
    switch (cellBytes) {
    case 1:
        return;
    case 2:
        *cell += palette << TILE_PALETTE_SHIFT;
        return;
    }
}
