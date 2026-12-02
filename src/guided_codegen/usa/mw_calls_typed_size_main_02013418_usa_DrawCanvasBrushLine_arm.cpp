extern "C" int target_020a7c54(int);
extern "C" void target_02012e3c(void *, int, int, int);

extern "C" void main_02013418_usa_DrawCanvasBrushLine(void *canvas, int x,
                                                      int y, int endX, int endY,
                                                      int color) {
  int error;
  int dx = target_020a7c54(endX - x);
  int dy = target_020a7c54(endY - y);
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
      target_02012e3c(canvas, x, y, color);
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
      target_02012e3c(canvas, x, y, color);
      error -= dx;
      if (error < 0) {
        error += dy;
        x += step;
      }
    }
  }
}
