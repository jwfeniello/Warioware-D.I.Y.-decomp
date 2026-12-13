/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepCanvasBrushLine main_02013704_usa_entries
#define StampCanvasBrush target_02012e3c_a4
/* NAMES END */
#include "wwdiy/canvas.h"

extern void StampCanvasBrush(CanvasBitmap *canvas, int x, int y, int color);

/* Points of the line drawn each call. */
#define POINTS_PER_STEP 2

/* Step function of a brush line set up by 0x02013630 (canvas->tool.shape):
 * stamps the brush with colour 0 at the next two points of the line
 * (Bresenham) and returns 1 once the end point has been stamped. */
int StepCanvasBrushLine(CanvasBitmap *canvas)
{
    CanvasShapeState *line = &canvas->tool.shape;
    int i;

    if (line->width > line->height) {
        for (i = 0; i < POINTS_PER_STEP; ++i) {
            StampCanvasBrush(canvas, line->x, line->y, 0);
            line->step -= line->height;
            if (line->step < 0) {
                line->step += line->width;
                line->y += line->stepY;
            }
            if (line->x == line->endX) {
                return 1;
            }
            line->x += line->stepX;
        }
    } else {
        for (i = 0; i < POINTS_PER_STEP; ++i) {
            StampCanvasBrush(canvas, line->x, line->y, 0);
            line->step -= line->width;
            if (line->step < 0) {
                line->step += line->height;
                line->x += line->stepX;
            }
            if (line->y == line->endY) {
                return 1;
            }
            line->y += line->stepY;
        }
    }
    return 0;
}
