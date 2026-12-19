/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTilemapCellPalette main_0200952c_usa_m2c_context_sweep_sp2p4_natural
#define GetTilemapCellAddress target_020099ec
/* NAMES END */
#include "wwdiy/widget.h"

unsigned short *GetTilemapCellAddress();

/* Sets the palette of the cell (x, y). The cells of affine maps (one byte)
 * have none. */
void SetTilemapCellPalette(Tilemap *map, unsigned int x, int y, int palette) {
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
        *cell = (*cell & ~TILE_PALETTE_MASK) | ((palette << TILE_PALETTE_SHIFT) & TILE_PALETTE_MASK);
        return;
    }
}
