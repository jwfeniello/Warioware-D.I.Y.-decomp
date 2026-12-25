#include "wwdiy/dwc_core.h"

/* Marks as still to be found the candidates that were heard on another
 * channel than their own, and returns how many there are. */
extern "C" u8 MakeDifferChannelList(AcSearchWork *search)
{
    s32 i;
    u8 count = 0;

    for (i = 0; i < search->candidateCount; i++) {
        if (search->candidates[i].state == AC_RESULT_NONE &&
            search->beacons[i].channel - 1 != search->candidates[i].channel) {
            search->candidates[i].found = 0;
            count++;
        } else {
            search->candidates[i].found = 1;
        }
    }
    return count;
}
