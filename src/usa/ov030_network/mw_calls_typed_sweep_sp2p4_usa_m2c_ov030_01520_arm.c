/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_OVRlFree ov030_0224465c_usa_m2c_sweep_sp2p4_natural
#define gDwcUtilVram target_02255810
#define DWCi_LSTlErase target_02244208
#define DWCi_QUElPushBack target_022428b0
/* NAMES END */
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
