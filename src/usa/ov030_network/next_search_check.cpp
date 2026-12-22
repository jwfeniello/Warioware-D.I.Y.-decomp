#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/ov030_network.h"

extern "C" {
s32 CheckStartStealthSearch(AcSearchWork *);
s32 SearchAround2ndLap(AcSearchWork *);
void DWCi_AC_SearchReStart(s32);
}

/* There are two rounds. */
#define NEXT_ROUND(search) ((search)->round >= 1 ? AC_PHASE_SEARCH_END : SearchAround2ndLap(search))

/* Chooses and begins the search that follows a finished one. */
extern "C" s32 NextSearchCheck(AcSearchWork *search, s32 phase)
{
    switch (phase) {
    case AC_PHASE_SEARCH_AROUND:
        if (search->candidateCount != 0 || search->stealthChannels != 0) {
            if (DWCi_AC_MakeSearchList(1) != 0)
                phase = AC_PHASE_SEARCH_DIFFER_CHANNEL;
            else
                phase = CheckStartStealthSearch(search);
        } else
            phase = NEXT_ROUND(search);
        break;
    case AC_PHASE_SEARCH_DIFFER_CHANNEL:
        phase = CheckStartStealthSearch(search);
        break;
    case AC_PHASE_SEARCH_STEALTH:
        phase = NEXT_ROUND(search);
        break;
    }
    DWCi_AC_SearchReStart(phase);
    return phase;
}
