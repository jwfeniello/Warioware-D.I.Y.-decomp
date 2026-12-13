/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetPacketRing main_0201a9e8_usa_ResetSlotQueue
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
unsigned DisableIrq();
void SetIrqDisableBit(unsigned);
}
struct InterruptGuard {
  unsigned previous;
  InterruptGuard() : previous(DisableIrq()) {}
  ~InterruptGuard() { SetIrqDisableBit(previous); }
};

/* Empties the ring of received packets (interrupts disabled). */
extern "C" void ResetPacketRing(MpSRMgr *manager) {
  InterruptGuard irq;
  manager->packetHead = 0;
  manager->packetTail = manager->packetSlots;
}
