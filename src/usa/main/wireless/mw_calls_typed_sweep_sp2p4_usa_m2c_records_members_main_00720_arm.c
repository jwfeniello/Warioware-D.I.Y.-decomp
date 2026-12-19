/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PeekMpPacket main_0201aaec_usa_m2c_records_members_sweep_sp2p4_natural
#define OS_RestoreInterrupts target_02094b80
#define OS_DisableInterrupts target_02094b6c
#define GetMpPacketSlot target_0201aa14
/* NAMES END */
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
