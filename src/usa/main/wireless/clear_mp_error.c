#include "wwdiy/multiplayer.h"
#include "wwdiy/decls/main_wireless.h"

extern int QueueMpStates();

/* Clears the session's error, unless it is MP_ERROR_FATAL (returns 0
 * then). The session must be IDLE (assertion); with `shutDown` set the
 * session is then sent on to MP_STATE_NONE. */
int ClearMpError(MpMgr *session,int shutDown)

{
  if (session->error == MP_ERROR_FATAL) {
    return 0;
  }
  if (session->error != MP_ERROR_NONE) {
    if (session->state != MP_STATE_IDLE) {
      MpAssertFailed(0x15ec);
    }
    session->error = MP_ERROR_NONE;
    if (shutDown != 0) {
      QueueMpStates(session,MP_STATE_NONE);
    }
  }
  return 1;
}
