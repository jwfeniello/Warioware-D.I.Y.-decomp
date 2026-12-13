/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyBufferRange itcm_01ff87e8_usa_context
#define QueueCanvasToVramDmaCopy target_01ff87fc
/* NAMES END */
#include "wwdiy/canvas.h"

void QueueCanvasToVramDmaCopy(CanvasSurface *surface, int target, int offset, int vramOffset, int size);

/* Queues a DMA copy to VRAM of the surface from byte `offset`, sized as the
 * whole surface. */
void CopyBufferRange(CanvasSurface *surface, int target, int offset, int vramOffset) {
    QueueCanvasToVramDmaCopy(surface, target, offset, vramOffset, surface->size);
}
