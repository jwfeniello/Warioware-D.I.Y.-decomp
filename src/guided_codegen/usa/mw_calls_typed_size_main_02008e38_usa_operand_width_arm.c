/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillTilemapCells main_02008e38_usa_operand_width
#define gDmaQueue target_020c88a4
#define FlushAndStartDmaFill target_02002b4c_a3951875510
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned short u16;
typedef unsigned char u8;

extern int gDmaQueue;

/* Fills `size` bytes of the map's cells from byte `offset` with `value`
 * by DMA, 16 bits at a time: for an affine map the low byte of `value` is
 * put in both halves. Nothing happens without cells or for an odd size. */
void FillTilemapCells(Tilemap *map, int offset, int value, u16 size) {
    /* The same DMA fill under two link names (a suffix after the
     * address): with a single name the two calls compile differently. */
    extern void FlushAndStartDmaFill(int *queue, int destination, u16 value, int size, int flush);
    extern void target_02002b4c_a1982784188(int *queue, int destination, u16 value, int size, int flush);
    int flush;
    int cells;
    int cellBytes;

    cells = (int) map->cells;
    if (cells == 0) {
        return;
    }
    if (size & 1) {
        return;
    }
    if (map->format == TILEMAP_AFFINE) {
        cellBytes = 1;
    } else {
        cellBytes = 2;
    }
    switch (cellBytes) {
    case 1:
        flush = DMA_FLUSH;
        target_02002b4c_a1982784188(&gDmaQueue, cells + offset, (u16) ((u8) value | ((u8) value << 8)), size, flush);
        return;
    case 2:
        flush = DMA_FLUSH;
        FlushAndStartDmaFill(&gDmaQueue, cells + offset, value, size, flush);
        return;
    }
}
