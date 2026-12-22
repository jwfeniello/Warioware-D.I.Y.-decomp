#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/ov030_network.h"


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
