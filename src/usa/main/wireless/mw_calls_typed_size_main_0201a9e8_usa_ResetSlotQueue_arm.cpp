/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetPacketRing main_0201a9e8_usa_ResetSlotQueue
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
unsigned OS_DisableInterrupts();
void OS_RestoreInterrupts(unsigned);
}
struct InterruptGuard {
  unsigned previous;
  InterruptGuard() : previous(OS_DisableInterrupts()) {}
  ~InterruptGuard() { OS_RestoreInterrupts(previous); }
};

/* Empties the ring of received packets (interrupts disabled). */
extern "C" void ResetPacketRing(MpSRMgr *manager) {
  InterruptGuard irq;
  manager->packetHead = 0;
  manager->packetTail = manager->packetSlots;
}
