#include "wwdiy/dwc_core.h"

extern DwcControl *gDwcControl;

void DWCi_SetState(s32 state) {
    gDwcControl->lastState = gDwcControl->state;
    gDwcControl->state = state;
}
