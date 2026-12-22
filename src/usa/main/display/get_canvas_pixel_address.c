#include "wwdiy/canvas.h"
#include "wwdiy/decls/main_display.h"


/* The address of the byte holding pixel (x, y) of a surface, which must be
 * inside it. 4-bit surfaces are computed here: 32 bytes a tile, 4 a row,
 * two pixels a byte (odd x in the high nibble); 8-bit surfaces go to
 * Get8bppTiledPixelAddress. The expression keeps the retail order of the
 * additions. */
unsigned char *GetCanvasPixelAddress(CanvasSurface *surface, int x, int y) {
    if (surface->format == CANVAS_4BPP) {
        return surface->pixels + ((((y >> 3) << 5) * surface->widthTiles) + (((x & 7) >> 1) + ((x >> 3) << 5))
                                  + ((y & 7) << 2));
    }
    return Get8bppTiledPixelAddress(surface->pixels, x, y, surface->widthTiles);
}
