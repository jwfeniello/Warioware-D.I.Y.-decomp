#include "wwdiy/multiplayer.h"
extern "C" void RaiseMpError(MpMgr *, int);

/* Appends `state` to the step queue; a full queue raises
 * MP_ERROR_FATAL. */
extern "C" void AppendMpState(MpMgr *session, int state) {
  for (int i = 0; i < MP_STATE_QUEUE_SIZE; ++i) {
    if (session->stateQueue[i] == MP_STATE_END) {
      session->stateQueue[i] = state;
      if (i + 1 < MP_STATE_QUEUE_SIZE)
        session->stateQueue[i + 1] = MP_STATE_END;
      return;
    }
  }
  RaiseMpError(session, MP_ERROR_FATAL);
}
