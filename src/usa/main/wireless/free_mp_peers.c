#include "wwdiy/multiplayer_calls.h"

void FreeMpBuffer(MpMgr *session, void **buffer);

/* Frees the data buffers of all peers and forgets the peers. The address is
 * that of manager->peers[aid].data; written so, it compiles differently. */
void FreeMpPeers(MpSRMgr *manager)
{
    unsigned aid;

    aid = 0;
    do {
        FreeMpBuffer(gMpMgr,
                                     &((MpPeer *)(aid * sizeof(MpPeer) + (int)manager->peers))->data);
        aid++;
    } while (aid < MP_MAX_PEERS);
    ClearMpPeers(manager);
}
