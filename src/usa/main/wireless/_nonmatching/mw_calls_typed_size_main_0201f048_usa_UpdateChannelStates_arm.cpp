/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMpConnections main_0201f048_usa_UpdateChannelStates
#define SetChannelActive target_0201a75c
#define GetMpOwnAid target_0201e18c
#define SetMpOwnAid target_02019fe8
#define DismissMpChild target_0201de24
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"
typedef unsigned char u8;
typedef unsigned int u32;

extern "C" void SetMpOwnAid(MpSRMgr *manager, u32 aid);
extern "C" void SetChannelActive(MpSRMgr *manager, u32 aid, int connected);
extern "C" void DismissMpChild(MpMgr *session, u32 aid);

/* Once a frame: takes over what the wireless callbacks noted about the
 * connections and tells the send/receive manager who came and who went. A
 * new connection of this DS itself gives the manager its own AID. A system
 * that left and came back within the frame is reported as both. A parent
 * that accepts no more children tells the one that came nevertheless that
 * the session is over. */
extern "C" void UpdateMpConnections(MpMgr *session)
{
    u8 wasConnected[MP_MAX_PEERS], came[MP_MAX_PEERS], left[MP_MAX_PEERS];
    u32 i;
    u32 irq = OS_DisableInterrupts();
    for (i = 0; i < MP_MAX_PEERS; i++) {
        MpConnection *connection = &session->connections[i];
        wasConnected[i] = connection->field0;
        came[i] = connection->connectedEvent;
        left[i] = connection->disconnectedEvent;
        connection->field0 = connection->connected;
        connection->connectedEvent = 0;
        connection->disconnectedEvent = 0;
    }
    OS_RestoreInterrupts(irq);
    if ((u32)GetMpOwnAid(session) != MP_AID_UNKNOWN
        && came[GetMpOwnAid(session)] != 0)
        SetMpOwnAid(session->srMgr, GetMpOwnAid(session));
    for (i = 0; i < MP_MAX_PEERS; i++) {
        if (came[i] == 0 && left[i] == 0) continue;
        MpConnection *connection = &session->connections[i];
        int active = wasConnected[i];
        if (active != 0 && left[i] != 0) {
            active = 0;
            SetChannelActive(session->srMgr, i, active);
        } else if (active == 0 && came[i] != 0) {
            active = 1;
            SetChannelActive(session->srMgr, i, active);
        }
        if (active == 0 && connection->field0 != 0) SetChannelActive(session->srMgr, i, 1);
        else if (active != 0 && connection->field0 == 0) SetChannelActive(session->srMgr, i, 1);
        if (session->parentMode != 0 && session->acceptingChildren == 0 && connection->field0 != 0)
            DismissMpChild(session, i);
    }
}
