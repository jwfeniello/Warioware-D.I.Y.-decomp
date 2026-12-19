/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckDuplicate ov030_0220cbb4_usa_Function
#define strncmp target_020ab684
#define gAcBlocks target_02252720
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" {
s32 strncmp(void *, void *, u32);
extern AcBlocks gAcBlocks;
}

/* 2 if another access point with one of the DS's settings has the name of
 * the one connected to, else 1. */
extern "C" s32 CheckDuplicate(void)
{
    AcSearchWork *search = gAcBlocks.search;
    u8 connected = search->candidateNo;
    u8 *firstBssid = search->beacons[0].bssid;
    u8 count;
    u8 i;

    if (search->connectType >= AC_TARGET_NWCUSBAP)
        return 1;
    count = search->candidateCount;
    for (i = 0; i < count; i++) {
        if (i == connected)
            continue;
        if (search->candidates[i].type >= AC_TARGET_NWCUSBAP)
            continue;
        if (strncmp(firstBssid + connected * 0xc0, firstBssid + i * 0xc0, search->beacons[i].ssidLength) == 0)
            return 2;
    }
    return 1;
}
