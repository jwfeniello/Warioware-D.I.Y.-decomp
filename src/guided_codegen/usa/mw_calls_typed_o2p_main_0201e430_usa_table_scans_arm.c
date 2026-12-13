/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetMpTargetState main_0201e430_usa_table_scans
/* NAMES END */
#include "wwdiy/multiplayer.h"

/* The state the session will be in once its queued steps are done: the
 * last queued state, or the current state when nothing is queued. */
int GetMpTargetState(MpMgr *session)

{
  int last;
  int i;

  last = session->state;
  for (i = 0; i < MP_STATE_QUEUE_SIZE; i++) {
    int queued = session->stateQueue[i];
    if (queued == MP_STATE_END)
      break;
    last = queued;
  }
  return last;
}
