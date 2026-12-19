/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MpStepConnect main_0201f680_usa_m2c_sweep_sp2p4_byte_s
#define WM_StartConnectEx target_0209f4e4
#define ResetMpConnections target_0201eb10
#define MpAssertFailed target_0201856c
#define Wireless_OnConnect target_02020334
#define RaiseMpError target_0201ef74
/* NAMES END */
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
