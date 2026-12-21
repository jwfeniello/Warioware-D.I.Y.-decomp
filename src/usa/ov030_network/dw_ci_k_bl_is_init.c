#include "wwdiy/dwc_util.h"

/* Whether the keyboard is on the screen. */
s32 DWCi_KBlIsInit(void) {
    if (gDwcUtilKeyboard != NULL) {
        return 1;
    }
    return 0;
}
