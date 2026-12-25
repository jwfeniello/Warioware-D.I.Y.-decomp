#include "wwdiy/multiplayer_calls.h"
typedef unsigned long u32;
typedef unsigned char u8;

extern "C" void SetMpOwnAid(MpSRMgr *manager, unsigned aid);
extern "C" void SetChannelActive(MpSRMgr *manager, int aid, int connected);
extern "C" void DismissMpChild(MpMgr *session, unsigned aid);

/* Once a frame: takes over what the wireless callbacks noted about the
 * connections and tells the send/receive manager who came and who went. A
 * new connection of this DS itself gives the manager its own AID. A system
 * that left and came back within the frame is reported as both. A parent
 * that accepts no more children tells the one that came nevertheless that
 * the session is over. */
extern "C" void UpdateMpConnections(MpMgr *session)
{
    u8 wasConnected[MP_MAX_PEERS], came[MP_MAX_PEERS], left[MP_MAX_PEERS];
    {
        InterruptLock lock;
        u32 irq = OS_DisableInterrupts();
        for (u32 i = 0; i < MP_MAX_PEERS; i++) {
            MpConnection *connection = &session->connections[i];
            wasConnected[i] = connection->field0;
            came[i] = connection->connectedEvent;
            left[i] = connection->disconnectedEvent;
            connection->field0 = connection->connected;
            connection->connectedEvent = 0;
            connection->disconnectedEvent = 0;
        }
        OS_RestoreInterrupts(irq);
    }
    if (GetMpOwnAid(session) != MP_AID_UNKNOWN && came[GetMpOwnAid(session)])
        SetMpOwnAid(session->srMgr, GetMpOwnAid(session));
    for (u32 i = 0; i < MP_MAX_PEERS; i++) {
        if (!came[i] && !left[i])
            continue;
        MpConnection *connection = &session->connections[i];
        int active = wasConnected[i];
        if (active && left[i]) {
            active = 0;
            SetChannelActive(session->srMgr, i, active);
        } else if (!active && came[i]) {
            active = 1;
            SetChannelActive(session->srMgr, i, active);
        }
        if (!active && connection->field0)
            SetChannelActive(session->srMgr, i, 1);
        else if (active && !connection->field0)
            SetChannelActive(session->srMgr, i, 1);
        if (session->parentMode && !session->acceptingChildren && connection->field0)
            DismissMpChild(session, i);
    }
}
