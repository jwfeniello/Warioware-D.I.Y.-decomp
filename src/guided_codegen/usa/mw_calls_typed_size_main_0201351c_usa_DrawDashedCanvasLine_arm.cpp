extern "C" int target_020a7c54(int);
extern "C" void target_01ff89bc(void *, int, int, int);

extern "C" void main_0201351c_usa_DrawDashedCanvasLine(void *canvas, int x,
                                                       int y, int endX,
                                                       int endY, int first,
                                                       int second, int *phase) {
  int error;
  int dx = target_020a7c54(endX - x);
  int dy = target_020a7c54(endY - y);
  int sx = x < endX ? 1 : -1;
  int sy = y < endY ? 1 : -1;
  if (dx > dy) {
    error = dx / 2;
    for (;;) {
      target_01ff89bc(canvas, x, y, (--*phase & 4) ? first : second);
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
      target_01ff89bc(canvas, x, y, (--*phase & 4) ? first : second);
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
