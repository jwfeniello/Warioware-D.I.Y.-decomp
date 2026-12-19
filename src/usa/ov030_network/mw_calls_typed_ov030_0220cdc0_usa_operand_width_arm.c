/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_AC_CheckNintendoSSID ov030_0220cdc0_usa_operand_width
#define DWCi_AC_GetMemPtr target_0220c9b8
#define DWCi_AC_CheckNintendoShopAP target_0220ecd8
#define DWCi_AC_CheckNintendoUsbAP target_0220ed84
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern AcSearchWork *DWCi_AC_GetMemPtr(u32);
extern u32 DWCi_AC_CheckNintendoShopAP(u8 *);
extern u32 DWCi_AC_CheckNintendoUsbAP(u8 *);

/* Whether a protected access point's SSID is one of Nintendo's own:
 * AC_TARGET_NWCUSBAP, AC_TARGET_NDWCSHAP or -1. */
s32 DWCi_AC_CheckNintendoSSID(AcBeacon *beacon) {
    AcSearchWork *search = DWCi_AC_GetMemPtr(AC_MEM_SEARCH);
    unsigned mode;

    mode = search->mode;
    if ((mode == AC_MODE_ALL || mode == AC_MODE_NWCUSBAP) &&
        (((int)beacon->capability >> 4) & 1) == 1 &&
        DWCi_AC_CheckNintendoUsbAP(beacon->ssid) == 1) {
        return AC_TARGET_NWCUSBAP;
    }

    mode = search->mode;
    if ((mode == AC_MODE_ALL || mode == AC_MODE_NDWCSHAP) &&
        (((int)beacon->capability >> 4) & 1) == 1 &&
        DWCi_AC_CheckNintendoShopAP(beacon->ssid) == 1) {
        return AC_TARGET_NDWCSHAP;
    }

    return -1;
}
