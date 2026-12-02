struct Canvas {
  char pad[44];
  int left, top, right, bottom, unused, step, radius, error;
};
extern "C" {
void target_02012e3c(Canvas *, int, int, int);
}

extern "C" int main_0201463c_usa_StepInsetBrushEllipse(Canvas *c) {
  int w = c->right - c->left, h = c->bottom - c->top;
  int ox = ((w + 1) & 1) == 0, oy = ((h + 1) & 1) == 0;
  int rx = w / 2, ry = h / 2, cx = (c->left + c->right) / 2,
      cy = (c->top + c->bottom) / 2;
  if (rx == ry && w <= 1) {
    target_02012e3c(c, cx, cy, 0);
    target_02012e3c(c, cx, cy + oy, 0);
    target_02012e3c(c, cx + ox, cy, 0);
    target_02012e3c(c, cx + ox, cy + oy, 0);
    return 1;
  }
  if (rx >= ry) {
    if (c->error < 0)
      c->error += 4 * c->step + 6;
    else
      c->error += 4 * c->step + 10 - 4 * c->radius--;
    int a = c->step * ry / rx, b = c->radius * ry / rx;
    target_02012e3c(c, ox + (c->radius + cx), oy + (a + cy), 0);
    target_02012e3c(c, ox + (c->step + cx), oy + (b + cy), 0);
    target_02012e3c(c, cx - c->step + 1, oy + (b + cy), 0);
    target_02012e3c(c, cx - c->radius + 1, oy + (a + cy), 0);
    target_02012e3c(c, cx - c->radius + 1, cy - a + 1, 0);
    target_02012e3c(c, cx - c->step + 1, cy - b + 1, 0);
    target_02012e3c(c, ox + (c->step + cx), cy - b + 1, 0);
    target_02012e3c(c, ox + (c->radius + cx), cy - a + 1, 0);
  } else {
    if (c->error < 0)
      c->error += 4 * c->step + 6;
    else
      c->error += 4 * c->step + 10 - 4 * c->radius--;
    int a = c->step * rx / ry, b = c->radius * rx / ry;
    target_02012e3c(c, ox + (b + cx), oy + (c->step + cy), 0);
    target_02012e3c(c, ox + (a + cx), oy + (c->radius + cy), 0);
    target_02012e3c(c, cx - a + 1, oy + (c->radius + cy), 0);
    target_02012e3c(c, cx - b + 1, oy + (c->step + cy), 0);
    target_02012e3c(c, cx - b + 1, cy - c->step + 1, 0);
    target_02012e3c(c, cx - a + 1, cy - c->radius + 1, 0);
    target_02012e3c(c, ox + (a + cx), cy - c->radius + 1, 0);
    target_02012e3c(c, ox + (b + cx), cy - c->step + 1, 0);
  }
  if (c->step >= c->radius)
    return 1;
  ++c->step;
  return 0;
}
