/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetDataListTail ov030_0220d028_usa_linear_guards
#define MIi_CpuCopy32 target_02095540
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern void MIi_CpuCopy32(AcBeacon *, AcBeacon *, u32);

/* Writes a beacon into the spare candidate at the end of the list. */
void SetDataListTail(u8 type, AcBeacon *beacon, u8 channel, AcSearchWork *search) {
    u16 rssi;

    search->candidates[AC_CANDIDATE_MAX].type = type;
    rssi = beacon->rssi;
    if ((u32)(rssi & 2) == 0) {
    }
    search->candidates[AC_CANDIDATE_MAX].rssi = ((u32)(rssi & 2) == 0 ? ((s32)rssi >> 2) + 0x19 : (s32)rssi >> 2) & 0xffu;
    search->candidates[AC_CANDIDATE_MAX].channel = channel;
    MIi_CpuCopy32(beacon, &search->beacons[AC_CANDIDATE_MAX], sizeof(AcBeacon));
    return;
}
