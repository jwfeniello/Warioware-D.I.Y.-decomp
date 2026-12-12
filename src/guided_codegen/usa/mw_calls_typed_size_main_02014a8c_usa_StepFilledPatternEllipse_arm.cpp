/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepFilledPatternEllipse main_02014a8c_usa_StepFilledPatternEllipse
#define DrawCanvasPatternLine target_02013320
#define DrawPatternPixel target_02012dc8
/* NAMES END */
struct Canvas {
  char pad[44];
  int left, top, right, bottom, unused, step, radius, error;
};
extern "C" {
void DrawPatternPixel(Canvas *, int, int);
void DrawCanvasPatternLine(Canvas *, int, int, int, int);
}

extern "C" int StepFilledPatternEllipse(Canvas *c) {
  int w = c->right - c->left, h = c->bottom - c->top;
  int ox = ((w + 1) & 1) == 0, oy = ((h + 1) & 1) == 0;
  int rx = w / 2, ry = h / 2, cx = (c->left + c->right) / 2,
      cy = (c->top + c->bottom) / 2;
  if (rx == ry && w <= 1) {
    DrawPatternPixel(c, cx, cy);
    DrawPatternPixel(c, cx, cy + oy);
    DrawPatternPixel(c, cx + ox, cy);
    DrawPatternPixel(c, cx + ox, cy + oy);
    return 1;
  }
  if (rx >= ry) {
    if (c->error < 0)
      c->error += 4 * c->step + 6;
    else
      c->error += 4 * c->step + 10 - 4 * c->radius--;
    int a = c->step * ry / rx, b = c->radius * ry / rx;
    DrawCanvasPatternLine(c, ox + (c->radius + cx), oy + (a + cy), cx - c->radius,
                    oy + (a + cy));
    DrawCanvasPatternLine(c, ox + (c->step + cx), oy + (b + cy), cx - c->step,
                    oy + (b + cy));
    DrawCanvasPatternLine(c, cx - c->radius, cy - a, ox + (c->radius + cx), cy - a);
    DrawCanvasPatternLine(c, cx - c->step, cy - b, ox + (c->step + cx), cy - b);
  } else {
    if (c->error < 0)
      c->error += 4 * c->step + 6;
    else
      c->error += 4 * c->step + 10 - 4 * c->radius--;
    int a = c->step * rx / ry, b = c->radius * rx / ry;
    DrawCanvasPatternLine(c, ox + (b + cx), oy + (c->step + cy), cx - b,
                    oy + (c->step + cy));
    DrawCanvasPatternLine(c, ox + (a + cx), oy + (c->radius + cy), cx - a,
                    oy + (c->radius + cy));
    DrawCanvasPatternLine(c, cx - a, cy - c->radius, ox + (a + cx), cy - c->radius);
    DrawCanvasPatternLine(c, cx - b, cy - c->step, ox + (b + cx), cy - c->step);
  }
  if (c->step >= c->radius)
    return 1;
  ++c->step;
  return 0;
}
