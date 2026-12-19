/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasPendingMpError main_0201e4a8_usa_HasChannelRequest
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

/* Whether an error was raised and not yet taken over (pendingError). */
extern "C" int HasPendingMpError(MpMgr *session) {
  int result;
  {
    InterruptGuard irq;
    result = session->pendingError != MP_ERROR_NONE;
  }
  return result;
}
