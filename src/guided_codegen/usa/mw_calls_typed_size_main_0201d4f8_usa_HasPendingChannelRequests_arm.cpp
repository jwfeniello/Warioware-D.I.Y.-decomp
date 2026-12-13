/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasMpSendsInFlight main_0201d4f8_usa_HasPendingChannelRequests
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
unsigned DisableIrq();
void SetIrqDisableBit(unsigned);
}
/* Disables interrupts for its lifetime. */
struct InterruptGuard {
  unsigned previous;
  InterruptGuard() : previous(DisableIrq()) {}
  ~InterruptGuard() { SetIrqDisableBit(previous); }
};

/* Whether any WM send of the manager is still waiting for its callback. */
extern "C" int HasMpSendsInFlight(MpSRMgr *manager) {
  InterruptGuard irq;
  return manager->field1630 != 0;
}
