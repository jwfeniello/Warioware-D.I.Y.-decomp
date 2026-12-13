/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepCanvasLineFillRow main_02013bf0_usa_branches
#define DrawCanvasLine target_0201321c
/* NAMES END */
#include "wwdiy/canvas.h"

extern void DrawCanvasLine(CanvasBitmap *canvas, int x, int y, int endX, int endY, int color);

/* Step function of a filled rectangle set up by 0x02013ba0
 * (canvas->tool.shape): like StepCanvasPatternLineRow, but draws each row
 * in tool.shape.color (DrawCanvasLine). One row a frame; returns 1 after
 * the row at endY. */
int StepCanvasLineFillRow(CanvasBitmap *canvas) {
    CanvasShapeState *rect = &canvas->tool.shape;
    int row;
    int y = rect->y;

    if (y <= rect->endY) {
        row = y + rect->step;
        DrawCanvasLine(canvas, rect->x, row, rect->endX, row, rect->color);
    } else {
        row = y - rect->step;
        DrawCanvasLine(canvas, rect->x, row, rect->endX, row, rect->color);
    }
    if (rect->step == rect->height) {
        return 1;
    }
    ++rect->step;
    return 0;
}
