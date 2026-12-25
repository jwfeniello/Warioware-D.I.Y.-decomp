#include "wwdiy/dwc_core.h"

extern "C" {
s32 strncmp(void *, void *, u32);
extern AcBlocks gAcBlocks;
}

/* 2 if another access point with one of the DS's settings has the name of
 * the one connected to, else 1. */
extern "C" s32 CheckDuplicate(void)
{
    u8 i;
    u8 connected;
    AcSearchWork *search;
    u8 count;

    search = gAcBlocks.search;
    connected = search->candidateNo;
    u8 *first = search->beacons[0].bssid;
    u32 offset = connected * sizeof(AcBeacon);

    if (search->connectType >= AC_TARGET_NWCUSBAP)
        return 1;
    count = search->candidateCount;
    for (i = 0; i < count; i++) {
        if (i == connected)
            continue;
        if (search->candidates[i].type >= AC_TARGET_NWCUSBAP)
            continue;
        if (strncmp(first + offset, search->beacons[i].bssid, search->beacons[i].ssidLength) == 0)
            return 2;
    }
    return 1;
}
