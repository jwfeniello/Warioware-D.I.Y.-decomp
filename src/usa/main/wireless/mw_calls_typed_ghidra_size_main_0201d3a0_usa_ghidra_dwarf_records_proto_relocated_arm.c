/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrainReceivedPackets main_0201d3a0_usa_ghidra_dwarf_records_proto_relocated
#define ReceiveMpPacket target_0201d00c_a4
#define PeekMpPacket target_0201aaec_a2
#define DropOldestPacket target_0201ab54_a1
/* NAMES END */
#include "wwdiy/multiplayer.h"

extern int PeekMpPacket(MpSRMgr *, MpPacketInfo *);
extern void DropOldestPacket(MpSRMgr *);
extern void ReceiveMpPacket(MpSRMgr *, unsigned char aid, MpPacket *, int size);

/* Passes every packet waiting in the received-packet ring to
 * ReceiveMpPacket, oldest first, removing each from the ring. */
void DrainReceivedPackets(MpSRMgr *manager)

{
  MpPacketInfo info;

  while (PeekMpPacket(manager, &info) != 0) {
    ReceiveMpPacket(manager, info.aid, info.packet, info.size);
    DropOldestPacket(manager);
  }
  return;
}
