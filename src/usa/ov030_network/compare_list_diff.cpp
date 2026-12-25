#include "wwdiy/dwc_core.h"

extern "C" {
s32 strncmp(const void *, const void *, u32) __attribute__((pure));   /* only reads memory */
s32 DWCi_AC_CheckNintendoSSID(AcBeacon *, AcSearchWork *);
}

/* The kind (AC_TARGET_*) of the candidate with the beacon's SSID, or -1. */
extern "C" s32 CompareListDiff(AcBeacon *beacon, AcSearchWork *search)
{
    s32 i;

    if (beacon->ssidLength == 0x20) {
        s32 type = DWCi_AC_CheckNintendoSSID(beacon, search);
        if (type > 0)
            return type;
    }
    for (i = 0; i < search->candidateCount; i++) {
        if (beacon->ssidLength == search->beacons[i].ssidLength &&
            strncmp(beacon->ssid, search->beacons[i].ssid, beacon->ssidLength) == 0)
            return search->candidates[i].type;
    }
    return -1;
}
