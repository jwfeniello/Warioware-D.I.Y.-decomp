/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrainReceivedPackets main_0201d3a0_usa_ghidra_dwarf_records_proto_relocated
#define ReceiveChannelPacket target_0201d00c_a4
#define GetPoolEntryInfo target_0201aaec_a2
#define DropOldestPacket target_0201ab54_a1
/* NAMES END */
#include "wwdiy/multiplayer.h"

extern int GetPoolEntryInfo(MpSRMgr *, MpPacketInfo *);
extern void DropOldestPacket(MpSRMgr *);
extern void ReceiveChannelPacket(MpSRMgr *, unsigned char aid, MpPacket *, int size);

/* Passes every packet waiting in the received-packet ring to
 * ReceiveChannelPacket, oldest first, removing each from the ring. */
void DrainReceivedPackets(MpSRMgr *manager)

{
  MpPacketInfo info;

  while (GetPoolEntryInfo(manager, &info) != 0) {
    ReceiveChannelPacket(manager, info.aid, info.packet, info.size);
    DropOldestPacket(manager);
  }
  return;
}
