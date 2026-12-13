/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMpConnection main_0201f248_usa_return_path
#define MpAssertFailed target_0201856c
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned int u32;
typedef signed char s8;
typedef unsigned char u8;

void MpAssertFailed();

/* Records that `aid` connected (`connected` set) or disconnected, raising
 * the matching event flag. On connection also stores the AID, the 24
 * bytes at `ssid` and the 6-byte `macAddress` when given. */
void SetMpConnection(MpMgr *session, s8 connected, u32 aid, u8 *ssid, u8 *macAddress) {
    MpConnection *entry;
    u32 i;

    if (aid >= MP_MAX_PEERS) {
        MpAssertFailed(0x1C87);
    }
    entry = &session->connections[aid];
    entry->connected = connected;
    if (connected != 0) {
        entry->connectedEvent = 1;
    } else {
        entry->disconnectedEvent = 1;
    }
    if (connected != 0) {
        entry->aid = (s8) aid;
        if (ssid != 0) {
            i = 0;
            do {
                entry->ssid[i] = ssid[i];
                i += 1;
            } while (i < 0x18U);
        }
        if (macAddress == 0) {
            return;
        }
        i = 0;
        do {
            entry->macAddress[i] = macAddress[i];
            i += 1;
        } while (i < 6U);
    } else {
        return;
    }
}
