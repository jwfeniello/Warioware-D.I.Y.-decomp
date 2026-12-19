/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpDateList ov030_0220d074_usa_linear_guards
#define MIi_CpuCopy32 target_02095540
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern void MIi_CpuCopy32(u32, u32, u32);

#pragma always_inline on

/* Signal strength out of WM's rssi: without bit 1, 25 is to be added. */
static inline u8 GetLevel(u16 rssi) {
    return ((rssi & 2) == 0) ? (u8)((rssi >> 2) + 0x19) : (u8)(rssi >> 2);
}

/* Takes a candidate's new beacon; its channel counts if the signal is better. */
void UpDateList(s32 index, AcBeacon *beacon, u8 channel, AcSearchWork *search) {
    u16 rssi = beacon->rssi;
    AcCandidate *candidate = &search->candidates[index];
    u8 *beacons = (u8 *)search->beacons;
    u32 offset = index * 0xc0;
    u8 level = GetLevel(rssi);
    if (level > candidate->rssi) {
        candidate->rssi = level;
        candidate->channel = channel;
    }
    MIi_CpuCopy32((u32)beacon, (u32)(beacons + offset), sizeof(AcBeacon));
}
