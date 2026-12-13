/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearMpError main_0201dc84_usa_ghidra_stack
#define QueueMpStates target_0201e300
#define MpAssertFailed target_0201856c
/* NAMES END */
#include "wwdiy/multiplayer.h"

extern int QueueMpStates();
extern void MpAssertFailed();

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
