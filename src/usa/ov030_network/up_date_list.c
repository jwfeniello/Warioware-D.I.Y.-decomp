#include "wwdiy/dwc_core.h"

extern void MIi_CpuCopy32(u32, u32, u32);

#pragma always_inline on

/* Signal strength out of WM's rssi, whose bit 1 says that 25 is already
 * counted in. */
static inline s32 GetLevel(u16 rssi) {
    return ((rssi & 2) == 0) ? (u8)((rssi >> 2) + 0x19) : (u8)(rssi >> 2);
}

/* Takes a candidate's new beacon; its channel counts if the signal is better. */
void UpDateList(s32 index, AcBeacon *beacon, u8 channel, AcSearchWork *search) {
    AcCandidate *candidate = &search->candidates[index];
    AcBeacon *kept = &search->beacons[index];
    u8 level = GetLevel(beacon->rssi);

    if (level > candidate->rssi) {
        candidate->rssi = level;
        candidate->channel = channel;
    }
    MIi_CpuCopy32((u32)beacon, (u32)kept, sizeof(AcBeacon));
}
