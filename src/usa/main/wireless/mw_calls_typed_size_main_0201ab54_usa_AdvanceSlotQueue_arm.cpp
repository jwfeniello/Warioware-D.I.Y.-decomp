/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DropOldestPacket main_0201ab54_usa_AdvanceSlotQueue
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
