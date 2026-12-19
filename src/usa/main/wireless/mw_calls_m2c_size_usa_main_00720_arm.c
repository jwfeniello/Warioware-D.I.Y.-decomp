/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetMpPeerMask main_0201996c_usa_m2c
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

/* One bit for each peer the manager knows as connected, itself only with
 * `includeSelf`. */
unsigned GetMpPeerMask(MpSRMgr *manager, int includeSelf)
{
    unsigned mask = 0;
    unsigned aid;

    for (aid = 0; aid < MP_MAX_PEERS; aid++) {
        if (includeSelf == 0 && aid == manager->myAid) {
            /* not itself */
        } else if (aid < MP_MAX_PEERS && manager->peers[aid].connected != 0) {
            mask |= 1 << aid;
        }
    }
    return mask;
}
