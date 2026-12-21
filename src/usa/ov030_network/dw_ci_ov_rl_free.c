#include "wwdiy/dwc_move.h"

/* Gives a block of object VRAM back to the screen it belongs to. */
void DWCi_OVRlFree(VramBlock *block)
{
    int screen;

    screen = 0;
    DWCi_LSTlErase(block);
    if (block >= (VramBlock *)&gDwcUtilVram[1]) {
        screen = 1;
    }
    DWCi_QUElPushBack(gDwcUtilVram[screen].freeBlocks, block);
}
