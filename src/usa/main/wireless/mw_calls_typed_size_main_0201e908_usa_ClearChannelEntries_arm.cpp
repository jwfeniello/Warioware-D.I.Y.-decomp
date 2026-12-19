/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetMpStateMachine main_0201e908_usa_ClearChannelEntries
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

/* Resets the state machine: MP_STATE_NONE, an empty step queue, and all
 * step and mode flags (0x23BC-0x23C6) cleared. Errors are kept. */
extern "C" void ResetMpStateMachine(MpMgr *session) {
  InterruptGuard irq;
  session->state = MP_STATE_NONE;
  for (int i = 0; i < MP_STATE_QUEUE_SIZE; ++i)
    session->stateQueue[i] = MP_STATE_END;
  session->stepBusy = 0;
  session->stepDone = 0;
  session->stepFailed = 0;
  session->busy = 0;
  session->shuttingDown = 0;
  session->scanning = 0;
  session->field23C2 = 0;
  session->parentMode = 0;
  session->childMode = 0;
  session->field23C5 = 0;
  session->field23C6 = 0;
}
