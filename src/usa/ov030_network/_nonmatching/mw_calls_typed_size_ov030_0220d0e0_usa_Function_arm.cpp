/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SortList ov030_0220d0e0_usa_Function
#define MIi_CpuCopy32 target_02095540
#define MIi_CpuClear32 target_02095524
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" {
void MIi_CpuCopy32(const void *, void *, u32);
void MIi_CpuClear32(u32, void *, u32);
}

struct Saved {
    u8 candidate[sizeof(AcCandidate)];
    u8 beacon[sizeof(AcBeacon)];
};

/* Moves a candidate up past those with a weaker signal, then clears the
 * spare entry at the end. */
extern "C" void SortList(s32 index, AcSearchWork *search)
{
    Saved saved;
    /* Bytes, so that the index is multiplied as in the original. */
    u8 *candidates = (u8 *)search->candidates;
    u8 *beacons = (u8 *)search->beacons;
    s32 above;

    for (above = index - 1; above >= 0; above--) {
        if (candidates[index * 4 + 2] < candidates[above * 4 + 2])     /* rssi */
            break;
        MIi_CpuCopy32(candidates + above * 4, saved.candidate, 4);
        MIi_CpuCopy32(candidates + index * 4, candidates + above * 4, 4);
        MIi_CpuCopy32(saved.candidate, candidates + index * 4, 4);
        MIi_CpuCopy32(beacons + above * 0xc0, saved.beacon, 0xc0);
        MIi_CpuCopy32(beacons + index * 0xc0, beacons + above * 0xc0, 0xc0);
        MIi_CpuCopy32(saved.beacon, beacons + index * 0xc0, 0xc0);
        index = above;
    }
    MIi_CpuClear32(0, candidates + AC_CANDIDATE_MAX * 4, sizeof(AcCandidate));
    MIi_CpuClear32(0, beacons + AC_CANDIDATE_MAX * 0xc0, sizeof(AcBeacon));
}
