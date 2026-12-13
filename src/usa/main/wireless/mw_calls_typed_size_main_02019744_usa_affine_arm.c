/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMpSRMgr main_02019744_usa_affine
#define ConstructMpSysSendHandle target_020196e4_a1
#define ConstructMpSysRecvHandle target_02019710
#define DestructBlockBase_02019878 target_02019878
#define ConstructArrayElements target_020b5f70_a5
#define ClearChannelSlots target_0201abac_a1
#define ClearFields0CTo14 target_0201a85c_a1
#define ResetChannelSlotArray target_0201aef4_a1
#define InitChannelRecords target_0201b32c_a1
#define ClearAllChannelEntries target_0201c3c8_a1
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern s32 ClearChannelSlots(s32);
extern u32 * ConstructMpSysSendHandle(u32 *);
extern u32 * ConstructMpSysRecvHandle();
extern u32 * DestructBlockBase_02019878();
extern u8 target_020c09b8[];   /* CMpSRMgr vtable */
extern void ClearFields0CTo14(u32);
extern void ResetChannelSlotArray(MpSRMgr *);
extern void InitChannelRecords(MpSRMgr *);
extern void ClearAllChannelEntries(void *);
extern void ConstructArrayElements(void *, s32, s32, void *, void *);

/* The CMpSRMgr constructor: builds the two record senders and the two
 * arrays of 16 record receivers, starts unconnected (myAid MP_NO_AID) and
 * clears the packet ring, peers, remote ports, record queue and handle
 * lists. */
MpSRMgr * ConstructMpSRMgr(MpSRMgr *manager)

{
  int i;
  
  manager->vtable = target_020c09b8;
  ConstructMpSysSendHandle((u32 *)&manager->recordSender);
  ConstructMpSysSendHandle((u32 *)&manager->recordSender14);
  ConstructArrayElements(manager->recordReceivers,MP_MAX_PEERS,sizeof(MpSysRecvHandle),ConstructMpSysRecvHandle,DestructBlockBase_02019878);
  ConstructArrayElements(manager->recordReceivers14,MP_MAX_PEERS,sizeof(MpSysRecvHandle),ConstructMpSysRecvHandle,DestructBlockBase_02019878);
  manager->myAid = MP_NO_AID;
  manager->peerDataSize = 0;
  ClearFields0CTo14((u32)manager);
  ClearChannelSlots((s32)manager);
  ResetChannelSlotArray(manager);
  InitChannelRecords(manager);
  for (i=0; i<MP_MAX_HANDLES; ++i) {
    manager->senders[i] = 0;
  }
  manager->workBuffer = 0;
  manager->workBufferSize = 0;
  manager->workBufferStride = 0;
  manager->field162C = 0;
  manager->field1630 = 0;
  ClearAllChannelEntries(manager);
  for (i=0; i<MP_MAX_HANDLES; ++i) {
    manager->receivers[i] = 0;
  }
  manager->nextTag = 1;
  return manager;
}
