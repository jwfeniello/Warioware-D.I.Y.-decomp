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
