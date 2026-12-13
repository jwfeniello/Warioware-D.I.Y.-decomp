/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawDashedCanvasLine main_0201351c_usa_DrawDashedCanvasLine
#define Abs_020a7c54 target_020a7c54
#define SetCanvasPixel target_01ff89bc
/* NAMES END */
#include "wwdiy/canvas.h"

extern "C" int Abs_020a7c54(int);
extern "C" void SetCanvasPixel(CanvasBitmap *, int x, int y, int color);

/* Bit of the dash counter that picks the colour: dashes of 4 pixels. */
#define DASH_BIT 4

/* Draws a dashed one-pixel line from (x, y) to (endX, endY), both ends
 * included, in the order given: each pixel decrements *phase and takes
 * `color` while bit 2 of it is set, else `otherColor`, so the two colours
 * alternate every 4 pixels and the dashes continue from one line to the
 * next (DrawDashedCanvasRectangle passes the same counter to its four
 * sides). Probably the marching outline of a selection. */
extern "C" void DrawDashedCanvasLine(CanvasBitmap *canvas, int x, int y,
                                     int endX, int endY, int color,
                                     int otherColor, int *phase) {
  int error;
  int dx = Abs_020a7c54(endX - x);
  int dy = Abs_020a7c54(endY - y);
  int stepX = x < endX ? 1 : -1;
  int stepY = y < endY ? 1 : -1;
  if (dx > dy) {
    error = dx / 2;
    for (;;) {
      SetCanvasPixel(canvas, x, y, (--*phase & DASH_BIT) ? color : otherColor);
      error -= dy;
      if (error < 0) {
        error += dx;
        y += stepY;
      }
      if (x == endX)
        break;
      x += stepX;
    }
  } else {
    error = dy / 2;
    for (;;) {
      SetCanvasPixel(canvas, x, y, (--*phase & DASH_BIT) ? color : otherColor);
      error -= dx;
      if (error < 0) {
        error += dy;
        x += stepX;
      }
      if (y == endY)
        break;
      y += stepY;
    }
  }
}
