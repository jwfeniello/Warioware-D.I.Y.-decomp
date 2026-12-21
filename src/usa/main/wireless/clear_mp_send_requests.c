#include "wwdiy/multiplayer_calls.h"

/* Empties the list of packets handed to WM. */
void ClearMpSendRequests(MpSRMgr *manager)
{
    int i;

    for (i = 0; i < MP_MAX_SEND_REQUESTS; i++) {
        ClearMpSendRequest(manager, &manager->requests[i]);
    }
}
