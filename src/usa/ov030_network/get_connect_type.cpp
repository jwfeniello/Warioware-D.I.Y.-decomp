#include "wwdiy/dwc_core.h"

extern "C" {
s32 strncmp(const void *, const void *, u32) __attribute__((pure));   /* only reads memory */
s32 DWCi_AC_CheckNintendoSSID(AcBeacon *);
s32 DWCi_AC_CheckFreespot(AcBeacon *);
}

/* Which setting or kind of access point (AC_TARGET_*) the chosen candidate
 * is. If several targets have its SSID, sameSsid is set, they are marked,
 * and each further call gives the next of them. */
extern "C" u8 GetConnectType(AcSearchWork *search)
{
    s32 type;
    AcBeacon *beacon;
    s32 i;
    s32 matches;

    type = 0;
    beacon = &search->beacons[search->candidateNo];
    if (search->sameSsid == 0) {
        matches = 0;
        if (beacon->ssidLength == 0x20) {
            type = DWCi_AC_CheckNintendoSSID(beacon);
            if (type > 0)
                matches++;
            else
                type = 0;
        } else if (beacon->ssidLength == 8) {
            type = DWCi_AC_CheckFreespot(beacon);
            if (type != 0)
                matches++;
            else
                type = 0;
        }
        for (i = 0; i < search->targetCount; i++) {
            if (beacon->ssidLength == search->targets[i].length &&
                strncmp(beacon->ssid, search->targets[i].ssid, beacon->ssidLength) == 0) {
                if (matches == 0) {
                    type = search->targets[i].type;
                } else {
                    search->targets[i].duplicate = 1;
                    search->sameSsid = 1;
                }
                matches++;
            }
        }
    } else {
        for (i = 0, matches = 0; i < search->targetCount; i++) {
            if (search->targets[i].duplicate == 1) {
                if (matches == 0) {
                    search->targets[i].duplicate = 0;
                    type = search->targets[i].type;
                }
                matches++;
            }
        }
        if (matches == 1)
            search->sameSsid = 0;
    }
    return (u8)type;
}
