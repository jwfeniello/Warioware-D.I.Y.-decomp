#include "wwdiy/dwc_move.h"

/* The sprites of both screens, all off the screen; 64 of each can be taken. */
void DWCi_OBJlInit(void)
{
    UtilStack *freeOam;
    int screen;
    int offset;
    void **place;

    gDwcUtilOam = DWCi_HEAPlAllocEx(sizeof(OamBuffer), 4);
    MIi_CpuClearFast(0x200, gDwcUtilOam, 0x800);
    screen = 0;
    offset = 0;
    do {
        freeOam = DWCi_QUElFormEx(64, (u8 *)gDwcUtilOam + offset, 8);
        offset += sizeof(gDwcUtilOam->oam[0]);
        place = (void **)gDwcUtilOam + screen;
        screen += 1;
        place[0x800 / 4] = freeOam; /* freeOam[screen] */
    } while (screen < 2);
    gDwcUtilOam->task = DWCi_TSKlForm(TASKS_VBLANK, obj_taskTransfer, 0, 200);
}
