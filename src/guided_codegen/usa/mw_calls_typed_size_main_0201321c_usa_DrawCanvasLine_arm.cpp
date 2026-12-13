/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCanvasLine main_0201321c_usa_DrawCanvasLine
#define Abs_020a7c54 target_020a7c54
#define SetCanvasPixel target_01ff89bc
/* NAMES END */
#include "wwdiy/canvas.h"

extern "C" int Abs_020a7c54(int);
extern "C" void SetCanvasPixel(CanvasBitmap *, int x, int y, int color);

/* Draws a one-pixel line from (x, y) to (endX, endY) in `color`
 * (Bresenham), both ends included. */
extern "C" void DrawCanvasLine(CanvasBitmap *canvas, int x, int y, int endX, int endY, int color) {
  int error;
  int dx = Abs_020a7c54(endX - x);
  int dy = Abs_020a7c54(endY - y);
  /* The step of the shorter axis: +1 when both coordinates grow; drawing
   * from the other end turns a line that falls on both axes into one
   * that grows on both. */
  int step = (x < endX && y < endY) ? 1 : -1;
  if (dx > dy) {
    /* Mostly horizontal: one pixel per column, from left to right. */
    if (x > endX) {
      int temp = x;
      x = endX;
      endX = temp;
      if (y > endY)
        step = 1;
      y = endY;
    }
    error = dx / 2;
    for (; x <= endX; ++x) {
      SetCanvasPixel(canvas, x, y, color);
      error -= dy;
      if (error < 0) {
        error += dx;
        y += step;
      }
    }
  } else {
    /* Mostly vertical: one pixel per row, from top to bottom. */
    if (y > endY) {
      int temp = y;
      y = endY;
      endY = temp;
      if (x > endX)
        step = 1;
      x = endX;
    }
    error = dy / 2;
    for (; y <= endY; ++y) {
      SetCanvasPixel(canvas, x, y, color);
      error -= dx;
      if (error < 0) {
        error += dy;
        x += step;
      }
    }
  }
}
