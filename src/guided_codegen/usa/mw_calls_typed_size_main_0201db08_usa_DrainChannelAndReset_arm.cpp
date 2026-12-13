/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShutDownMpSession main_0201db08_usa_DrainChannelAndReset
#define UpdateMpSession target_0201e4dc
#define FreeChannelPtrIfSet_0201a9c4 target_0201a9c4
#define RequestChannelDrain target_0201dbf8
#define ResetChannelManagerSlots target_02019f64
#define FreeChannelPtrIfSet_0201a9a0 target_0201a9a0
#define InitDefaultChannelConfig target_0201d7d0
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
void RequestChannelDrain(MpMgr *), UpdateMpSession(MpMgr *), ResetChannelManagerSlots(MpSRMgr *),
    FreeChannelPtrIfSet_0201a9c4(MpMgr *, void **), FreeChannelPtrIfSet_0201a9a0(MpMgr *, void **),
    InitDefaultChannelConfig(MpMgr *);
}

/* Shuts the session down (CMpMgr's destructor calls it): if WM is in use
 * or busy, asks for the shutdown and runs UpdateMpSession until the
 * session is back in MP_STATE_NONE with nothing pending. Then resets the
 * send/receive manager, frees the WM buffers and restores the default
 * configuration. */
extern "C" void ShutDownMpSession(MpMgr *session) {
  if (session->busy || session->state) {
    RequestChannelDrain(session);
    while ((session->busy == 0 && session->state == MP_STATE_NONE ? 1 : 0) == 0)
      UpdateMpSession(session);
  }
  ResetChannelManagerSlots(session->srMgr);
  FreeChannelPtrIfSet_0201a9c4(session, &session->mpSendBuffer);
  FreeChannelPtrIfSet_0201a9c4(session, &session->mpRecvBuffer);
  FreeChannelPtrIfSet_0201a9a0(session, &session->wmBuffer);
  InitDefaultChannelConfig(session);
}
