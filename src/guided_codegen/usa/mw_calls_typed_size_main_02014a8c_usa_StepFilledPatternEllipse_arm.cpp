struct Canvas {
  char pad[44];
  int left, top, right, bottom, unused, step, radius, error;
};
extern "C" {
void target_02012dc8(Canvas *, int, int);
void target_02013320(Canvas *, int, int, int, int);
}

extern "C" int main_02014a8c_usa_StepFilledPatternEllipse(Canvas *c) {
  int w = c->right - c->left, h = c->bottom - c->top;
  int ox = ((w + 1) & 1) == 0, oy = ((h + 1) & 1) == 0;
  int rx = w / 2, ry = h / 2, cx = (c->left + c->right) / 2,
      cy = (c->top + c->bottom) / 2;
  if (rx == ry && w <= 1) {
    target_02012dc8(c, cx, cy);
    target_02012dc8(c, cx, cy + oy);
    target_02012dc8(c, cx + ox, cy);
    target_02012dc8(c, cx + ox, cy + oy);
    return 1;
  }
  if (rx >= ry) {
    if (c->error < 0)
      c->error += 4 * c->step + 6;
    else
      c->error += 4 * c->step + 10 - 4 * c->radius--;
    int a = c->step * ry / rx, b = c->radius * ry / rx;
    target_02013320(c, ox + (c->radius + cx), oy + (a + cy), cx - c->radius,
                    oy + (a + cy));
    target_02013320(c, ox + (c->step + cx), oy + (b + cy), cx - c->step,
                    oy + (b + cy));
    target_02013320(c, cx - c->radius, cy - a, ox + (c->radius + cx), cy - a);
    target_02013320(c, cx - c->step, cy - b, ox + (c->step + cx), cy - b);
  } else {
    if (c->error < 0)
      c->error += 4 * c->step + 6;
    else
      c->error += 4 * c->step + 10 - 4 * c->radius--;
    int a = c->step * rx / ry, b = c->radius * rx / ry;
    target_02013320(c, ox + (b + cx), oy + (c->step + cy), cx - b,
                    oy + (c->step + cy));
    target_02013320(c, ox + (a + cx), oy + (c->radius + cy), cx - a,
                    oy + (c->radius + cy));
    target_02013320(c, cx - a, cy - c->radius, ox + (a + cx), cy - c->radius);
    target_02013320(c, cx - b, cy - c->step, ox + (b + cx), cy - c->step);
  }
  if (c->step >= c->radius)
    return 1;
  ++c->step;
  return 0;
}
