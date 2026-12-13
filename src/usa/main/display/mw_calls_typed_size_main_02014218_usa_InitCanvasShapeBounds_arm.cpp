/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitCanvasEllipse main_02014218_usa_InitCanvasShapeBounds
/* NAMES END */
#include "wwdiy/canvas.h"

/* Sets up an ellipse in the box from (left, top) to (right, bottom) for
 * StepBrushEllipse / StepInsetBrushEllipse (canvas->tool.ellipse): sorts
 * the corners, then starts the midpoint circle on the longer radius with
 * step 0 and error -(longer side). */
extern "C" void InitCanvasEllipse(CanvasBitmap *canvas, int left, int top, int right, int bottom) {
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
  canvas->tool.ellipse.left = left;
  canvas->tool.ellipse.top = top;
  canvas->tool.ellipse.right = right;
  canvas->tool.ellipse.bottom = bottom;
  int width = canvas->tool.ellipse.right - canvas->tool.ellipse.left;
  int radiusX = width / 2;
  int height = canvas->tool.ellipse.bottom - canvas->tool.ellipse.top;
  int radiusY = height / 2;
  canvas->tool.ellipse.step = 0;
  if (radiusX >= radiusY) {
    canvas->tool.ellipse.error = -width;
    canvas->tool.ellipse.radius = radiusX;
  } else {
    canvas->tool.ellipse.error = -height;
    canvas->tool.ellipse.radius = radiusY;
  }
}
