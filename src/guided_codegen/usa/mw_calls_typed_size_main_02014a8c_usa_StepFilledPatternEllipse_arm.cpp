/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepFilledPatternEllipse main_02014a8c_usa_StepFilledPatternEllipse
#define DrawCanvasPatternLine target_02013320
#define DrawPatternPixel target_02012dc8
/* NAMES END */
#include "wwdiy/canvas.h"

extern "C" {
void DrawPatternPixel(CanvasBitmap *, int x, int y);
void DrawCanvasPatternLine(CanvasBitmap *, int x, int y, int endX, int endY);
}

/* The filled form of StepBrushEllipse: each step draws the four
 * horizontal spans between mirrored points with the brush pattern
 * (DrawCanvasPatternLine) instead of stamping the points. A box of at most
 * 2 x 2 pixels is drawn at once with DrawPatternPixel. Returns 1 when step
 * reaches radius. */
extern "C" int StepFilledPatternEllipse(CanvasBitmap *canvas) {
  CanvasEllipseState *ellipse = &canvas->tool.ellipse;
  int width = ellipse->right - ellipse->left, height = ellipse->bottom - ellipse->top;
  int shiftX = ((width + 1) & 1) == 0, shiftY = ((height + 1) & 1) == 0;
  int radiusX = width / 2, radiusY = height / 2, centerX = (ellipse->left + ellipse->right) / 2,
      centerY = (ellipse->top + ellipse->bottom) / 2;
  if (radiusX == radiusY && width <= 1) {
    DrawPatternPixel(canvas, centerX, centerY);
    DrawPatternPixel(canvas, centerX, centerY + shiftY);
    DrawPatternPixel(canvas, centerX + shiftX, centerY);
    DrawPatternPixel(canvas, centerX + shiftX, centerY + shiftY);
    return 1;
  }
  if (radiusX >= radiusY) {
    if (ellipse->error < 0)
      ellipse->error += 4 * ellipse->step + 6;
    else
      ellipse->error += 4 * ellipse->step + 10 - 4 * ellipse->radius--;
    int stepScaled = ellipse->step * radiusY / radiusX, radiusScaled = ellipse->radius * radiusY / radiusX;
    DrawCanvasPatternLine(canvas, shiftX + (ellipse->radius + centerX), shiftY + (stepScaled + centerY), centerX - ellipse->radius,
                    shiftY + (stepScaled + centerY));
    DrawCanvasPatternLine(canvas, shiftX + (ellipse->step + centerX), shiftY + (radiusScaled + centerY), centerX - ellipse->step,
                    shiftY + (radiusScaled + centerY));
    DrawCanvasPatternLine(canvas, centerX - ellipse->radius, centerY - stepScaled, shiftX + (ellipse->radius + centerX), centerY - stepScaled);
    DrawCanvasPatternLine(canvas, centerX - ellipse->step, centerY - radiusScaled, shiftX + (ellipse->step + centerX), centerY - radiusScaled);
  } else {
    if (ellipse->error < 0)
      ellipse->error += 4 * ellipse->step + 6;
    else
      ellipse->error += 4 * ellipse->step + 10 - 4 * ellipse->radius--;
    int stepScaled = ellipse->step * radiusX / radiusY, radiusScaled = ellipse->radius * radiusX / radiusY;
    DrawCanvasPatternLine(canvas, shiftX + (radiusScaled + centerX), shiftY + (ellipse->step + centerY), centerX - radiusScaled,
                    shiftY + (ellipse->step + centerY));
    DrawCanvasPatternLine(canvas, shiftX + (stepScaled + centerX), shiftY + (ellipse->radius + centerY), centerX - stepScaled,
                    shiftY + (ellipse->radius + centerY));
    DrawCanvasPatternLine(canvas, centerX - stepScaled, centerY - ellipse->radius, shiftX + (stepScaled + centerX), centerY - ellipse->radius);
    DrawCanvasPatternLine(canvas, centerX - radiusScaled, centerY - ellipse->step, shiftX + (radiusScaled + centerX), centerY - ellipse->step);
  }
  if (ellipse->step >= ellipse->radius)
    return 1;
  ++ellipse->step;
  return 0;
}
