/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_WINlIsInit ov030_0223e818_usa_m2c_abi_sweep_sp2p4_natural
#define gDwcUtilWindow target_022557bc
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Whether a dialog is on the screen. */
int DWCi_WINlIsInit(void)
{
    if (gDwcUtilWindow != NULL) {
        return 1;
    }
    return 0;
}
