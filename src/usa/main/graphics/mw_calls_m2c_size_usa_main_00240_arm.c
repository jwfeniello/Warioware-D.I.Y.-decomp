/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueClearVramBytes main_020085d4_usa_m2c
#define ClearVramBytes main_020084d0_usa_m2c
#define gDmaQueue target_020c88a4
#define GetGraphicsTileBase target_02008ac0
#define QueueDmaFill target_0200289c
#define FlushAndDmaFill32 target_02002ac0
/* NAMES END */
#include "wwdiy/widget.h"

void QueueDmaFill();
void FlushAndDmaFill32();               /* a 32-bit fill at once */
extern int gDmaQueue;
int GetGraphicsTileBase();

/* Both functions clear `size` bytes of the VRAM of every target in `target`
 * (main and sub engine, BG and OBJ), `offset` bytes from its character
 * base. */

/* With the DMA queue of the next VBlank. */
void QueueClearVramBytes(int target, int offset, int size) {
    if (target & GRAPHICS_MAIN_ENGINE) {
        if (target & GRAPHICS_BG) {
            QueueDmaFill(&gDmaQueue, offset + GetGraphicsTileBase(GRAPHICS_ONLY_MAIN_BG(target)), 0, size, DMA_WIDTH_32);
        }
        if (target & GRAPHICS_OBJ) {
            QueueDmaFill(&gDmaQueue, offset + GetGraphicsTileBase(GRAPHICS_ONLY_MAIN_OBJ(target)), 0, size, DMA_WIDTH_32);
        }
    }
    if (target & GRAPHICS_SUB_ENGINE) {
        if (target & GRAPHICS_BG) {
            QueueDmaFill(&gDmaQueue, offset + GetGraphicsTileBase(GRAPHICS_ONLY_SUB_BG(target)), 0, size, DMA_WIDTH_32);
        }
        if (target & GRAPHICS_OBJ) {
            QueueDmaFill(&gDmaQueue, offset + GetGraphicsTileBase(GRAPHICS_ONLY_SUB_OBJ(target)), 0, size, DMA_WIDTH_32);
        }
    }
}

/* At once. */
void ClearVramBytes(int target, int offset, int size) {
    if (target & GRAPHICS_MAIN_ENGINE) {
        if (target & GRAPHICS_BG) {
            FlushAndDmaFill32(&gDmaQueue, offset + GetGraphicsTileBase(GRAPHICS_ONLY_MAIN_BG(target)), 0, size, DMA_FLUSH);
        }
        if (target & GRAPHICS_OBJ) {
            FlushAndDmaFill32(&gDmaQueue, offset + GetGraphicsTileBase(GRAPHICS_ONLY_MAIN_OBJ(target)), 0, size, DMA_FLUSH);
        }
    }
    if (target & GRAPHICS_SUB_ENGINE) {
        if (target & GRAPHICS_BG) {
            FlushAndDmaFill32(&gDmaQueue, offset + GetGraphicsTileBase(GRAPHICS_ONLY_SUB_BG(target)), 0, size, DMA_FLUSH);
        }
        if (target & GRAPHICS_OBJ) {
            FlushAndDmaFill32(&gDmaQueue, offset + GetGraphicsTileBase(GRAPHICS_ONLY_SUB_OBJ(target)), 0, size, DMA_FLUSH);
        }
    }
}
