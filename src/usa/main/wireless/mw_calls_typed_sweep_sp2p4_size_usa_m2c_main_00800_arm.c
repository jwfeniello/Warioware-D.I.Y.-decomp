/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearMpSendRequests main_0201c3c8_usa_m2c_sweep_sp2p4_byte_s
#define ClearMpSendRequest target_0201c3ac
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

/* Empties the list of packets handed to WM. */
void ClearMpSendRequests(MpSRMgr *manager)
{
    int i;

    for (i = 0; i < MP_MAX_SEND_REQUESTS; i++) {
        ClearMpSendRequest(manager, &manager->requests[i]);
    }
}
