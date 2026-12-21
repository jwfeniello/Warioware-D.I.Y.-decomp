#include "wwdiy/dwc_core.h"

extern "C" {
s32 strncmp(void *, void *, u32);
s32 DWCi_AC_CheckNintendoSSID(AcBeacon *, AcSearchWork *);
}

/* The kind (AC_TARGET_*) of the candidate with the beacon's SSID, or -1. */
extern "C" s32 CompareListDiff(AcBeacon *beacon, AcSearchWork *search)
{
    s32 i, count;
    u16 length;

    if (beacon->ssidLength == 0x20) {
        s32 type = DWCi_AC_CheckNintendoSSID(beacon, search);
        if (type > 0)
            return type;
    }
    count = search->candidateCount;
    length = beacon->ssidLength;
    for (i = 0; i < count; i++) {
        /* Both are the entry's field, written so that the code stays the same. */
#define BEACON ((AcSearchWork *)((u8 *)search + i * sizeof(AcBeacon)))->beacons[0]
#define CANDIDATE_TYPE ((u8 *)search)[0x445 + i * 4]
        if (length == BEACON.ssidLength) {
            if (strncmp(beacon->ssid, BEACON.ssid, length) == 0)
                return CANDIDATE_TYPE;
        }
    }
    return -1;
}
