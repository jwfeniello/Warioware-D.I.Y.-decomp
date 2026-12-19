/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTilemapFormatAndSize main_02008ddc_usa_context
#define AllocateTileBuffer target_02008d08
/* NAMES END */
#include "wwdiy/widget.h"

void AllocateTileBuffer();

/* Gives a tilemap its size (enum TilemapSize) and format (TILEMAP_TEXT or
 * TILEMAP_AFFINE) and allocates its cells. */
void SetTilemapFormatAndSize(Tilemap *map, short size, int format) {
    map->format = format;
    AllocateTileBuffer(map, (unsigned int)size);
}
