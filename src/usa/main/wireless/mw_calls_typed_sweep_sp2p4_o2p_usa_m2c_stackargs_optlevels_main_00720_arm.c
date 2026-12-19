/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeMpPeers main_0201ac50_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define FreeMpBuffer target_0201a9a0
#define gMpMgr target_021a2b34
#define ClearMpPeers target_0201acb0
/* NAMES END */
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
