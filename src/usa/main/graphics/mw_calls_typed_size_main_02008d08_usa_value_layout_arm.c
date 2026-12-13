/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocateTileBuffer main_02008d08_usa_value_layout
#define ReleaseTileBuffer target_02008dec
#define AllocWithFlags target_02002730
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned short u16;

void *AllocWithFlags(unsigned int size, int flags);
void ReleaseTileBuffer(Tilemap *map);

/* Frees the map's cells and allocates new ones for one of the BG screen
 * sizes (enum TilemapSize) in the map's format. Size 6 and unknown sizes
 * keep the width and height ReleaseTileBuffer left (0). */
void AllocateTileBuffer(Tilemap *map, unsigned int screenSize) {
    int cellBytes;

    ReleaseTileBuffer(map);
    switch (screenSize) {
    case 6:
    default:
        break;
    case TILEMAP_SIZE_16x16:
        map->width = 16;
        map->height = 16;
        break;
    case TILEMAP_SIZE_32x32:
        map->width = 32;
        map->height = 32;
        break;
    case TILEMAP_SIZE_32x64:
        map->width = 32;
        map->height = 64;
        break;
    case TILEMAP_SIZE_64x32:
        map->width = 64;
        map->height = 32;
        break;
    case TILEMAP_SIZE_64x64:
        map->width = 64;
        map->height = 64;
        break;
    case TILEMAP_SIZE_128x128:
        map->width = 128;
        map->height = 128;
        break;
    }
    if (map->format == TILEMAP_AFFINE) {
        cellBytes = 1;
    } else {
        cellBytes = 2;
    }
    {
        /* The size goes through two locals; computed in one expression it
         * compiles differently. */
        int cells = map->width * map->height;
        int size = cells * cellBytes;
        map->size = (u16) size;
    }
    map->cells = AllocWithFlags(map->size, 0);
}
