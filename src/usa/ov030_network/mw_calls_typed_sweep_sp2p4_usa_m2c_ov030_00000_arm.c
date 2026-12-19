/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_AC_GetApSpotInfo ov030_0220c614_usa_m2c_sweep_sp2p4_natural
#define DWCi_AC_SetPhase ov030_0220ca10_usa_m2c_sweep_sp2p4_natural
#define gAcBlocks target_02252720
#define DWCi_AC_GetMemPtr target_0220c9b8
#define MI_CpuCopy8 target_020956d8
#define DWCi_AC_GetPhase target_0220ca70
#define DWCi_ConvConnectAPType target_0220cb6c
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern AcBlocks gAcBlocks;
void MI_CpuCopy8();
void *DWCi_AC_GetMemPtr();
u32 DWCi_AC_GetPhase();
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
