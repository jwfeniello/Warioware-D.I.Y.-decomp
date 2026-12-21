#include "wwdiy/multiplayer_calls.h"

int WM_StartConnectEx(MpWmCallback callback, const MpFoundParent *parent, const void *ssid,
                      int powerSave, int authMode);

/* Step from IDLE to CHILD_CONNECTED: connects to the chosen parent. */
int MpStepConnect(MpMgr *session)
{
    ResetMpConnections(session);
    if (session->chosenParent.timer == 0) {
        MpAssertFailed(0x1E82);
    }
    if (WM_StartConnectEx(Wireless_OnConnect, &session->chosenParent, session->pad1C78, 1,
                          0)
        == MP_WM_OPERATING) {
        return MP_STEP_WAITING;
    }
    RaiseMpError(session, MP_ERROR_WM_FAILED);
    return MP_STEP_FAILED;
}
