/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueCanvasToVramDmaCopy itcm_01ff87fc_usa_m2c
#define QueueDmaCopy target_02002918
#define GetGraphicsTileBase target_02008ac0
/* NAMES END */
#include "wwdiy/canvas.h"

#define gDmaQueue target_020c88a4  /* queue that QueueDmaCopy adds requests to */
extern int gDmaQueue;
/* Addresses are passed as integers, as the DMA routines take them. */
void QueueDmaCopy(void *queue, int source, int dest, int size, int width, int owned);
int GetGraphicsTileBase(int target);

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
