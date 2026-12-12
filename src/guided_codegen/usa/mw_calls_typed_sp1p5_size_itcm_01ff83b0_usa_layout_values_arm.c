/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillCanvasRowWithColor itcm_01ff83b0_usa_layout_values
#define FlushAndStartDmaCopy target_02002ac0
/* NAMES END */
#include "wwdiy/canvas.h"

#define gDmaQueue target_020c88a4  /* queue of the DMA routines */
extern int gDmaQueue;
/* DMA fill of `size` bytes at `dest` with a 32-bit value; flushes the cache
 * first when `flush` is set. */
extern int FlushAndStartDmaCopy(int queue, int dest, int value, int size, signed char flush);

/* Fills `size` bytes of the surface from byte `offset` with `color`,
 * repeated into every pixel of a 32-bit word (8 pixels at 4 bits, 4 at 8). */
void FillCanvasRowWithColor(CanvasSurface *surface, int offset, int color, int size) {
    if (surface->format == CANVAS_4BPP) {
        FlushAndStartDmaCopy((int) &gDmaQueue, (int) surface->pixels + offset,
                             color | ((color << 0x1C) | (color << 0x18) | (color << 0x14) | (color << 0x10) |
                                      (color << 0xC) | (color << 8) | (color * 0x10)),
                             size, 1);
        return;
    }
    FlushAndStartDmaCopy((int) &gDmaQueue, (int) surface->pixels + offset,
                         color | ((color << 0x18) | (color << 0x10) | (color << 8)), size, 1);
}
