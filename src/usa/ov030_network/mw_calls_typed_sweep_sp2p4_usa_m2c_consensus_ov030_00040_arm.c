/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckStartStealthSearch ov030_0220e710_usa_m2c_consensus_sweep_sp2p4_natural
#define DWCi_AC_GetStealthChannel target_0220e0bc
#define DWCi_AC_MakeSearchList target_0220dae0
#define SearchAround2ndLap target_0220e2f8
/* NAMES END */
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
