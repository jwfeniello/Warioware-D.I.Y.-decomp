/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTilemapCellByIndex main_0200962c_usa_related_routine
#define GetTilemapCellAddressByIndex target_020094d4
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned short u16;

extern u16 *GetTilemapCellAddressByIndex(Tilemap *map, unsigned index);

/* Returns the cell at position `index` of the cell buffer, counted in
 * cells from the start (GetTilemapCellAddressByIndex), or 0 when `index` is not
 * below the buffer's size. The bound is the size in bytes, so for a text
 * map it allows indexes past the end. */
int GetTilemapCellByIndex(Tilemap *map, unsigned index)
{
  int cellBytes;
  u16 *cell;
  u16 value;
  if (index >= ((unsigned) map->size))
  {
    return 0;
  }
  cell = GetTilemapCellAddressByIndex(map, index);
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
