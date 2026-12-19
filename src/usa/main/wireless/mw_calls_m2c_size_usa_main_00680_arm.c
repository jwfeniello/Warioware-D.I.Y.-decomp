/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TakeMpPacketSkipped main_02018c2c_usa_m2c
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

/* Whether the receiver has missed a packet since the last call, so that the
 * sender must be asked to go back. */
int TakeMpPacketSkipped(MpRecvHandle *receiver)
{
    if (receiver->skipped != 0) {
        receiver->skipped = 0;
        return 1;
    }
    return 0;
}
