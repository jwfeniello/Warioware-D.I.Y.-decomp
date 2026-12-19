/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define dwc_ac_wcm_AddList ov030_0220cf60_usa_parameter_types
#define SetDataListTail target_0220d028
#define UpDateList target_0220d074
/* NAMES END */
#include "wwdiy/dwc_core.h"

void SetDataListTail(u8, AcBeacon *, u8, AcSearchWork *);
void UpDateList(s32, AcBeacon *, u8, AcSearchWork *);

/* Adds a beacon to the candidates, or updates the entry with its address.
 * Returns the entry's number; a new one is put at the end (10). */
s32 dwc_ac_wcm_AddList(int type, AcBeacon *beacon, u8 channel, AcSearchWork *search) {
    s32 i;
    s32 index;
    u8 *bssid;                 /* of candidate i */
    u8 newCount;
    u8 count;

    count = search->candidateCount;
    index = -1;
    i = 0;
    if ((s32) count > 0) {
        bssid = search->beacons[0].bssid;
next:
        if ((beacon->bssid[0] == bssid[0]) && (beacon->bssid[1] == bssid[1]) && (beacon->bssid[2] == bssid[2]) &&
            (beacon->bssid[3] == bssid[3]) && (beacon->bssid[4] == bssid[4]) && (beacon->bssid[5] == bssid[5])) {
            index = i;
        } else {
            i += 1;
            bssid += 0xC0;
            if (i < (s32) count) {
                goto next;
            }
        }
    }
    if (index == -1) {
        SetDataListTail(type, beacon, channel, search);
        newCount = search->candidateCount;
        index = AC_CANDIDATE_MAX;
        if ((u32) newCount < AC_CANDIDATE_MAX) {
            search->candidateCount = newCount + 1;
        }
    } else {
        UpDateList(index, beacon, channel, search);
    }
    return index;
}
