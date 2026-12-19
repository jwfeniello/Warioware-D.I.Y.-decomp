/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShutDownMpSession main_0201db08_usa_DrainChannelAndReset
#define UpdateMpSession target_0201e4dc
#define FreeMpPacketBuffer target_0201a9c4
#define StopMpSession target_0201dbf8
#define ResetChannelManagerSlots target_02019f64
#define FreeMpBuffer target_0201a9a0
#define InitMpConfig target_0201d7d0
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
void StopMpSession(MpMgr *), UpdateMpSession(MpMgr *), ResetChannelManagerSlots(MpSRMgr *),
    FreeMpPacketBuffer(MpMgr *, void **), FreeMpBuffer(MpMgr *, void **),
    InitMpConfig(MpMgr *);
}

/* Shuts the session down (CMpMgr's destructor calls it): if WM is in use
 * or busy, asks for the shutdown and runs UpdateMpSession until the
 * session is back in MP_STATE_NONE with nothing pending. Then resets the
 * send/receive manager, frees the WM buffers and restores the default
 * configuration. */
extern "C" void ShutDownMpSession(MpMgr *session) {
  if (session->busy || session->state) {
    StopMpSession(session);
    while ((session->busy == 0 && session->state == MP_STATE_NONE ? 1 : 0) == 0)
      UpdateMpSession(session);
  }
  ResetChannelManagerSlots(session->srMgr);
  FreeMpPacketBuffer(session, &session->mpSendBuffer);
  FreeMpPacketBuffer(session, &session->mpRecvBuffer);
  FreeMpBuffer(session, &session->wmBuffer);
  InitMpConfig(session);
}
