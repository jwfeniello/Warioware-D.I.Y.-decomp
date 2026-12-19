/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RaiseMpError main_0201ef74_usa_RequestChannelState
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
unsigned OS_DisableInterrupts();
void OS_RestoreInterrupts(unsigned);
}
/* Disables interrupts for its lifetime. */
struct InterruptGuard {
  unsigned prior;
  InterruptGuard() : prior(OS_DisableInterrupts()) {}
  ~InterruptGuard() { OS_RestoreInterrupts(prior); }
};

/* Raises `error` (enum MpError) as the pending error. It is ignored while
 * MP_ERROR_FATAL is pending or in effect, and while another error is
 * pending or in effect unless it is MP_ERROR_FATAL itself. */
extern "C" void RaiseMpError(MpMgr *session, int error) {
  InterruptGuard irq;
  int allow = 0;
  int current = session->pendingError;
  if (current == MP_ERROR_FATAL || session->error == MP_ERROR_FATAL)
    return;
  if (!current && !session->error)
    allow = 1;
  else if (error == MP_ERROR_FATAL)
    allow = 1;
  if (allow) {
    session->pendingError = error;
    session->errorRaised = 1;
  }
}
