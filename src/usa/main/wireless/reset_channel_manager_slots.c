#include "wwdiy/multiplayer.h"
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 gMpMgr[];   /* the session object pointer (MpMgr *) */
extern void ReleaseChannelSlotByPointer();
extern void ReleaseAllChannelSlots();
extern void ResetChannelSlots();
extern void FreeChannelBuffers_0201a950();
extern void FreeMpPeers();
extern void ReleaseMpBuffer();

/* Shuts the manager down: resets the session state, removes every sender
 * (its own record senders too), frees the work buffer, the peers' data and
 * the packet ring. Also called by the destructors. The session pointer is
 * read through a byte array as in the retail code. */
void ResetChannelManagerSlots(MpSRMgr *manager)

{
  ResetChannelSlots(manager);
  ReleaseAllChannelSlots(manager);
  ReleaseChannelSlotByPointer(manager,&manager->recordSender);
  ReleaseChannelSlotByPointer(manager,&manager->recordSender14);
  u32 *session = (*(u32 * *)gMpMgr);
  if (manager->workBuffer != 0) {
    ReleaseMpBuffer(session,manager->workBuffer);
    manager->workBuffer = 0;
  }
  manager->workBufferSize = 0;
  manager->workBufferStride = 0;
  FreeMpPeers(manager);
  FreeChannelBuffers_0201a950(manager);
  return;
}
