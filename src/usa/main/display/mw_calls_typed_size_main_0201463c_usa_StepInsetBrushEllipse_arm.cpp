/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepInsetBrushEllipse main_0201463c_usa_StepInsetBrushEllipse
#define StampCanvasBrush target_02012e3c
/* NAMES END */
#include "wwdiy/canvas.h"

extern "C" void StampCanvasBrush(CanvasBitmap *, int x, int y, int color);

/* StepBrushEllipse with the left and top halves drawn one pixel further
 * right and down (the "+ 1"s), so the ellipse is probably one pixel smaller
 * on those sides. Same setup (canvas->tool.ellipse) and return value. */
extern "C" int StepInsetBrushEllipse(CanvasBitmap *canvas) {
  CanvasEllipseState *ellipse = &canvas->tool.ellipse;
  int width = ellipse->right - ellipse->left, height = ellipse->bottom - ellipse->top;
  int shiftX = ((width + 1) & 1) == 0, shiftY = ((height + 1) & 1) == 0;
  int radiusX = width / 2, radiusY = height / 2, centerX = (ellipse->left + ellipse->right) / 2,
      centerY = (ellipse->top + ellipse->bottom) / 2;
  if (radiusX == radiusY && width <= 1) {
    StampCanvasBrush(canvas, centerX, centerY, 0);
    StampCanvasBrush(canvas, centerX, centerY + shiftY, 0);
    StampCanvasBrush(canvas, centerX + shiftX, centerY, 0);
    StampCanvasBrush(canvas, centerX + shiftX, centerY + shiftY, 0);
    return 1;
  }
  if (radiusX >= radiusY) {
    if (ellipse->error < 0)
      ellipse->error += 4 * ellipse->step + 6;
    else
      ellipse->error += 4 * ellipse->step + 10 - 4 * ellipse->radius--;
    int stepScaled = ellipse->step * radiusY / radiusX, radiusScaled = ellipse->radius * radiusY / radiusX;
    StampCanvasBrush(canvas, shiftX + (ellipse->radius + centerX), shiftY + (stepScaled + centerY), 0);
    StampCanvasBrush(canvas, shiftX + (ellipse->step + centerX), shiftY + (radiusScaled + centerY), 0);
    StampCanvasBrush(canvas, centerX - ellipse->step + 1, shiftY + (radiusScaled + centerY), 0);
    StampCanvasBrush(canvas, centerX - ellipse->radius + 1, shiftY + (stepScaled + centerY), 0);
    StampCanvasBrush(canvas, centerX - ellipse->radius + 1, centerY - stepScaled + 1, 0);
    StampCanvasBrush(canvas, centerX - ellipse->step + 1, centerY - radiusScaled + 1, 0);
    StampCanvasBrush(canvas, shiftX + (ellipse->step + centerX), centerY - radiusScaled + 1, 0);
    StampCanvasBrush(canvas, shiftX + (ellipse->radius + centerX), centerY - stepScaled + 1, 0);
  } else {
    if (ellipse->error < 0)
      ellipse->error += 4 * ellipse->step + 6;
    else
      ellipse->error += 4 * ellipse->step + 10 - 4 * ellipse->radius--;
    int stepScaled = ellipse->step * radiusX / radiusY, radiusScaled = ellipse->radius * radiusX / radiusY;
    StampCanvasBrush(canvas, shiftX + (radiusScaled + centerX), shiftY + (ellipse->step + centerY), 0);
    StampCanvasBrush(canvas, shiftX + (stepScaled + centerX), shiftY + (ellipse->radius + centerY), 0);
    StampCanvasBrush(canvas, centerX - stepScaled + 1, shiftY + (ellipse->radius + centerY), 0);
    StampCanvasBrush(canvas, centerX - radiusScaled + 1, shiftY + (ellipse->step + centerY), 0);
    StampCanvasBrush(canvas, centerX - radiusScaled + 1, centerY - ellipse->step + 1, 0);
    StampCanvasBrush(canvas, centerX - stepScaled + 1, centerY - ellipse->radius + 1, 0);
    StampCanvasBrush(canvas, shiftX + (stepScaled + centerX), centerY - ellipse->radius + 1, 0);
    StampCanvasBrush(canvas, shiftX + (radiusScaled + centerX), centerY - ellipse->step + 1, 0);
  }
  if (ellipse->step >= ellipse->radius)
    return 1;
  ++ellipse->step;
  return 0;
}
