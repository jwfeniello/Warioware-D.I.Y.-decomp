/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepBrushEllipse main_0201429c_usa_StepBrushEllipse
#define StampCanvasBrush target_02012e3c
/* NAMES END */
#include "wwdiy/canvas.h"

extern "C" void StampCanvasBrush(CanvasBitmap *, int x, int y, int color);

/* Step function of an ellipse outline set up by InitCanvasShapeBounds
 * (canvas->tool.ellipse): one step of the midpoint circle algorithm on the
 * longer radius, with the other axis scaled by radiusY / radiusX (or the
 * inverse), stamping the brush with colour 0 at the eight mirrored points.
 * When the box is an even number of pixels wide or high (right - left or
 * bottom - top odd) the centre lies between two pixels and the right or
 * bottom half is drawn one pixel further (shiftX, shiftY). A box of at
 * most 2 x 2 pixels is drawn at once. Returns 1 when step reaches
 * radius. */
extern "C" int StepBrushEllipse(CanvasBitmap *canvas) {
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
    StampCanvasBrush(canvas, centerX - ellipse->step, shiftY + (radiusScaled + centerY), 0);
    StampCanvasBrush(canvas, centerX - ellipse->radius, shiftY + (stepScaled + centerY), 0);
    StampCanvasBrush(canvas, centerX - ellipse->radius, centerY - stepScaled, 0);
    StampCanvasBrush(canvas, centerX - ellipse->step, centerY - radiusScaled, 0);
    StampCanvasBrush(canvas, shiftX + (ellipse->step + centerX), centerY - radiusScaled, 0);
    StampCanvasBrush(canvas, shiftX + (ellipse->radius + centerX), centerY - stepScaled, 0);
  } else {
    if (ellipse->error < 0)
      ellipse->error += 4 * ellipse->step + 6;
    else
      ellipse->error += 4 * ellipse->step + 10 - 4 * ellipse->radius--;
    int stepScaled = ellipse->step * radiusX / radiusY, radiusScaled = ellipse->radius * radiusX / radiusY;
    StampCanvasBrush(canvas, shiftX + (radiusScaled + centerX), shiftY + (ellipse->step + centerY), 0);
    StampCanvasBrush(canvas, shiftX + (stepScaled + centerX), shiftY + (ellipse->radius + centerY), 0);
    StampCanvasBrush(canvas, centerX - stepScaled, shiftY + (ellipse->radius + centerY), 0);
    StampCanvasBrush(canvas, centerX - radiusScaled, shiftY + (ellipse->step + centerY), 0);
    StampCanvasBrush(canvas, centerX - radiusScaled, centerY - ellipse->step, 0);
    StampCanvasBrush(canvas, centerX - stepScaled, centerY - ellipse->radius, 0);
    StampCanvasBrush(canvas, shiftX + (stepScaled + centerX), centerY - ellipse->radius, 0);
    StampCanvasBrush(canvas, shiftX + (radiusScaled + centerX), centerY - ellipse->step, 0);
  }
  if (ellipse->step >= ellipse->radius)
    return 1;
  ++ellipse->step;
  return 0;
}
