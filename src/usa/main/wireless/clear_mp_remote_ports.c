#include "wwdiy/multiplayer_calls.h"

/* Empties the list of receivers the peers have opened. */
void ClearMpRemotePorts(MpSRMgr *manager)
{
    int i;

    for (i = 0; i < MP_MAX_REMOTE_PORTS; i++) {
        ClearMpRemotePort(manager, &manager->remotePorts[i]);
    }
    manager->remotePortCount = 0;
}
