#include "wwdiy/canvas.h"

int Get4bppTiledPixelAddress(int, int, int, int);

/* The address of pixel (x, y) of a surface; in a 4-bit surface two pixels
 * share a byte. The 8-bit address is Get8bppTiledPixelAddress written out. */
int GetTilePixelAddress(CanvasSurface *surface, int x, int y) {
    if (surface->format == CANVAS_4BPP) {
        return Get4bppTiledPixelAddress((int)surface->pixels, x, y, surface->widthTiles);
    }
    return (int)surface->pixels +
           ((((y >> 3) << 6) * surface->widthTiles) + ((x & 7) + ((x >> 3) << 6)) + ((unsigned int)(y << 29) >> 26));
}
