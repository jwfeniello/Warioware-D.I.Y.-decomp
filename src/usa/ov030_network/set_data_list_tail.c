#include "wwdiy/dwc_core.h"

extern void MIi_CpuCopy32(AcBeacon *, AcBeacon *, u32);

#pragma always_inline on

/* Signal strength out of WM's rssi, whose bit 1 says that 25 is already
 * counted in. */
static inline s32 GetLevel(u16 rssi) {
    return ((rssi & 2) == 0) ? (u8)((rssi >> 2) + 0x19) : (u8)(rssi >> 2);
}

/* Writes a beacon into the spare candidate at the end of the list. */
void SetDataListTail(u8 type, AcBeacon *beacon, u8 channel, AcSearchWork *search) {
    AcCandidate *candidate = &search->candidates[AC_CANDIDATE_MAX];

    candidate->type = type;
    candidate->rssi = GetLevel(beacon->rssi);
    candidate->channel = channel;
    MIi_CpuCopy32(beacon, &search->beacons[AC_CANDIDATE_MAX], sizeof(AcBeacon));
}
