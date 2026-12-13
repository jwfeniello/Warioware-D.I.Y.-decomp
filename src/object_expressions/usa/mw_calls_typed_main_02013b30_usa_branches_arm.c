/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepCanvasPatternLineRow main_02013b30_usa_branches
#define DrawCanvasPatternLine target_02013320
/* NAMES END */
#include "wwdiy/canvas.h"

extern void DrawCanvasPatternLine(CanvasBitmap *canvas, int x, int y, int endX, int endY);

/* Step function of a pattern-filled rectangle set up by 0x02013ae8
 * (canvas->tool.shape): draws the next row, y + step (or y - step when
 * endY is above y), from x to endX with the brush pattern, and returns 1
 * after the row at endY. One row a frame. */
int StepCanvasPatternLineRow(CanvasBitmap *canvas) {
    CanvasShapeState *rect = &canvas->tool.shape;
    int row;
    int y = rect->y;

    if (y <= rect->endY) {
        row = y + rect->step;
        DrawCanvasPatternLine(canvas, rect->x, row, rect->endX, row);
    } else {
        row = y - rect->step;
        DrawCanvasPatternLine(canvas, rect->x, row, rect->endX, row);
    }
    if (rect->step == rect->height) {
        return 1;
    }
    ++rect->step;
    return 0;
}
