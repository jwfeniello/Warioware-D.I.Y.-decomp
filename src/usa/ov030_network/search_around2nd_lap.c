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
