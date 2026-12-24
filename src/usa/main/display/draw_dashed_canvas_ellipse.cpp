#include "wwdiy/canvas.h"

extern "C" void SetCanvasPixel(CanvasBitmap *, int x, int y, int color);

#define DASH_COLOR (*phase & 4 ? first : second)

#pragma always_inline on
/* A distance along one axis, scaled to the other radius. */
static inline int Scale(int value, int to, long from) { return value * to / from; }
/* Draws an ellipse inside a box as a dashed line of two colours, four pixels
 * each. `phase` counts on over the pixels drawn, so that the dashes go on from
 * one call to the next. The outline is that of StepBrushEllipse. */
extern "C" void DrawDashedCanvasEllipse(CanvasBitmap *canvas, int left, int top, int right, int bottom, int first,
                                        int second, int *phase) {
  if (left > right) {
    int temp = left;
    left = right;
    right = temp;
  }
  if (top > bottom) {
    int temp = top;
    top = bottom;
    bottom = temp;
  }
  int width = right - left;
  int height = bottom - top;
  int shiftX = ((width + 1) & 1) == 0;
  int shiftY = ((height + 1) & 1) == 0;
  int radiusX = width / 2;
  int radiusY = height / 2;
  int centerX = (left + right) / 2;
  int centerY = (top + bottom) / 2;
  if (radiusX == radiusY && width <= 1) {
    SetCanvasPixel(canvas, centerX, centerY, DASH_COLOR);
    SetCanvasPixel(canvas, centerX, centerY + shiftY, DASH_COLOR);
    SetCanvasPixel(canvas, centerX + shiftX, centerY, DASH_COLOR);
    SetCanvasPixel(canvas, centerX + shiftX, centerY + shiftY, DASH_COLOR);
    return;
  }
  if (radiusX >= radiusY) {
    int error = -width;
    int radius = radiusX;
    for (int step = 0; step <= radius; ++step) {
      if (error >= 0)
        error += 4 * step + 10 - 4 * radius--;
      else
        error += 4 * step + 6;
      --*phase;
      long stepScaled = Scale(step, radiusY, radiusX);
      long radiusScaled = Scale(radius, radiusY, radiusX);
      SetCanvasPixel(canvas, shiftX + (radius + centerX), shiftY + (stepScaled + centerY), DASH_COLOR);
      SetCanvasPixel(canvas, shiftX + (step + centerX), shiftY + (radiusScaled + centerY), DASH_COLOR);
      SetCanvasPixel(canvas, centerX - step, shiftY + (radiusScaled + centerY), DASH_COLOR);
      SetCanvasPixel(canvas, centerX - radius, shiftY + (stepScaled + centerY), DASH_COLOR);
      SetCanvasPixel(canvas, centerX - radius, centerY - stepScaled, DASH_COLOR);
      SetCanvasPixel(canvas, centerX - step, centerY - radiusScaled, DASH_COLOR);
      SetCanvasPixel(canvas, shiftX + (step + centerX), centerY - radiusScaled, DASH_COLOR);
      SetCanvasPixel(canvas, shiftX + (radius + centerX), centerY - stepScaled, DASH_COLOR);
    }
  } else {
    int error = -height;
    int radius = radiusY;
    for (int step = 0; step <= radius; ++step) {
      if (error >= 0)
        error += 4 * step + 10 - 4 * radius--;
      else
        error += 4 * step + 6;
      --*phase;
      long stepScaled = Scale(step, radiusX, radiusY);
      long radiusScaled = Scale(radius, radiusX, radiusY);
      SetCanvasPixel(canvas, shiftX + (radiusScaled + centerX), shiftY + (step + centerY), DASH_COLOR);
      SetCanvasPixel(canvas, shiftX + (stepScaled + centerX), shiftY + (radius + centerY), DASH_COLOR);
      SetCanvasPixel(canvas, centerX - stepScaled, shiftY + (radius + centerY), DASH_COLOR);
      SetCanvasPixel(canvas, centerX - radiusScaled, shiftY + (step + centerY), DASH_COLOR);
      SetCanvasPixel(canvas, centerX - radiusScaled, centerY - step, DASH_COLOR);
      SetCanvasPixel(canvas, centerX - stepScaled, centerY - radius, DASH_COLOR);
      SetCanvasPixel(canvas, shiftX + (stepScaled + centerX), centerY - radius, DASH_COLOR);
      SetCanvasPixel(canvas, shiftX + (radiusScaled + centerX), centerY - step, DASH_COLOR);
    }
  }
}
