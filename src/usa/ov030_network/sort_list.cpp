#include "wwdiy/dwc_core.h"

extern "C" {
void MIi_CpuCopy32(const void *, void *, u32);
void MIi_CpuClear32(u32, void *, u32);
}

/* Moves a candidate up past those with a weaker signal, then clears the
 * spare entry at the end. */
extern "C" void SortList(s32 index, AcSearchWork *search)
{
    s32 above;
    AcCandidate *candidates = search->candidates;
    AcBeacon *beacons = search->beacons;
    AcCandidate candidate;
    AcBeacon beacon;

    for (above = index - 1; above >= 0; above--) {
        if (candidates[index].rssi < candidates[above].rssi)
            break;
        MIi_CpuCopy32(&candidates[above], &candidate, sizeof(AcCandidate));
        MIi_CpuCopy32(&candidates[index], &candidates[above], sizeof(AcCandidate));
        MIi_CpuCopy32(&candidate, &candidates[index], sizeof(AcCandidate));
        MIi_CpuCopy32(&beacons[above], &beacon, sizeof(AcBeacon));
        MIi_CpuCopy32(&beacons[index], &beacons[above], sizeof(AcBeacon));
        MIi_CpuCopy32(&beacon, &beacons[index], sizeof(AcBeacon));
        index = above;
    }
    MIi_CpuClear32(0, &candidates[AC_CANDIDATE_MAX], sizeof(AcCandidate));
    MIi_CpuClear32(0, &beacons[AC_CANDIDATE_MAX], sizeof(AcBeacon));
}
