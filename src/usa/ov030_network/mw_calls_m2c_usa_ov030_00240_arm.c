/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_SetState ov030_02217b48_usa_m2c
#define gDwcControl target_02252874
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern DwcControl *gDwcControl;

void DWCi_SetState(s32 state) {
    gDwcControl->lastState = gDwcControl->state;
    gDwcControl->state = state;
}
