/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocTilemapBuffer main_02008cb4_usa_ast
#define AllocWithFlags target_02002730
#define ReleaseTileBuffer target_02008dec
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned short u16;

void *AllocWithFlags(unsigned int size, int flags);
void ReleaseTileBuffer(Tilemap *map);

/* Frees the map's cells and allocates new ones for width x height cells
 * of the map's format. */
void AllocTilemapBuffer(Tilemap *map, u16 width, u16 height)
{
  int cells;
  int cellBytes;
  ReleaseTileBuffer(map);
  map->width = width;
  map->height = height;
  if (map->format == TILEMAP_AFFINE)
  {
    cellBytes = 1;
  }
  else
  {
    cellBytes = 2;
  }
  /* The product goes through a local first; written in one expression it
   * compiles differently. */
  cells = map->width * map->height;
  map->size = (u16) (cells * cellBytes);
  map->cells = AllocWithFlags(map->size, 0);
}
