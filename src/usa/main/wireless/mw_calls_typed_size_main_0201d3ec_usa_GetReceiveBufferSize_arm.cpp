/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetMpParentPacketSize main_0201d3ec_usa_GetReceiveBufferSize
#define gMpPacketConstants target_020c090c
#define GetMpParentPacketSize_data_020c0918 target_020c0918
#define GetMpChildPacketSize_data_020c0920 target_020c0920
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned U;
extern "C" {
extern MpMgr *target_021a2b34;   /* gMpMgr, the session object */
/* Minimum packet data sizes, 4 bytes each: gMpPacketConstants[3] is
 * GetMpParentPacketSize_data_020c0918 (receive), gMpPacketConstants[5] is GetMpChildPacketSize_data_020c0920 (send). */
extern U gMpPacketConstants[], GetMpParentPacketSize_data_020c0918, GetMpChildPacketSize_data_020c0920;
}

/* Size of one MP packet sent by the parent (probably): a 4-byte header,
 * perPeerSize bytes for each of field24 + 1 AIDs, and parentDataSize, at
 * least 4 bytes. The argument (the send/receive manager) is unused. The
 * maximum picks a pointer, as matched. */
extern "C" int GetMpParentPacketSize(void *) {
  MpMgr *session = target_021a2b34;
  U size = 0;
  size += 4;
  if (session->perPeerSize)
    size += session->perPeerSize * (session->field24 + 1);
  U configured = session->parentDataSize;
  size += *(gMpPacketConstants[3] < configured ? &configured : &GetMpParentPacketSize_data_020c0918);
  return size;
}
