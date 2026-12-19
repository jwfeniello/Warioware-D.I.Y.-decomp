/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawDashedCanvasEllipse main_02013c70_usa_DrawDashedCanvasEllipse
#define SetCanvasPixel target_01ff89bc
/* NAMES END */
extern "C" void SetCanvasPixel(void *, int, int, int);

/* Draws an ellipse inside a box as a dashed line of two colours, four pixels
 * each. `phase` counts on over the pixels drawn, so that the dashes go on from
 * one call to the next. */
extern "C" void DrawDashedCanvasEllipse(void *c, int left,
                                                          int top, int right,
                                                          int bottom, int first,
                                                          int second,
                                                          int *phase) {
  int cy;
  if (left > right) {
    int t = left;
    left = right;
    right = t;
  }
  if (top > bottom) {
    cy = top;
    top = bottom;
    bottom = cy;
  }
  int w = right - left;
  int ox = ((w + 1) & 1) == 0;
  cy = (top + bottom) / 2;
  int cx = (left + right) / 2;
  int rx = w / 2;
  right = bottom - top;
  int oy = ((right + 1) & 1) == 0;
  int ry = right / 2;
  if (rx == ry && w <= 1) {
    SetCanvasPixel(c, cx, cy, ((*phase & 4) ? first : second));
    SetCanvasPixel(c, cx, cy + oy, ((*phase & 4) ? first : second));
    SetCanvasPixel(c, cx + ox, cy, ((*phase & 4) ? first : second));
    SetCanvasPixel(c, cx + ox, cy + oy, ((*phase & 4) ? first : second));
    return;
  }
  if (rx >= ry) {
    int error = -w;
    int step = 0;
    int divisor = rx;
    for (; step <= rx; ++step) {
      if (error >= 0) {
        error += 4 * step + 10 - 4 * rx--;
      } else {
        error += 4 * step + 6;
      }
      --*phase;
      int a = step * ry / divisor, b = rx * ry / divisor;
      SetCanvasPixel(c, ox + (rx + cx), oy + (a + cy),
                      ((*phase & 4) ? first : second));
      SetCanvasPixel(c, ox + (step + cx), oy + (b + cy),
                      ((*phase & 4) ? first : second));
      SetCanvasPixel(c, cx - step, oy + (b + cy),
                      ((*phase & 4) ? first : second));
      SetCanvasPixel(c, cx - rx, oy + (a + cy),
                      ((*phase & 4) ? first : second));
      SetCanvasPixel(c, cx - rx, cy - a, ((*phase & 4) ? first : second));
      SetCanvasPixel(c, cx - step, cy - b, ((*phase & 4) ? first : second));
      SetCanvasPixel(c, ox + (step + cx), cy - b,
                      ((*phase & 4) ? first : second));
      SetCanvasPixel(c, ox + (rx + cx), cy - a,
                      ((*phase & 4) ? first : second));
    }
  } else {
    int step = 0;
    int error = -right;
    int divisor = ry;
    for (; step <= ry; ++step) {
      if (error >= 0) {
        error += 4 * step + 10 - 4 * ry--;
      } else {
        error += 4 * step + 6;
      }
      --*phase;
      int a = step * rx / divisor, b = ry * rx / divisor;
      SetCanvasPixel(c, ox + (b + cx), oy + (step + cy),
                      ((*phase & 4) ? first : second));
      SetCanvasPixel(c, ox + (a + cx), oy + (ry + cy),
                      ((*phase & 4) ? first : second));
      SetCanvasPixel(c, cx - a, oy + (ry + cy),
                      ((*phase & 4) ? first : second));
      SetCanvasPixel(c, cx - b, oy + (step + cy),
                      ((*phase & 4) ? first : second));
      SetCanvasPixel(c, cx - b, cy - step, ((*phase & 4) ? first : second));
      SetCanvasPixel(c, cx - a, cy - ry, ((*phase & 4) ? first : second));
      SetCanvasPixel(c, ox + (a + cx), cy - ry,
                      ((*phase & 4) ? first : second));
      SetCanvasPixel(c, ox + (b + cx), cy - step,
                      ((*phase & 4) ? first : second));
    }
  }
}