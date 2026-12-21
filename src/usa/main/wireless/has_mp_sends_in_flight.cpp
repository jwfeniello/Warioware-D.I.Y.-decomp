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
