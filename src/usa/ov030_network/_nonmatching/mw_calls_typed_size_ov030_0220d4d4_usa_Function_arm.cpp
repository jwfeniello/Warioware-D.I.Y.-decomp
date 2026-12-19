/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetConnectType ov030_0220d4d4_usa_Function
#define strncmp target_020ab684
#define DWCi_AC_CheckNintendoSSID target_0220cdc0
#define DWCi_AC_CheckFreespot target_0220db74
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" {
s32 strncmp(void *, void *, u32);
s32 DWCi_AC_CheckNintendoSSID(AcBeacon *);
s32 DWCi_AC_CheckFreespot(AcBeacon *);
}

/* Which setting or kind of access point (AC_TARGET_*) the chosen candidate
 * is. If several targets have its SSID, sameSsid is set, they are marked,
 * and each further call gives the next of them. */
/* The flag nibbles are written by hand: bit fields compile differently. */
#define SAME_SSID_BYTE ((u8 *)search)[0xd0c]      /* .sameSsid is its bits 6 and 7 */

extern "C" u8 GetConnectType(AcSearchWork *search)
{
    AcBeacon *beacon = &search->beacons[search->candidateNo];
    s32 type = 0;
    s32 matches, i;

    if (((SAME_SSID_BYTE >> 6) & 3) == 0) {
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
#define TARGET ((AcSearchWork *)target)->targets[0]
            u8 *target = (u8 *)search + i * sizeof(AcTarget);
            u16 length = beacon->ssidLength;

            if (length == TARGET.length && strncmp(beacon->ssid, TARGET.ssid, length) == 0) {
                if (matches == 0) {
                    type = TARGET.type;
                } else {
                    target[0x300] = (target[0x300] & ~0xf0) | 0x10;         /* TARGET.duplicate = 1 */
                    SAME_SSID_BYTE = (SAME_SSID_BYTE & ~0xc0) | 0x40;
                }
                matches++;
            }
        }
    } else {
        matches = 0;
        for (i = 0; i < search->targetCount; i++) {
            AcTarget *target = &search->targets[i];
            u8 flags = *(u8 *)target;

            if (((flags >> 4) & 0xf) == 1) {
                if (matches == 0) {
                    *(u8 *)target = flags & ~0xf0;          /* .duplicate = 0 */
                    type = target->type;
                }
                matches++;
            }
        }
        if (matches == 1)
            SAME_SSID_BYTE &= ~0xc0;
    }
    return (u8)type;
}
