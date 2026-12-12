/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitCanvasShapeBounds main_02014218_usa_InitCanvasShapeBounds
/* NAMES END */
struct Bounds {
  char pad[44];
  int left, top, right, bottom, unknown, step, radius, error;
};

extern "C" void InitCanvasShapeBounds(Bounds *b, int left,
                                                        int top, int right,
                                                        int bottom) {
  if (left > right) {
    int t = left;
    left = right;
    right = t;
  }
  if (top > bottom) {
    int t = top;
    top = bottom;
    bottom = t;
  }
  b->left = left;
  b->top = top;
  b->right = right;
  b->bottom = bottom;
  int w = b->right - b->left;
  int rx = w / 2;
  int h = b->bottom - b->top;
  int ry = h / 2;
  b->step = 0;
  if (rx >= ry) {
    b->error = -w;
    b->radius = rx;
  } else {
    b->error = -h;
    b->radius = ry;
  }
}
