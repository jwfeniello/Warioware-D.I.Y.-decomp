/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DropOldestPacket main_0201ab54_usa_AdvanceSlotQueue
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

/* Drops the oldest packet of the received-packet ring (interrupts
 * disabled): the read slot moves on, wrapping, and the ring is marked
 * empty when it reaches the write slot. */
extern "C" void DropOldestPacket(MpSRMgr *manager) {
  InterruptGuard irq;
  if (manager->packetTail < manager->packetSlots) {
    ++manager->packetTail;
    if (manager->packetTail == manager->packetSlots)
      manager->packetTail = 0;
    if (manager->packetTail == manager->packetHead)
      manager->packetTail = manager->packetSlots;
  }
}
