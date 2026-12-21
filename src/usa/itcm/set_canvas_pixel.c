#include "wwdiy/canvas.h"

unsigned char *GetTilePixelAddress(CanvasSurface *surface, int x, int y);

/* Sets pixel (x, y) of the surface to `color`; points outside the clip
 * rectangle are ignored. A 4-bit surface holds even x in the low nibble. The
 * pixel pointer is volatile because the plain form compiles differently. */
void SetCanvasPixel(CanvasSurface *surface, int x, int y, unsigned char color) {
    unsigned char pair;
    volatile unsigned char *address;

    if (x < surface->clipLeft) {
        return;
    }
    if (x >= surface->clipRight) {
        return;
    }
    if (y < surface->clipTop) {
        return;
    }
    if (y >= surface->clipBottom) {
        return;
    }
    address = GetTilePixelAddress(surface, x, y);
    if (surface->format == CANVAS_4BPP) {
        pair = *address;
        if (x & 1) {
            *address = (pair & 0xF) + (color * 0x10);
        } else {
            *address = (pair & 0xF0) + color;
        }
        return;
    }
    *address = color;
}
