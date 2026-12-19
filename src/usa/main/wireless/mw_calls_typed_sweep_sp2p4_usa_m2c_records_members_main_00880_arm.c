/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMpOwnConnection main_0201f2f0_usa_m2c_records_members_sweep_sp2p4_natural
#define OS_GetMacAddress target_02094c8c
#define SetMpConnection target_0201f248
#define MpAssertFailed target_0201856c
/* NAMES END */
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
