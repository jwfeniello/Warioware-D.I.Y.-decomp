/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTilemapCell main_020094f0_usa_cache_types
#define GetTilemapCellAddress target_020099ec
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned short u16;

u16 *GetTilemapCellAddress(Tilemap *map, unsigned x, int y);

/* Writes `value` to cell (x, y): a byte for an affine map, a halfword for
 * a text map. There is no bounds check. */
void SetTilemapCell(Tilemap *map, u16 x, int y, int value)
{
  u16 *cell;
  int cellBytes;
  cell = GetTilemapCellAddress(map, x, y);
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
      *cell = (u16) value;
      return;

    case 1:
      *((unsigned char *)(cell)) = value;
      return;

  }

}
