/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMpBusyFlag main_0201ebe0_usa_UpdateChannelPendingFlag
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
#define HasPendingMpError target_0201e4a8
#define IsMpStepPending target_0201e46c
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
extern "C" int HasPendingMpError(MpMgr *);
extern "C" int IsMpStepPending(MpMgr *);

/* Sets `busy` when an error is pending or a state step is in progress or
 * queued. */
extern "C" void UpdateMpBusyFlag(MpMgr *session) {
  {
    InterruptGuard irq;
    int value = HasPendingMpError(session);
    if (!value)
      value = IsMpStepPending(session);
    session->busy = value;
  }
}
