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
