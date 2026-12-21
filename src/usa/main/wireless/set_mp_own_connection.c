#include "wwdiy/multiplayer_calls.h"

int OS_GetMacAddress(unsigned char *macAddress);
void SetMpConnection(MpMgr *session, signed char connected, unsigned aid,
                     const unsigned char *ssid, const unsigned char *macAddress);

/* This DS itself is now connected or disconnected, under its AID
 * (MpMgr.field17C9); when connected it notes its own MAC address. */
void SetMpOwnConnection(MpMgr *session, signed char connected)
{
    if (connected != 0) {
        if (session->field17C9 == MP_AID_UNKNOWN) {
            MpAssertFailed(0x1CAA);
        }
        OS_GetMacAddress(session->connections[session->field17C9].macAddress);
    }
    SetMpConnection(session, connected, session->field17C9, 0, 0);
}
