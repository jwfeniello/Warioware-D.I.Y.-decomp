#include "wwdiy/canvas.h"

void QueueCanvasToVramDmaCopy(CanvasSurface *surface, int target, int offset, int vramOffset, int size);

/* Queues a DMA copy to VRAM of the surface from byte `offset`, sized as the
 * whole surface. */
void CopyBufferRange(CanvasSurface *surface, int target, int offset, int vramOffset) {
    QueueCanvasToVramDmaCopy(surface, target, offset, vramOffset, surface->size);
}
