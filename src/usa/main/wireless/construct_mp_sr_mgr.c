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
extern void __cxa_vec_ctor(void *, s32, s32, void *, void *);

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
  __cxa_vec_ctor(manager->recordReceivers,MP_MAX_PEERS,sizeof(MpSysRecvHandle),ConstructMpSysRecvHandle,DestructMpSysRecvHandle);
  __cxa_vec_ctor(manager->recordReceivers14,MP_MAX_PEERS,sizeof(MpSysRecvHandle),ConstructMpSysRecvHandle,DestructMpSysRecvHandle);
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
