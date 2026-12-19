/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SearchAround2ndLap ov030_0220e2f8_usa_recovered_types
#define DWCi_AC_MakeSearchList target_0220dae0
/* NAMES END */
#include "wwdiy/dwc_core.h"

u8 DWCi_AC_MakeSearchList(s32);

/* Begins the search again, now on the channels that the first round left. */
u8 SearchAround2ndLap(AcSearchWork *search) {
    u8 flags;

    search->attempts = 0;
    flags = ((u8 *)search)[0xd0b];
    search->round++;
    DWCi_AC_MakeSearchList(0);
    search->channel = 1;
    return AC_PHASE_SEARCH_AROUND;
}
