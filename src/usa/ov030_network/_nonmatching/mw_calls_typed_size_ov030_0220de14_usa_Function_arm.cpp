/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MakeDifferChannelList ov030_0220de14_usa_Function
/* NAMES END */
#include "wwdiy/dwc_core.h"

/* Marks as still to be found the candidates that were heard on another
 * channel than their own, and returns how many there are. */
extern "C" u8 MakeDifferChannelList(AcSearchWork *search)
{
    u8 count = 0;
    s32 i;

    for (i = 0; i < search->candidateCount; i++) {
        u8 *channelAndFound = &search->candidates[0].rssi + 1 + i * 4;

        if (search->candidates[i].state == AC_RESULT_NONE &&
            search->beacons[i].channel - 1 != (*channelAndFound & 0x7f)) {
            *channelAndFound &= ~0x80;
            count++;
        } else {
            *channelAndFound |= 0x80;
        }
    }
    return count;
}
