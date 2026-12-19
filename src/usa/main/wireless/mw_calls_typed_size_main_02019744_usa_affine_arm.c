/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMpSRMgr main_02019744_usa_affine
#define ConstructMpSysSendHandle target_020196e4_a1
#define ConstructMpSysRecvHandle target_02019710
#define DestructMpSysRecvHandle target_02019878
#define ConstructArrayElements target_020b5f70_a5
#define ConstructMpPeers target_0201abac_a1
#define gMpSRMgrVtable target_020c09b8
#define ConstructMpPacketRing target_0201a85c_a1
#define ClearMpRemotePorts target_0201aef4_a1
#define InitChannelRecords target_0201b32c_a1
#define ClearMpSendRequests target_0201c3c8_a1
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern s32 ConstructMpPeers(s32);
extern u32 * ConstructMpSysSendHandle(u32 *);
extern u32 * ConstructMpSysRecvHandle();
extern u32 * DestructMpSysRecvHandle();
extern u8 gMpSRMgrVtable[];   /* CMpSRMgr vtable */
extern void ConstructMpPacketRing(u32);
extern void ClearMpRemotePorts(MpSRMgr *);
extern void InitChannelRecords(MpSRMgr *);
extern void ClearMpSendRequests(void *);
extern void ConstructArrayElements(void *, s32, s32, void *, void *);

/* The CMpSRMgr constructor: builds the two record senders and the two
 * arrays of 16 record receivers, starts unconnected (myAid MP_NO_AID) and
 * clears the packet ring, peers, remote ports, record queue and handle
 * lists. */
MpSRMgr * ConstructMpSRMgr(MpSRMgr *manager)

{
  int i;
  
  manager->vtable = gMpSRMgrVtable;
  ConstructMpSysSendHandle((u32 *)&manager->recordSender);
  ConstructMpSysSendHandle((u32 *)&manager->recordSender14);
  ConstructArrayElements(manager->recordReceivers,MP_MAX_PEERS,sizeof(MpSysRecvHandle),ConstructMpSysRecvHandle,DestructMpSysRecvHandle);
  ConstructArrayElements(manager->recordReceivers14,MP_MAX_PEERS,sizeof(MpSysRecvHandle),ConstructMpSysRecvHandle,DestructMpSysRecvHandle);
  manager->myAid = MP_NO_AID;
  manager->peerDataSize = 0;
  ConstructMpPacketRing((u32)manager);
  ConstructMpPeers((s32)manager);
  ClearMpRemotePorts(manager);
  InitChannelRecords(manager);
  for (i=0; i<MP_MAX_HANDLES; ++i) {
    manager->senders[i] = 0;
  }
  manager->workBuffer = 0;
  manager->workBufferSize = 0;
  manager->workBufferStride = 0;
  manager->field162C = 0;
  manager->field1630 = 0;
  ClearMpSendRequests(manager);
  for (i=0; i<MP_MAX_HANDLES; ++i) {
    manager->receivers[i] = 0;
  }
  manager->nextTag = 1;
  return manager;
}
