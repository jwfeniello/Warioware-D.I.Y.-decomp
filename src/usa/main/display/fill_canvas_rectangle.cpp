#include "wwdiy/canvas.h"

extern "C" void DrawCanvasLine(CanvasBitmap *, int x, int y, int endX, int endY, int color);

/* Fills the rectangle from (left, top) to (right, bottom), all edges
 * included, with `color`: one DrawCanvasLine per row. Only the rows are
 * sorted; DrawCanvasLine accepts left > right. */
extern "C" void FillCanvasRectangle(CanvasBitmap *canvas, int left, int top,
                                    int right, int bottom, int color) {
  if (top > bottom) {
    int temp = top;
    top = bottom;
    bottom = temp;
  }
  for (; top <= bottom; ++top)
    DrawCanvasLine(canvas, left, top, right, top, color);
}
