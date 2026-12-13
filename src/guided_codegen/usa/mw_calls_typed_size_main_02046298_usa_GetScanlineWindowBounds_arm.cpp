/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetScanlineWindowBounds main_02046298_usa_GetScanlineWindowBounds
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
typedef unsigned short u16;

/* Gives the bounding box of the mask's shape in the buffer drawn this
 * frame: for a rectangle (MASK_SHAPE_RECT) the first and last non-empty
 * rows and the first row's left and right; for the other shapes the
 * first row's left and right over the whole height, and when the mask has
 * a row target it sets up the per-scanline transfer of the rows after the
 * first (gMenuDisplayWindows.transfer*). (0, 0, 0, 192) when the shape is
 * not drawn. */
extern "C" void
GetScanlineWindowBounds(MenuMask *mask, int *leftOut, int *topOut,
                                          int *rightOut, int *bottomOut) {
  int left = 0, right = 0, top = 0, bottom = MASK_ROWS;
  if (MASK_BITS(mask)->enabled) {
    int y;
    int buffer = mask->buffer;
    if (mask->shape == MASK_SHAPE_RECT) {
      int offset = buffer * sizeof(mask->rows[0]);
      /* The buffer addressed as a byte offset from the mask, and the row
       * read twice: rows[buffer][y] compiles differently. */
      u8 *base = (u8 *)mask + offset;
      for (y = 0; y < MASK_ROWS; y++) {
        if (((MenuMask *)base)->rows[0][y]) {
          u16 packed = *(u16 *)((u8 *)mask + 0xd8 + offset + y * 2);
          left = (packed >> 8) & 255;
          right = packed & 255;
          top = y;
          break;
        }
      }
      for (++y; y < MASK_ROWS; y++) {
        if (!((MenuMask *)base)->rows[0][y]) {
          bottom = y;
          break;
        }
      }
      if (y == MASK_ROWS)
        bottom = MASK_ROWS;
    } else {
      if (mask->rowTarget) {
        gMenuDisplayWindows.transferSource =
            &mask->rows[buffer][1];
        gMenuDisplayWindows.transferTarget = mask->rowTarget;
        gMenuDisplayWindows.transferMode = 2;
        gMenuDisplayWindows.transfer259 = 1;
        gMenuDisplayWindows.transferOn = 1;
      }
      y = mask->rows[buffer][0];
      left = (y >> 8) & 255;
      right = y & 255;
    }
  }
  *leftOut = left;
  *topOut = top;
  *rightOut = right;
  *bottomOut = bottom;
}
