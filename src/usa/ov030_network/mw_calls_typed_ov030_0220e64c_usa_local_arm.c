/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SearchEndCheck ov030_0220e64c_usa_local
#define DWCi_AC_SetError target_0220ca8c
#define WCM_EndSearchAsync target_020850ec
/* NAMES END */
#include "wwdiy/dwc_core.h"

void DWCi_AC_SetError();
s32 WCM_EndSearchAsync();

/* Takes the best candidate not tried yet, at once if its signal is 20 or
 * more, else when the searches are over; then ends the search. With none
 * left the error is "no access point" or "no internet". */
u8 SearchEndCheck(AcSearchWork *search, u8 phaseNow) {
    u8 count;
    u8 i;
    u8 phase;

    phase = phaseNow;
    if (phase == AC_PHASE_ERROR) {
        return phase;
    }
    count = search->candidateCount;
    i = 0;
    if ((u32) count > (u32) i) {
next:
        if (search->candidates[i].state != AC_RESULT_NONE) {
            i += 1;
            if ((u32) i < (u32) count) {
                goto next;
            }
        }
    }
    if (phase == AC_PHASE_SEARCH_END) {
        if (count == i) {
            if (i == 0) {
                DWCi_AC_SetError(AC_ERROR_NO_AP);
            } else {
                DWCi_AC_SetError(AC_ERROR_NO_INET);
            }
            return AC_PHASE_ERROR;
        }
        goto take;
    }
    if (count == 0) {
        return phase;
    }
    if (count == i) {
        return phase;
    }
    if ((u32) search->candidates[i].rssi < 0x14U) {
        return phase;
    }
take:
    search->candidateNo = i;
    if (WCM_EndSearchAsync() != 1) {
        search->resumePhase = phase;
        phase = AC_PHASE_CONNECT_START;
    }
    return phase;
}
