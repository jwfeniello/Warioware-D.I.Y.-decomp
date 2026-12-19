/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasMpSendsInFlight main_0201d4f8_usa_HasPendingChannelRequests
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
  unsigned previous;
  InterruptGuard() : previous(OS_DisableInterrupts()) {}
  ~InterruptGuard() { OS_RestoreInterrupts(previous); }
};

/* Whether any WM send of the manager is still waiting for its callback. */
extern "C" int HasMpSendsInFlight(MpSRMgr *manager) {
  InterruptGuard irq;
  return manager->field1630 != 0;
}
