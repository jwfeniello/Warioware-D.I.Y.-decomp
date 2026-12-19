/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_AC_Free ov030_0220c830_usa_m2c_abi_sweep_sp2p4_natural
#define DWCi_AC_FreeAll ov030_0220c894_usa_m2c_abi_sweep_sp2p4_natural
#define DWCi_AC_GetPhase ov030_0220ca70_usa_m2c_abi_sweep_sp2p4_natural
#define DWCi_AC_GetMemPtr target_0220c9b8
#define gAcBlocks target_02252720
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern AcBlocks gAcBlocks;
void *DWCi_AC_GetMemPtr();

/* Gives a block back to the caller's allocator, if it exists. */
void DWCi_AC_Free(s32 block, void *memory, s32 size) {
    u8 allocated;
    AcControl *control;

    control = DWCi_AC_GetMemPtr(AC_MEM_CONTROL);
    if (control == NULL) {
        return;
    }
    allocated = control->allocated;
    if (!(allocated & block)) {
        return;
    }
    control->allocated = (u8) (allocated & ~block);
    control->release(block, memory, size);
    if (block == AC_MEM_CONTROL) {
        gAcBlocks.control = NULL;
    }
}

/* Frees every block that still exists, the control block last. */
void DWCi_AC_FreeAll(void) {
    u8 allocated;
    AcControl *control;
    void *search;
    void *netcheck;
    void *socConfig;
    void *wcm;

    control = DWCi_AC_GetMemPtr(AC_MEM_CONTROL);
    if (control == NULL) {
        return;
    }
    if (control->allocated & AC_MEM_SEARCH) {
        search = DWCi_AC_GetMemPtr(AC_MEM_SEARCH);
        control->allocated = (u8) (control->allocated & ~AC_MEM_SEARCH);
        control->release(AC_MEM_SEARCH, search, sizeof(AcSearchWork));
    }
    if (control->allocated & AC_MEM_NETCHECK) {
        netcheck = DWCi_AC_GetMemPtr(AC_MEM_NETCHECK);
        control->allocated = (u8) (control->allocated & ~AC_MEM_NETCHECK);
        control->release(AC_MEM_NETCHECK, netcheck, sizeof(AcNetcheckParam));
    }
    if (control->allocated & AC_MEM_SOC_CONFIG) {
        socConfig = DWCi_AC_GetMemPtr(AC_MEM_SOC_CONFIG);
        control->allocated = (u8) (control->allocated & ~AC_MEM_SOC_CONFIG);
        control->release(AC_MEM_SOC_CONFIG, socConfig, sizeof(AcSocConfig));
    }
    if (control->allocated & AC_MEM_WCM) {
        wcm = DWCi_AC_GetMemPtr(AC_MEM_WCM);
        control->allocated = (u8) (control->allocated & ~AC_MEM_WCM);
        control->release(AC_MEM_WCM, wcm, 0x2300);
    }
    allocated = control->allocated;
    if (!(allocated & AC_MEM_CONTROL)) {
        return;
    }
    control->allocated = (u8) (allocated & ~AC_MEM_CONTROL);
    control->release(AC_MEM_CONTROL, control, sizeof(AcControl));
    gAcBlocks.control = NULL;
}

u32 DWCi_AC_GetPhase(void) {
    if (gAcBlocks.control != NULL) {
        return (u32) gAcBlocks.control->phase;
    }
    return AC_PHASE_NULL;
}
