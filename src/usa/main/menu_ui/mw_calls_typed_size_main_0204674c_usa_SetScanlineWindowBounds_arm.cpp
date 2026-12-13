/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMaskRowPair main_0204674c_usa_SetScanlineWindowBounds
#define ClampInt_02046814 target_02046814
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
extern "C" void ClampInt_02046814(int *, int, int);

/* Writes one pair of rows of the mask's shape: the rows `distance` above
 * and below y get the span x - halfWidth to x + halfWidth (clamped to the
 * screen) in the buffer drawn this frame; rows off the screen are
 * skipped. */
extern "C" void
SetMaskRowPair(MenuMask *mask, int distance, int x, int y,
                                          unsigned short halfWidth) {
  int left = x - halfWidth;
  ClampInt_02046814(&left, 0, MASK_SCREEN_WIDTH - 1);
  int right = x + halfWidth;
  ClampInt_02046814(&right, 1, MASK_SCREEN_WIDTH - 1);
  int top = y - distance, bottom = y + distance;
  if (top >= 0 && top < MASK_ROWS) {
    mask->rows[mask->buffer][top] = ((unsigned)left << 24 >> 16) | (right & 255);
  }
  if (bottom >= 0 && bottom < MASK_ROWS) {
    mask->rows[mask->buffer][bottom] = ((unsigned)left << 24 >> 16) | (right & 255);
  }
}
