#include "wwdiy/widget.h"

void AllocateTilemapCells();

/* Gives a tilemap its size (enum TilemapSize) and format (TILEMAP_TEXT or
 * TILEMAP_AFFINE) and allocates its cells. */
void SetTilemapFormatAndSize(Tilemap *map, short size, int format) {
    map->format = format;
    AllocateTilemapCells(map, (unsigned int)size);
}
