#include "wwdiy/multiplayer.h"
#include "wwdiy/decls/main_lib_nitro.h"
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
