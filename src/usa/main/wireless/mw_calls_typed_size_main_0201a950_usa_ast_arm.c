/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeChannelBuffers_0201a950 main_0201a950_usa_ast
#define gMpMgr target_021a2b34
#define FreeChannelPtrIfSet_0201a9a0 target_0201a9a0
#define FreeChannelPtrIfSet_0201a9c4 target_0201a9c4
#define CallChannelFreeCallback target_0201e2ac
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef int s32;

extern MpMgr *gMpMgr;   /* the session object */
/* free *pointer if set and clear it */
void FreeChannelPtrIfSet_0201a9a0(MpMgr *, void *pointer);
void FreeChannelPtrIfSet_0201a9c4(MpMgr *, void *pointer);
void CallChannelFreeCallback(void *, s32);

/* Frees the three arrays of the packet ring (AllocateAlignedBuffers). */
void FreeChannelBuffers_0201a950(MpSRMgr *manager)
{
  MpMgr *session;
  s32 sizes;
  session = gMpMgr;
  sizes = (s32) manager->packetSizes;
  if (sizes != 0)
  {
    CallChannelFreeCallback(session, sizes);
    manager->packetSizes = 0;
  }
  FreeChannelPtrIfSet_0201a9c4(gMpMgr, &manager->packetAids);
  FreeChannelPtrIfSet_0201a9a0(gMpMgr, &manager->packetData);
}
