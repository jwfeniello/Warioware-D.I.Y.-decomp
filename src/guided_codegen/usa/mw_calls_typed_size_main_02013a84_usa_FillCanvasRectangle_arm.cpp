extern "C" void target_0201321c(void *, int, int, int, int, int);

extern "C" void main_02013a84_usa_FillCanvasRectangle(void *canvas, int left,
                                                      int top, int right,
                                                      int bottom, int color) {
  if (top > bottom) {
    int t = top;
    top = bottom;
    bottom = t;
  }
  for (; top <= bottom; ++top)
    target_0201321c(canvas, left, top, right, top, color);
}
