/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillCanvasRectangle main_02013a84_usa_FillCanvasRectangle
#define DrawCanvasLine target_0201321c
/* NAMES END */
extern "C" void DrawCanvasLine(void *, int, int, int, int, int);

extern "C" void FillCanvasRectangle(void *canvas, int left,
                                                      int top, int right,
                                                      int bottom, int color) {
  if (top > bottom) {
    int t = top;
    top = bottom;
    bottom = t;
  }
  for (; top <= bottom; ++top)
    DrawCanvasLine(canvas, left, top, right, top, color);
}
