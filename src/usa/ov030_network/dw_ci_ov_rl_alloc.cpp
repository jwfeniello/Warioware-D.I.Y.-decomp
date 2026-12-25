#include "wwdiy/dwc_move.h"

#define HEAD(screen) (&gDwcUtilVram[screen].head)
#define TAIL(screen) (&gDwcUtilVram[screen].tail)

/* Takes `size` characters of a screen's object VRAM: the first gap that is
 * big enough, from the start or from the end. Stops the DS when there is
 * none. */
extern "C" VramBlock *DWCi_OVRlAlloc(int screen, int size, int fromFront, u32 *offset)
{
    VramBlock *block;
    VramBlock *at;
    int interrupts;
    int units;
    VramBlock *other;

    block = (VramBlock *)DWCi_QUElPopBack(gDwcUtilVram[screen].freeBlocks);
    units = (int)((size + 3) & ~3) >> 2;
    block->size = units;
    interrupts = OS_DisableIrqMask(1);
    if (fromFront) {
        for (at = HEAD(screen); at != TAIL(screen); at = other) {
            int start;

            other = at->next;
            start = at->offset + at->size;
            if (start + units <= other->offset) {
                block->offset = start;
                DWCi_LSTlInsert(other, block);
                break;
            }
        }
        if (at == TAIL(screen))
            OS_Terminate();
    } else {
        for (at = TAIL(screen); at != HEAD(screen); at = other) {
            int start;

            other = at->prev;
            start = at->offset - units;
            if (start >= other->offset + other->size) {
                block->offset = start;
                DWCi_LSTlInsert(at, block);
                break;
            }
        }
        if (at == HEAD(screen))
            OS_Terminate();
    }
    *offset = block->offset;
    OS_EnableIrqMask(interrupts);
    return block;
}
