/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsMpStepPending main_0201e46c_usa_HasChannelEntries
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

/* Whether a state step is in progress or queued. */
extern "C" int IsMpStepPending(MpMgr *session) {
  int result;
  {
    InterruptGuard irq;
    result = session->stepBusy != 0 || session->stateQueue[0] != MP_STATE_END;
  }
  return result;
}
