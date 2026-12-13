/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyTilemapRectangle main_0200906c_usa_CopyTilemapRectangle
#define GetTilemapCell target_0200967c
#define SetTilemapCell target_020094f0
/* NAMES END */
#include "wwdiy/widget.h"
extern "C" {
unsigned GetTilemapCell(Tilemap *, unsigned, unsigned);
void SetTilemapCell(Tilemap *, unsigned, unsigned, unsigned);
}

/* Copies a width x height rectangle of `src`, from (srcX, srcY), into `dst`
 * at (x, y), clipped to the right and bottom edges of `dst`. */
extern "C" void CopyTilemapRectangle(Tilemap *dst, unsigned x, unsigned y, unsigned width,
                                     unsigned height, Tilemap *src, unsigned srcX,
                                     unsigned srcY) {
  if (width > dst->width - x)
    width = dst->width - x;
  if (height > dst->height - y)
    height = dst->height - y;
  for (unsigned row = 0; row < height; row++)
    for (unsigned column = 0; column < width; column++) {
      unsigned cell = GetTilemapCell(src, srcX + column, srcY + row);
      SetTilemapCell(dst, column + x, row + y, cell);
    }
}
