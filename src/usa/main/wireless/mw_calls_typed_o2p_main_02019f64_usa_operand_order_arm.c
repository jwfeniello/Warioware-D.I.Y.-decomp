/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetChannelManagerSlots main_02019f64_usa_operand_order
#define ReleaseChannelSlotByPointer target_02019b7c
#define gMpMgr target_021a2b34
#define ReleaseAllChannelSlots target_02019bd4
#define ResetChannelSlots target_0201a040
#define FreeChannelBuffers_0201a950 target_0201a950
#define FreeChannelBuffers_0201ac50 target_0201ac50
#define CallChannelFreeCallback target_0201e2ac
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 gMpMgr[];   /* the session object pointer (MpMgr *) */
extern void ReleaseChannelSlotByPointer();
extern void ReleaseAllChannelSlots();
extern void ResetChannelSlots();
extern void FreeChannelBuffers_0201a950();
extern void FreeChannelBuffers_0201ac50();
extern void CallChannelFreeCallback();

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
    CallChannelFreeCallback(session,manager->workBuffer);
    manager->workBuffer = 0;
  }
  manager->workBufferSize = 0;
  manager->workBufferStride = 0;
  FreeChannelBuffers_0201ac50(manager);
  FreeChannelBuffers_0201a950(manager);
  return;
}
