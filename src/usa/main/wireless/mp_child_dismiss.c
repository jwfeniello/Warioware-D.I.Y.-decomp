#include "wwdiy/multiplayer_calls.h"

int IsMpAidConnected(MpMgr *session, unsigned aid);

/* Parent: marks a connected child to be told that the session is over (an
 * MP_RECORD_2 record, sent by WirelessUpdate). */
void DismissMpChild(MpMgr *session, unsigned aid)
{
    if (aid == MP_PARENT_AID) {
        return;
    }
    if (IsMpAidConnected(session, aid) == 0) {
        return;
    }
    session->srMgr->peerBits |= 1 << aid;
}

/* Child: no reconnecting under way, no parents found. */
void ResetMpChildState(MpMgr *session)
{
    session->reconnecting = 0;
    session->reconnectRequested = 0;
    session->field1C92 = 0;
    ClearMpFoundParents(session);
}
