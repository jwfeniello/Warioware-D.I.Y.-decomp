#include "wwdiy/dwc_move.h"

/* Turns the screens off when the DS is closed and on when it is opened. */
void DWCi_IPTlCheckFold(void)
{
    if (gDwcUtilInput.lidClosed) {
        if (!((SHARED_KEYS & SHARED_KEYS_LID) >> 15) && PM_SetLCDPower(1))
            gDwcUtilInput.lidClosed = 0;
    } else {
        if (((SHARED_KEYS & SHARED_KEYS_LID) >> 15) && PM_SetLCDPower(0))
            gDwcUtilInput.lidClosed = 1;
    }
}
