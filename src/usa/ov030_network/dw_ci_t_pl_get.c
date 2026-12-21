#include "wwdiy/dwc_move.h"

/* Where the pen is, or where it was last. Returns whether it is down. */
u8 DWCi_TPlGet(UtilPoint *point)
{
    UtilInput *input;
    if ((SHARED_KEYS & SHARED_KEYS_LID) >> 15)
        return 0;
    input = gDwcUtilInput.input;
    if (!gDwcUtilInput.input->touching) {
        *point = gDwcUtilInput.input->prevPoint;
        return 0;
    }
    *point = gDwcUtilInput.input->point;
    return 1;
}
