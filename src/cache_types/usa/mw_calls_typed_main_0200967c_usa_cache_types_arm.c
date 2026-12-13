/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTilemapCell main_0200967c_usa_cache_types
#define GetTilemapCellAddress target_020099ec
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned short u16;

u16 *GetTilemapCellAddress(Tilemap *map, unsigned x, int y);

/* Returns cell (x, y), or 0 outside the map. */
int GetTilemapCell(Tilemap *map, unsigned x, unsigned y)
{
  int cellBytes;
  u16 *cell;
  u16 value;
  if (x >= map->width)
  {
    return 0;
  }
  if (y >= map->height)
  {
    return 0;
  }
  cell = GetTilemapCellAddress(map, x, (int) y);
  value = 0;
  if (map->format == TILEMAP_AFFINE)
  {
    cellBytes = 1;
  }
  else
  {
    cellBytes = 2;
  }
  switch (cellBytes)
  {
    case 2:
      value = *cell;
      break;

    case 1:
      value = *((unsigned char *)(cell));
      break;

  }

  return (int) value;
}
