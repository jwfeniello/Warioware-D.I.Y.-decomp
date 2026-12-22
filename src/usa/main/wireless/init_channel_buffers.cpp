#include "wwdiy/multiplayer.h"
#include "wwdiy/decls/main_wireless.h"
typedef unsigned U;
extern "C" {
extern MpMgr *gMpMgr;   /* the session object */
/* constants in rodata (020c090c-020c0927); [4] (020c091c) and [6]
 * (020c0924) are both 1, read through the table and directly */
extern int gMpPacketConstants[], InitChannelBuffers_data_020c091c, InitChannelBuffers_data_020c0924;
void ResetChannelManagerSlots(MpSRMgr *), AllocMpPacketRing(MpSRMgr *),
    AllocMpPeers(MpSRMgr *), ClearMpPeers(MpSRMgr *);
U GetMpChildPacketSize(MpSRMgr *), GetMpParentPacketSize(MpSRMgr *);
void *AllocMpBuffer(MpMgr *, U);
}
/* std::max, as the matched code has it. */
template <class T> static inline const T &larger(const T &a, const T &b) {
  return a < b ? b : a;
}

/* Sets the manager up for a session: resets it, allocates the packet ring
 * and the peers' data, clears the peers, then allocates the work buffer:
 * one stride (the larger of the send and receive buffer sizes, rounded up
 * to 32 bytes) for each of max(maxPlayers, 1) players. */
extern "C" void InitChannelBuffers(MpSRMgr *manager) {
  U receiveSize;
  U sendSize;
  int players;
  ResetChannelManagerSlots(manager);
  AllocMpPacketRing(manager);
  AllocMpPeers(manager);
  ClearMpPeers(manager);
  sendSize = GetMpChildPacketSize(manager);
  receiveSize = GetMpParentPacketSize(manager);
  U size = larger(receiveSize, sendSize);
  if (size) {
    if (gMpMgr->maxPlayers > MP_MAX_PLAYERS)
      MpAssertFailed(1610);
    manager->workBufferStride = (size + 31) & ~31;
    players = gMpMgr->maxPlayers;
    /* max(players, 1), written as two std::max-style pointer selections */
    const int *count = players < gMpPacketConstants[4] ? &InitChannelBuffers_data_020c091c : &players;
    if (gMpPacketConstants[6] >= *count)
      count = &InitChannelBuffers_data_020c0924;
    manager->workBufferSize = manager->workBufferStride * (*count);
    manager->workBuffer = AllocMpBuffer(gMpMgr, manager->workBufferSize);
  }
}
