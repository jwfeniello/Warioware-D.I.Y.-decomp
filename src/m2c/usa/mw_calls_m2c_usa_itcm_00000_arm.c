/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawGlyphWithDefault itcm_01ff8724_usa_m2c
#define CopyClampedBufferRange itcm_01ff8488_usa_m2c
#define FlushCopyVramToCanvas itcm_01ff88b4_usa_m2c
#define CopyCanvasSurface itcm_01ff8230_usa_m2c
#define FillBufferRange itcm_01ff8398_usa_m2c
#define DrawTextWithDefault itcm_01ff8938_usa_m2c
#define CopyTilesWithDefault itcm_01ff87cc_usa_m2c
#define FlushCopyCanvasToVram itcm_01ff8740_usa_m2c
#define CopyTilesWithDefault2 itcm_01ff8898_usa_m2c
#define FlushAndDmaCopy target_02002b00
#define GetGraphicsTileBase target_02008ac0
#define InitCanvasSurface target_01ff82f0
#define FillCanvasRowWithColor target_01ff83b0
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define CopyTextGlyphsToBothScreens target_01ff8954
#define MemCopy32 target_020955c4
/* NAMES END */
/* Canvas surface copies (CanvasSurface in wwdiy/canvas.h): whole
 * surface helpers, copies between a surface and VRAM, and surface to surface.
 *
 * Three callees are also defined in this file under other link names, so the
 * calls keep the retail symbols: target_01ff8488 is CopyClampedBufferRange,
 * target_01ff8740 FlushCopyCanvasToVram and target_01ff88b4
 * FlushCopyVramToCanvas. */
#include "wwdiy/canvas.h"

#define gDmaQueue target_020c88a4  /* queue of the DMA copy routines */
extern int gDmaQueue;

/* Addresses are passed as integers, as the copy routines take them. */
void InitCanvasSurface(CanvasSurface *surface, int widthTiles, unsigned int heightTiles);
void FillCanvasRowWithColor(CanvasSurface *surface, int offset, int color, int size);
void target_01ff8488(CanvasSurface *surface, int offset, int source, int sourceOffset, int size);
void target_01ff8740(CanvasSurface *surface, int target, int offset, int vramOffset, int size);
void QueueCanvasToVramDmaCopy(CanvasSurface *surface, int target, int offset, int vramOffset, int size);
void target_01ff88b4(CanvasSurface *surface, int target, int offset, int vramOffset, int size);
void CopyTextGlyphsToBothScreens(CanvasSurface *surface, int target, int offset, int vramOffset, int size);
void FlushAndDmaCopy(void *queue, int source, int dest, int size, int flush);
void MemCopy32(int source, int dest, int size);
int GetGraphicsTileBase(int target);

/* Copies the whole surface to VRAM at `vramOffset` (FlushCopyCanvasToVram). */
void DrawGlyphWithDefault(CanvasSurface *surface, int target, int vramOffset) {
    target_01ff8740(surface, target, 0, vramOffset, surface->size);
}

/* Copies `size` bytes from source + sourceOffset to byte `offset` of the
 * surface, cut short at the end of the surface. */
void CopyClampedBufferRange(CanvasSurface *surface, int offset, int source, int sourceOffset, int size) {
    int pixels;
    int count;
    unsigned int surfaceSize;

    count = size;
    if (count != 0) {
        pixels = (int)surface->pixels;
        if ((pixels != 0) && (count != 0)) {
            surfaceSize = surface->size;
            if ((unsigned int) (offset + count) > surfaceSize) {
                count = surfaceSize - offset;
            }
            MemCopy32(source + sourceOffset, pixels + offset, count);
        }
    }
}

/* Copies `size` bytes from VRAM at `vramOffset` (each engine set in
 * `target`) to byte `offset` of the surface, flushing the cache first. */
void FlushCopyVramToCanvas(CanvasSurface *surface, int target, int offset, int vramOffset, int size) {
    int pixels;

    pixels = (int)surface->pixels;
    if (pixels == 0) {
        return;
    }
    if (target & GRAPHICS_MAIN_ENGINE) {
        FlushAndDmaCopy(&gDmaQueue, vramOffset + GetGraphicsTileBase(target & ~GRAPHICS_SUB_ENGINE), offset + pixels, size, 1);
    }
    if (!(target & GRAPHICS_SUB_ENGINE)) {
        return;
    }
    FlushAndDmaCopy(&gDmaQueue, vramOffset + GetGraphicsTileBase(target & ~GRAPHICS_MAIN_ENGINE), offset + pixels, size, 1);
}

/* Makes `dest` a copy of `source`: same size, format, clip rectangle and
 * pixels. The pixel buffer is reallocated only when the size or format
 * differs. */
CanvasSurface *CopyCanvasSurface(CanvasSurface *dest, CanvasSurface *source) {
    if ((source->size == dest->size) && (source->format == dest->format)) {
        dest->clipLeft = source->clipLeft;
        dest->clipTop = source->clipTop;
        dest->clipRight = source->clipRight;
        dest->clipBottom = source->clipBottom;
        target_01ff8488(dest, 0, (int)source->pixels, 0, source->size);
    } else {
        dest->format = source->format;
        InitCanvasSurface(dest, source->widthTiles, source->heightTiles);
        dest->clipLeft = source->clipLeft;
        dest->clipTop = source->clipTop;
        dest->clipRight = source->clipRight;
        dest->clipBottom = source->clipBottom;
        target_01ff8488(dest, 0, (int)source->pixels, 0, source->size);
    }
    return dest;
}

/* Fills the whole surface with one colour. */
void FillBufferRange(CanvasSurface *surface, int color) {
    FillCanvasRowWithColor(surface, 0, color, surface->size);
}

/* Copies the whole surface to VRAM at `vramOffset` with the CPU
 * (CopyTextGlyphsToBothScreens). */
void DrawTextWithDefault(CanvasSurface *surface, int target, int vramOffset) {
    CopyTextGlyphsToBothScreens(surface, target, 0, vramOffset, surface->size);
}

/* Queues a DMA copy of the whole surface to VRAM at `vramOffset`. */
void CopyTilesWithDefault(CanvasSurface *surface, int target, int vramOffset) {
    QueueCanvasToVramDmaCopy(surface, target, 0, vramOffset, surface->size);
}

/* Copies `size` bytes from byte `offset` of the surface to VRAM at
 * `vramOffset` (each engine set in `target`), flushing the cache first. */
void FlushCopyCanvasToVram(CanvasSurface *surface, int target, int offset, int vramOffset, int size) {
    int pixels;

    pixels = (int)surface->pixels;
    if ((pixels != 0) && (size != 0)) {
        if (target & GRAPHICS_MAIN_ENGINE) {
            FlushAndDmaCopy(&gDmaQueue, offset + pixels, vramOffset + GetGraphicsTileBase(target & ~GRAPHICS_SUB_ENGINE), size, 1);
        }
        if (!(target & GRAPHICS_SUB_ENGINE)) {
            return;
        }
        FlushAndDmaCopy(&gDmaQueue, offset + pixels, vramOffset + GetGraphicsTileBase(target & ~GRAPHICS_MAIN_ENGINE), size, 1);
    }
}

/* Copies VRAM at `vramOffset` back into the whole surface
 * (FlushCopyVramToCanvas). */
void CopyTilesWithDefault2(CanvasSurface *surface, int target, int vramOffset) {
    target_01ff88b4(surface, target, 0, vramOffset, surface->size);
}
