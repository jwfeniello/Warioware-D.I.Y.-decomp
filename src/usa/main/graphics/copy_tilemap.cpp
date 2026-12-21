#include "wwdiy/widget.h"
extern "C" {
unsigned GetTilemapCell(Tilemap *, unsigned, unsigned);
void SetTilemapCell(Tilemap *, unsigned, unsigned, unsigned);
}

/* Copies the whole of `src` into `dst` with its top left cell at (x, y),
 * leaving out the columns and rows that fall outside `dst`. */
extern "C" void CopyTilemap(Tilemap *dst, unsigned x, unsigned y, Tilemap *src) {
  for (unsigned row = 0; row < src->height; row++) {
    if (row + y >= dst->height)
      break;
    for (unsigned column = 0; column < src->width; column++) {
      if (column + x >= dst->width)
        break;
      unsigned cell = GetTilemapCell(src, column, row);
      SetTilemapCell(dst, column + x, row + y, cell);
    }
  }
}
