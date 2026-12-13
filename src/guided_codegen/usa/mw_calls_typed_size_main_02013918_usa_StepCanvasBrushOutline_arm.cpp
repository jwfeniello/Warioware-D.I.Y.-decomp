/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepCanvasBrushOutline main_02013918_usa_StepCanvasBrushOutline
#define StampCanvasBrush target_02012e3c
/* NAMES END */
#include "wwdiy/canvas.h"

extern "C" void StampCanvasBrush(CanvasBitmap *, int x, int y, int color);

/* Step function of a rectangle outline set up by 0x020138d0
 * (canvas->tool.shape): two paths start at the corner (x, y) and run
 * along the edges to the opposite corner (endX, endY), one first along
 * the horizontal edge and then down the far side, the other first along
 * the vertical edge and then across. Each call stamps the brush with
 * colour 0 at the next two points of both paths; returns 1 when `step`
 * reaches width + height (the paths meet at the far corner). */
extern "C" int StepCanvasBrushOutline(CanvasBitmap *canvas) {
  CanvasShapeState *rect = &canvas->tool.shape;
  for (int i = 0; i < 2; ++i) {
    /* The path along the horizontal edge first. */
    if (rect->step <= rect->width) {
      if (rect->x <= rect->endX)
        StampCanvasBrush(canvas, rect->x + rect->step, rect->y, 0);
      else
        StampCanvasBrush(canvas, rect->x - rect->step, rect->y, 0);
    } else {
      if (rect->y <= rect->endY)
        StampCanvasBrush(canvas, rect->endX, rect->y + (rect->step - rect->width), 0);
      else
        StampCanvasBrush(canvas, rect->endX, rect->y - (rect->step - rect->width), 0);
    }
    /* The path along the vertical edge first. */
    if (rect->step <= rect->height) {
      if (rect->y <= rect->endY)
        StampCanvasBrush(canvas, rect->x, rect->y + rect->step, 0);
      else
        StampCanvasBrush(canvas, rect->x, rect->y - rect->step, 0);
    } else {
      if (rect->x <= rect->endX)
        StampCanvasBrush(canvas, rect->x + (rect->step - rect->height), rect->endY, 0);
      else
        StampCanvasBrush(canvas, rect->x - (rect->step - rect->height), rect->endY, 0);
    }
    if (rect->step == rect->width + rect->height)
      return 1;
    ++rect->step;
  }
  return 0;
}
