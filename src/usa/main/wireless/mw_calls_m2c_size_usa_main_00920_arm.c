/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MpStepStartParentMp main_0201fb20_usa_m2c
#define MpAssertFailed target_0201856c
#define WM_StartMP target_0209f8ac
#define Wireless_OnParentStartMp target_020207e4
#define RaiseMpError target_0201ef74
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

/* Step from PARENT to PARENT_MP: the parent starts to exchange data with
 * its children. */
int MpStepStartParentMp(MpMgr *session)
{
    if (session->maxPlayers > MP_MAX_PLAYERS) {
        MpAssertFailed(0x2063);
    }
    if (WM_StartMP(Wireless_OnParentStartMp, session->mpRecvBuffer,
                   (unsigned short)session->mpRecvBufferSize, session->mpSendBuffer,
                   (unsigned short)session->mpSendBufferSize, session->maxPlayers)
        == MP_WM_OPERATING) {
        return MP_STEP_WAITING;
    }
    RaiseMpError(session, MP_ERROR_WM_FAILED);
    return MP_STEP_FAILED;
}
