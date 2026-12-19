/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeChannelBuffers_0201a950 main_0201a950_usa_ast
#define gMpMgr target_021a2b34
#define FreeMpBuffer target_0201a9a0
#define FreeMpPacketBuffer target_0201a9c4
#define ReleaseMpBuffer target_0201e2ac
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef int s32;

extern MpMgr *gMpMgr;   /* the session object */
/* free *pointer if set and clear it */
void FreeMpBuffer(MpMgr *, void *pointer);
void FreeMpPacketBuffer(MpMgr *, void *pointer);
void ReleaseMpBuffer(void *, s32);

/* Frees the three arrays of the packet ring (AllocMpPacketRing). */
void FreeChannelBuffers_0201a950(MpSRMgr *manager)
{
  MpMgr *session;
  s32 sizes;
  session = gMpMgr;
  sizes = (s32) manager->packetSizes;
  if (sizes != 0)
  {
    ReleaseMpBuffer(session, sizes);
    manager->packetSizes = 0;
  }
  FreeMpPacketBuffer(gMpMgr, &manager->packetAids);
  FreeMpBuffer(gMpMgr, &manager->packetData);
}
