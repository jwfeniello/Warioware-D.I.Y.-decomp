/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_AC_SetApType ov030_0220cac4_usa_cache_types
#define gAcBlocks target_02252720
#define WCM_GetApEssid target_02087204
#define DC_InvalidateRange target_02093df0
#define MI_CpuFill8 target_0209561c
#define DWCi_ConvConnectAPType target_0220cb6c
#define DWCi_AC_GetPostalCode target_0220ed38
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern AcBlocks gAcBlocks;
extern s32 WCM_GetApEssid();
extern s32 DC_InvalidateRange();
extern s32 MI_CpuFill8();
extern s32 DWCi_ConvConnectAPType();
extern s32 DWCi_AC_GetPostalCode();

/* Notes the kind of access point connected to and, for a shop's, the id in
 * its SSID; an id with unprintable characters is cleared. */
void DWCi_AC_SetApType(s32 connectType) {
    s32 ssid;
    s32 i;
    s8 c;
    unsigned int type;
    AcControl *control;

    type = gAcBlocks.control->fixedApType;
    if (type == 0) {
        type = DWCi_ConvConnectAPType((u32) connectType);
    }
    gAcBlocks.control->apType = type;
    ssid = WCM_GetApEssid(0);
    if (ssid != 0) {
        DC_InvalidateRange(ssid, 0x20);
        DWCi_AC_GetPostalCode(ssid, gAcBlocks.control->spotInfo);
    }
    i = 0;
    control = gAcBlocks.control;
next:
    c = ((s8 *) control->spotInfo)[0];          /* control moves on: spotInfo[i] */
    if (((s32) c < 0x20) || ((s32) c > 0x7E)) {
        MI_CpuFill8((u32) gAcBlocks.control->spotInfo, 0, 0xAU);
        return;
    }
    i += 1;
    control = (AcControl *)((u8 *) control + 1);
    if (i >= 0xA) {
        return;
    }
    goto next;
}
