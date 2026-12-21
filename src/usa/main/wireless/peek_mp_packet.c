#include "wwdiy/multiplayer_calls.h"

/* The oldest packet in the ring of received packets: its sender, data and
 * size. Returns 0 if the ring is empty. Interrupts are off meanwhile, since
 * a WM callback fills the ring. */
int PeekMpPacket(MpSRMgr *manager, MpPacketInfo *info)
{
    int irq = OS_DisableInterrupts();
    unsigned slot = manager->packetTail;

    if (slot >= manager->packetSlots) {
        OS_RestoreInterrupts(irq);
        return 0;
    }
    info->aid = manager->packetAids[slot];
    info->packet = (MpPacket *)GetMpPacketSlot(manager, slot);
    info->size = manager->packetSizes[slot];
    OS_RestoreInterrupts(irq);
    return 1;
}
