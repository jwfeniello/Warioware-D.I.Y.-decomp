/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_KBlIsInit ov030_0222a964_usa_m2c_abi_sweep_sp2p4_natural
#define gDwcUtilKeyboard target_022556bc
/* NAMES END */
#include "wwdiy/dwc_util.h"

/* Whether the keyboard is on the screen. */
s32 DWCi_KBlIsInit(void) {
    if (gDwcUtilKeyboard != NULL) {
        return 1;
    }
    return 0;
}
