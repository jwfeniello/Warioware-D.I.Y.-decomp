#include "wwdiy/dwc_core.h"

s8 DWCi_AC_GetStealthChannel(u8);
u8 DWCi_AC_MakeSearchList(s32);
u8 SearchAround2ndLap(AcSearchWork *);

/* Begins the search for hidden access points if there are any; else the
 * second round or the end. Returns the next phase. */
u8 CheckStartStealthSearch(AcSearchWork *search) {
    if ((search->stealthChannels != 0) && (DWCi_AC_MakeSearchList(2) != 0)) {
        search->channel = DWCi_AC_GetStealthChannel(0U);
        return AC_PHASE_SEARCH_STEALTH;
    }
    if ((u32) search->round >= 1U) {
        return AC_PHASE_SEARCH_END;
    }
    return SearchAround2ndLap(search);
}
