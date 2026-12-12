/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepInsetBrushEllipse main_0201463c_usa_StepInsetBrushEllipse
#define StampCanvasBrush target_02012e3c
/* NAMES END */
struct Canvas {
  char pad[44];
  int left, top, right, bottom, unused, step, radius, error;
};
extern "C" {
void StampCanvasBrush(Canvas *, int, int, int);
}

extern "C" int StepInsetBrushEllipse(Canvas *c) {
  int w = c->right - c->left, h = c->bottom - c->top;
  int ox = ((w + 1) & 1) == 0, oy = ((h + 1) & 1) == 0;
  int rx = w / 2, ry = h / 2, cx = (c->left + c->right) / 2,
      cy = (c->top + c->bottom) / 2;
  if (rx == ry && w <= 1) {
    StampCanvasBrush(c, cx, cy, 0);
    StampCanvasBrush(c, cx, cy + oy, 0);
    StampCanvasBrush(c, cx + ox, cy, 0);
    StampCanvasBrush(c, cx + ox, cy + oy, 0);
    return 1;
  }
  if (rx >= ry) {
    if (c->error < 0)
      c->error += 4 * c->step + 6;
    else
      c->error += 4 * c->step + 10 - 4 * c->radius--;
    int a = c->step * ry / rx, b = c->radius * ry / rx;
    StampCanvasBrush(c, ox + (c->radius + cx), oy + (a + cy), 0);
    StampCanvasBrush(c, ox + (c->step + cx), oy + (b + cy), 0);
    StampCanvasBrush(c, cx - c->step + 1, oy + (b + cy), 0);
    StampCanvasBrush(c, cx - c->radius + 1, oy + (a + cy), 0);
    StampCanvasBrush(c, cx - c->radius + 1, cy - a + 1, 0);
    StampCanvasBrush(c, cx - c->step + 1, cy - b + 1, 0);
    StampCanvasBrush(c, ox + (c->step + cx), cy - b + 1, 0);
    StampCanvasBrush(c, ox + (c->radius + cx), cy - a + 1, 0);
  } else {
    if (c->error < 0)
      c->error += 4 * c->step + 6;
    else
      c->error += 4 * c->step + 10 - 4 * c->radius--;
    int a = c->step * rx / ry, b = c->radius * rx / ry;
    StampCanvasBrush(c, ox + (b + cx), oy + (c->step + cy), 0);
    StampCanvasBrush(c, ox + (a + cx), oy + (c->radius + cy), 0);
    StampCanvasBrush(c, cx - a + 1, oy + (c->radius + cy), 0);
    StampCanvasBrush(c, cx - b + 1, oy + (c->step + cy), 0);
    StampCanvasBrush(c, cx - b + 1, cy - c->step + 1, 0);
    StampCanvasBrush(c, cx - a + 1, cy - c->radius + 1, 0);
    StampCanvasBrush(c, ox + (a + cx), cy - c->radius + 1, 0);
    StampCanvasBrush(c, ox + (b + cx), cy - c->step + 1, 0);
  }
  if (c->step >= c->radius)
    return 1;
  ++c->step;
  return 0;
}
