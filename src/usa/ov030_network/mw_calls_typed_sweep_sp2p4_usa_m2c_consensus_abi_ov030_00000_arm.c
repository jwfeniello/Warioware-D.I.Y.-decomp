/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_AC_SetSpecifyApEx ov030_0220c6a8_usa_m2c_consensus_abi_sweep_sp2p4_byte
#define DWCi_AC_GetMemPtr target_0220c9b8
#define MI_CpuFill8 target_0209561c
#define MI_CpuCopy8 target_020956d8
#define DWC_AC_SetSpecifyAp target_0220c70c
/* NAMES END */
#include "wwdiy/dwc_core.h"

void *DWCi_AC_GetMemPtr(s32);
void MI_CpuFill8(u32, s32, u32);
void MI_CpuCopy8(const void *, u32, u32);
void DWC_AC_SetSpecifyAp(const u8 *, const u8 *, u8);

/* Makes auto-connect look for one access point only, with its hotspot id
 * and the kind to report for it. */
void DWC_AC_SetSpecifyApEx(const u8 *ssid, const u8 *wepKey, u8 wepMode, const u8 *spotInfo, s32 apType) {
    AcControl *control;

    control = DWCi_AC_GetMemPtr(AC_MEM_CONTROL);
    if (spotInfo != NULL) {
        MI_CpuCopy8(spotInfo, (u32) control->spotInfo, 0xAU);
    } else {
        MI_CpuFill8((u32) control->spotInfo, 0, 0xAU);
    }
    control->fixedApType = apType;
    DWC_AC_SetSpecifyAp(ssid, wepKey, wepMode);
}
