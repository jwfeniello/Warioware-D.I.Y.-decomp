/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocMpPeerData main_0201abd4_usa_m2c_consensus_sweep_sp2p4_natural
#define MpAssertFailed target_0201856c
#define AllocMpBuffer target_0201e23c
#define gMpMgr target_021a2b34
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

/* Allocates the data buffer of a peer, if peers have data. */
void AllocMpPeerData(MpSRMgr *manager, MpPeer *peer)
{
    unsigned size;

    if (peer->data != 0) {
        MpAssertFailed(0x907);
    }
    size = manager->peerDataSize;
    if (size == 0) {
        return;
    }
    peer->data = AllocMpBuffer(gMpMgr, size);
}
