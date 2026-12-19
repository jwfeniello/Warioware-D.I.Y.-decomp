/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitCanvasBrushLine main_02013630_usa_m2c
#define Abs_020a7c54 target_020a7c54
/* NAMES END */
#include "wwdiy/canvas.h"

int Abs_020a7c54();

/* Sets up a line from (x, y) to (endX, endY) for StepCanvasBrushLine, which
 * draws it with the brush a little each frame. With `shrink`
 * set, the left and the top end move one pixel towards the other end; the
 * lengths and directions still come from the points passed. */
void InitCanvasBrushLine(CanvasBitmap *canvas, int x, int y, int endX, int endY, unsigned char shrink) {
    CanvasShapeState *line = &canvas->tool.shape;
    int startX;
    int startY;
    int width;
    int lastX;
    int lastY;
    int height;
    int stepX;
    int doubleError;
    int stepY;

    line->x = x;
    line->y = y;
    line->endX = endX;
    line->endY = endY;
    if (shrink != 0) {
        lastX = line->endX;
        startX = line->x;
        if (startX > lastX) {
            line->endX = lastX + 1;
        } else if (startX < lastX) {
            line->x = startX + 1;
        }
        lastY = line->endY;
        startY = line->y;
        if (startY > lastY) {
            line->endY = lastY + 1;
        } else if (startY < lastY) {
            line->y = startY + 1;
        }
    }
    line->width = Abs_020a7c54(endX - x);
    line->height = Abs_020a7c54(endY - y);
    if (x < endX) {
        stepX = 1;
    } else {
        stepX = -1;
    }
    line->stepX = stepX;
    if (y < endY) {
        stepY = 1;
    } else {
        stepY = -1;
    }
    line->stepY = stepY;
    /* half the longer side */
    height = line->height;
    width = line->width;
    if (width > height) {
        doubleError = width + ((unsigned int)width >> 31);
    } else {
        doubleError = height + ((unsigned int)height >> 31);
    }
    line->step = doubleError >> 1;
}
