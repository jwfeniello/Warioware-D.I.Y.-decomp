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
