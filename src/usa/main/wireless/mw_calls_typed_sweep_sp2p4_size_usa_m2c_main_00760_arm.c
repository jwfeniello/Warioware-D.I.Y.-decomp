/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearMpRemotePorts main_0201aef4_usa_m2c_sweep_sp2p4_byte_s
#define ClearMpRemotePort target_0201aed4
/* NAMES END */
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
