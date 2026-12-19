/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocMpPacketRing main_0201a870_usa_AllocateAlignedBuffers
#define AllocMpBuffer target_0201e23c
#define FreeChannelBuffers_0201a950 target_0201a950
#define ResetPacketRing target_0201a9e8
#define GetMpChildPacketSize target_0201d454
#define GetMpParentPacketSize target_0201d3ec
#define MpAssertFailed target_0201856c
#define gMpMgr target_021a2b34
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

extern "C" {
void FreeChannelBuffers_0201a950(MpSRMgr *manager), ResetPacketRing(MpSRMgr *manager);
unsigned GetMpChildPacketSize(MpSRMgr *), GetMpParentPacketSize(MpSRMgr *);
}
/* std::max, as a reference. */
inline const unsigned &larger(const unsigned &a, const unsigned &b) {
  return a < b ? b : a;
}

/* Allocates the ring of received packets: four slots for each child and
 * packet of a frame, each large enough for the larger of the two kinds of
 * packet, with the sender and the size of every slot. */
extern "C" void AllocMpPacketRing(MpSRMgr *manager) {
  MpMgr *session = gMpMgr;
  FreeChannelBuffers_0201a950(manager);
  manager->packetSlots = session->field24 * session->maxPlayers * 4;
  unsigned size = larger(GetMpParentPacketSize(manager), GetMpChildPacketSize(manager));
  unsigned slotSize = (size + 3) & ~3u;
  manager->packetSlotSize = slotSize;
  manager->packetData =
      (unsigned char *)AllocMpBuffer(session, slotSize * manager->packetSlots);
  manager->packetAids = (unsigned char *)AllocMpBuffer(session, manager->packetSlots);
  manager->packetSizes = (unsigned *)AllocMpBuffer(session, manager->packetSlots * 4);
  if ((unsigned)manager->packetData & 1)
    MpAssertFailed(0x878);
  if ((unsigned)manager->packetSizes & 3)
    MpAssertFailed(0x87a);
  ResetPacketRing(manager);
}
