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
