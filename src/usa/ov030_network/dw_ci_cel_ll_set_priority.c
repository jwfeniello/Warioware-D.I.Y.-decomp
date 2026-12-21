#include "wwdiy/dwc_move.h"

/* Sets the display priority of one sprite of a cell, or of all (-1). */
void DWCi_CELLlSetPriority(UtilCell *cell, int index, int priority)
{
    OamAttr *oam;
    int i;

    oam = cell->oam;
    if (index >= 0) {
        oam[index].attr2 = (oam[index].attr2 & ~0xC00) | (priority << 10);
        return;
    }
    i = 0;
    if ((int)cell->count <= 0) {
        return;
    }
    do {
        OamAttr *sprite = &oam[i];
        u16 attr2 = sprite->attr2;
        i++;
        *(s16 *)&sprite->attr2 = (attr2 & ~0xC00) | (priority << 10);
    } while (i < cell->count);
}
