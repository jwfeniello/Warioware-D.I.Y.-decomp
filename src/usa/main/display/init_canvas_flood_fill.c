#include "wwdiy/canvas.h"
#include "wwdiy/decls/main_lib_nitro.h"

void FreeHeapLocked();
signed char GetCanvasPixel();
void *AllocWithFlags();

#define FILL_LIST_SIZE 0x10000
#define CANVAS_BYTES(c) \
    ((c)->surface.heightTiles * ((c)->surface.widthTiles * CANVAS_TILE) * CANVAS_TILE)

/* The flood fill's use of CanvasBitmap: buffers[0] and [1] are two lists of
 * points, the ones FloodFillStep works on and the ones for its next call;
 * buffers[2] has a byte per pixel, 0 until the fill has looked at it; the
 * word at 0x74 is the colour under the first point, which is replaced. */

/* Sets up a flood fill from (x, y) for FloodFillStep, with
 * the brush's pattern or, without one, `color`: frees the old buffers, and
 * unless there is no brush or the point is clipped allocates the new ones and
 * puts the first point in the list, with (-1, -1) after it as the end.
 * `verticalFirst` (unknown7C) makes a step run up and down as far as it can
 * and spread sideways by one pixel; 0 the other way round. */
void InitCanvasFloodFill(CanvasBitmap *canvas, int x, int y, int color, unsigned char verticalFirst) {
    if (canvas->buffers[2] != 0) {
        FreeHeapLocked();                  /* the buffer, still in its register */
        canvas->buffers[2] = 0;
    }
    if (canvas->buffers[3] != 0) {
        FreeHeapLocked();
        canvas->buffers[3] = 0;
    }
    if (canvas->buffers[0] != 0) {
        FreeHeapLocked();
        canvas->buffers[0] = 0;
    }
    if (canvas->buffers[1] != 0) {
        FreeHeapLocked();
        canvas->buffers[1] = 0;
    }
    if (canvas->brush == 0) {
        return;
    }
    if (x < canvas->surface.clipLeft) {
        return;
    }
    if (x >= canvas->surface.clipRight) {
        return;
    }
    if (y < canvas->surface.clipTop) {
        return;
    }
    if (y >= canvas->surface.clipBottom) {
        return;
    }
    canvas->buffers[0] = AllocWithFlags(FILL_LIST_SIZE, 0);
    canvas->buffers[1] = AllocWithFlags(FILL_LIST_SIZE, 0);
    canvas->buffers[2] = AllocWithFlags(CANVAS_BYTES(canvas), 0);
    canvas->replacedColor = GetCanvasPixel(canvas, x, y);
    canvas->fillColor = color;
    MIi_CpuClearFast(0, canvas->buffers[2], CANVAS_BYTES(canvas));
    ((short *)canvas->buffers[1])[0] = x;
    ((short *)canvas->buffers[1])[1] = y;
    ((short *)canvas->buffers[1])[2] = -1;
    ((short *)canvas->buffers[1])[3] = -1;
    canvas->unknown7C = verticalFirst;
}
