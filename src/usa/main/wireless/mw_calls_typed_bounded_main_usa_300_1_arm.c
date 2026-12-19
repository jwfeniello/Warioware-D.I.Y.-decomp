/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PushMpPacket main_0201aa3c_usa_typed_bounded
#define GetMpPacketSlot target_0201aa14
#define MpAssertFailed target_0201856c
#define MI_CpuCopy8 target_020956d8
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

/* Puts a packet from `aid` into the ring of received packets. Returns 0 if
 * there is no ring or it is full. */
int PushMpPacket(MpSRMgr *manager, unsigned char aid, const void *packet, unsigned int size)
{
  unsigned slot;
  unsigned char *data;

  if (manager->packetData == 0)
    return 0;
  slot = manager->packetHead;
  if (slot == manager->packetTail)
    return 0;
  data = GetMpPacketSlot(manager, manager->packetHead);
  if (size > manager->packetSlotSize)
    MpAssertFailed(2228);
  MI_CpuCopy8(packet, data, size);
  manager->packetAids[slot] = aid;
  manager->packetSizes[slot] = size;
  if (manager->packetTail >= manager->packetSlots)   /* the ring was empty */
    manager->packetTail = slot;
  if (++manager->packetHead == manager->packetSlots)
    manager->packetHead = 0;
  return 1;
}
