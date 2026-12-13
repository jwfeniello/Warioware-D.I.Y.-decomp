/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetCanvasPixel itcm_01ff8a38_usa_linear_expressions
#define GetTilePixelAddress target_020080c8
/* NAMES END */
#include "wwdiy/canvas.h"

unsigned char *GetTilePixelAddress(CanvasSurface *surface, int x, int y);

/* Returns the colour of pixel (x, y) of the surface, or 0 outside its clip
 * rectangle. A 4-bit surface holds even x in the low nibble. */
int GetCanvasPixel(CanvasSurface *surface, int x, int y) {
    unsigned char *address;
    unsigned char pair;

    if (x < surface->clipLeft) {
        return 0;
    }
    if (x >= surface->clipRight) {
        return 0;
    }
    if (y < surface->clipTop) {
        return 0;
    }
    if (y >= surface->clipBottom) {
        return 0;
    }
    address = GetTilePixelAddress(surface, x, y);
    if (surface->format == CANVAS_4BPP) {
        pair = *address;
        return (x & 1) ? (pair >> 4) : (pair & 0xfu);
    }
    return *address;
}
