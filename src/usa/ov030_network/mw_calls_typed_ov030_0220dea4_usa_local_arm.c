/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckDifferChannelStart ov030_0220dea4_usa_local
/* NAMES END */
#include "wwdiy/dwc_core.h"

/* The first candidate that is still to be found on its own channel. */
u8 CheckDifferChannelStart(AcSearchWork *search) {
    u8 count;
    u8 i;
    u8 first;

    count = search->candidateCount;
    first = 0;
    i = 0;
    if ((u32) count > (u32) first) {
next:
        if (search->candidates[i].found == 0) {
            first = i;
        } else {
            i += 1;
            if ((u32) i < (u32) count) {
                goto next;
            }
        }
    }
    return first;
}
