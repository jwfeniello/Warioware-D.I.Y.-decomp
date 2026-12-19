/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NextSearchCheck ov030_0220e588_usa_Function
#define CheckStartStealthSearch target_0220e710
#define DWCi_AC_MakeSearchList target_0220dae0
#define SearchAround2ndLap target_0220e2f8
#define DWCi_AC_SearchReStart target_0220e124
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" {
s32 DWCi_AC_MakeSearchList(s32);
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
