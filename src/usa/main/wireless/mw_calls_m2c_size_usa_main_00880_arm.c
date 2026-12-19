/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FailMpStep main_0201ef1c_usa_m2c
#define MpStepStartChildMp main_0201f980_usa_m2c
#define MpAssertFailed target_0201856c
#define WM_GetMPSendBufferSize target_0209e8a8
#define WM_GetMPReceiveBufferSize target_0209e914
#define WM_StartMP target_0209f8ac
#define Wireless_OnChildStartMp target_020204d8
#define RaiseMpError target_0201ef74
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

unsigned WM_GetMPSendBufferSize(void);
unsigned WM_GetMPReceiveBufferSize(void);

/* A WM callback reports that the step to `state` failed (MP_ANY_STEP: the
 * step under way); UpdateMpSession then keeps the old state. */
void FailMpStep(MpMgr *session, int state)
{
    if (session->stepBusy == 0) {
        return;
    }
    if (state != MP_ANY_STEP && state != session->stateQueue[0]) {
        return;
    }
    session->stepDone = 1;
    session->stepFailed = 1;
}

/* Step from CHILD_CONNECTED to CHILD_MP: the child starts to exchange data
 * with its parent. The buffers must be large enough for what the parent
 * chose. A failure counts as a lost parent. */
int MpStepStartChildMp(MpMgr *session)
{
    if (WM_GetMPReceiveBufferSize() > session->mpRecvBufferSize) {
        MpAssertFailed(0x1FB2);
    }
    if (WM_GetMPSendBufferSize() > session->mpSendBufferSize) {
        MpAssertFailed(0x1FB3);
    }
    if (session->maxPlayers > MP_MAX_PLAYERS) {
        MpAssertFailed(0x1FB5);
    }
    if (WM_StartMP(Wireless_OnChildStartMp, session->mpRecvBuffer,
                   (unsigned short)session->mpRecvBufferSize, session->mpSendBuffer,
                   (unsigned short)session->mpSendBufferSize, session->maxPlayers)
        == MP_WM_OPERATING) {
        return MP_STEP_WAITING;
    }
    RaiseMpError(session, MP_ERROR_PARENT_LOST);
    return MP_STEP_FAILED;
}
