/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetMpChildPacketSize main_0201d454_usa_GetSendBufferSize
#define gMpPacketConstants target_020c090c
#define GetMpChildPacketSize_data_020c0920 target_020c0920
#define GetMpParentPacketSize_data_020c0918 target_020c0918
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned U;
extern "C" {
extern MpMgr *target_021a2b34;   /* gMpMgr, the session object */
/* Minimum packet data sizes, 4 bytes each: gMpPacketConstants[3] is
 * GetMpParentPacketSize_data_020c0918 (receive), gMpPacketConstants[5] is GetMpChildPacketSize_data_020c0920 (send). */
extern U gMpPacketConstants[], GetMpParentPacketSize_data_020c0918, GetMpChildPacketSize_data_020c0920;
}

/* Size of one MP packet sent by a child (probably): a 2-byte header,
 * perPeerSize bytes for each of field24 + 1 AIDs, and childDataSize, at
 * least 4 bytes. The argument (the send/receive manager) is unused. The
 * maximum picks a pointer, as matched. */
extern "C" int GetMpChildPacketSize(void *) {
  MpMgr *session = target_021a2b34;
  U size = 0;
  size += 2;
  if (session->perPeerSize)
    size += session->perPeerSize * (session->field24 + 1);
  U configured = session->childDataSize;
  size += *(gMpPacketConstants[5] < configured ? &configured : &GetMpChildPacketSize_data_020c0920);
  return size;
}
