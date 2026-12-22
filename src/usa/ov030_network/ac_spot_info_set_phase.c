#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/main_lib_nitro.h"
#include "wwdiy/decls/ov030_network.h"

extern AcBlocks gAcBlocks;
u8 DWCi_ConvConnectAPType();

/* Copies the id of the hotspot connected to (10 bytes); 0 if it is none
 * (only kinds 4, shop, and 8 have one). */
s32 DWC_AC_GetApSpotInfo(u8 *spotInfo) {
    s32 found;
    u32 phase;
    u8 type;

    found = 0;
    phase = DWCi_AC_GetPhase();
    if ((phase >= AC_PHASE_TEST_START) && (phase <= AC_PHASE_COMPLETE)) {
        type = gAcBlocks.control->apType;
        if ((type != 4) && (type != 8)) {

        } else {
            MI_CpuCopy8(gAcBlocks.control->spotInfo, spotInfo, 0xA);
            found = 1;
        }
    }
    return found;
}

/* Enters a phase, and notes how far the connection came for the error code. */
void DWCi_AC_SetPhase(u8 phase) {
    AcSearchWork *search;
    AcControl *control;

    control = DWCi_AC_GetMemPtr(AC_MEM_CONTROL);
    search = DWCi_AC_GetMemPtr(AC_MEM_SEARCH);
    control->phase = phase;
    if ((u32) phase >= AC_PHASE_COMPLETE) {
        return;
    }
    if ((u32) phase > (u32) control->endPhase) {
        control->endPhase = phase;
        if ((u32) phase > AC_PHASE_CONNECT_START) {
            control->endType = DWCi_ConvConnectAPType(search->connectType);
            control->endState = search->candidates[search->candidateNo].state;
        }
    }
}
