#include "wwdiy/multiplayer_calls.h"

void SetMpPeer(MpSRMgr *manager, unsigned aid, int connected, int value, const void *data);

/* The number each system announces for itself; 0 means not known yet. */
#define MP_OWN_PEER_VALUE 0xFEFF

/* The manager learns its own AID: it starts with itself as the only peer,
 * plus the parent if it is a child. */
void SetMpOwnAid(MpSRMgr *manager, unsigned char aid)
{
    ClearMpPeers(manager);
    manager->myAid = aid;
    SetMpPeer(manager, manager->myAid, 1, MP_OWN_PEER_VALUE, 0);
    if (manager->myAid == MP_PARENT_AID) {
        return;
    }
    SetMpPeer(manager, MP_PARENT_AID, 1, 0, 0);
}
