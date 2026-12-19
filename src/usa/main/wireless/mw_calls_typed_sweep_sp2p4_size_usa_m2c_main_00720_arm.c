/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocMpPeers main_0201ac1c_usa_m2c_sweep_sp2p4_byte_s
#define ClearMpPeers main_0201acb0_usa_m2c_sweep_sp2p4_byte_s
#define AllocMpPeerData target_0201abd4
#define ClearMpPeer target_0201ac98
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

/* Allocates the data buffer of every peer. */
void AllocMpPeers(MpSRMgr *manager)
{
    unsigned aid;

    for (aid = 0; aid < MP_MAX_PEERS; aid++) {
        AllocMpPeerData(manager, &manager->peers[aid]);
    }
}

/* Forgets every peer: none is connected. */
void ClearMpPeers(MpSRMgr *manager)
{
    unsigned aid;

    for (aid = 0; aid < MP_MAX_PEERS; aid++) {
        ClearMpPeer(manager, &manager->peers[aid]);
    }
}
