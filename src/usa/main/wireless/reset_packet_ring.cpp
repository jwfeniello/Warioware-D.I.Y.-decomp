#include "wwdiy/multiplayer.h"
#include "wwdiy/decls/main_lib_nitro.h"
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
