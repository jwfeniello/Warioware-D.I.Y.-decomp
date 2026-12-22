#include "wwdiy/canvas.h"

#define gDmaQueue target_020c88a4  /* queue that QueueDmaCopy adds requests to */
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
/* Addresses are passed as integers, as the DMA routines take them. */
void QueueDmaCopy(void *queue, int source, int dest, int size, int width, int owned);

/* Queues DMA copies of `size` bytes from byte `offset` of the surface's
 * pixels to byte `vramOffset` of the tile base that `target` names, once for
 * each engine bit set in `target`. Does nothing before the surface has
 * pixels. */
void QueueCanvasToVramDmaCopy(CanvasSurface *surface, int target, int offset, int vramOffset, int size) {
    int pixels;

    pixels = (int)surface->pixels;
    if (pixels != 0) {
        if (target & GRAPHICS_MAIN_ENGINE) {
            QueueDmaCopy(&gDmaQueue, offset + pixels, vramOffset + GetGraphicsTileBase(target & ~GRAPHICS_SUB_ENGINE),
                         size, DMA_WIDTH_32, 0);
        }
        if (target & GRAPHICS_SUB_ENGINE) {
            QueueDmaCopy(&gDmaQueue, offset + pixels, vramOffset + GetGraphicsTileBase(target & ~GRAPHICS_MAIN_ENGINE),
                         size, DMA_WIDTH_32, 0);
        }
    }
}
