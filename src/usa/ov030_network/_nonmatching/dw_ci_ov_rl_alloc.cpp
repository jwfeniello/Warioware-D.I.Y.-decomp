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
    int units;
    int interrupts;

    block = (VramBlock *)DWCi_QUElPopBack(gDwcUtilVram[screen].freeBlocks);
    units = (int)((size + 3) & ~3) >> 2;
    block->size = units;
    interrupts = OS_DisableIrqMask(1);
    if (fromFront) {
        at = HEAD(screen);
        if (at != TAIL(screen)) {
            VramBlock *end = TAIL(screen);
            do {
                VramBlock *next = at->next;
                int start = at->offset + at->size;
                if (start + units <= next->offset) {
                    block->offset = start;
                    DWCi_LSTlInsert(next, block);
                    break;
                }
                at = next;
            } while (at != end);
        }
        if (at == TAIL(screen)) {
            OS_Terminate();
        }
    } else {
        at = TAIL(screen);
        if (at != HEAD(screen)) {
            VramBlock *stop = HEAD(screen);
            do {
                VramBlock *prev = at->prev;
                int start = at->offset - units;
                if (start >= prev->offset + prev->size) {
                    block->offset = start;
                    DWCi_LSTlInsert(at, block);
                    break;
                }
                at = prev;
            } while (at != stop);
        }
        if (at == HEAD(screen)) {
            OS_Terminate();
        }
    }
    *offset = block->offset;
    OS_EnableIrqMask(interrupts);
    return block;
}
