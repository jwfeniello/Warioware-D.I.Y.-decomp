/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawDashedCanvasLine main_0201351c_usa_DrawDashedCanvasLine
#define Abs_020a7c54 target_020a7c54
#define SetCanvasPixel target_01ff89bc
/* NAMES END */
extern "C" int Abs_020a7c54(int);
extern "C" void SetCanvasPixel(void *, int, int, int);

extern "C" void DrawDashedCanvasLine(void *canvas, int x,
                                                       int y, int endX,
                                                       int endY, int first,
                                                       int second, int *phase) {
  int error;
  int dx = Abs_020a7c54(endX - x);
  int dy = Abs_020a7c54(endY - y);
  int sx = x < endX ? 1 : -1;
  int sy = y < endY ? 1 : -1;
  if (dx > dy) {
    error = dx / 2;
    for (;;) {
      SetCanvasPixel(canvas, x, y, (--*phase & 4) ? first : second);
      error -= dy;
      if (error < 0) {
        error += dx;
        y += sy;
      }
      if (x == endX)
        break;
      x += sx;
    }
  } else {
    error = dy / 2;
    for (;;) {
      SetCanvasPixel(canvas, x, y, (--*phase & 4) ? first : second);
      error -= dx;
      if (error < 0) {
        error += dy;
        x += sx;
      }
      if (y == endY)
        break;
      y += sy;
    }
  }
}
