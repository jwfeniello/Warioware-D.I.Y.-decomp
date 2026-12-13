/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UploadSpriteTilesToVram main_020087c8_usa_refined
#define QueueDmaCopy target_02002918
#define gDmaQueue target_020c88a4
#define GetGraphicsTileBase target_02008ac0
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned int u32;

void QueueDmaCopy(int *queue, int source, int destination, int size, int width, u32 extra);
extern int gDmaQueue;
int GetGraphicsTileBase(unsigned int target);

/* Queues DMA copies of `size` bytes from `source` to byte `offset` of the
 * character base of each target in `target` (main/sub engine, BG/OBJ).
 * `extra` goes with the first copy only, the others get null. */
void UploadSpriteTilesToVram(int target, int source, int offset, int size, u32 *extra) {
    /* An integer copy of `extra`; a pointer copy compiles differently. */
    u32 first = (u32) extra;

    if (size != 0) {
        if (target & GRAPHICS_MAIN_ENGINE) {
            if (target & GRAPHICS_BG) {
                QueueDmaCopy(&gDmaQueue, source, offset + GetGraphicsTileBase(GRAPHICS_ONLY_MAIN_BG(target)),
                             size, DMA_WIDTH_32, first);
                first = 0;
            }
            if (target & GRAPHICS_OBJ) {
                QueueDmaCopy(&gDmaQueue, source, offset + GetGraphicsTileBase(GRAPHICS_ONLY_MAIN_OBJ(target)),
                             size, DMA_WIDTH_32, first);
                first = 0;
            }
        }
        if (target & GRAPHICS_SUB_ENGINE) {
            if (target & GRAPHICS_BG) {
                QueueDmaCopy(&gDmaQueue, source, offset + GetGraphicsTileBase(GRAPHICS_ONLY_SUB_BG(target)),
                             size, DMA_WIDTH_32, first);
                first = 0;
            }
            if (target & GRAPHICS_OBJ) {
                QueueDmaCopy(&gDmaQueue, source, offset + GetGraphicsTileBase(GRAPHICS_ONLY_SUB_OBJ(target)),
                             size, DMA_WIDTH_32, first);
            }
        }
    }
}
