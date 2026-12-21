#include "wwdiy/dwc_util.h"

/* Puts the four corners of the cursor around a button. */
void DWCi_FOCUSlDisp4(int left, int right, int top, int bottom) {
    int cell;
    int corner;

    cell = 6;
    DWCi_FOCUSlDelete();
    corner = 0;
    do {
        gDwcUtilFocusCells[corner] = DWCi_CEINlSetExCell(DWC_UTIL_MAIN, cell, 1);
        DWCi_CELLlSetPriority(gDwcUtilFocusCells[corner], -1, 1);
        corner++;
        cell++;
    } while (corner < 4);
    DWCi_CELLlSetPosition(gDwcUtilFocusCells[0], -1, left, top);
    DWCi_CELLlSetPosition(gDwcUtilFocusCells[1], -1, right, top);
    DWCi_CELLlSetPosition(gDwcUtilFocusCells[2], -1, left, bottom);
    DWCi_CELLlSetPosition(gDwcUtilFocusCells[3], -1, right, bottom);
}
