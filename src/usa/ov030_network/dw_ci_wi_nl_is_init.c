#include "wwdiy/dwc_move.h"

/* Whether a dialog is on the screen. */
int DWCi_WINlIsInit(void)
{
    if (gDwcUtilWindow != NULL) {
        return 1;
    }
    return 0;
}
