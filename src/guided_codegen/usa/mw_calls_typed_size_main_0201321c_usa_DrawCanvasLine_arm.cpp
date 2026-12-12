/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCanvasLine main_0201321c_usa_DrawCanvasLine
#define Abs_020a7c54 target_020a7c54
#define SetCanvasPixel target_01ff89bc
/* NAMES END */
extern "C" int Abs_020a7c54(int);
extern "C" void SetCanvasPixel(void *, int, int, int);

extern "C" void DrawCanvasLine(void *canvas, int x, int y,
                                                 int endX, int endY,
                                                 int color) {
  int error;
  int dx = Abs_020a7c54(endX - x);
  int dy = Abs_020a7c54(endY - y);
  int step = (x < endX && y < endY) ? 1 : -1;
  if (dx > dy) {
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
