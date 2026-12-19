/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountMpPeers main_020199c0_usa_m2c_register
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

/* The number of peers the manager knows as connected, itself included. */
unsigned CountMpPeers(MpSRMgr *manager)
{
    unsigned count = 0;
    unsigned aid;

    for (aid = 0; aid < MP_MAX_PEERS; aid++) {
        if (aid < MP_MAX_PEERS && manager->peers[aid].connected != 0) {
            count += 1;
        }
    }
    return count;
}
