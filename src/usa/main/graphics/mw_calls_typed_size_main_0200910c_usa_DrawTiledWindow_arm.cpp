/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawTiledWindow main_0200910c_usa_DrawTiledWindow
#define GetTilemapCell target_0200967c
#define SetTilemapCell target_020094f0
/* NAMES END */
#include "wwdiy/widget.h"
extern "C" {
unsigned GetTilemapCell(Tilemap *, unsigned, unsigned);
void SetTilemapCell(Tilemap *, unsigned, unsigned, unsigned);
}

/* Inner cells of the frame, repeated: column or row 1 .. size - 2 of the
 * frame for position i of the window. */
#define INNER_COLUMN(i) (1 + (i) % (frame->width - 2))
#define INNER_ROW(i) (1 + (i) % (frame->height - 2))

/* Draws a width x height window at (x, y) into `dst` from the small
 * tilemap `frame`: its corners at the corners, its edges repeated along the
 * edges and its inner cells repeated over the inside. The right edge takes
 * its column from frame->height - 1 rather than width - 1, which is the
 * same cell only for a square frame. */
extern "C" void DrawTiledWindow(Tilemap *dst, unsigned x, unsigned y, unsigned width,
                                unsigned height, Tilemap *frame) {
  SetTilemapCell(dst, x, y, GetTilemapCell(frame, 0, 0));
  SetTilemapCell(dst, x + width - 1, y, GetTilemapCell(frame, frame->width - 1, 0));
  SetTilemapCell(dst, x, y + height - 1, GetTilemapCell(frame, 0, frame->height - 1));
  SetTilemapCell(dst, x + width - 1, y + height - 1,
                 GetTilemapCell(frame, frame->width - 1, frame->height - 1));
  for (unsigned i = 1; i < width - 1; i++) {
    SetTilemapCell(dst, x + i, y, GetTilemapCell(frame, INNER_COLUMN(i), 0));
    SetTilemapCell(dst, x + i, y + height - 1,
                   GetTilemapCell(frame, INNER_COLUMN(i), frame->height - 1));
  }
  for (unsigned j = 1; j < height - 1; j++) {
    SetTilemapCell(dst, x, y + j, GetTilemapCell(frame, 0, INNER_ROW(j)));
    SetTilemapCell(dst, x + width - 1, y + j,
                   GetTilemapCell(frame, frame->height - 1, INNER_ROW(j)));
  }
  for (unsigned j = 1; j < height - 1; j++)
    for (unsigned i = 1; i < width - 1; i++) {
      SetTilemapCell(dst, x + i, y + j, GetTilemapCell(frame, INNER_COLUMN(i), INNER_ROW(j)));
    }
}
