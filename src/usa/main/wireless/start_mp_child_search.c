#include "wwdiy/multiplayer.h"
typedef unsigned char uchar;

extern int QueueMpStates();
extern int GetMpTargetState();
extern int OS_DisableInterrupts();
extern int OS_RestoreInterrupts();

/* Starts looking for parents as a child: from an idle session queues the
 * step to MP_STATE_SCANNING; once that is queued, sets child mode and
 * stores `value` as sessionValue. Returns whether child mode is on. */
uchar StartMpChildSearch(MpMgr *session,int value)

{
  int irq;

  if (session->childMode == 0) {
    if (GetMpTargetState(session) == MP_STATE_IDLE) {
      QueueMpStates(session,MP_STATE_SCANNING);
    }
    if (GetMpTargetState(session) == MP_STATE_SCANNING) {
      irq = OS_DisableInterrupts();
      session->childMode = 1;
      session->sessionValue = value;
      OS_RestoreInterrupts(irq);
    }
  }
  return session->childMode;
}
