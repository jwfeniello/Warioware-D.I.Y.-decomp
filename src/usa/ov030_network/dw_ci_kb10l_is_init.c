#include "wwdiy/dwc_util.h"

/* Whether the number pad is on the screen. */
s32 DWCi_KB10lIsInit(void) {
    if (gDwcUtilNumberPad != NULL) {
        return 1;
    }
    return 0;
}
