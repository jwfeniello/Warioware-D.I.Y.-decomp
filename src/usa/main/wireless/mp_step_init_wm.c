#include "wwdiy/multiplayer.h"
#include "wwdiy/decls/main_wireless.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

s32 WM_Init(void *, u8);
s32 WM_SetPortCallback(u16, void *, s32);
void RaiseMpError(MpMgr *, s32);
void Wireless_OnPortRecv(void *);

/* The WM port all packets of the session travel on. */
#define MP_WM_PORT 12

/* Step handler for MP_STATE_NONE -> MP_STATE_INITIALIZED: WM_Init with
 * the system buffer and DMA channel, then Wireless_OnPortRecv as the
 * callback of WM port 12. Returns 0 when done, 2 after raising
 * MP_ERROR_FATAL on a failure (the step handlers return 1 while a WM
 * call is in progress, probably). The loop over all 16 ports is kept as
 * matched. */
s32 MpStepInitWm(MpMgr *session) {
    u32 port;

    if (session->wmBuffer == 0) {
        MpAssertFailed(0x1DBA);
    }
    if (WM_Init(session->wmBuffer, session->dmaChannel) != 0) {
        RaiseMpError(session, MP_ERROR_FATAL);
        return 2;
    }
    port = 0;
    while (port < 0x10U) {
        if ((port == MP_WM_PORT) && (WM_SetPortCallback((u16) port, Wireless_OnPortRecv, 0) != 0)) {
            RaiseMpError(session, MP_ERROR_FATAL);
            return 2;
        }
        port += 1;
    }
    return 0;
}
